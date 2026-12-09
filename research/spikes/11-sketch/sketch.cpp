// Spike 11: throwaway sketch of every core function except Engine, to show the frozen tests can pass
// (lesson PK-037 / L-...-interface-gap-found-only-by-implementing). NOT production code; never copied into src/.
// Built with the frozen tests by research/spikes/11-sketch/run.sh; Engine methods still throw.
#include <algorithm>
#include <charconv>
#include <cmath>
#include <complex>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>

#include "golden/golden_data.inc"  // half-band taps only (a spike shortcut; the product computes its own)
#include "mxg/dsp.h"
#include "mxg/engine.h"

namespace mxg {
namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double IN = 0.0254;
const StringSpec G6[] = {{"E2", 82.41, 6.825e-3, 77.8, 5.33e-4, 0.018 * IN}, {"A2", 110.00, 4.279e-3, 86.9, 3.33e-4, 0.016 * IN},
                         {"D3", 146.83, 2.263e-3, 81.9, 1.95e-4, 0.014 * IN}, {"G3", 196.00, 1.143e-3, 73.7, 3.53e-4, 0.017 * IN},
                         {"B3", 246.94, 0.669e-3, 68.4, 1.21e-4, 0.013 * IN}, {"E4", 329.63, 0.396e-3, 72.1, 4.23e-5, 0.010 * IN}};
const StringSpec B4[] = {{"E1", 41.20, 32.06e-3, 162.4, 2.60e-3, 0.028 * IN}, {"A1", 55.00, 20.70e-3, 186.8, 1.40e-3, 0.024 * IN},
                         {"D2", 73.42, 14.19e-3, 228.2, 8.53e-4, 0.021 * IN}, {"G2", 98.00, 6.64e-3, 190.4, 3.82e-4, 0.018 * IN}};
const StringSpec B5[] = {{"B0", 30.87, 57.89e-3, 164.6, 4.43e-3, 0.032 * IN}, {"E1", 41.20, 32.06e-3, 162.4, 2.60e-3, 0.028 * IN},
                         {"A1", 55.00, 20.70e-3, 186.8, 1.40e-3, 0.024 * IN}, {"D2", 73.42, 14.19e-3, 228.2, 8.53e-4, 0.021 * IN},
                         {"G2", 98.00, 6.64e-3, 190.4, 3.82e-4, 0.018 * IN}};
double sincN(double x) { return x == 0.0 ? 1.0 : std::sin(kPi * x) / (kPi * x); }
}  // namespace

double scaleLength(Instrument i) { return i == Instrument::Guitar6 ? 0.6477 : 0.8636; }
std::span<const StringSpec> strings(Instrument i) {
    switch (i) { case Instrument::Guitar6: return G6; case Instrument::Bass4: return B4; default: return B5; }
}
double tensionForTuning(const StringSpec& s, double L) { return s.mu * std::pow(2.0 * L * s.fOpen, 2); }
std::pair<double, double> dampingFromT60(double lo, double hi, double L, int h) {
    if (!(lo > hi && hi > 0.0) || h < 2 || !(L > 0.0)) throw std::invalid_argument("dampingFromT60");
    const double b1 = kPi / L, bh = h * kPi / L, g1 = 3 * std::log(10.0) / lo, gh = 3 * std::log(10.0) / hi;
    const double s1 = (gh - g1) / (bh * bh - b1 * b1);
    return {g1 - s1 * b1 * b1, s1};
}
void modalCoeffsInto(ModalCoeffs& o, double L, double mu, double T, double ei, double s0, double s1, double fs, double fc) {
    o.omega.clear(); o.gamma.clear(); o.lambda.clear();
    const double lim = std::min(fc, 0.45 * fs);
    for (int p = 1;; ++p) {
        const double lam = std::pow(p * kPi / L, 2), w = std::sqrt(T / mu * lam + ei / mu * lam * lam);
        if (w / (2 * kPi) >= lim) break;
        const double g = s0 + s1 * lam;
        if (g >= w) break;
        o.omega.push_back(w); o.gamma.push_back(g); o.lambda.push_back(lam);
    }
}
ModalCoeffs modalCoeffs(double L, double mu, double T, double ei, double s0, double s1, double fs, double fc) {
    ModalCoeffs o; modalCoeffsInto(o, L, mu, T, ei, s0, s1, fs, fc); return o;
}
std::vector<double> modeWeights(double x, double w, double L, std::size_t n) {
    std::vector<double> v(n, 0.0);
    if (!(x > 0.0 && x < L)) return v;
    for (std::size_t p = 1; p <= n; ++p) v[p - 1] = std::sin(p * kPi * x / L) * sincN(p * w / (2 * L));
    return v;
}
void modeWeightsInto(std::span<float> o, double x, double w, double L) {
    for (std::size_t p = 1; p <= o.size(); ++p) o[p - 1] = (x > 0.0 && x < L) ? float(std::sin(p * kPi * x / L) * sincN(p * w / (2 * L))) : 0.f;
}
void pluckAmplitudesInto(std::span<float> o, double xp, double L, double amp) {
    const double a = xp / L;
    for (std::size_t p = 1; p <= o.size(); ++p) o[p - 1] = float(2 * amp * std::sin(p * kPi * a) / (std::pow(p * kPi, 2) * a * (1 - a)));
}
std::vector<float> pluckAmplitudes(double xp, double L, double amp, std::size_t n) {
    std::vector<float> v(n); pluckAmplitudesInto(v, xp, L, amp); return v;
}

void ModalString::prepare(std::size_t m) {
    for (auto* v : {&pr_, &pi_, &invWd_, &kc_, &lam_, &zr_[0], &zr_[1], &zi_[0], &zi_[1], &q_[0], &q_[1]}) v->assign(m, 0.f);
    n_ = 0;
}
void ModalString::configure(const ModalCoeffs& c, double fs, double mu, double L, double ea) {
    const std::size_t n = std::min(c.omega.size(), pr_.size());
    const double k = 1.0 / fs;
    for (std::size_t i = 0; i < n; ++i) {
        const double wd = std::sqrt(c.omega[i] * c.omega[i] - c.gamma[i] * c.gamma[i]), e = std::exp(-c.gamma[i] * k);
        const double oldWd = (i < n_) ? 1.0 / invWd_[i] : wd;
        if (i < n_) {  // keep displacement q = Im z / wd: rescale the state to the new wd
            zi_[0][i] = float(zi_[0][i] * (wd / oldWd)); zi_[1][i] = float(zi_[1][i] * (wd / oldWd));
            zr_[0][i] = float(zr_[0][i] * (wd / oldWd)); zr_[1][i] = float(zr_[1][i] * (wd / oldWd));
        } else { zr_[0][i] = zr_[1][i] = zi_[0][i] = zi_[1][i] = 0.f; }
        pr_[i] = float(e * std::cos(wd * k)); pi_[i] = float(e * std::sin(wd * k));
        invWd_[i] = float(1.0 / wd); lam_[i] = float(c.lambda[i]);
        q_[0][i] = (i < n_) ? q_[0][i] : 0.f;
    }
    for (std::size_t i = n; i < n_; ++i) zr_[0][i] = zr_[1][i] = zi_[0][i] = zi_[1][i] = 0.f;
    n_ = n; k_ = float(k); fScale_ = float(2.0 / (mu * L)); kcScale_ = float(ea / (4 * mu));
}
std::size_t ModalString::numModes() const { return n_; }
void ModalString::step(float fz, float fy, std::span<const float> w) {
    float S = 0.f;
    for (std::size_t i = 0; i < n_; ++i) {
        const float qz = zi_[0][i] * invWd_[i], qy = zi_[1][i] * invWd_[i];
        S += lam_[i] * (qz * qz + qy * qy);
    }
    const float kS = kcScale_ * S;
    for (std::size_t i = 0; i < n_; ++i) {
        for (int pol = 0; pol < 2; ++pol) {
            const float q = zi_[pol][i] * invWd_[i];
            const float u = fScale_ * (pol == 0 ? fz : fy) * w[i] - kS * lam_[i] * q;
            const float ar = zr_[pol][i] + k_ * u, ai = zi_[pol][i];
            // z' = P (z + k u): the input enters the real part (impulse invariance: z = P^n k u -> q = Im z / wd)
            zr_[pol][i] = pr_[i] * ar - pi_[i] * ai;
            zi_[pol][i] = pr_[i] * ai + pi_[i] * ar;
        }
    }
}
std::pair<float, float> ModalString::read(std::span<const float> w) const {
    float a = 0.f, b = 0.f;
    for (std::size_t i = 0; i < n_; ++i) { a += zi_[0][i] * invWd_[i] * w[i]; b += zi_[1][i] * invWd_[i] * w[i]; }
    return {a, b};
}
std::span<const float> ModalString::amplitudes(int pol) const {
    for (std::size_t i = 0; i < n_; ++i) q_[pol][i] = zi_[pol][i] * invWd_[i];
    return {q_[pol].data(), n_};
}
void ModalString::setAmplitudes(int pol, std::span<const float> q) {
    for (std::size_t i = 0; i < n_ && i < q.size(); ++i) {
        // displacement q with zero velocity: z = q (wd cot(wd k)... ) approximated as a state whose next Im is q P;
        // sketch: set Im z = q wd and Re z = q gamma-free cosine phase (Re = 0 gives zero velocity at the peak).
        zi_[pol][i] = q[i] / invWd_[i]; zr_[pol][i] = 0.f;
    }
}
void ModalString::setExtraDamping(double) {}
void ModalString::reset() { for (int p = 0; p < 2; ++p) { std::fill(zr_[p].begin(), zr_[p].end(), 0.f); std::fill(zi_[p].begin(), zi_[p].end(), 0.f); } }

double novakPsi(double z, double l, double r) { const double a = z + l; return a / std::cbrt(r * r + a * a) - z / std::cbrt(r * r + z * z); }
double novakDpsi(double z, double l, double r) {
    const double a = z + l;
    return ((a * a + 3 * r * r) / std::pow(a * a + r * r, 4.0 / 3.0) - (z * z + 3 * r * r) / std::pow(z * z + r * r, 4.0 / 3.0)) / 3.0;
}
double logCosh(double x) { const double a = std::fabs(x); return a + std::log1p(std::exp(-2 * a)) - std::log(2.0); }
float Adaa1Tanh::process(float xf) {
    const double x = xf, d = x - x1_;
    const double y = std::fabs(d) > 1e-5 ? (logCosh(x) - logCosh(x1_)) / d : std::tanh(0.5 * (x + x1_));
    x1_ = x; return float(y);
}
void Adaa1Tanh::reset() { x1_ = 0; }
void OnePoleHP::setup(double fc, double fs) { const double k = std::tan(kPi * std::min(fc, 0.45 * fs) / fs); b0_ = 1 / (1 + k); a1_ = (1 - k) / (1 + k); }
float OnePoleHP::process(float x) { const double y = b0_ * (x - x1_) + a1_ * y1_; x1_ = x; y1_ = y; return float(y); }
void OnePoleHP::reset() { x1_ = y1_ = 0; }
void OnePoleAP::setup(double fc, double fs) { const double k = std::tan(kPi * std::min(fc, 0.45 * fs) / fs); c_ = (k - 1) / (k + 1); }
float OnePoleAP::process(float x) { const double y = c_ * x + x1_ - c_ * y1_; x1_ = x; y1_ = y; return float(-y); }
void OnePoleAP::reset() { x1_ = y1_ = 0; }
void BandPass::setup(double fc, double q, double fs) {
    const double w0 = 2 * kPi * std::min(fc, 0.45 * fs) / fs, al = std::sin(w0) / (2 * q), a0 = 1 + al;
    b0_ = al / a0; b2_ = -al / a0; a1_ = -2 * std::cos(w0) / a0; a2_ = (1 - al) / a0;
}
float BandPass::process(float xf) {
    const double x = xf, y = b0_ * x + b2_ * x2_ - a1_ * y1_ - a2_ * y2_;
    x2_ = x1_; x1_ = x; y2_ = y1_; y1_ = y; return float(y);
}
void BandPass::reset() { x1_ = x2_ = y1_ = y2_ = 0; }
void RLCoil::setup(double L, double R, double fs) { den_ = R + 2 * fs * L; c_ = 2 * fs * L - R; }
float RLCoil::process(float v) { const double i = (v + v1_ + c_ * i1_) / den_; v1_ = v; i1_ = i; return float(i); }
void RLCoil::reset() { v1_ = i1_ = 0; }
double loopLagRad(double f, double L, double R, double lp) { return std::atan(2 * kPi * f * L / R) + std::atan(f / lp); }
double compensatedCentre(double ft, double q, double lag) {
    lag = std::min(lag, 75.0 * kPi / 180.0);
    const double t = std::tan(lag) / q; return (t + std::sqrt(t * t + 4)) / 2 * ft;
}
std::pair<int, float> choosePartial(bool harm, std::span<const double> ws, std::span<const double> wa) {
    int p = 1;
    if (harm) { const double c2 = std::fabs(ws[1] * wa[1]), c3 = ws.size() > 2 ? std::fabs(ws[2] * wa[2]) : 0.0; p = c2 >= 0.3 * c3 ? 2 : 3; }
    return {p, ws[p - 1] * wa[p - 1] >= 0 ? 1.f : -1.f};
}
Analog3 pickupNetwork(double rs, double lp, double ct, double rl, double rt, double cn) {
    Analog3 h;
    h.num = {0, 0, rt * cn, 1};
    h.den = {lp * rt * cn * ct, lp * (ct + cn) + rt * cn * (rs * ct + lp / rl), lp / rl + rs * (ct + cn) + rt * cn * (1 + rs / rl), 1 + rs / rl};
    return h;
}
Digital3 bilinear3(const Analog3& h, double fs) {
    const double c = 2 * fs;
    // (1 - z^-1)^pw (1 + z^-1)^(3-pw) expansions
    const double P[4][4] = {{1, 3, 3, 1}, {1, 1, -1, -1}, {1, -1, -1, 1}, {1, -3, 3, -1}};
    auto tf = [&](const std::array<double, 4>& co) { std::array<double, 4> o{}; for (int k = 0; k < 4; ++k) { const int pw = 3 - k; for (int j = 0; j < 4; ++j) o[j] += co[k] * std::pow(c, pw) * P[pw][j]; } return o; };
    auto b = tf(h.num), a = tf(h.den);
    Digital3 d; for (int j = 0; j < 4; ++j) { d.b[j] = b[j] / a[0]; d.a[j] = a[j] / a[0]; } return d;
}
void Iir3::setup(const Digital3& c) { c_ = c; }
float Iir3::process(float xf) {
    const double x = xf, y = c_.b[0] * x + z_[0];
    z_[0] = c_.b[1] * x - c_.a[1] * y + z_[1]; z_[1] = c_.b[2] * x - c_.a[2] * y + z_[2]; z_[2] = c_.b[3] * x - c_.a[3] * y;
    return float(y);
}
void Iir3::reset() { z_[0] = z_[1] = z_[2] = 0; }
const std::array<double, HalfBandDecimator::kTaps>& HalfBandDecimator::taps() {
    static const std::array<double, kTaps> t = [] { std::array<double, kTaps> a{}; for (int i = 0; i < kTaps; ++i) a[i] = golden::halfband_taps[i]; return a; }();
    return t;
}
float HalfBandDecimator::process(float x0, float x1) {
    // history: buf_[pos_] newest; y[n] = sum_k taps[k] x[2n+1-k]
    buf_[pos_] = x0; pos_ = (pos_ + 1) % (2 * kTaps); buf_[pos_] = x1;
    const int newest = pos_; pos_ = (pos_ + 1) % (2 * kTaps);
    double y = 0; const auto& t = taps();
    for (int k = 0; k < kTaps; ++k) y += t[k] * buf_[(newest - k + 2 * kTaps) % (2 * kTaps)];
    return float(y);
}
void HalfBandDecimator::reset() { buf_.fill(0); pos_ = 0; }

// ---- parameters (D-020) ----
namespace {
constexpr std::string_view cI[] = {"Guitar (6)", "Bass (4)", "Bass (5)"}, cT[] = {"EBow", "Sustainer", "Polyphonic", "Lorentz"},
                           cM[] = {"Normal", "Harmonic", "Raw normal", "Raw harmonic"}, cP[] = {"Single coil", "Humbucker", "Rail"};
const ParamSpec kTable[] = {
    {ParamId::Instrument, "instrument", "Instrument", ParamKind::Choice, 0, 2, 0, "", cI},
    {ParamId::Topology, "topology", "Exciter", ParamKind::Choice, 0, 3, 0, "", cT},
    {ParamId::Mode, "mode", "Mode", ParamKind::Choice, 0, 3, 0, "", cM},
    {ParamId::Drive, "drive", "Drive", ParamKind::Continuous, 0, 1, 0.6f, "", {}},
    {ParamId::Position, "position", "Exciter position", ParamKind::Continuous, 0, 1, float((0.30 - 0.10) / (0.45 - 0.10)), "", {}},
    {ParamId::ScaleFactor, "scale", "Scale length", ParamKind::Continuous, 0.85f, 1.15f, 1.0f, "x", {}},
    {ParamId::PickupType, "pickup_type", "Pickup", ParamKind::Choice, 0, 2, 0, "", cP},
    {ParamId::PickupPosition, "pickup_pos", "Pickup position", ParamKind::Continuous, 0.02f, 0.25f, 0.16f, "m", {}},
    {ParamId::Volume, "volume", "Volume", ParamKind::Continuous, 0, 1, 1, "", {}},
    {ParamId::Tone, "tone", "Tone", ParamKind::Continuous, 0, 1, 1, "", {}},
    {ParamId::CoilInductanceScale, "coil_l_scale", "Coil inductance", ParamKind::Continuous, 0.5f, 2.0f, 1.0f, "x", {}},
    {ParamId::CoilCapacitanceScale, "coil_c_scale", "Coil capacitance", ParamKind::Continuous, 0.5f, 3.0f, 1.0f, "x", {}},
    {ParamId::DriverBandwidth, "driver_bw", "Driver bandwidth", ParamKind::Continuous, 300.f, 20000.f, float(24.0 / (2 * kPi * 2.5e-3)), "Hz", {}},
    {ParamId::PluckAmount, "pluck", "Pluck", ParamKind::Continuous, 0, 1, 0, "", {}},
    {ParamId::Sustain, "sustain", "Sustain", ParamKind::Continuous, 1, 30, 8, "s", {}},
    {ParamId::Brightness, "brightness", "Brightness", ParamKind::Continuous, 0.1f, 10, 1, "s", {}},
    {ParamId::OutputGain, "output_gain", "Output gain", ParamKind::Continuous, -24, 24, 0, "dB", {}},
    {ParamId::BendRange, "bend_range", "Bend range", ParamKind::Continuous, 0, 12, 2, "st", {}},
    {ParamId::Aperture, "aperture", "Pickup aperture", ParamKind::Continuous, 0.002f, 0.020f, 0.008f, "m", {}},
    {ParamId::PluckAngle, "pluck_angle", "Pluck angle", ParamKind::Continuous, 0.0f, 90.0f, 30.0f, "deg", {}},
};
}  // namespace
std::span<const ParamSpec> parameterTable() { return kTable; }
const ParamSpec& paramSpec(ParamId id) { return kTable[static_cast<int>(id)]; }
float sanitiseParam(ParamId id, float v) {
    const auto& s = paramSpec(id);
    if (std::isnan(v)) return s.def;
    v = std::clamp(v, s.min, s.max);
    return s.kind == ParamKind::Choice ? std::round(v) : v;
}
double driveGain(float d) { return d <= 0.f ? 0.0 : 2000.0 * std::pow(10.0, 2.0 * (double(d) - 0.6)); }
double positionFraction(float p) { return 0.10 + 0.35 * double(p); }
ParamValues defaultParams() { ParamValues v{}; for (const auto& s : kTable) v[static_cast<std::size_t>(s.id)] = s.def; return v; }
std::string serialiseState(const ParamValues& v) {
    std::string o = "mxg-state 1\n"; char buf[64];
    for (const auto& s : kTable) {
        auto r = std::to_chars(buf, buf + sizeof buf, v[static_cast<std::size_t>(s.id)]);  // shortest round-trip form
        o.append(s.key).push_back('='); o.append(buf, r.ptr); o.push_back('\n');
    }
    return o;
}
std::optional<ParamValues> parseState(std::string_view t) {
    if (t.size() > 65536 || t.find('\0') != std::string_view::npos) return std::nullopt;
    constexpr std::string_view head = "mxg-state 1\n";
    if (t.substr(0, head.size()) != head) return std::nullopt;
    ParamValues v = defaultParams(); t.remove_prefix(head.size());
    while (!t.empty()) {
        const auto nl = t.find('\n'); const auto line = t.substr(0, nl); t = nl == std::string_view::npos ? std::string_view{} : t.substr(nl + 1);
        if (line.empty()) continue;
        const auto eq = line.find('='); if (eq == std::string_view::npos) return std::nullopt;
        const auto key = line.substr(0, eq), val = line.substr(eq + 1);
        float x = 0; auto r = std::from_chars(val.data(), val.data() + val.size(), x);
        if (r.ec != std::errc() || r.ptr != val.data() + val.size() || !std::isfinite(x)) return std::nullopt;
        for (const auto& s : kTable) if (s.key == key) v[static_cast<std::size_t>(s.id)] = sanitiseParam(s.id, x);
    }
    return v;
}
std::optional<StringFret> allocateString(Instrument inst, int note, std::span<const int> busy) {
    const auto ss = strings(inst); int best = -1, bestFret = 99, steal = -1, stealAge = 1 << 30;
    for (std::size_t i = 0; i < ss.size(); ++i) {
        const int open = int(std::lround(69 + 12 * std::log2(ss[i].fOpen / 440.0))), fret = note - open;
        if (fret < 0 || fret > 24) continue;
        if (busy[i] < 0) { if (fret < bestFret) { bestFret = fret; best = int(i); } }
        else if (busy[i] < stealAge) { stealAge = busy[i]; steal = int(i); }
    }
    if (best >= 0) return StringFret{best, bestFret};
    if (steal >= 0) { const int open = int(std::lround(69 + 12 * std::log2(ss[steal].fOpen / 440.0))); return StringFret{steal, note - open}; }
    return std::nullopt;
}

// Engine stays unimplemented in the sketch.
#define MXG_NI throw std::logic_error("not implemented")
struct Engine::Impl {};
Engine::Engine() : impl_(nullptr) {}
Engine::~Engine() = default;
void Engine::prepare(double, int) { MXG_NI; }
double Engine::internalRate() const { MXG_NI; }
int Engine::latencySamples() const { MXG_NI; }
void Engine::setParam(ParamId, float) { MXG_NI; }
void Engine::noteOn(int, float) { MXG_NI; }
void Engine::noteOff(int) { MXG_NI; }
void Engine::noteOnString(int, int, float) { MXG_NI; }
void Engine::pitchBend(float) { MXG_NI; }
void Engine::modWheel(float) { MXG_NI; }
void Engine::allNotesOff() { MXG_NI; }
void Engine::process(float*, int) { MXG_NI; }
EngineView Engine::view() const { MXG_NI; }
void Engine::reset() { MXG_NI; }
}  // namespace mxg
