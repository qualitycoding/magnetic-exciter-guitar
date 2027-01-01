// mxg engine: strings, exciter loops, pickup, output stage (plan/DECISIONS.md D-012..D-022).
//
// Structure. Up to six voices (one per string) each hold a ModalString and the weights that read and drive it.
// The exciter topologies are EBow (monophonic, one loop over the excited string), Sustainer (one shared loop
// whose sense is the sum over all held strings, assisted filter tracking the latest note), Polyphonic and Lorentz
// (one loop per held string). Everything runs at the internal rate (2 x host up to 96 kHz); the pickup network is
// followed by a half-band decimator and an ADAA1-tanh soft clip at the host rate.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

#if defined(__SSE__) || defined(_M_X64) || defined(_M_IX86)
#include <xmmintrin.h>
#endif

#include "mxg/dsp.h"
#include "mxg/engine.h"

namespace mxg {
namespace {
constexpr double kPi = std::numbers::pi;
constexpr int kMaxStrings = 6;
constexpr int kControlHostSamples = 32;   // coefficient recomputation interval (D-021)
constexpr int kNetworkHostSamples = 64;   // network recomputation / crossfade interval (D-021)
constexpr double kFCut = 10000.0;         // Hz, highest modelled partial (D-012)
constexpr double kMuRef = 2.263e-3;       // kg/m, D3 guitar string (D-014)

// Exciter and pickup constants (D-013, D-014, D-016, D-017; tools/oracle/mxg_ref.py ExciterConfig, PickupConfig)
constexpr double kRamp = 0.03;            // s, engage/disengage ramp
constexpr double kVRail = 4.5;            // V, rail of the exciter amplifier at velocity 1
constexpr double kVelFloor = 1.0 / 127.0; // smallest velocity that scales the rail (MIDI velocity 1)
constexpr double kCoilR = 24.0;           // ohm
constexpr double kISat = 0.6, kIOff = 0.2;
constexpr double kGapDrive = 0.003, kGapSense = 0.003, kRMin = 0.0005;
constexpr double kForceEff = 0.02, kMassExp = 0.5;
constexpr double kTurns = 300.0;
constexpr double kPoleRadius = 0.00465;
constexpr double kLorentzK = 0.0025;      // N/A
constexpr double kMountedGain = 10.0;     // electronics gain of the mounted topologies relative to the EBow (D-014)
constexpr double kSenseLp = 2000.0;       // Hz
constexpr double kHpHz = 20.0, kApHz = 5.0, kBpQ = 2.0;
constexpr double kPurifyQ = 1.0;           // Q of the Harmonic-mode output filter (G-LISTEN round 1)
constexpr double kNoiseV = 1e-7;          // V rms sense-coil noise floor
constexpr double kEbowSpacing = 0.018;    // m, sense-to-drive distance
constexpr double kCoilWidth = 0.0093;     // m
constexpr double kDriveFrac = 0.25, kSenseFrac = 0.0618;
constexpr double kPickupGap = 0.003, kSigmaY = 0.004, kHumSpacing = 0.018;
constexpr double kReleaseGamma = 30.0;    // 1/s extra damping on release (D-015)
constexpr double kRunawayGaps = 20.0;  // |pickup-point displacement| beyond this (60 mm) is numerical runaway, never playing (F-002)
constexpr double kVoiceOffLevel2 = 1e-12; // (1e-6)^2: -120 dB, a releasing string is freed below it (D-021)

constexpr double kForceK = kForceEff * (4e-7 * kPi) * kTurns * kTurns * (kPi * kPoleRadius * kPoleRadius) / 4.0;

struct PickupShape {
    double leq, req;       // Novak shape (D-016)
    double rs, lp, cCoil;  // coil: series resistance, inductance, capacitance
    bool humbucker;
};
constexpr PickupShape kPickups[3] = {{12.98e-3, 2.77e-3, 6.0e3, 2.2, 110e-12, false},
                                     {9.86e-3, 1.34e-3, 8.0e3, 4.2, 150e-12, true},
                                     {13.11e-3, 1.88e-3, 14.0e3, 6.0, 130e-12, false}};

// Make-up gain per [topology][instrument group (0 guitar, 1 bass)][mode family (0 normal, 1 harmonic)] (D-019).
// Produced by `python3 tools/calibrate_levels.py build/mxg_calibrate` run with this table at all 1.0 (S-006).
constexpr double kMakeup[4][2][2] = {
    {{0.613698, 1.59184}, {2.87624, 4.46062}},
    {{0.601825, 0.961468}, {2.77776, 4.67054}},
    {{0.601825, 0.961468}, {2.77776, 4.67054}},
    {{0.459, 0.515039}, {0.651835, 0.744753}},
};

struct ScopedFtz {
#if defined(__SSE__) || defined(_M_X64) || defined(_M_IX86)
    unsigned saved;
    ScopedFtz() : saved(_mm_getcsr()) { _mm_setcsr(saved | 0x8040u); }  // FTZ (bit 15) and DAZ (bit 6)
    ~ScopedFtz() { _mm_setcsr(saved); }
#elif defined(__aarch64__)
    std::uint64_t saved;
    ScopedFtz() {
        asm volatile("mrs %0, fpcr" : "=r"(saved));
        const std::uint64_t v = saved | (1ull << 24);  // FZ
        asm volatile("msr fpcr, %0" : : "r"(v));
    }
    ~ScopedFtz() { asm volatile("msr fpcr, %0" : : "r"(saved)); }
#else
    ScopedFtz() = default;
#endif
};

double smoothingCoeff(double seconds, double rate) { return 1.0 - std::exp(-1.0 / (seconds * rate)); }

// Deterministic noise: xorshift32 and an Irwin-Hall sum of four uniforms scaled to unit variance.
struct Noise {
    std::uint32_t s = 1;
    void seed(std::uint32_t v) { s = v ? v : 1; }
    double uniform() {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return static_cast<double>(s) * (1.0 / 4294967296.0);
    }
    double gaussian() { return (uniform() + uniform() + uniform() + uniform() - 2.0) * 1.7320508075688772; }
};

// One exciter loop: sense -> (low-pass, high-pass, band-pass pair or raw all-pass) -> saturator -> drive coil.
struct Loop {
    OnePoleHP hp;
    OnePoleAP ap;
    BandPass bp1, bp2;
    BandPass bp3;   // Harmonic mode: output filter after the saturator, centred on the target partial
    bool purify = false;
    Adaa1Tanh sat;
    RLCoil coil;
    double lpY = 0.0;
    double env = 0.0;  // 0..1 engage/disengage ramp
    float pol = 1.f;
    bool raw = false;

    void clear() {
        hp.reset();
        ap.reset();
        bp1.reset();
        bp2.reset();
        bp3.reset();
        sat.reset();
        coil.reset();
        lpY = 0.0;
        env = 0.0;
    }
};

struct Voice {
    ModalString ms;
    ModalCoeffs co;
    std::vector<float> wa, ws, wp;  // drive, sense and pickup weights (size = max modes)
    bool held = false;              // holds a note (D-021 "sounding")
    bool active = false;            // rendered: held, or releasing and still audible
    int midi = -1, fret = 0, stringIdx = 0;
    std::uint64_t seq = 0;
    float velocity = 1.f;
    double length = 0.6477, f0 = 82.41, mu = 1e-3, ea = 3e4, kmag = 0.0, lorentz = 0.0;
    double makeup = 1.0;
    double gain = 0.0;              // smoothed electronics gain x velocity
    double rail = kVRail;           // smoothed rail of the exciter amplifier: kVRail x velocity (G-LISTEN round 1)
    Loop loop;
    double phiSPrev = 0.0, phiPPrev = 0.0;
    bool phiSInit = false, phiPInit = false;
    double level2 = 0.0;            // exponential mean square of the pickup-point displacement / gap (view() level)
    int loopTopology = 0;           // topology the voice was started with
    double ws3[3] = {0, 0, 0}, wa3[3] = {0, 0, 0};
    double disp = 0.0;
};

void weights3(double x, double width, double length, double out[3]) {
    for (int p = 1; p <= 3; ++p) {
        const double a = p * width / (2.0 * length), sinc = a == 0.0 ? 1.0 : std::sin(kPi * a) / (kPi * a);
        out[p - 1] = (x > 0.0 && x < length) ? std::sin(p * kPi * x / length) * sinc : 0.0;
    }
}
}  // namespace

struct Engine::Impl {
    double hostRate = 48000.0, fsInt = 96000.0;
    int ratio = 2, maxBlock = 128;
    std::size_t maxModes = 0;
    ParamValues p = defaultParams();
    bool wheelOverride = false;
    float wheelValue = 0.f;
    float bend = 0.f;  // normalised -1..1
    std::array<Voice, kMaxStrings> voices;
    std::uint64_t seqCounter = 0;
    int tracked = -1;  // Sustainer: most recently played held string
    Loop shared;       // Sustainer loop
    double sharedGain = 0.0;
    double sharedRail = kVRail;
    Noise noise;
    int heldTopology = 0;

    // pickup and output
    PickupShape ps = kPickups[0];
    double dpsi0 = -1.0;
    Iir3 netA, netB;
    int xfadeLeft = 0, xfadeTotal = 0;
    bool dirtyNet = false;
    HalfBandDecimator dec;
    Adaa1Tanh clip;
    double outGainSm = 1.0, volSm = 1.0, posSm = 0.16, posApplied = 0.16;
    double aHost20 = 0.0, aTick20 = 0.0, levelCoeff = 0.0, lpC = 0.0;
    int tick = 0;
    bool dirtyStrings = false;

    // ---- derived configuration -------------------------------------------------------------------------
    Instrument inst() const { return static_cast<Instrument>(static_cast<int>(p[static_cast<std::size_t>(ParamId::Instrument)])); }
    int topology() const { return static_cast<int>(p[static_cast<std::size_t>(ParamId::Topology)]); }
    int mode() const { return static_cast<int>(p[static_cast<std::size_t>(ParamId::Mode)]); }
    float param(ParamId id) const { return p[static_cast<std::size_t>(id)]; }
    double openScale() const { return scaleLength(inst()) * static_cast<double>(param(ParamId::ScaleFactor)); }
    double coilInductance() const { return kCoilR / (2.0 * kPi * static_cast<double>(param(ParamId::DriverBandwidth))); }
    double positionFrac() const { return positionFraction(wheelOverride ? wheelValue : param(ParamId::Position)); }
    bool driveOn() const { return param(ParamId::Drive) > 0.f; }
    double electronicsGain(float velocity) const {
        return driveGain(param(ParamId::Drive)) * static_cast<double>(velocity) * (topology() == 0 ? 1.0 : kMountedGain);
    }
    // Velocity is the supply of the exciter amplifier: the loop gain still follows electronicsGain, but the rail that
    // limits the drive voltage, and with it the settled level, scales with the velocity (1 at velocity 1).
    static double railFor(float velocity) { return kVRail * std::clamp(static_cast<double>(velocity), kVelFloor, 1.0); }
    std::size_t numStrings() const { return strings(inst()).size(); }

    void prepare(double host, int block);
    void reset();
    void setupNetwork(bool immediate);
    void applyPickupShape();
    void configureVoice(Voice& v, int s, int fret);
    void updateWeights(Voice& v, bool pickupOnly);
    void retuneLoop(Voice& v);
    void setupFixed(Loop& l);
    void retuneShared();
    void releaseVoice(Voice& v);
    void killVoice(Voice& v);
    void recover();
    void startNote(int s, int fret, int midi, float vel);
    void control();
    void processChunk(float* out, int n);
    double internalSample();
    double senseSignal(Voice& v);
    double stepVoice(Voice& v, double ia, bool driven, double ie);
    void reduceTracked();
    void snapSmoothers();
    double makeupFor(int topo, int mode) const;
};

// ---- setup ---------------------------------------------------------------------------------------------------

void Engine::Impl::prepare(double host, int block) {
    hostRate = std::clamp(host, 22050.0, 192000.0);
    ratio = hostRate <= 96000.0 ? 2 : 1;
    fsInt = hostRate * ratio;
    maxBlock = std::max(1, block);
    // worst-case mode count: longest string, largest scale, bent down by the full range, no damping (D-021)
    std::size_t most = 0;
    for (Instrument in : {Instrument::Guitar6, Instrument::Bass4, Instrument::Bass5})
        for (const auto& s : strings(in)) {
            const double L = scaleLength(in) * 1.15, T = tensionForTuning(s, L) * 0.25;
            most = std::max(most, modalCoeffs(L, s.mu, T, s.ei, 0.0, 0.0, 44100.0, kFCut).omega.size());
        }
    maxModes = most + 8;
    for (auto& v : voices) {
        v.ms.prepare(maxModes);
        v.co.omega.assign(maxModes, 0.0);
        v.co.gamma.assign(maxModes, 0.0);
        v.co.lambda.assign(maxModes, 0.0);
        v.co.omega.clear();
        v.co.gamma.clear();
        v.co.lambda.clear();
        v.wa.assign(maxModes, 0.f);
        v.ws.assign(maxModes, 0.f);
        v.wp.assign(maxModes, 0.f);
    }
    aHost20 = smoothingCoeff(0.02, hostRate);
    aTick20 = smoothingCoeff(0.02, hostRate / kControlHostSamples);
    levelCoeff = smoothingCoeff(0.1, fsInt);
    lpC = std::exp(-2.0 * kPi * std::min(kSenseLp, 0.45 * fsInt) / fsInt);
    reset();
    applyPickupShape();
    setupNetwork(true);
    for (auto& v : voices) setupFixed(v.loop);
    setupFixed(shared);
}

void Engine::Impl::reset() {
    for (auto& v : voices) {
        v.ms.reset();
        v.ms.setExtraDamping(0.0);
        v.held = v.active = false;
        v.midi = -1;
        v.level2 = 0.0;
        v.loop.clear();
        v.phiSInit = v.phiPInit = false;
    }
    shared.clear();
    tracked = -1;
    noise.seed(1);
    dec.reset();
    clip.reset();
    netA.reset();
    netB.reset();
    xfadeLeft = 0;
    outGainSm = std::pow(10.0, static_cast<double>(param(ParamId::OutputGain)) / 20.0);
    volSm = static_cast<double>(param(ParamId::Volume)) * static_cast<double>(param(ParamId::Volume));
    posSm = posApplied = static_cast<double>(param(ParamId::PickupPosition));
    tick = 0;
    dirtyStrings = false;
    bend = 0.f;
    wheelOverride = false;
}

void Engine::Impl::applyPickupShape() {
    const int t = std::clamp(static_cast<int>(param(ParamId::PickupType)), 0, 2);
    ps = kPickups[t];
    dpsi0 = novakDpsi(kPickupGap, ps.leq, ps.req);
}

void Engine::Impl::setupNetwork(bool immediate) {
    const double tone = static_cast<double>(param(ParamId::Tone));
    const double rTone = std::max(250e3 * tone * tone, 100.0);
    const double cTot = ps.cCoil * static_cast<double>(param(ParamId::CoilCapacitanceScale)) + 300e-12;
    const double lp = ps.lp * static_cast<double>(param(ParamId::CoilInductanceScale));
    const double rLoad = 1.0 / (1.0 / 250e3 + 1.0 / 1e6);
    const Digital3 d = bilinear3(pickupNetwork(ps.rs, lp, cTot, rLoad, rTone, 22e-9), fsInt);
    if (immediate) {
        netA.setup(d);
        netB = netA;
        xfadeLeft = 0;
    } else {
        netB = netA;  // state copied; the new coefficients are crossfaded in over kNetworkHostSamples
        netB.setup(d);
        xfadeTotal = xfadeLeft = kNetworkHostSamples * ratio;
    }
    dirtyNet = false;
}

double Engine::Impl::makeupFor(int topo, int md) const {
    const int group = inst() == Instrument::Guitar6 ? 0 : 1;
    return kMakeup[std::clamp(topo, 0, 3)][group][(md == 1 || md == 3) ? 1 : 0];
}

// ---- voices ---------------------------------------------------------------------------------------------------

void Engine::Impl::updateWeights(Voice& v, bool pickupOnly) {
    const std::size_t n = v.ms.numModes();
    const double L = v.length;
    const double width = static_cast<double>(param(ParamId::Aperture));
    // pickup weights: aperture-averaged; the humbucker reads through two apertures 18 mm apart (D-016)
    // D-048 (issue #2, A-004): like the exciter coils (D-017), the pickup is kept within 0.9 of the sounding length, so a
    // fret that passes the pickup position still reads the string (the reading aperture stays inside that reach)
    const double humHalf = ps.humbucker ? 0.5 * kHumSpacing : 0.0;
    const double xp = std::min(posSm, std::max(0.9 * L - 0.5 * width - humHalf, 0.5 * width + humHalf));
    float* wp = v.wp.data();
    if (ps.humbucker) {
        modeWeightsInto({wp, n}, xp - 0.5 * kHumSpacing, width, L);
        // average with the second aperture, element by element, using the sense array as scratch (no allocation)
        modeWeightsInto({v.ws.data(), n}, xp + 0.5 * kHumSpacing, width, L);
        for (std::size_t i = 0; i < n; ++i) wp[i] = 0.5f * (wp[i] + v.ws[i]);
    } else {
        modeWeightsInto({wp, n}, xp, width, L);
    }
    v.phiPInit = false;
    (void)pickupOnly;  // the sense weights used as scratch above are rebuilt below in every case
    // exciter coil weights (D-017)
    double xa, xs;
    const double scale = openScale();
    if (topology() == 0) {
        const double xc = std::min(positionFrac() * scale, 0.9 * L - 0.5 * kEbowSpacing);
        xa = xc - 0.5 * kEbowSpacing;
        xs = xc + 0.5 * kEbowSpacing;
    } else {
        xa = std::min(kDriveFrac * scale, 0.9 * L - 0.5 * kCoilWidth);
        xs = kSenseFrac * scale;
    }
    modeWeightsInto({v.wa.data(), n}, xa, kCoilWidth, L);
    modeWeightsInto({v.ws.data(), n}, xs, kCoilWidth, L);
    weights3(xa, kCoilWidth, L, v.wa3);
    weights3(xs, kCoilWidth, L, v.ws3);
    v.phiSInit = false;
}

void Engine::Impl::configureVoice(Voice& v, int s, int fret) {
    const auto spec = strings(inst())[static_cast<std::size_t>(s)];
    const double scale = openScale();
    const double tuned = tensionForTuning(spec, scale);
    const double bendSemis = static_cast<double>(bend) * static_cast<double>(param(ParamId::BendRange));
    const double tension = tuned * std::pow(2.0, 2.0 * bendSemis / 12.0);
    const double L = scale * std::pow(2.0, -static_cast<double>(fret) / 12.0);
    const double f0 = std::sqrt(tuned / spec.mu) / (2.0 * L);  // unbent: the damping keeps the unbent fret's values
    const int h = std::max(2, static_cast<int>(std::lround(2000.0 / f0)));
    const double sustain = static_cast<double>(param(ParamId::Sustain));
    const double bright = std::min(static_cast<double>(param(ParamId::Brightness)), 0.95 * sustain);
    const auto [s0, s1] = dampingFromT60(sustain, bright, L, h);
    modalCoeffsInto(v.co, L, spec.mu, tension, spec.ei, s0, s1, fsInt, kFCut);
    if (v.co.omega.size() > maxModes) {
        v.co.omega.resize(maxModes);
        v.co.gamma.resize(maxModes);
        v.co.lambda.resize(maxModes);
    }
    v.length = L;
    v.f0 = f0;
    v.mu = spec.mu;
    v.ea = 207e9 * kPi * (spec.coreD / 2.0) * (spec.coreD / 2.0);
    v.kmag = kForceK * std::pow(spec.mu / kMuRef, kMassExp);
    v.lorentz = kLorentzK * (spec.mu / kMuRef);
    v.ms.configure(v.co, fsInt, spec.mu, L, v.ea);
    v.stringIdx = s;
    v.fret = fret;
    updateWeights(v, false);
}

// Fixed (non-tracking) filters and the drive coil: they depend only on the rate and DriverBandwidth.
void Engine::Impl::setupFixed(Loop& l) {
    l.hp.setup(kHpHz, fsInt);
    l.ap.setup(kApHz, fsInt);
    l.coil.setup(coilInductance(), kCoilR, fsInt);
}

void Engine::Impl::retuneLoop(Voice& v) {
    Loop& l = v.loop;
    const int md = mode();
    l.raw = md >= 2;
    l.purify = md == 1;
    if (l.raw) {
        l.pol = md == 3 ? -1.f : 1.f;
        return;
    }
    const std::size_t n = v.co.omega.size();
    if (n < 3) return;
    auto [target, pol] = choosePartial(md == 1, std::span<const double>(v.ws3, 3), std::span<const double>(v.wa3, 3));
    target = std::min<int>(target, static_cast<int>(n));
    l.pol = pol;
    const double ft = v.co.omega[static_cast<std::size_t>(target - 1)] / (2.0 * kPi);
    const double lag = 0.5 * loopLagRad(ft, coilInductance(), kCoilR, kSenseLp);
    const double fc = compensatedCentre(ft, kBpQ, lag);
    l.bp1.setup(fc, kBpQ, fsInt);
    l.bp2.setup(fc, kBpQ, fsInt);
    l.bp3.setup(ft, kPurifyQ, fsInt);
}

void Engine::Impl::retuneShared() {
    if (tracked < 0) return;
    Voice& v = voices[static_cast<std::size_t>(tracked)];
    retuneLoop(v);
    shared.raw = v.loop.raw;
    shared.pol = v.loop.pol;
    shared.bp1 = v.loop.bp1;
    shared.bp2 = v.loop.bp2;
    shared.bp3 = v.loop.bp3;
    shared.purify = v.loop.purify;
    // keep the shared loop's own filter state: copy coefficients only
}

void Engine::Impl::releaseVoice(Voice& v) {
    if (!v.held) return;
    v.held = false;
    v.ms.setExtraDamping(kReleaseGamma);
}

// Hard stop of one voice whose state left the physical range (F-001, F-002). Its loop and string state are cleared, so
// nothing non-finite survives in it; the shared loop is cleared too because it summed this voice's sense signal.
void Engine::Impl::killVoice(Voice& v) {
    v.ms.reset();
    v.ms.setExtraDamping(0.0);
    v.held = v.active = false;
    v.midi = -1;
    v.level2 = 0.0;
    v.disp = 0.0;
    v.loop.clear();
    v.phiSInit = v.phiPInit = false;
    shared.clear();
    reduceTracked();
}

// Last line of defence: a non-finite sample reached the output, so some state that is not per voice is poisoned (pickup
// network, decimator, shared loop). Everything is reset, as in prepareToPlay, but the host-visible controller state stays.
void Engine::Impl::recover() {
    const float savedBend = bend;
    const bool savedWheel = wheelOverride;
    const int savedTick = tick;
    reset();
    bend = savedBend;
    wheelOverride = savedWheel;
    tick = savedTick;
}

void Engine::Impl::reduceTracked() {
    // Sustainer: the most recently played held string is tracked
    int best = -1;
    std::uint64_t bestSeq = 0;
    for (int i = 0; i < kMaxStrings; ++i) {
        const Voice& v = voices[static_cast<std::size_t>(i)];
        if (v.held && (best < 0 || v.seq > bestSeq)) { best = i; bestSeq = v.seq; }
    }
    tracked = best;
}

// With nothing sounding no smoothing artefact can be heard, so the smoothers start at their targets (D-021, R-034).
void Engine::Impl::snapSmoothers() {
    for (const auto& v : voices)
        if (v.active) return;
    outGainSm = std::pow(10.0, static_cast<double>(param(ParamId::OutputGain)) / 20.0);
    volSm = static_cast<double>(param(ParamId::Volume)) * static_cast<double>(param(ParamId::Volume));
    posSm = static_cast<double>(param(ParamId::PickupPosition));
}

void Engine::Impl::startNote(int s, int fret, int midi, float vel) {
    snapSmoothers();
    Voice& v = voices[static_cast<std::size_t>(s)];
    const bool legato = v.held;
    const int topo = topology();
    if (topo == 0)  // the EBow is monophonic: the previous string is released
        for (int j = 0; j < kMaxStrings; ++j)
            if (j != s) releaseVoice(voices[static_cast<std::size_t>(j)]);
    if (!v.active) v.ms.reset();
    v.ms.setExtraDamping(0.0);
    v.midi = midi;
    v.seq = ++seqCounter;
    v.velocity = vel;
    configureVoice(v, s, fret);
    setupFixed(v.loop);
    if (!legato) {
        v.loop.clear();
        setupFixed(v.loop);
        v.loop.env = 0.0;
        v.level2 = v.active ? v.level2 : 0.0;
        v.makeup = makeupFor(topo, mode());
        v.gain = electronicsGain(vel);
        v.rail = railFor(vel);
        v.loopTopology = topo;
    }
    v.held = true;
    v.active = true;
    reduceTracked();
    if (topo == 1) {
        if (!legato || tracked == s) {
            if (!shared.env) { shared.clear(); }
            setupFixed(shared);
            sharedGain = electronicsGain(vel);
            sharedRail = railFor(vel);
        }
        retuneShared();
    } else {
        retuneLoop(v);
    }
    // optional pluck: triangular displacement of 1 mm x Pluck at 0.1 L, cos(theta) into z and sin(theta) into y (D-018, D-045)
    const double pluck = static_cast<double>(param(ParamId::PluckAmount));
    if (pluck > 0.0) {
        const std::size_t n = v.ms.numModes();
        std::vector<float>& tmp = v.wp;  // scratch: the pickup weights are rebuilt below
        pluckAmplitudesInto({tmp.data(), n}, 0.1 * v.length, v.length, 1e-3 * pluck);
        const double a = static_cast<double>(param(ParamId::PluckAngle)) * kPi / 180.0;
        const float c = static_cast<float>(std::cos(a)), sn = static_cast<float>(std::sin(a));
        std::vector<float>& scratch = v.ws;
        for (std::size_t i = 0; i < n; ++i) scratch[i] = c * tmp[i];
        v.ms.addAmplitudes(0, {scratch.data(), n});
        if (sn != 0.f) {
            for (std::size_t i = 0; i < n; ++i) scratch[i] = sn * tmp[i];
            v.ms.addAmplitudes(1, {scratch.data(), n});
        }
        updateWeights(v, false);
    }
}

// ---- control rate --------------------------------------------------------------------------------------------

void Engine::Impl::control() {
    const double target = static_cast<double>(param(ParamId::PickupPosition));
    posSm += aTick20 * (target - posSm);
    const bool posMoved = std::fabs(posSm - posApplied) > 1e-6;
    if (dirtyStrings || posMoved) {
        for (int i = 0; i < kMaxStrings; ++i) {
            Voice& v = voices[static_cast<std::size_t>(i)];
            if (!v.active) continue;
            if (v.held && dirtyStrings) {
                configureVoice(v, v.stringIdx, v.fret);
                if (topology() != 1) retuneLoop(v);
            } else if (v.ms.numModes() > 0) {
                updateWeights(v, false);
            }
        }
        if (dirtyStrings) {
            for (auto& v : voices) setupFixed(v.loop);
            setupFixed(shared);
        }
        if (topology() == 1 && dirtyStrings) retuneShared();
        posApplied = posSm;
        dirtyStrings = false;
    }
    if (dirtyNet && xfadeLeft == 0) setupNetwork(false);
}

// ---- audio rate -----------------------------------------------------------------------------------------------

double Engine::Impl::senseSignal(Voice& v) {
    const double uz = static_cast<double>(v.ms.read({v.ws.data(), v.ms.numModes()}).first);
    const double phi = novakPsi(kGapSense - uz, ps.leq, ps.req) / (-dpsi0);
    const double d = v.phiSInit ? (phi - v.phiSPrev) * fsInt : 0.0;
    v.phiSPrev = phi;
    v.phiSInit = true;
    return d;
}

// Drive force, string update and pickup EMF for one internal sample. `driven` says whether the exciter acts on
// this string; `ia` is the drive-coil current and `ie` the (shared or own) effective reluctance current.
double Engine::Impl::stepVoice(Voice& v, double ia, bool driven, double ie) {
    const std::size_t n = v.ms.numModes();
    double f = 0.0;
    if (driven) {
        if (topology() == 3 && v.loopTopology == 3) {
            f = v.lorentz * ia;
        } else {
            const double uza = static_cast<double>(v.ms.read({v.wa.data(), n}).first);
            const double r = std::max(kGapDrive - uza, kRMin);
            f = v.kmag * ie * ie / (r * r);
        }
    }
    v.ms.step(static_cast<float>(f), 0.f, {v.wa.data(), n});
    const auto [uzp, uyp] = v.ms.read({v.wp.data(), n});
    v.disp = static_cast<double>(uzp);
    double phi = novakPsi(kPickupGap - static_cast<double>(uzp), ps.leq, ps.req) / (-dpsi0);
    if (uyp != 0.f) phi *= std::exp(-static_cast<double>(uyp) * static_cast<double>(uyp) / (2.0 * kSigmaY * kSigmaY));
    const double emf = v.phiPInit ? -(phi - v.phiPPrev) * fsInt : 0.0;
    v.phiPPrev = phi;
    v.phiPInit = true;
    return emf;
}

double Engine::Impl::internalSample() {
    const int topo = topology();
    const bool on = driveOn();
    const double rampStep = 1.0 / (kRamp * fsInt);
    double sum = 0.0;

    // Sustainer: shared loop over the sum of the held strings' sense signals
    double sharedIa = 0.0, sharedIe = 0.0;
    bool sharedDrives = false;
    if (topo == 1) {
        bool anyHeld = false;
        double vs = 0.0;
        for (auto& v : voices)
            if (v.held) { anyHeld = true; vs += senseSignal(v); }
        shared.env = anyHeld ? std::min(1.0, shared.env + rampStep) : std::max(0.0, shared.env - rampStep);
        if (on && shared.env > 0.0) {
            Loop& l = shared;
            l.lpY = (1.0 - lpC) * (vs + kNoiseV * noise.gaussian()) + lpC * l.lpY;
            float x = l.hp.process(static_cast<float>(l.lpY));
            x = l.raw ? l.ap.process(x) : l.bp2.process(l.bp1.process(x));
            const double drive = l.env * static_cast<double>(l.pol) * sharedGain * static_cast<double>(x) / sharedRail;
            float va = static_cast<float>(sharedRail) * l.sat.process(static_cast<float>(drive));
            if (l.purify && !l.raw) va = l.bp3.process(va);
            sharedIa = static_cast<double>(l.coil.process(va));
            sharedIe = kISat * std::tanh((l.env * kIOff + sharedIa) / kISat);
            sharedDrives = true;
        }
    }

    for (auto& v : voices) {
        if (!v.active) continue;
        double ia = 0.0, ie = 0.0;
        bool driven = false;
        if (v.loopTopology == 1) {
            driven = sharedDrives && v.held && topo == 1;
            ia = sharedIa;
            ie = sharedIe;
        } else if (!on) {
            // Drive 0: no loop runs, but a released voice's envelope must still fall so that the voice is freed (F-009)
            if (!v.held) v.loop.env = std::max(0.0, v.loop.env - rampStep);
        } else {
            Loop& l = v.loop;
            l.env = v.held ? std::min(1.0, l.env + rampStep) : std::max(0.0, l.env - rampStep);
            if (l.env > 0.0) {
                const double vs = senseSignal(v);
                l.lpY = (1.0 - lpC) * (vs + kNoiseV * noise.gaussian()) + lpC * l.lpY;
                float x = l.hp.process(static_cast<float>(l.lpY));
                x = l.raw ? l.ap.process(x) : l.bp2.process(l.bp1.process(x));
                const double drive = l.env * static_cast<double>(l.pol) * v.gain * static_cast<double>(x) / v.rail;
                float va = static_cast<float>(v.rail) * l.sat.process(static_cast<float>(drive));
                if (l.purify && !l.raw) va = l.bp3.process(va);
                ia = static_cast<double>(l.coil.process(va));
                ie = kISat * std::tanh((l.env * kIOff + ia) / kISat);
                driven = true;
            }
        }
        const double e = stepVoice(v, ia, driven, ie);
        const double dn = v.disp / kPickupGap;  // pickup-point displacement in gaps: the level shown by view()
        if (!std::isfinite(e) || !(std::fabs(dn) < kRunawayGaps)) {  // also true for NaN
            killVoice(v);
            continue;
        }
        sum += v.makeup * e;
        v.level2 += levelCoeff * (dn * dn - v.level2);
        if (!v.held && v.level2 < kVoiceOffLevel2 && v.loop.env <= 0.0 && !(sharedDrives && v.loopTopology == 1)) {
            v.active = false;
            v.ms.reset();
            v.ms.setExtraDamping(0.0);
            v.level2 = 0.0;
        }
    }

    // pickup network (crossfaded while a recomputation is in progress)
    const float x = static_cast<float>(sum);
    float y = netA.process(x);
    if (xfadeLeft > 0) {
        const float yb = netB.process(x);
        const float t = 1.f - static_cast<float>(xfadeLeft) / static_cast<float>(xfadeTotal);
        y += t * (yb - y);
        if (--xfadeLeft == 0) netA = netB;
    }
    return static_cast<double>(y);
}

void Engine::Impl::processChunk(float* out, int n) {
    for (int i = 0; i < n; ++i) {
        if (++tick >= kControlHostSamples) {
            tick = 0;
            control();
        }
        outGainSm += aHost20 * (std::pow(10.0, static_cast<double>(param(ParamId::OutputGain)) / 20.0) - outGainSm);
        const double vol = static_cast<double>(param(ParamId::Volume));
        volSm += aHost20 * (vol * vol - volSm);
        // smoothed electronics gain of the held strings (D-021)
        for (auto& v : voices)
            if (v.held) {
                v.gain += aHost20 * (electronicsGain(v.velocity) - v.gain);
                v.rail += aHost20 * (railFor(v.velocity) - v.rail);
            }
        if (topology() == 1 && tracked >= 0) {
            const float tv = voices[static_cast<std::size_t>(tracked)].velocity;
            sharedGain += aHost20 * (electronicsGain(tv) - sharedGain);
            sharedRail += aHost20 * (railFor(tv) - sharedRail);
        }

        float y;
        if (ratio == 2) {
            const float a = static_cast<float>(internalSample());
            const float b = static_cast<float>(internalSample());
            y = dec.process(a, b);
        } else {
            y = static_cast<float>(internalSample());
        }
        const double scaled = static_cast<double>(y) * outGainSm * volSm;
        float o = clip.process(static_cast<float>(scaled));
        if (!std::isfinite(o)) {  // never let a numerical failure reach the host, nor stay in the engine
            o = 0.f;
            recover();
        }
        out[i] = o;
    }
}

// ---- public interface ----------------------------------------------------------------------------------------

Engine::Engine() : impl_(new Impl) { impl_->prepare(48000.0, 512); }
Engine::~Engine() { delete impl_; }

void Engine::prepare(double hostRate, int maxBlock) { impl_->prepare(hostRate, maxBlock); }
double Engine::internalRate() const { return impl_->fsInt; }
int Engine::latencySamples() const { return impl_->ratio == 2 ? HalfBandDecimator::kLatencyOut : 0; }

void Engine::setParam(ParamId id, float value) {
    Impl& e = *impl_;
    if (static_cast<std::size_t>(id) >= static_cast<std::size_t>(ParamId::Count)) return;  // out of contract (A-009)
    const float v = sanitiseParam(id, value);
    const float old = e.p[static_cast<std::size_t>(id)];
    const bool changed = v != old;
    if (id == ParamId::Instrument || id == ParamId::Topology) {
        if (changed) allNotesOff();  // takes effect at once (D-021)
    }
    e.p[static_cast<std::size_t>(id)] = v;
    if (!changed) return;
    switch (id) {
        case ParamId::Position: e.wheelOverride = false; e.dirtyStrings = true; break;
        case ParamId::Mode:
        case ParamId::ScaleFactor:
        case ParamId::Sustain:
        case ParamId::Brightness:
        case ParamId::BendRange:
        case ParamId::Aperture:
        case ParamId::DriverBandwidth: e.dirtyStrings = true; break;
        case ParamId::PickupType: e.applyPickupShape(); e.dirtyStrings = true; e.dirtyNet = true; break;
        case ParamId::Tone:
        case ParamId::CoilInductanceScale:
        case ParamId::CoilCapacitanceScale: e.dirtyNet = true; break;
        default: break;
    }
}

void Engine::noteOnString(int stringIndex, int fret, float velocity) {
    Impl& e = *impl_;
    const int n = static_cast<int>(e.numStrings());
    if (stringIndex < 0 || stringIndex >= n) return;
    fret = std::clamp(fret, 0, 24);
    const auto spec = strings(e.inst())[static_cast<std::size_t>(stringIndex)];
    const int open = static_cast<int>(std::lround(69.0 + 12.0 * std::log2(spec.fOpen / 440.0)));
    if (!(velocity > 0.f)) {  // also NaN
        noteOff(open + fret);
        return;
    }
    e.startNote(stringIndex, fret, open + fret, std::min(velocity, 1.f));
}

void Engine::noteOn(int midiNote, float velocity) {
    Impl& e = *impl_;
    if (!(velocity > 0.f)) {  // also NaN
        noteOff(midiNote);
        return;
    }
    const std::size_t n = e.numStrings();
    int busy[kMaxStrings];
    for (std::size_t i = 0; i < n; ++i) {
        busy[i] = -1;
        const Voice& vi = e.voices[i];
        if (!vi.held) continue;
        int rank = 0;
        for (std::size_t j = 0; j < n; ++j)
            if (e.voices[j].held && e.voices[j].seq < vi.seq) ++rank;
        busy[i] = rank;
    }
    const auto r = allocateString(e.inst(), midiNote, std::span<const int>(busy, n));
    if (!r) return;
    e.startNote(r->stringIndex, r->fret, midiNote, std::min(velocity, 1.f));
}

void Engine::noteOff(int midiNote) {
    Impl& e = *impl_;
    for (auto& v : e.voices)
        if (v.held && v.midi == midiNote) {
            e.releaseVoice(v);
            break;
        }
    e.reduceTracked();
    if (e.topology() == 1) e.retuneShared();
}

void Engine::pitchBend(float normalised) {
    Impl& e = *impl_;
    const float b = std::isfinite(normalised) ? std::clamp(normalised, -1.f, 1.f) : 0.f;
    if (b == e.bend) return;
    e.bend = b;
    e.dirtyStrings = true;
}

void Engine::modWheel(float normalised) {
    Impl& e = *impl_;
    const float w = std::isfinite(normalised) ? std::clamp(normalised, 0.f, 1.f) : 0.f;
    e.wheelOverride = true;
    e.wheelValue = w;
    e.dirtyStrings = true;
}

void Engine::allNotesOff() {
    Impl& e = *impl_;
    for (auto& v : e.voices) e.releaseVoice(v);
    e.reduceTracked();
}

void Engine::process(float* out, int n) {
    if (n <= 0) return;
    ScopedFtz ftz;
    while (n > 0) {
        const int c = std::min(n, impl_->maxBlock);
        impl_->processChunk(out, c);
        out += c;
        n -= c;
    }
}

EngineView Engine::view() const {
    const Impl& e = *impl_;
    EngineView v;
    for (int i = 0; i < kMaxStrings; ++i) {
        const Voice& s = e.voices[static_cast<std::size_t>(i)];
        v.strings[static_cast<std::size_t>(i)] = {s.held, s.fret, static_cast<float>(std::sqrt(std::max(s.level2, 0.0)))};
    }
    if (e.topology() == 0) {
        v.exciterFraction = static_cast<float>(e.positionFrac());
        for (int i = 0; i < kMaxStrings; ++i)
            if (e.voices[static_cast<std::size_t>(i)].held) v.excitedString = i;
    } else {
        v.exciterFraction = static_cast<float>(kDriveFrac);
        v.excitedString = -1;
    }
    return v;
}

void Engine::reset() { impl_->reset(); }
}  // namespace mxg
