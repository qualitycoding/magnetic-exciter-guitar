// FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256)
// Enforces: D-020 "APVTS parameters mirror mxg::parameterTable() (IDs = keys, ranges, defaults)"; D-020 "plug-in
// state is the mxg state text; malformed state leaves parameters unchanged"; D-010 "processBlock renders the
// engine and reports its latency"; A-011 "the editor creates one control per parameter". The editor case needs a
// display; on Linux CI it runs under xvfb-run (plan/ENVIRONMENT.md).
#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <random>

#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "mxg/engine.h"

namespace {
struct JuceScope { juce::ScopedJuceInitialiser_GUI init; };
}  // namespace

TEST_CASE("T-PLUG-001 parameters mirror the core table", "[plugin]") {
    JuceScope js;
    MagneticExciterProcessor p;
    auto& apvts = p.parameters();
    for (const auto& s : mxg::parameterTable()) {
        auto* prm = apvts.getParameter(juce::String(std::string(s.key)));
        INFO("key " << std::string(s.key));
        REQUIRE(prm != nullptr);
        auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(prm);
        REQUIRE(ranged != nullptr);
        const auto& r = ranged->getNormalisableRange();
        CHECK(r.start == s.min);
        CHECK(r.end == s.max);
        CHECK(std::fabs(ranged->convertFrom0to1(ranged->getDefaultValue()) - s.def) <= 1e-6f * std::max(1.f, std::fabs(s.def)));
    }
    CHECK(p.getParameters().size() == static_cast<int>(mxg::parameterTable().size()));
}

TEST_CASE("T-PLUG-002 state round trip and malformed state", "[plugin][state]") {
    JuceScope js;
    MagneticExciterProcessor a, b;
    std::mt19937 rng(11);
    for (auto* prm : a.getParameters()) prm->setValueNotifyingHost(std::uniform_real_distribution<float>(0.f, 1.f)(rng));
    juce::MemoryBlock blob;
    a.getStateInformation(blob);
    b.setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
    for (int i = 0; i < a.getParameters().size(); ++i)
        CHECK(std::fabs(a.getParameters()[i]->getValue() - b.getParameters()[i]->getValue()) < 1e-6f);
    // malformed blobs leave every parameter unchanged and do not throw
    std::vector<float> before;
    for (auto* prm : b.getParameters()) before.push_back(prm->getValue());
    const char junk[] = "mxg-state 9\nnonsense";
    b.setStateInformation(junk, sizeof(junk));
    b.setStateInformation(nullptr, 0);
    std::vector<char> big(1 << 20, 'x');
    b.setStateInformation(big.data(), static_cast<int>(big.size()));
    for (int i = 0; i < b.getParameters().size(); ++i) CHECK(b.getParameters()[i]->getValue() == before[i]);
}

TEST_CASE("T-PLUG-003 processBlock renders a note and reports latency", "[plugin][audio]") {
    JuceScope js;
    MagneticExciterProcessor p;
    p.setPlayConfigDetails(0, 2, 48000.0, 512);
    p.prepareToPlay(48000.0, 512);
    CHECK(p.getLatencySamples() == 16);
    juce::AudioBuffer<float> buf(2, 512);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 55, 1.0f), 0);
    double energy = 0;
    for (int b = 0; b < 200; ++b) {  // about 2.1 s
        buf.clear();
        p.processBlock(buf, midi);
        midi.clear();
        for (int c = 0; c < 2; ++c)
            for (int i = 0; i < 512; ++i) {
                const float x = buf.getSample(c, i);
                REQUIRE(std::isfinite(x));
                REQUIRE(std::fabs(x) <= 1.0f);
                energy += double(x) * x;
            }
    }
    CHECK(energy > 1e-3);
    // both channels carry the same mono signal (D-010)
    for (int i = 0; i < 512; ++i) CHECK(buf.getSample(0, i) == buf.getSample(1, i));
}

TEST_CASE("T-PLUG-004 the editor creates one control per parameter", "[plugin][editor]") {
    JuceScope js;
    MagneticExciterProcessor p;
    std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditor());
    REQUIRE(ed != nullptr);
    auto* mine = dynamic_cast<MagneticExciterEditor*>(ed.get());
    REQUIRE(mine != nullptr);
    CHECK(mine->controlCount() == static_cast<int>(mxg::parameterTable().size()));
}
