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

TEST_CASE("T-PLUG-005 oversized and tiny host buffers", "[plugin][audio]") {
    JuceScope js;
    MagneticExciterProcessor p;
    p.setPlayConfigDetails(0, 2, 48000.0, 64);
    p.prepareToPlay(48000.0, 64);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 55, 1.0f), 0);
    for (int n : {4096, 1, 777, 64, 8192}) {
        juce::AudioBuffer<float> buf(2, n);
        buf.clear();
        p.processBlock(buf, midi);
        midi.clear();
        for (int c = 0; c < 2; ++c)
            for (int i = 0; i < n; ++i) REQUIRE(std::isfinite(buf.getSample(c, i)));
    }
}

TEST_CASE("T-PLUG-006 MIDI handling", "[plugin][midi]") {
    JuceScope js;
    {   // sample-accurate note start: exact silence before the event; sound within the block after it. The linear-phase
        // decimator (D-012) is symmetric about its 16-sample latency, so output may begin at the event itself
        // (pre-mortem R-033); the peak follows the latency.
        MagneticExciterProcessor p;
        p.setPlayConfigDetails(0, 2, 48000.0, 512);
        p.prepareToPlay(48000.0, 512);
        p.parameters().getParameter("pluck")->setValueNotifyingHost(1.0f);
        juce::AudioBuffer<float> buf(2, 512);
        buf.clear();
        juce::MidiBuffer midi;
        midi.addEvent(juce::MidiMessage::noteOn(1, 55, 1.0f), 300);
        p.processBlock(buf, midi);
        const int lat = p.getLatencySamples();
        CHECK(lat == 16);
        for (int i = 0; i < 300; ++i) CHECK(buf.getSample(0, i) == 0.f);
        bool any = false;
        for (int i = 300 + lat; i < 512; ++i) any = any || buf.getSample(0, i) != 0.f;
        CHECK(any);
    }
    {   // CC1 sets the exciter position and persists across blocks while Position is unchanged; CC123 stops notes
        MagneticExciterProcessor p;
        p.setPlayConfigDetails(0, 2, 48000.0, 256);
        p.prepareToPlay(48000.0, 256);
        juce::AudioBuffer<float> buf(2, 256);
        juce::MidiBuffer midi;
        midi.addEvent(juce::MidiMessage::noteOn(1, 45, 1.0f), 0);
        midi.addEvent(juce::MidiMessage::controllerEvent(1, 1, 127), 10);
        p.processBlock(buf, midi);
        midi.clear();
        for (int b = 0; b < 20; ++b) p.processBlock(buf, midi);
        CHECK(std::fabs(p.latestView().exciterFraction - 0.45f) < 1e-4f);
        midi.addEvent(juce::MidiMessage::controllerEvent(1, 123, 0), 0);
        p.processBlock(buf, midi);
        midi.clear();
        p.processBlock(buf, midi);
        bool sounding = false;
        for (const auto& v : p.latestView().strings) sounding = sounding || v.sounding;
        CHECK_FALSE(sounding);
    }
    {   // pitch wheel: full up with the default 2-semitone range raises the sustained pitch by 200 +/- 10 cents
        MagneticExciterProcessor p;
        p.setPlayConfigDetails(0, 2, 48000.0, 512);
        p.prepareToPlay(48000.0, 512);
        auto run = [&](int wheel) {
            juce::AudioBuffer<float> buf(2, 512);
            juce::MidiBuffer midi;
            std::vector<float> out;
            midi.addEvent(juce::MidiMessage::pitchWheel(1, wheel), 0);
            midi.addEvent(juce::MidiMessage::noteOn(1, 55, 1.0f), 0);
            for (int b = 0; b < 230; ++b) {
                buf.clear();
                p.processBlock(buf, midi);
                midi.clear();
                for (int i = 0; i < 512; ++i) out.push_back(buf.getSample(0, i));
            }
            midi.addEvent(juce::MidiMessage::noteOff(1, 55), 0);
            p.processBlock(buf, midi);
            return out;
        };
        auto zeroCrossFreq = [](const std::vector<float>& x) {
            const std::size_t a = x.size() - 24000;
            int n = 0; double first = -1, last = 0;
            for (std::size_t i = a + 1; i < x.size(); ++i)
                if (x[i - 1] < 0 && x[i] >= 0) { const double t = (i - 1) + (-x[i - 1]) / (x[i] - x[i - 1]); if (first < 0) first = t; last = t; ++n; }
            return (n - 1) / ((last - first) / 48000.0);
        };
        const double f0 = zeroCrossFreq(run(8192)), f1 = zeroCrossFreq(run(16383));
        CHECK(std::fabs(1200 * std::log2(f1 / f0) - 200.0) < 10.0);
        // CC 80 >= 64 selects Harmonic without changing the Mode parameter (D-018): G3 open on the EBow locks to
        // partial 2 (spike 03 case ebow/guitar6/3/0/harmonic), an octave above the Normal pitch
        MagneticExciterProcessor h;
        h.setPlayConfigDetails(0, 2, 48000.0, 512);
        h.prepareToPlay(48000.0, 512);
        juce::AudioBuffer<float> hb(2, 512);
        juce::MidiBuffer hm;
        std::vector<float> hout;
        hm.addEvent(juce::MidiMessage::controllerEvent(1, 80, 127), 0);
        hm.addEvent(juce::MidiMessage::noteOn(1, 55, 1.0f), 0);
        for (int b = 0; b < 230; ++b) {
            hb.clear();
            h.processBlock(hb, hm);
            hm.clear();
            for (int i = 0; i < 512; ++i) hout.push_back(hb.getSample(0, i));
        }
        CHECK(h.parameters().getRawParameterValue("mode")->load() == 0.f);
        CHECK(std::fabs(1200 * std::log2(zeroCrossFreq(hout) / f0) - 1200.0) < 20.0);
    }
}
