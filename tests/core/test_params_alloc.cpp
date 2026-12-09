// FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256)
// Enforces: D-020 "parameterTable() is the single source; keys never renamed; state text format";
// D-018 "allocation: lowest fret among free capable strings, else steal the oldest"; D-018 "Drive and Position
// mappings"; A-018 "hostile state input is rejected, never crashes". Expected values: tests/golden/golden_data.inc.
#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <limits>
#include <random>
#include <string>

#include "golden/golden_data.inc"
#include "mxg/engine.h"

using mxg::ParamId;

TEST_CASE("T-CORE-050 parameter table equals D-020", "[core][params]") {
    auto t = mxg::parameterTable();
    REQUIRE(t.size() == std::size(golden::param_rows));
    REQUIRE(t.size() == static_cast<std::size_t>(ParamId::Count));
    for (std::size_t i = 0; i < t.size(); ++i) {
        const auto& g = golden::param_rows[i];
        INFO("row " << i << " key " << g.key);
        CHECK(static_cast<std::size_t>(t[i].id) == i);
        CHECK(t[i].key == std::string_view(g.key));
        CHECK(t[i].name == std::string_view(g.name));
        CHECK((t[i].kind == mxg::ParamKind::Choice) == g.choice);
        CHECK(t[i].min == static_cast<float>(g.min));
        CHECK(t[i].max == static_cast<float>(g.max));
        CHECK(t[i].def == static_cast<float>(g.def));
        CHECK(t[i].unit == std::string_view(g.unit));
        CHECK(static_cast<int>(t[i].choices.size()) == g.nchoices);
        CHECK(t[i].min <= t[i].def);
        CHECK(t[i].def <= t[i].max);
        CHECK(&mxg::paramSpec(t[i].id) == &t[i]);
    }
    const char* const* names[] = {golden::choices_instrument, golden::choices_topology, golden::choices_mode, golden::choices_pickup_type};
    const ParamId ids[] = {ParamId::Instrument, ParamId::Topology, ParamId::Mode, ParamId::PickupType};
    for (int k = 0; k < 4; ++k) {
        const auto& sp = mxg::paramSpec(ids[k]);
        for (std::size_t c = 0; c < sp.choices.size(); ++c) CHECK(sp.choices[c] == std::string_view(names[k][c]));
    }
}

TEST_CASE("T-CORE-051 sanitiseParam clamps, replaces NaN and rounds choices", "[core][params]") {
    for (const auto& s : mxg::parameterTable()) {
        CHECK(mxg::sanitiseParam(s.id, s.max + 1000.f) == s.max);
        CHECK(mxg::sanitiseParam(s.id, s.min - 1000.f) == s.min);
        CHECK(mxg::sanitiseParam(s.id, std::numeric_limits<float>::quiet_NaN()) == s.def);
        CHECK(mxg::sanitiseParam(s.id, std::numeric_limits<float>::infinity()) == s.max);
        CHECK(mxg::sanitiseParam(s.id, -std::numeric_limits<float>::infinity()) == s.min);
    }
    CHECK(mxg::sanitiseParam(ParamId::Mode, 1.4f) == 1.f);
    CHECK(mxg::sanitiseParam(ParamId::Mode, 1.6f) == 2.f);
    CHECK(mxg::sanitiseParam(ParamId::Drive, 0.25f) == 0.25f);
}

TEST_CASE("T-CORE-052 control mappings for Drive and Position", "[core][params]") {
    for (const auto& c : golden::drive_cases) {
        INFO("drive " << c.d);
        // driveGain takes a float; the oracle evaluates the same formula at the same float-representable inputs
        CHECK(std::fabs(mxg::driveGain(static_cast<float>(c.d)) - c.gain) <= 1e-6 * std::max(1.0, c.gain));
    }
    CHECK(std::fabs(mxg::positionFraction(0.f) - 0.10) < 1e-12);
    CHECK(std::fabs(mxg::positionFraction(1.f) - 0.45) < 1e-7);
    // default position maps to 0.30 of the open scale length (spike 03 operating point, D-017)
    CHECK(std::fabs(mxg::positionFraction(mxg::paramSpec(ParamId::Position).def) - 0.30) < 1e-6);
    // default drive gives the spike 03 gain of 2000
    CHECK(std::fabs(mxg::driveGain(mxg::paramSpec(ParamId::Drive).def) - 2000.0) < 1e-3);
}

TEST_CASE("T-CORE-053 state text round trip", "[core][state]") {
    std::mt19937 rng(20261205);
    for (int trial = 0; trial < 200; ++trial) {
        mxg::ParamValues v{};
        for (const auto& s : mxg::parameterTable()) {
            std::uniform_real_distribution<float> d(s.min, s.max);
            v[static_cast<std::size_t>(s.id)] = mxg::sanitiseParam(s.id, d(rng));
        }
        const std::string text = mxg::serialiseState(v);
        REQUIRE(text.rfind("mxg-state 1\n", 0) == 0);
        auto back = mxg::parseState(text);
        REQUIRE(back.has_value());
        for (std::size_t i = 0; i < v.size(); ++i) CHECK((*back)[i] == v[i]);  // exact: values printed round-trip safe
    }
}

TEST_CASE("T-CORE-054 hostile state text is rejected or sanitised, never trusted", "[core][state][security]") {
    const auto defaults = mxg::defaultParams();
    CHECK_FALSE(mxg::parseState("").has_value());
    CHECK_FALSE(mxg::parseState("mxg-state 2\ndrive=0.5\n").has_value());
    CHECK_FALSE(mxg::parseState("garbage").has_value());
    CHECK_FALSE(mxg::parseState("mxg-state 1\ndrive 0.5\n").has_value());
    CHECK_FALSE(mxg::parseState("mxg-state 1\ndrive=nan\n").has_value());
    CHECK_FALSE(mxg::parseState("mxg-state 1\ndrive=inf\n").has_value());
    CHECK_FALSE(mxg::parseState("mxg-state 1\ndrive=0.5xyz\n").has_value());
    CHECK_FALSE(mxg::parseState(std::string("mxg-state 1\ndrive=0.5\0\n", 23)).has_value());
    CHECK_FALSE(mxg::parseState("mxg-state 1\n" + std::string(70000, 'a')).has_value());
    // unknown keys are ignored; missing keys keep defaults; out-of-range values are sanitised
    auto r = mxg::parseState("mxg-state 1\nnot_a_param=3\ndrive=7\n");
    REQUIRE(r.has_value());
    CHECK((*r)[static_cast<std::size_t>(ParamId::Drive)] == 1.0f);
    for (std::size_t i = 0; i < r->size(); ++i)
        if (i != static_cast<std::size_t>(ParamId::Drive)) CHECK((*r)[i] == defaults[i]);
    // random byte soup never crashes and never yields a non-finite value
    std::mt19937 rng(7);
    for (int t = 0; t < 2000; ++t) {
        std::string s = "mxg-state 1\n";
        const int n = static_cast<int>(rng() % 300);
        for (int i = 0; i < n; ++i) s.push_back(static_cast<char>(rng() % 256));
        auto p = mxg::parseState(s);
        if (p) for (float x : *p) CHECK(std::isfinite(x));
    }
}

TEST_CASE("T-CORE-055 MIDI-to-string allocation", "[core][alloc]") {
    for (const auto& c : golden::alloc_cases) {
        const auto inst = static_cast<mxg::Instrument>(c.inst);
        const std::size_t n = mxg::strings(inst).size();
        auto r = mxg::allocateString(inst, c.note, std::span<const int>(c.busy, n));
        INFO("inst " << c.inst << " note " << c.note);
        if (c.string < 0) {
            CHECK_FALSE(r.has_value());
        } else {
            REQUIRE(r.has_value());
            CHECK(r->stringIndex == c.string);
            CHECK(r->fret == c.fret);
        }
    }
}
