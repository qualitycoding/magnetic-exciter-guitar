// FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256)
// Amendment D-050 (issue #4). Enforces: D-019 "never let a numerical failure reach the host" (T-CORE-041, 042, 043);
// D-048 "the output pickup is kept within 0.9 of the sounding length" (T-CORE-044); D-021/D-022 voice allocation,
// legato and release, and the parameter table's documented directions (T-CORE-045); D-047 "velocity scales the
// exciter rail" (T-CORE-046) and "Harmonic mode band-passes the saturator output at Q 1" (T-CORE-047).
// Every threshold cites the review finding, decision or measurement it comes from (TEST_PROPOSALS.md, reviews/).
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>
#include <string>
#include <utility>
#include <vector>

#include "mxg/dsp.h"
#include "mxg/engine.h"

using mxg::Engine;
using mxg::ParamId;

namespace {
constexpr double kFs = 48000.0;

std::vector<float> render(Engine& e, double seconds, int block = 128) {
    const int total = static_cast<int>(seconds * kFs);
    std::vector<float> out(static_cast<std::size_t>(total));
    for (int i = 0; i < total; i += block) e.process(out.data() + i, std::min(block, total - i));
    return out;
}

double rms(const std::vector<float>& x, double fromS, double toS) {
    const auto a = static_cast<std::size_t>(fromS * kFs);
    const auto b = std::min(x.size(), static_cast<std::size_t>(toS * kFs));
    double acc = 0;
    for (std::size_t i = a; i < b; ++i) acc += static_cast<double>(x[i]) * x[i];
    return std::sqrt(acc / static_cast<double>(std::max<std::size_t>(1, b - a)));
}

double peakOf(const std::vector<float>& x, double fromS, double toS) {
    const auto a = static_cast<std::size_t>(fromS * kFs);
    const auto b = std::min(x.size(), static_cast<std::size_t>(toS * kFs));
    double p = 0;
    for (std::size_t i = a; i < b; ++i) p = std::max(p, static_cast<double>(std::fabs(x[i])));
    return p;
}

bool allFinite(const std::vector<float>& x) {
    return std::all_of(x.begin(), x.end(), [](float v) { return std::isfinite(v); });
}

// Hann-windowed amplitude of the strongest bin within +-2 % of f, over [fromS, toS).
double amplitudeNear(const std::vector<float>& x, double f, double fromS, double toS) {
    const auto a = static_cast<std::size_t>(fromS * kFs);
    const auto b = std::min(x.size(), static_cast<std::size_t>(toS * kFs));
    const std::size_t n = b - a;
    double best = 0;
    for (int k = -20; k <= 20; ++k) {
        const double fk = f * (1.0 + 0.001 * k);
        double re = 0, im = 0;
        for (std::size_t i = 0; i < n; ++i) {
            const double w = 0.5 - 0.5 * std::cos(2 * std::numbers::pi * static_cast<double>(i) / static_cast<double>(n));
            const double ph = 2 * std::numbers::pi * fk * static_cast<double>(i) / kFs;
            re += w * x[a + i] * std::cos(ph);
            im -= w * x[a + i] * std::sin(ph);
        }
        best = std::max(best, std::hypot(re, im));
    }
    return best;
}

// Hann-windowed amplitude at exactly f.
double amplitudeAt(const std::vector<float>& x, double f, double fromS, double toS) {
    const auto a = static_cast<std::size_t>(fromS * kFs);
    const auto b = std::min(x.size(), static_cast<std::size_t>(toS * kFs));
    const std::size_t n = b - a;
    double re = 0, im = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const double w = 0.5 - 0.5 * std::cos(2 * std::numbers::pi * static_cast<double>(i) / static_cast<double>(n));
        const double ph = 2 * std::numbers::pi * f * static_cast<double>(i) / kFs;
        re += w * x[a + i] * std::cos(ph);
        im -= w * x[a + i] * std::sin(ph);
    }
    return std::hypot(re, im);
}

double partialHz(mxg::Instrument inst, int s, int fret, int p) {
    const auto sp = mxg::strings(inst)[static_cast<std::size_t>(s)];
    const double L = mxg::scaleLength(inst) * std::pow(2.0, -fret / 12.0);
    const double T = mxg::tensionForTuning(sp, mxg::scaleLength(inst));
    const double f0 = std::sqrt(T / sp.mu) / (2 * L);
    const int h = std::max(2, static_cast<int>(std::lround(2000.0 / f0)));
    auto [s0, s1] = mxg::dampingFromT60(8.0, 1.0, L, h);
    auto c = mxg::modalCoeffs(L, sp.mu, T, sp.ei, s0, s1, kFs, 10000.0);
    return c.omega[static_cast<std::size_t>(p - 1)] / (2 * std::numbers::pi);
}

double toDb(double ratio) { return 20.0 * std::log10(ratio); }
}  // namespace

// ---- T-CORE-041: F-001, F-002, F-003 (review), the review's reproduction -------------------------------------------
TEST_CASE("T-CORE-041 engine recovers after a bend storm and never keeps non-finite state", "[core][robustness]") {
    Engine e;
    e.prepare(kFs, 128);
    e.setParam(ParamId::BendRange, 12.f);
    e.noteOnString(4, 12, 1.f);
    std::vector<float> buf(128);
    const float seq[3] = {1.f, -1.f, 0.f};
    for (int b = 0; b < 1200; ++b) {
        e.pitchBend(seq[b % 3]);
        e.process(buf.data(), 128);
        for (float x : buf) REQUIRE(std::isfinite(x));
        for (const auto& s : e.view().strings) REQUIRE(std::isfinite(s.level));
    }
    e.pitchBend(0.f);
    e.setParam(ParamId::BendRange, 2.f);
    e.allNotesOff();
    for (int b = 0; b < 188; ++b) e.process(buf.data(), 128);
    e.noteOnString(3, 0, 0.8f);
    double acc = 0;
    int n = 0;
    for (int b = 0; b < 375; ++b) {
        e.process(buf.data(), 128);
        if (b >= 187)
            for (float x : buf) {
                acc += static_cast<double>(x) * x;
                ++n;
            }
    }
    CHECK(std::sqrt(acc / n) > 1e-3);  // the engine plays again; 0 on the unfixed commit 96056b5
}

// ---- T-CORE-042: F-010 ----------------------------------------------------------------------------------------------
TEST_CASE("T-CORE-042 a NaN velocity never reaches a voice", "[core][robustness]") {
    Engine e;
    e.prepare(kFs, 128);
    const float nan = std::numeric_limits<float>::quiet_NaN();
    e.noteOn(60, nan);
    e.noteOnString(2, 5, nan);
    for (const auto& s : e.view().strings) CHECK_FALSE(s.sounding);  // treated as note-off, as velocity 0 is
    auto out = render(e, 0.2);
    CHECK(allFinite(out));
    e.noteOn(64, 0.8f);
    out = render(e, 0.5);
    CHECK(allFinite(out));
    CHECK(rms(out, 0.25, 0.5) > 1e-3);
}

// ---- T-CORE-043: A-003 (non-finite value in the saved state) --------------------------------------------------------
TEST_CASE("T-CORE-043 serialiseState never writes a non-finite value", "[core][state][robustness]") {
    mxg::ParamValues v = mxg::defaultParams();
    v[static_cast<std::size_t>(ParamId::Sustain)] = 20.f;
    v[static_cast<std::size_t>(ParamId::Drive)] = std::numeric_limits<float>::quiet_NaN();
    v[static_cast<std::size_t>(ParamId::Volume)] = std::numeric_limits<float>::infinity();
    const std::string text = mxg::serialiseState(v);
    CHECK(text.find("nan") == std::string::npos);
    CHECK(text.find("inf") == std::string::npos);
    const auto p = mxg::parseState(text);
    REQUIRE(p.has_value());
    CHECK((*p)[static_cast<std::size_t>(ParamId::Sustain)] == 20.f);  // the other parameters of the preset survive
    for (const auto& s : mxg::parameterTable()) {
        const float x = (*p)[static_cast<std::size_t>(s.id)];
        INFO("key " << std::string(s.key));
        CHECK(std::isfinite(x));
        CHECK(x >= s.min);
        CHECK(x <= s.max);
    }
}

// ---- T-CORE-044: A-004 -> D-048 -------------------------------------------------------------------------------------
TEST_CASE("T-CORE-044 no top fret is exactly silent at default settings", "[core][robustness][slow]") {
    for (int topology : {0, 2}) {
        for (float scale : {0.85f, 1.0f, 1.15f}) {
            for (int fret : {20, 22, 24}) {
                Engine e;
                e.prepare(kFs, 128);
                e.setParam(ParamId::Topology, static_cast<float>(topology));
                e.setParam(ParamId::ScaleFactor, scale);
                e.noteOnString(5, fret, 1.f);
                const auto out = render(e, 2.0);
                INFO("topology " << topology << " scale " << scale << " fret " << fret);
                CHECK(peakOf(out, 1.5, 2.0) > 1e-4);  // exactly 0 for scale 0.85 frets 22 and 24 before D-048
            }
        }
    }
}

TEST_CASE("T-CORE-044b the pickup clamp leaves a pickup inside the sounding length where it was", "[core][engine]") {
    // D-048: at fret 0 and 12 on the default pickup position (0.16 m) the clamp is inactive, so the level must not depend
    // on the clamp: the same note sounds the same with the pickup at 0.16 m and at 0.159 m to within 1 dB.
    for (int fret : {0, 12}) {
        double level[2];
        int i = 0;
        for (float pos : {0.16f, 0.159f}) {
            Engine e;
            e.prepare(kFs, 128);
            e.setParam(ParamId::Topology, 2.f);
            e.setParam(ParamId::PickupPosition, pos);
            e.noteOnString(5, fret, 1.f);
            level[i++] = rms(render(e, 2.0), 1.5, 2.0);
        }
        INFO("fret " << fret);
        CHECK(std::fabs(toDb(level[0] / level[1])) < 1.0);
    }
}

// ---- T-CORE-045: engine behaviours no other frozen test observes (mutation survivors of engine.cpp) -----------------
TEST_CASE("T-CORE-045a the seventh note steals the oldest capable string", "[core][engine][mutation]") {
    Engine e;
    e.prepare(kFs, 128);
    e.setParam(ParamId::Topology, 2.f);
    for (int note : {40, 45, 50, 55, 59, 64}) {
        e.noteOn(note, 0.8f);
        render(e, 0.05);
    }
    auto v = e.view();
    for (int s = 0; s < 6; ++s) {
        INFO("string " << s);
        CHECK(v.strings[static_cast<std::size_t>(s)].sounding);
        CHECK(v.strings[static_cast<std::size_t>(s)].fret == 0);
    }
    e.noteOn(52, 0.8f);  // capable: E2 fret 12, A2 fret 7, D3 fret 2; the oldest of them is E2 (D-018 allocation)
    render(e, 0.05);
    v = e.view();
    CHECK(v.strings[0].fret == 12);
    CHECK(v.strings[0].sounding);
    for (int s = 1; s < 6; ++s) CHECK(v.strings[static_cast<std::size_t>(s)].fret == 0);
}

TEST_CASE("T-CORE-045b a re-fret of a sounding string keeps its amplitude", "[core][engine][mutation]") {
    // D-022: a frequency change keeps displacement and velocity, so the note does not restart from silence.
    Engine e;
    e.prepare(kFs, 128);
    e.setParam(ParamId::Topology, 2.f);
    e.noteOnString(3, 0, 1.f);
    const auto before = render(e, 1.0);
    const double level = rms(before, 0.75, 1.0);
    REQUIRE(level > 1e-3);
    e.noteOnString(3, 2, 1.f);
    const auto after = render(e, 0.05);
    CHECK(rms(after, 0.0, 0.05) > 0.5 * level);
    CHECK(e.view().strings[3].fret == 2);
}

TEST_CASE("T-CORE-045c an Instrument or Topology change releases every string at once", "[core][engine][mutation]") {
    for (auto [id, value] : {std::pair{ParamId::Instrument, 1.f}, std::pair{ParamId::Topology, 3.f}}) {
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Topology, 2.f);
        e.noteOnString(1, 0, 1.f);
        e.noteOnString(3, 2, 1.f);
        render(e, 0.2);
        int sounding = 0;
        for (const auto& s : e.view().strings) sounding += s.sounding ? 1 : 0;
        REQUIRE(sounding == 2);
        e.setParam(id, value);
        render(e, 0.05);
        INFO("parameter " << static_cast<int>(id));
        for (const auto& s : e.view().strings) CHECK_FALSE(s.sounding);
    }
}

TEST_CASE("T-CORE-045d Volume, OutputGain and Tone move the level in the documented direction", "[core][engine][mutation]") {
    auto level = [](ParamId id, float v) {
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Topology, 2.f);
        e.setParam(id, v);
        e.noteOnString(4, 3, 1.f);
        return rms(render(e, 1.5), 1.0, 1.5);
    };
    const double volLow = level(ParamId::Volume, 0.3f), volHigh = level(ParamId::Volume, 1.0f);
    CHECK(volLow < volHigh);
    const double g0 = level(ParamId::OutputGain, 0.f), gDown = level(ParamId::OutputGain, -12.f), gUp = level(ParamId::OutputGain, 6.f);
    CHECK(toDb(gDown / g0) == Catch::Approx(-12.0).margin(1.0));  // dB, parameter table
    CHECK(toDb(gUp / g0) == Catch::Approx(6.0).margin(1.0));
}

TEST_CASE("T-CORE-045d2 Tone closes the top of the spectrum", "[core][engine][mutation]") {
    // Parameter table: Tone 1 = fully open. Measured (48 kHz, Polyphonic, G3 open, partials relative to the fundamental):
    // partial 6 is -50.7 dB at Tone 0 against -44.5 dB open, partial 7 -53.5 against -44.1 dB.
    auto partial = [](float tone, int p) {
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Topology, 2.f);
        e.setParam(ParamId::Tone, tone);
        e.noteOnString(3, 0, 1.f);
        const auto out = render(e, 2.0);
        const double f0 = mxg::strings(mxg::Instrument::Guitar6)[3].fOpen;
        return toDb(amplitudeNear(out, p * f0, 1.5, 2.0) / amplitudeNear(out, f0, 1.5, 2.0));
    };
    for (int p : {6, 7}) {
        INFO("partial " << p);
        CHECK(partial(0.f, p) < partial(1.f, p) - 3.0);
    }
}

TEST_CASE("T-CORE-045e Sustain and Brightness set how long a plucked string rings", "[core][engine][mutation]") {
    auto ring = [](ParamId id, float v, double from, double to, double hiFrom) {
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Topology, 2.f);
        e.setParam(ParamId::Drive, 0.f);  // no loop: the string rings freely from the pick
        e.setParam(ParamId::PluckAmount, 1.f);
        e.setParam(id, v);
        e.noteOnString(2, 0, 1.f);
        const auto out = render(e, to);
        return std::pair{rms(out, from, to), amplitudeNear(out, 2.0 * partialHz(mxg::Instrument::Guitar6, 2, 0, 1), hiFrom, to)};
    };
    const auto s1 = ring(ParamId::Sustain, 1.f, 2.5, 3.0, 2.5), s30 = ring(ParamId::Sustain, 30.f, 2.5, 3.0, 2.5);
    CHECK(s30.first > 2.0 * s1.first);  // T60 at the fundamental: 30 s rings longer than 1 s
    const auto b01 = ring(ParamId::Brightness, 0.1f, 1.0, 1.5, 1.0), b10 = ring(ParamId::Brightness, 10.f, 1.0, 1.5, 1.0);
    CHECK(b10.second > 2.0 * b01.second);  // T60 at 2 kHz: the upper partials last longer when brighter
}

TEST_CASE("T-CORE-045f ScaleFactor keeps the pitch and PickupType and PickupPosition change the sound", "[core][engine][mutation][slow]") {
    auto render1 = [](ParamId id, float v) {
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Topology, 2.f);
        e.setParam(id, v);
        e.noteOnString(3, 0, 1.f);
        return render(e, 2.0);
    };
    const double f0 = mxg::strings(mxg::Instrument::Guitar6)[3].fOpen;
    // Tension is retuned to keep pitch (parameter table), so the sounding pitch of the loop (open G3, limit-cycle pitch a
    // few tens of cents above the modal frequency, D-010) is nearly the same at both ends of the range. Measured: 9 and
    // 32 cents above 196 Hz; without the retune the ends would be 240 cents apart.
    double cents[2];
    int ci = 0;
    for (float scale : {0.85f, 1.15f}) {
        const auto out = render1(ParamId::ScaleFactor, scale);
        double best = 0, bestF = f0;
        for (int k = -600; k <= 600; ++k) {  // +-200 cents around the open-string pitch, 1/30 semitone steps
            const double f = f0 * std::pow(2.0, k / 3600.0);
            const double a = amplitudeAt(out, f, 1.5, 2.0);
            if (a > best) { best = a; bestF = f; }
        }
        cents[ci] = 1200.0 * std::log2(bestF / f0);
        INFO("scale " << scale << " cents " << cents[ci]);
        CHECK(std::fabs(cents[ci]) < 50.0);
        ++ci;
    }
    CHECK(std::fabs(cents[0] - cents[1]) < 40.0);
    auto partialDb = [&](ParamId id, float v, int p) {
        const auto out = render1(id, v);
        return toDb(amplitudeNear(out, p * f0, 1.5, 2.0) / amplitudeNear(out, f0, 1.5, 2.0));
    };
    // PickupType changes the spectrum: partial 4 relative to the fundamental is 1.8 dB lower with the humbucker (SH-2N
    // reads through two apertures 18 mm apart, D-016) than with the single coil; the three types also differ in level.
    CHECK(std::fabs(partialDb(ParamId::PickupType, 0.f, 4) - partialDb(ParamId::PickupType, 1.f, 4)) > 1.0);
    const double single = rms(render1(ParamId::PickupType, 0.f), 1.5, 2.0), rail = rms(render1(ParamId::PickupType, 2.f), 1.5, 2.0);
    CHECK(std::fabs(toDb(single / rail)) > 0.3);
    // PickupPosition moves the level: 0.04 m (near the bridge) is 10 dB below 0.16 m on this note
    const double nearBridge = rms(render1(ParamId::PickupPosition, 0.04f), 1.5, 2.0), mid = rms(render1(ParamId::PickupPosition, 0.16f), 1.5, 2.0);
    CHECK(toDb(mid / nearBridge) > 3.0);
}

TEST_CASE("T-CORE-045g DriverBandwidth changes the loop and the sound", "[core][engine][mutation]") {
    auto level = [](float bw) {
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Topology, 2.f);
        e.setParam(ParamId::DriverBandwidth, bw);
        e.noteOnString(4, 5, 1.f);
        return rms(render(e, 1.5), 1.0, 1.5);
    };
    const double narrow = level(300.f), wide = level(20000.f);
    CHECK(std::isfinite(narrow));
    CHECK(std::isfinite(wide));
    CHECK(narrow > 0.0);
    CHECK(std::fabs(toDb(narrow / wide)) > 0.5);  // measured 1.2 dB: 300 Hz corner against 20 kHz
}

TEST_CASE("T-CORE-045h view() reports the excited string and releases on note-off for every mounted topology", "[core][engine][mutation]") {
    for (int topology : {1, 2, 3}) {
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Topology, static_cast<float>(topology));
        e.noteOnString(2, 0, 1.f);
        e.noteOnString(4, 3, 1.f);
        render(e, 1.0);
        auto v = e.view();
        INFO("topology " << topology);
        CHECK(v.strings[2].sounding);
        CHECK(v.strings[4].sounding);
        CHECK(v.strings[4].fret == 3);
        CHECK(v.strings[4].level > 0.f);
        CHECK(v.excitedString == -1);  // only the EBow has an excited string (view(), D-017)
        CHECK(v.exciterFraction == Catch::Approx(0.25f));  // the mounted topologies' driver sits at 0.25 of the scale
        e.noteOff(static_cast<int>(std::lround(69.0 + 12.0 * std::log2(mxg::strings(mxg::Instrument::Guitar6)[4].fOpen / 440.0))) + 3);
        render(e, 0.2);
        v = e.view();
        CHECK_FALSE(v.strings[4].sounding);
        CHECK(v.strings[2].sounding);
    }
}

// ---- T-CORE-046: D-047, owner answer to G-LISTEN round 1 question 7 ("louder with velocity") -------------------------
TEST_CASE("T-CORE-046 velocity sets the settled level", "[core][engine][velocity][slow]") {
    auto tail = [](float velocity) {
        Engine e;
        e.prepare(kFs, 128);
        e.noteOnString(2, 0, velocity);
        return rms(render(e, 6.0), 5.5, 6.0);
    };
    const double v1 = tail(1.0f), v05 = tail(0.5f), v025 = tail(0.25f), v01 = tail(0.1f);
    REQUIRE(v1 > 1e-3);
    // -6 dB per halving of the rail; bounds from the oracle (tools/oracle, velocity_rail) run on the same note:
    // -5.4, -11.3, -19.2 dB at 0.5, 0.25, 0.1
    CHECK(toDb(v05 / v1) == Catch::Approx(-6.0).margin(1.5));
    CHECK(toDb(v025 / v1) == Catch::Approx(-12.0).margin(2.0));
    CHECK(toDb(v01 / v1) == Catch::Approx(-20.0).margin(3.0));
    CHECK(v01 < v025);
    CHECK(v025 < v05);
    CHECK(v05 < v1);
}

// ---- T-CORE-047: D-047, owner answer to G-LISTEN round 1 question 2 ("closer to a sine") ---------------------------
TEST_CASE("T-CORE-047 Harmonic mode plays a near-pure partial", "[core][engine][harmonic][slow]") {
    for (int note : {52, 57, 59, 64}) {
        const std::array<int, 6> free{-1, -1, -1, -1, -1, -1};
        const auto sf = mxg::allocateString(mxg::Instrument::Guitar6, note, free);
        REQUIRE(sf.has_value());
        Engine e;
        e.prepare(kFs, 128);
        e.setParam(ParamId::Mode, 1.f);
        e.noteOn(note, 0.8f);
        const auto out = render(e, 6.0);
        std::vector<double> amp;
        for (int p = 1; p <= 8; ++p)
            amp.push_back(amplitudeNear(out, partialHz(mxg::Instrument::Guitar6, sf->stringIndex, sf->fret, p), 5.0, 6.0));
        const auto target = static_cast<std::size_t>(std::max_element(amp.begin(), amp.end()) - amp.begin());
        INFO("note " << note << " target partial " << target + 1);
        CHECK((target == 1 || target == 2));  // D-013: Harmonic locks to partial 2 or 3
        for (std::size_t p = 0; p < amp.size(); ++p) {
            if (p == target) continue;
            INFO("partial " << p + 1 << " is " << toDb(amp[p] / amp[target]) << " dB");
            CHECK(toDb(amp[p] / amp[target]) < -28.0);
        }
    }
}
