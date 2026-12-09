// FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256)
// Enforces: D-012 "complex-rotation modal state in float: pitch error < 0.05 cent for B0 at 192 kHz";
// D-010 "Kirchhoff-Carrier raises pitch with amplitude"; D-013 "assisted Normal locks to partial 1 and Harmonic to
// the chosen partial for every fingering (spike 03 matrix)"; D-013/D-017 "mono capture sustains only the tracked
// string"; D-019 "output never exceeds 1.0 and is always finite"; D-012 "latency 16 host samples when oversampling";
// D-018 "pitch bend, mod wheel, velocity"; D-022 "note-off releases"; D-017 "EBow fixed in space".
// D-021 "process accepts any n and splits it into chunks of at most maxBlock" (pre-mortem R-001);
// D-019 "default levels within the calibrated window" (pre-mortem R-005, R-006).
// Each numeric bound cites the spike output it was derived from.
#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <complex>
#include <random>
#include <memory>
#include <vector>

#include "golden/golden_data.inc"
#include "mxg/dsp.h"
#include "mxg/engine.h"

using mxg::ParamId;

namespace {
constexpr double kPi = 3.14159265358979323846;

double modalF1(mxg::Instrument inst, int s, int fret, int p, double fs) {
    const auto sp = mxg::strings(inst)[s];
    const double L = mxg::scaleLength(inst) * std::pow(2.0, -fret / 12.0);
    const double T = mxg::tensionForTuning(sp, mxg::scaleLength(inst));
    const double f0 = std::sqrt(T / sp.mu) / (2 * L);
    const int h = std::max(2, static_cast<int>(std::lround(2000.0 / f0)));
    auto [s0, s1] = mxg::dampingFromT60(8.0, 1.0, L, h);
    auto c = mxg::modalCoeffs(L, sp.mu, T, sp.ei, s0, s1, fs, 10000.0);
    return c.omega[p - 1] / (2 * kPi);
}
double idealF0(mxg::Instrument inst, int s, int fret) {
    return mxg::strings(inst)[s].fOpen * std::pow(2.0, fret / 12.0);
}
// Energy share of partials 1..12 in the last `tail` seconds (Hann window), as in tools/oracle dominant_partial().
int dominantPartial(const std::vector<float>& x, double fs, double f0, double tail = 0.25) {
    const std::size_t n = static_cast<std::size_t>(tail * fs);
    const std::size_t off = x.size() - n;
    int best = 0; double bestE = 0;
    for (int p = 1; p <= 12; ++p) {
        double e = 0;
        // direct DFT on the band (p-0.5) f0 .. (p+0.5) f0 with bin spacing fs/n
        const int k0 = static_cast<int>(std::ceil((p - 0.5) * f0 * n / fs));
        const int k1 = static_cast<int>(std::floor((p + 0.5) * f0 * n / fs));
        for (int k = k0; k <= k1; ++k) {
            std::complex<double> acc = 0;
            for (std::size_t i = 0; i < n; ++i) {
                const double w = 0.5 - 0.5 * std::cos(2 * kPi * i / (n - 1));
                acc += w * x[off + i] * std::polar(1.0, -2 * kPi * k * static_cast<double>(i) / n);
            }
            e += std::norm(acc);
        }
        if (e > bestE) { bestE = e; best = p; }
    }
    return best;
}
double peakFrequency(const std::vector<float>& x, double fs, double guess, double tail = 0.5) {
    // zero-padded DFT search with 0.01 Hz steps around the guess, parabolic refinement
    const std::size_t n = static_cast<std::size_t>(tail * fs), off = x.size() - n;
    auto mag = [&](double f) {
        std::complex<double> acc = 0;
        for (std::size_t i = 0; i < n; ++i) {
            const double w = 0.5 - 0.5 * std::cos(2 * kPi * i / (n - 1));
            acc += w * x[off + i] * std::polar(1.0, -2 * kPi * f * static_cast<double>(i) / fs);
        }
        return std::abs(acc);
    };
    double bestF = guess, bestM = 0;
    for (double f = 0.97 * guess; f <= 1.03 * guess; f += guess * 2e-4) {
        const double m = mag(f);
        if (m > bestM) { bestM = m; bestF = f; }
    }
    const double d = guess * 2e-4, a = mag(bestF - d), b = bestM, c = mag(bestF + d);
    return bestF + 0.5 * d * (a - c) / (a - 2 * b + c);
}
std::vector<float> render(mxg::Engine& e, double seconds, double fs) {
    std::vector<float> out(static_cast<std::size_t>(seconds * fs));
    const int block = 128;
    for (std::size_t i = 0; i < out.size(); i += block) e.process(out.data() + i, static_cast<int>(std::min<std::size_t>(block, out.size() - i)));
    return out;
}
double rms(const std::vector<float>& x, std::size_t a, std::size_t b) {
    double s = 0;
    for (std::size_t i = a; i < b; ++i) s += double(x[i]) * x[i];
    return std::sqrt(s / double(b - a));
}
}  // namespace

TEST_CASE("T-CORE-020 modal string reproduces the continuous impulse response in float", "[core][modal]") {
    // spike 08: the document's two-term recursion in float detunes B0 by 6.9 cents at 192 kHz; the
    // complex-rotation form errs by 0.0001 cent. Bound 0.05 cent: 500x the measured error, 140x below the defect.
    const double fs = 192000.0, f = 30.87, g = 0.8635;
    mxg::ModalCoeffs c;
    const double wd = 2 * kPi * f;
    c.omega = {std::sqrt(wd * wd + g * g)};
    c.gamma = {g};
    c.lambda = {std::pow(kPi / 0.8636, 2)};
    mxg::ModalString m;
    m.prepare(4);
    m.configure(c, fs, 57.89e-3, 0.8636, 0.0);  // EA = 0: linear
    REQUIRE(m.numModes() == 1);
    const std::vector<float> w = {1.f};
    const double k = 1 / fs, scale = 2.0 / (57.89e-3 * 0.8636);
    const int N = static_cast<int>(4 * fs);
    std::vector<double> q(N);
    for (int n = 0; n < N; ++n) {
        m.step(n == 0 ? static_cast<float>(1.0 / k / scale) : 0.f, 0.f, w);
        q[n] = m.read(w).first;
    }
    // continuous reference: h(t) = e^{-g t} sin(wd t)/wd, sampled at t = (n+1) k (state after step n)
    double peak = 0, maxErr = 0;
    for (int n = 0; n < static_cast<int>(fs); ++n) {
        const double t = (n + 1) * k, h = std::exp(-g * t) * std::sin(wd * t) / wd;
        peak = std::max(peak, std::fabs(h));
        maxErr = std::max(maxErr, std::fabs(q[n] - h));
    }
    // Bound 3e-4 x peak: float rounding of P (|P| ~ 1 - 4.5e-6 per sample) accumulates over 192 000 samples to
    // about 7.6e-5 x peak when P itself is stored in float (cold read, 2026-12-09); 3e-4 leaves a 4x margin.
    CHECK(maxErr <= 3e-4 * peak);
    // frequency from zero crossings over 4 s
    std::vector<double> zc;
    for (int n = 1; n < N; ++n) if (q[n - 1] < 0 && q[n] >= 0) zc.push_back((n - 1) + (-q[n - 1]) / (q[n] - q[n - 1]));
    REQUIRE(zc.size() > 10);
    const double fm = (zc.size() - 1) / ((zc.back() - zc.front()) / fs);
    CHECK(std::fabs(1200 * std::log2(fm / f)) < 0.05);
}

TEST_CASE("T-CORE-021 Kirchhoff-Carrier tension raises pitch with amplitude", "[core][modal]") {
    // First principles (research document s.1): stretching raises mean tension, so a larger free vibration has a
    // higher fundamental. Sign test only; magnitude is not gated.
    auto measure = [](double ampMm) {
        const auto sp = mxg::strings(mxg::Instrument::Guitar6)[0];
        const double L = mxg::scaleLength(mxg::Instrument::Guitar6), fs = 96000.0;
        const double T = mxg::tensionForTuning(sp, L);
        auto [s0, s1] = mxg::dampingFromT60(8.0, 1.0, L, 24);
        auto c = mxg::modalCoeffs(L, sp.mu, T, sp.ei, s0, s1, fs, 10000.0);
        mxg::ModalString m;
        m.prepare(c.omega.size());
        m.configure(c, fs, sp.mu, L, 207e9 * kPi * std::pow(sp.coreD / 2, 2));
        auto q = mxg::pluckAmplitudes(0.5 * L, L, ampMm * 1e-3, c.omega.size());
        for (std::size_t i = 1; i < q.size(); ++i) q[i] = 0.f;  // fundamental only
        m.setAmplitudes(0, q);
        const auto w = mxg::modeWeights(0.5 * L, 0.0, L, c.omega.size());
        std::vector<float> wf(w.begin(), w.end());
        std::vector<float> x(static_cast<std::size_t>(fs));
        for (auto& v : x) { m.step(0.f, 0.f, wf); v = m.read(wf).first; }
        return peakFrequency(x, fs, sp.fOpen, 0.9);
    };
    CHECK(measure(3.0) > measure(0.05));
}

TEST_CASE("T-CORE-022 reconfiguring a string keeps the amplitudes of surviving modes", "[core][modal]") {
    const double fs = 96000.0;
    const auto sp = mxg::strings(mxg::Instrument::Guitar6)[2];
    const double L = mxg::scaleLength(mxg::Instrument::Guitar6), T = mxg::tensionForTuning(sp, L);
    auto [s0, s1] = mxg::dampingFromT60(8.0, 1.0, L, 13);
    auto c0 = mxg::modalCoeffs(L, sp.mu, T, sp.ei, s0, s1, fs, 10000.0);
    const double L2 = L * std::pow(2.0, -2.0 / 12.0);
    auto c2 = mxg::modalCoeffs(L2, sp.mu, T, sp.ei, s0, s1, fs, 10000.0);
    mxg::ModalString m;
    m.prepare(std::max(c0.omega.size(), c2.omega.size()));
    m.configure(c0, fs, sp.mu, L, 0.0);
    auto q = mxg::pluckAmplitudes(0.1 * L, L, 1e-3, c0.omega.size());
    m.setAmplitudes(0, q);
    m.configure(c2, fs, sp.mu, L2, 0.0);
    auto a = m.amplitudes(0);
    REQUIRE(a.size() == c2.omega.size());
    for (std::size_t i = 0; i < std::min(c0.omega.size(), c2.omega.size()); ++i)
        CHECK(std::fabs(a[i] - q[i]) <= 1e-6f * std::fabs(q[i]) + 1e-12f);  // float re-expression of the same displacement
}

TEST_CASE("T-CORE-030 assisted modes lock to the intended partial for every simulated fingering", "[core][regime][slow]") {
    // spike 03 matrix (research/spikes/03-regime): every case's oracle dominant partial equals its expected partial
    // (the D-013 target, except two recorded fret-24 cases, D-023) after the case's render length (2.5 s, 6 s or 10 s),
    // and every case had established its oscillation in the oracle (70 % bloom in time, and growth >= 20 dB or tail
    // EMF >= 1 mV), so a near-silent output cannot pass by chance.
    const double fs = 48000.0;
    int failures = 0;
    for (const auto& c : golden::regime_cases) {
        mxg::Engine e;
        e.prepare(fs, 128);
        e.setParam(ParamId::Instrument, static_cast<float>(c.inst));
        e.setParam(ParamId::Topology, static_cast<float>(c.topology));
        e.setParam(ParamId::Mode, c.harmonic ? 1.f : 0.f);
        e.noteOnString(c.string, c.fret, 1.f);
        auto out = render(e, c.seconds, fs);
        const auto inst = static_cast<mxg::Instrument>(c.inst);
        const int got = dominantPartial(out, fs, idealF0(inst, c.string, c.fret));
        // established: the last 0.25 s carries at least the oracle's growth minus 6 dB (capped at 20 dB) more RMS than
        // 0.05-0.15 s (golden min_growth_db; fast bloomers are already loud at 0.1 s, so their requirement is lower)
        const double early = rms(out, static_cast<std::size_t>(0.05 * fs), static_cast<std::size_t>(0.15 * fs));
        const double late = rms(out, out.size() - static_cast<std::size_t>(0.25 * fs), out.size());
        if (!(late > 0.0 && 20.0 * std::log10(late / std::max(early, 1e-30)) >= c.min_growth_db)) {
            ++failures;
            UNSCOPED_INFO("not established: topology " << c.topology << " inst " << c.inst << " string " << c.string << " fret " << c.fret);
        }
        if (got != c.expected) {
            ++failures;
            UNSCOPED_INFO("topology " << c.topology << " inst " << c.inst << " string " << c.string << " fret " << c.fret
                                      << (c.harmonic ? " harmonic" : " normal") << ": expected " << c.expected << " got " << got);
        }
    }
    CHECK(failures == 0);
}

TEST_CASE("T-CORE-031 sustained pitch stays within 12 cents of the modal frequency", "[core][regime]") {
    // spike 09 (final oracle): the largest measured deviation is +6.8 cents (B0, EBow Normal; tension modulation and
    // loop pulling); bound 12 cents = 1.75x.
    struct C { int inst, topo, string, fret; bool harm; int p; };
    const C cases[] = {{0, 0, 0, 0, false, 1}, {0, 0, 3, 5, false, 1}, {0, 0, 5, 12, true, 2},
                       {2, 0, 0, 0, false, 1}, {2, 2, 4, 7, true, 2}, {0, 3, 2, 3, false, 1}};
    const double fs = 48000.0;
    for (const auto& c : cases) {
        mxg::Engine e;
        e.prepare(fs, 128);
        e.setParam(ParamId::Instrument, static_cast<float>(c.inst));
        e.setParam(ParamId::Topology, static_cast<float>(c.topo));
        e.setParam(ParamId::Mode, c.harm ? 1.f : 0.f);
        e.noteOnString(c.string, c.fret, 1.f);
        auto out = render(e, 2.5, fs);
        const auto inst = static_cast<mxg::Instrument>(c.inst);
        const double fp = modalF1(inst, c.string, c.fret, c.p, e.internalRate());
        const double fm = peakFrequency(out, fs, fp);
        INFO("case inst " << c.inst << " string " << c.string << " fret " << c.fret << " fp " << fp << " fm " << fm);
        CHECK(std::fabs(1200 * std::log2(fm / fp)) < 12.0);
    }
}

TEST_CASE("T-CORE-032 mono capture sustains only the tracked string", "[core][regime][slow]") {
    // spike 03b (output_long.txt, final oracle): after 6 s the tracked guitar string is 32.1 dB above its free decay
    // and 21.9 dB above the others. Bounds: 25 dB and 15 dB (about 7 dB below each measurement).
    const double fs = 48000.0;
    auto run = [&](float drive) {
        mxg::Engine e;
        e.prepare(fs, 128);
        e.setParam(ParamId::Instrument, 0.f);
        e.setParam(ParamId::Topology, 1.f);
        e.setParam(ParamId::PluckAmount, 1.f);
        e.setParam(ParamId::Drive, drive);
        e.noteOnString(3, 0, 1.f);
        e.noteOnString(2, 2, 1.f);
        e.noteOnString(1, 3, 1.f);
        render(e, 6.0, fs);
        return e.view();
    };
    const auto on = run(mxg::paramSpec(ParamId::Drive).def), off = run(0.f);
    auto db = [](float x) { return 20.0 * std::log10(std::max(x, 1e-12f)); };
    // Guard against a trivially true pass (lesson L-20261205T112000Z): every string was plucked, so in the
    // exciter-off run every string must still carry signal, and in the on run the untracked strings must not
    // have been silenced faster than their free decay (within 6 dB, spike 03b: 1-12 dB above free decay).
    for (int s = 1; s <= 3; ++s) CHECK(off.strings[s].level > 0.f);
    for (int s = 2; s <= 3; ++s) CHECK(db(on.strings[s].level) >= db(off.strings[s].level) - 6.0);
    CHECK(db(on.strings[1].level) - db(off.strings[1].level) >= 25.0);
    CHECK(db(on.strings[1].level) - std::max(db(on.strings[2].level), db(on.strings[3].level)) >= 15.0);
}

TEST_CASE("T-CORE-033 EBow Normal blooms slowly but surely", "[core][regime]") {
    // spike 03 matrix (EBow fixed in space, D-017): guitar EBow Normal 70 % bloom times 1.18-1.73 s. This case
    // (D3 open) must lie in 0.6-2.3 s: about 0.5 s either side of the measured range, allowing for the output-RMS
    // envelope here versus the modal amplitude in the oracle. Sign: the exciter needs time to build up (slow attack).
    const double fs = 48000.0;
    mxg::Engine e;
    e.prepare(fs, 128);
    e.noteOnString(2, 0, 1.f);
    auto out = render(e, 3.0, fs);
    std::vector<double> env;
    const std::size_t hop = 480;
    for (std::size_t i = 0; i + hop <= out.size(); i += hop) env.push_back(rms(out, i, i + hop));
    const double mx = *std::max_element(env.begin(), env.end());
    std::size_t first = 0;
    while (first < env.size() && env[first] < 0.7 * mx) ++first;
    const double t = first * hop / fs;
    CHECK(t >= 0.6);
    CHECK(t <= 2.3);
}

TEST_CASE("T-CORE-034 output is finite and never exceeds 1.0 under hostile use", "[core][robustness][slow]") {
    // D-019, skill audio-dsp-verification rule 1. Random parameters, note storms, rates and block sizes.
    std::mt19937 rng(424242);
    const double rates[] = {22050, 44100, 48000, 96000, 192000};
    const int blocks[] = {1, 7, 128, 4096};
    for (double fs : rates)
        for (int blk : blocks) {
            mxg::Engine e;
            e.prepare(fs, blk);
            std::vector<float> buf(blk);
            const int total = static_cast<int>(1.5 * fs);
            for (int done = 0; done < total; done += blk) {
                if (rng() % 3 == 0)
                    for (const auto& s : mxg::parameterTable()) {
                        std::uniform_real_distribution<float> d(s.min - 1.f, s.max + 1.f);
                        e.setParam(s.id, d(rng));
                    }
                e.setParam(ParamId::OutputGain, 24.f);
                e.setParam(ParamId::Drive, 1.f);
                if (rng() % 2) e.noteOn(static_cast<int>(rng() % 128), (rng() % 101) / 100.f);
                if (rng() % 3 == 0) e.noteOff(static_cast<int>(rng() % 128));
                if (rng() % 5 == 0) e.pitchBend(((rng() % 2001) / 1000.f) - 1.f);
                if (rng() % 5 == 0) e.modWheel((rng() % 1001) / 1000.f);
                e.process(buf.data(), std::min(blk, total - done));
                for (int i = 0; i < std::min(blk, total - done); ++i) {
                    INFO("fs " << fs << " block " << blk);
                    REQUIRE(std::isfinite(buf[i]));
                    REQUIRE(std::fabs(buf[i]) <= 1.0f);
                }
            }
        }
}

TEST_CASE("T-CORE-035 silence without notes; release after note-off", "[core][engine]") {
    const double fs = 48000.0;
    mxg::Engine e;
    e.prepare(fs, 128);
    auto quiet = render(e, 1.0, fs);
    CHECK(*std::max_element(quiet.begin(), quiet.end(), [](float a, float b) { return std::fabs(a) < std::fabs(b); }) == 0.f);
    e.noteOnString(2, 5, 1.f);
    auto held = render(e, 2.0, fs);
    const double sustained = rms(held, held.size() - 4800, held.size());
    REQUIRE(sustained > 1e-4);
    e.noteOff(50 + 5);  // D3 (MIDI 50) fret 5 = MIDI 55
    auto rel = render(e, 1.0, fs);
    // D-022: release damping 30 1/s gives -60 dB in 0.23 s; bound -60 dB by the last 100 ms of 1 s
    CHECK(rms(rel, rel.size() - 4800, rel.size()) <= 1e-3 * sustained);
}

TEST_CASE("T-CORE-036 latency and internal rate", "[core][engine]") {
    struct C { double host, internal; int latency; };
    const C cases[] = {{44100, 88200, 16}, {48000, 96000, 16}, {96000, 192000, 16}, {192000, 192000, 0}, {22050, 44100, 16}};
    for (const auto& c : cases) {
        mxg::Engine e;
        e.prepare(c.host, 256);
        CHECK(e.internalRate() == c.internal);
        CHECK(e.latencySamples() == c.latency);
    }
}

TEST_CASE("T-CORE-037 pitch bend, mod wheel and velocity", "[core][engine]") {
    const double fs = 48000.0;
    {   // bend +2 semitones (default range) raises the sustained fundamental by 200 +/- 10 cents
        mxg::Engine e;
        e.prepare(fs, 128);
        e.noteOnString(2, 5, 1.f);
        auto a = render(e, 2.0, fs);
        const double f1 = peakFrequency(a, fs, idealF0(mxg::Instrument::Guitar6, 2, 5));
        e.pitchBend(1.f);
        auto b = render(e, 1.5, fs);
        const double f2 = peakFrequency(b, fs, f1 * std::pow(2.0, 2.0 / 12.0));
        CHECK(std::fabs(1200 * std::log2(f2 / f1) - 200.0) < 10.0);
    }
    {   // mod wheel sets the EBow centre fraction 0.10..0.45 (D-018)
        mxg::Engine e;
        e.prepare(fs, 128);
        e.noteOnString(1, 0, 1.f);
        e.modWheel(0.f);
        render(e, 0.01, fs);
        CHECK(std::fabs(e.view().exciterFraction - 0.10f) < 1e-5f);
        e.modWheel(1.f);
        render(e, 0.01, fs);
        CHECK(std::fabs(e.view().exciterFraction - 0.45f) < 1e-5f);
        CHECK(e.view().excitedString == 1);
        CHECK(e.view().strings[1].sounding);
    }
    {   // velocity 0 acts as note-off; Drive 0 means no exciter sustain
        mxg::Engine e;
        e.prepare(fs, 128);
        e.noteOn(55, 0.f);
        CHECK_FALSE(e.view().strings[3].sounding);
        e.setParam(ParamId::Drive, 0.f);
        e.noteOn(55, 1.f);
        auto x = render(e, 2.0, fs);
        CHECK(rms(x, x.size() - 4800, x.size()) < 1e-6);
    }
}

TEST_CASE("T-CORE-038 process accepts blocks larger than prepared and of length 1", "[core][engine]") {
    // Pre-mortem R-001: hosts may exceed the announced block size. Splitting is internal, so the output of one
    // 4096-sample call must equal that of 64-sample calls exactly (same deterministic engine, D-013 seed).
    const double fs = 48000.0;
    auto make = [&] {
        auto e = std::make_unique<mxg::Engine>();
        e->prepare(fs, 64);
        e->setParam(ParamId::PluckAmount, 1.f);
        e->noteOnString(2, 5, 1.f);
        return e;
    };
    auto a = make(), b = make();
    std::vector<float> big(4096), small(4096);
    a->process(big.data(), 4096);
    for (int i = 0; i < 4096; i += 64) b->process(small.data() + i, 64);
    for (int i = 0; i < 4096; ++i) {
        REQUIRE(std::isfinite(big[i]));
        REQUIRE(big[i] == small[i]);
    }
    std::vector<float> one(1);
    for (int i = 0; i < 1000; ++i) { a->process(one.data(), 1); REQUIRE(std::isfinite(one[0])); }
}

TEST_CASE("T-CORE-039 default levels sit in the calibrated window", "[core][engine][slow]") {
    // Pre-mortem R-005/R-006/V-R-006 (D-019): with every parameter at its default, each case plays one string at fret 0
    // or 12 for 4 s (velocity 1), in every (topology, instrument, mode) set of golden::level_sets (EBow, Polyphonic,
    // Lorentz x Guitar6, Bass5 x Normal, Harmonic). Requirements: the tail (last 0.5 s) RMS of every case lies in
    // [level_min_db, level_max_db] dBFS; every peak stays at or below 0.9 (soft-clip gain reduction under 4.3 dB);
    // the median of each set lies within 6 dB of that set's calibrated median (-18 dBFS, or lower where the set's
    // loudest case would otherwise exceed -9 dBFS). All bounds are generated by tools/oracle/make_golden.py section 14
    // from the spike 03 tail EMF.
    const double fs = 48000.0;
    for (const auto& set : golden::level_sets) {
        const int nStrings = static_cast<int>(mxg::strings(static_cast<mxg::Instrument>(set.inst)).size());
        std::vector<double> levels;
        for (int s = 0; s < nStrings; ++s)
            for (int fret : {0, 12}) {
                mxg::Engine e;
                e.prepare(fs, 128);
                e.setParam(ParamId::Instrument, static_cast<float>(set.inst));
                e.setParam(ParamId::Topology, static_cast<float>(set.topology));
                e.setParam(ParamId::Mode, set.harmonic ? 1.f : 0.f);
                e.noteOnString(s, fret, 1.f);
                auto out = render(e, 4.0, fs);
                const double r = rms(out, out.size() - static_cast<std::size_t>(0.5 * fs), out.size());
                const double db = 20 * std::log10(std::max(r, 1e-12));
                float pk = 0.f;
                for (float x : out) pk = std::max(pk, std::fabs(x));
                INFO("topology " << set.topology << " inst " << set.inst << " harmonic " << set.harmonic << " string " << s
                     << " fret " << fret << " level " << db << " dBFS peak " << pk);
                CHECK(db >= golden::level_min_db);
                CHECK(db <= golden::level_max_db);
                CHECK(pk <= 0.9f);
                levels.push_back(db);
            }
        std::sort(levels.begin(), levels.end());
        const double med = 0.5 * (levels[(levels.size() - 1) / 2] + levels[levels.size() / 2]);
        INFO("topology " << set.topology << " inst " << set.inst << " harmonic " << set.harmonic << " median " << med
             << " calibrated " << set.median_db);
        CHECK(std::fabs(med - set.median_db) <= 6.0);
    }
}

TEST_CASE("T-CORE-040 pluck angle excites the second polarisation", "[core][engine]") {
    // D-045, D-042 (owner decision 2026-12-09). Exciter off (Drive 0), Pluck 1, OutputGain -24 dB so the soft clip
    // stays linear. Spike 14 (research/spikes/14-pluck-angle/output.txt, oracle apply_pluck): the pickup level over
    // 0.25-0.75 s after note-on is 1.55-1.63 dB below the 0-degree pluck at 30 degrees and 17.9-18.4 dB below at
    // 90 degrees (guitar E2 and G3, bass E1, open). Bounds: 0.5..3 dB and 12..24 dB; at 90 degrees the output must not
    // be silent, which it would be if the y polarisation were not updated or not sensed.
    const double fs = 48000.0;
    struct Case { int inst, string; };
    for (const Case c : {Case{0, 0}, Case{0, 3}, Case{2, 1}}) {
        auto level = [&](float angle) {
            mxg::Engine e;
            e.prepare(fs, 128);
            e.setParam(ParamId::Instrument, static_cast<float>(c.inst));
            e.setParam(ParamId::Drive, 0.f);
            e.setParam(ParamId::PluckAmount, 1.f);
            e.setParam(ParamId::OutputGain, -24.f);
            e.setParam(ParamId::PluckAngle, angle);
            e.noteOnString(c.string, 0, 1.f);
            auto out = render(e, 0.75, fs);
            float pk = 0.f;
            for (float x : out) pk = std::max(pk, std::fabs(x));
            CHECK(pk <= 0.5f);
            const double r = rms(out, static_cast<std::size_t>(0.25 * fs), out.size());
            return 20 * std::log10(std::max(r, 1e-30));
        };
        const double l0 = level(0.f), l30 = level(30.f), l90 = level(90.f);
        INFO("inst " << c.inst << " string " << c.string << " levels " << l0 << " " << l30 << " " << l90 << " dB");
        CHECK(l0 - l30 >= 0.5);
        CHECK(l0 - l30 <= 3.0);
        CHECK(l0 - l90 >= 12.0);
        CHECK(l0 - l90 <= 24.0);
        CHECK(l90 > -200.0);
    }
}
