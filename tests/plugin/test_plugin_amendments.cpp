// FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256)
// Added by amendment D-050 (adopts T-PLUG-007..009 and T-PLUG-011 from TEST_PROPOSALS.md and the S-ADVERSARIAL review).
// Enforces: D-019 "never let a numerical failure reach the host"; D-021 "a string is released by note-off; no
// allocation after prepare()"; D-020 "plug-in state is the mxg state text"; A-001 (reset), A-002 (bypass), A-003
// (non-finite parameter in the saved state). Each expectation comes from the JUCE AudioProcessor contract:
// reset() "clears any delay lines and resets the processor's state", processBlockBypassed() must keep the processor's
// state consistent with the MIDI it is given, and getStateInformation() must return something the host can restore.
#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdlib>
#include <limits>
#include <new>
#include <string>

#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "mxg/engine.h"

namespace {
struct JuceScope { juce::ScopedJuceInitialiser_GUI init; };

// Allocation counter for the audio thread: counts calls made by the current thread while g_watch is set (as T-RT-000).
thread_local bool g_watch = false;
thread_local long g_count = 0;
}  // namespace

void* operator new(std::size_t n) {
    if (g_watch) ++g_count;
    if (void* p = std::malloc(n ? n : 1)) return p;
    throw std::bad_alloc();
}
void* operator new[](std::size_t n) { return operator new(n); }
void* operator new(std::size_t n, const std::nothrow_t&) noexcept {
    if (g_watch) ++g_count;
    return std::malloc(n ? n : 1);
}
void* operator new[](std::size_t n, const std::nothrow_t& t) noexcept { return operator new(n, t); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }

namespace {
void setChoice(MagneticExciterProcessor& p, const char* key, int index) {
    auto* r = dynamic_cast<juce::RangedAudioParameter*>(p.parameters().getParameter(key));
    REQUIRE(r != nullptr);
    r->setValueNotifyingHost(r->convertTo0to1(static_cast<float>(index)));
}

bool anySounding(const MagneticExciterProcessor& p) {
    for (const auto& s : p.latestView().strings)
        if (s.sounding) return true;
    return false;
}

void prepare(MagneticExciterProcessor& p, int block = 512) {
    p.setPlayConfigDetails(0, 2, 48000.0, block);
    p.prepareToPlay(48000.0, block);
}
}  // namespace

TEST_CASE("T-PLUG-007 the processor survives malformed MIDI without allocating", "[plugin][midi][robustness]") {
    JuceScope js;
    MagneticExciterProcessor p;
    prepare(p);
    juce::AudioBuffer<float> buf(2, 512);
    setChoice(p, "topology", 2);  // Polyphonic: a held string keeps sounding, so 'held' is visible in view()

    // (a) a 40-byte SysEx and (b) a 1-byte 0x90 (a status byte without data) change nothing and do not allocate
    {
        juce::MidiBuffer midi;
        midi.addEvent(juce::MidiMessage::noteOn(1, 45, 1.0f), 0);
        buf.clear();
        p.processBlock(buf, midi);  // warm-up block, outside the counted region
    }
    const juce::uint8 sysex[40] = {0xF0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
                                   20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 0xF7};
    const juce::uint8 lone = 0x90;
    for (int variant = 0; variant < 2; ++variant) {
        juce::MidiBuffer midi;
        if (variant == 0) midi.addEvent(juce::MidiMessage(sysex, 40), 5);
        else midi.addEvent(&lone, 1, 5);
        buf.clear();
        g_count = 0;
        g_watch = true;
        p.processBlock(buf, midi);
        g_watch = false;
        INFO("variant " << (variant == 0 ? "40-byte SysEx" : "1-byte 0x90"));
        CHECK(g_count == 0);
        for (int i = 0; i < 512; ++i) REQUIRE(std::isfinite(buf.getSample(0, i)));
        CHECK(anySounding(p));  // the held note is untouched
    }

    // (c) CC 120 (all sound off) releases the held string
    {
        juce::MidiBuffer midi;
        midi.addEvent(juce::MidiMessage::controllerEvent(1, 120, 0), 0);
        buf.clear();
        p.processBlock(buf, midi);
        juce::MidiBuffer none;
        p.processBlock(buf, none);
        CHECK_FALSE(anySounding(p));
    }
    // (d) CC 123 (all notes off) releases a newly held string
    {
        juce::MidiBuffer midi;
        midi.addEvent(juce::MidiMessage::noteOn(1, 50, 1.0f), 0);
        buf.clear();
        p.processBlock(buf, midi);
        REQUIRE(anySounding(p));
        juce::MidiBuffer panic;
        panic.addEvent(juce::MidiMessage::controllerEvent(1, 123, 0), 0);
        p.processBlock(buf, panic);
        juce::MidiBuffer none;
        p.processBlock(buf, none);
        CHECK_FALSE(anySounding(p));
    }
}

TEST_CASE("T-PLUG-008 reset() stops ringing strings", "[plugin][audio][robustness]") {
    JuceScope js;
    MagneticExciterProcessor p;
    prepare(p);
    setChoice(p, "topology", 2);
    juce::AudioBuffer<float> buf(2, 512);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 45, 1.0f), 0);
    for (int b = 0; b < 100; ++b) {
        buf.clear();
        p.processBlock(buf, midi);
        midi.clear();
    }
    REQUIRE(buf.getMagnitude(0, 0, 512) > 1e-3f);  // precondition: it is ringing
    p.reset();
    buf.clear();
    p.processBlock(buf, midi);
    CHECK(buf.getMagnitude(0, 0, 512) < 1e-4f);
    CHECK_FALSE(anySounding(p));
}

TEST_CASE("T-PLUG-009 a note-off sent while bypassed is not lost", "[plugin][audio][robustness]") {
    JuceScope js;
    MagneticExciterProcessor p;
    prepare(p);
    setChoice(p, "topology", 2);
    juce::AudioBuffer<float> buf(2, 512);
    juce::MidiBuffer on, off, none;
    on.addEvent(juce::MidiMessage::noteOn(1, 45, 1.0f), 0);
    off.addEvent(juce::MidiMessage::noteOff(1, 45), 0);
    for (int b = 0; b < 100; ++b) {
        buf.clear();
        p.processBlock(buf, b == 0 ? on : none);
    }
    REQUIRE(buf.getMagnitude(0, 0, 512) > 1e-3f);
    p.processBlockBypassed(buf, off);
    for (int b = 0; b < 400; ++b) {
        buf.clear();
        p.processBlock(buf, none);
    }
    CHECK(buf.getMagnitude(0, 0, 512) < 1e-4f);
    CHECK_FALSE(anySounding(p));
}

TEST_CASE("T-PLUG-011 a non-finite parameter does not lose the saved state", "[plugin][state][robustness]") {
    JuceScope js;
    MagneticExciterProcessor a, b;
    auto set = [&](const char* key, float v) {
        auto* r = dynamic_cast<juce::RangedAudioParameter*>(a.parameters().getParameter(key));
        REQUIRE(r != nullptr);
        r->setValueNotifyingHost(r->convertTo0to1(v));
    };
    set("sustain", 20.f);
    set("tone", 0.3f);
    // a host (or a buggy automation lane) can leave a NaN in the parameter's raw value
    a.parameters().getRawParameterValue("drive")->store(std::numeric_limits<float>::quiet_NaN());
    a.parameters().getRawParameterValue("volume")->store(std::numeric_limits<float>::infinity());

    juce::MemoryBlock blob;
    a.getStateInformation(blob);
    const std::string text(static_cast<const char*>(blob.getData()), blob.getSize());
    CHECK(text.find("nan") == std::string::npos);
    CHECK(text.find("inf") == std::string::npos);

    b.setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
    CHECK(std::fabs(b.parameters().getRawParameterValue("sustain")->load() - 20.f) < 1e-3f);
    CHECK(std::fabs(b.parameters().getRawParameterValue("tone")->load() - 0.3f) < 1e-3f);
    for (const auto& s : mxg::parameterTable()) {
        const float x = b.parameters().getRawParameterValue(juce::String(std::string(s.key)))->load();
        INFO("key " << std::string(s.key));
        CHECK(std::isfinite(x));
        CHECK(x >= s.min);
        CHECK(x <= s.max);
    }
}
