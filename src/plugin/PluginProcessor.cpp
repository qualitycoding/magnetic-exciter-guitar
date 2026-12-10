// JUCE glue (D-010, D-018, D-020, D-021): parameters mirror mxg::parameterTable(); MIDI is applied at sample
// positions by splitting the block; the engine's view is published to the editor through a seqlock.
#include "PluginProcessor.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string_view>

#include "PluginEditor.h"

static_assert(JUCE_MAJOR_VERSION == 9, "the plug-in is written against JUCE 9");

namespace {
constexpr std::size_t kParamCount = static_cast<std::size_t>(mxg::ParamId::Count);

juce::AudioProcessorValueTreeState::ParameterLayout makeLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& s : mxg::parameterTable()) {
        const juce::ParameterID id{juce::String(std::string(s.key)), 1};
        const juce::String name(std::string(s.name));
        if (s.kind == mxg::ParamKind::Choice) {
            juce::StringArray choices;
            for (const auto& c : s.choices) choices.add(juce::String(std::string(c)));
            layout.add(std::make_unique<juce::AudioParameterChoice>(id, name, choices, static_cast<int>(s.def)));
        } else {
            layout.add(std::make_unique<juce::AudioParameterFloat>(
                id, name, juce::NormalisableRange<float>(s.min, s.max), s.def,
                juce::AudioParameterFloatAttributes().withLabel(juce::String(std::string(s.unit)))));
        }
    }
    return layout;
}

// Seqlock-published EngineView (D-021): the audio thread writes a fixed array of 32-bit words between two increments
// of the sequence counter; readers retry until they see the same even value before and after the copy.
constexpr std::size_t kViewWords = 6 * 3 + 2;
std::array<std::uint32_t, kViewWords> pack(const mxg::EngineView& v) {
    std::array<std::uint32_t, kViewWords> w{};
    std::size_t k = 0;
    auto putf = [&](float f) { std::memcpy(&w[k++], &f, 4); };
    for (const auto& s : v.strings) {
        w[k++] = s.sounding ? 1u : 0u;
        w[k++] = static_cast<std::uint32_t>(s.fret);
        putf(s.level);
    }
    putf(v.exciterFraction);
    w[k++] = static_cast<std::uint32_t>(v.excitedString);
    return w;
}
mxg::EngineView unpack(const std::array<std::uint32_t, kViewWords>& w) {
    mxg::EngineView v;
    std::size_t k = 0;
    auto getf = [&]() { float f; std::memcpy(&f, &w[k++], 4); return f; };
    for (auto& s : v.strings) {
        s.sounding = w[k++] != 0u;
        s.fret = static_cast<int>(w[k++]);
        s.level = getf();
    }
    v.exciterFraction = getf();
    v.excitedString = static_cast<int>(w[k++]);
    return v;
}
}  // namespace

struct MagneticExciterProcessor::Impl {
    explicit Impl(MagneticExciterProcessor& p) : apvts(p, nullptr, "mxg", makeLayout()) {
        for (const auto& s : mxg::parameterTable()) {
            const auto i = static_cast<std::size_t>(s.id);
            raw[i] = apvts.getRawParameterValue(juce::String(std::string(s.key)));
            lastPushed[i] = s.def;
        }
        for (auto& w : words) w.store(0, std::memory_order_relaxed);
    }

    void pushAll() {
        for (std::size_t i = 0; i < kParamCount; ++i) {
            lastPushed[i] = raw[i]->load();
            engine.setParam(static_cast<mxg::ParamId>(i), lastPushed[i]);
        }
    }
    // Pushes a parameter only when it differs from the last value pushed, so that CC 1 and CC 80 overrides persist.
    void pushChanged() {
        for (std::size_t i = 0; i < kParamCount; ++i) {
            const float v = raw[i]->load();
            if (std::memcmp(&v, &lastPushed[i], sizeof v) != 0) {  // bitwise: any change, including a new NaN-free value
                lastPushed[i] = v;
                engine.setParam(static_cast<mxg::ParamId>(i), v);
            }
        }
    }
    void publish() {
        const auto w = pack(engine.view());
        seq.fetch_add(1, std::memory_order_relaxed);  // odd: writing
        std::atomic_thread_fence(std::memory_order_release);  // the odd value is visible before any data word (F-004)
        for (std::size_t i = 0; i < kViewWords; ++i) words[i].store(w[i], std::memory_order_relaxed);
        seq.fetch_add(1, std::memory_order_release);  // even: stable
    }
    // Decodes a channel message straight from the host's bytes: constructing a juce::MidiMessage allocates for anything
    // longer than eight bytes (SysEx), which must never happen on the audio thread (F-005). Anything that is not a complete
    // channel message of one to three bytes is ignored.
    void handle(const juce::uint8* d, int numBytes) {
        if (d == nullptr || numBytes < 2 || numBytes > 3 || d[0] < 0x80 || d[0] >= 0xf0) return;
        const int status = d[0] & 0xf0;
        if (status == 0xc0 || status == 0xd0) return;  // program change, channel pressure: not used
        if (numBytes < 3) return;
        const int d1 = d[1] & 0x7f, d2 = d[2] & 0x7f;
        if (status == 0x90 && d2 > 0) {
            engine.noteOn(d1, static_cast<float>(d2) / 127.f);
        } else if (status == 0x80 || status == 0x90) {  // note-on with velocity 0 is a note-off
            engine.noteOff(d1);
        } else if (status == 0xe0) {
            const int wheel = d1 | (d2 << 7);
            engine.pitchBend(std::clamp((static_cast<float>(wheel) - 8192.f) / 8192.f, -1.f, 1.f));
        } else if (status == 0xb0) {
            const int cc = d1, v = d2;
            if (cc == 1) {
                engine.modWheel(static_cast<float>(v) / 127.f);
            } else if (cc == 80) {
                // the harmonic (v >= 64) or normal member of the current family, without touching the APVTS value
                const int mode = static_cast<int>(std::lround(raw[static_cast<std::size_t>(mxg::ParamId::Mode)]->load()));
                const bool rawFamily = mode >= 2;
                engine.setParam(mxg::ParamId::Mode, static_cast<float>((rawFamily ? 2 : 0) + (v >= 64 ? 1 : 0)));
            } else if (cc == 120 || cc == 123) {  // all sound off, all notes off
                engine.allNotesOff();
            }
        }
    }

    mxg::Engine engine;
    juce::AudioProcessorValueTreeState apvts;
    std::array<std::atomic<float>*, kParamCount> raw{};
    std::array<float, kParamCount> lastPushed{};
    std::atomic<std::uint32_t> seq{0};
    std::array<std::atomic<std::uint32_t>, kViewWords> words;
};

MagneticExciterProcessor::MagneticExciterProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      impl_(std::make_unique<Impl>(*this)) {}

MagneticExciterProcessor::~MagneticExciterProcessor() = default;

void MagneticExciterProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    impl_->engine.prepare(sampleRate, std::max(1, samplesPerBlock));
    setLatencySamples(impl_->engine.latencySamples());
    impl_->pushAll();
    impl_->publish();
}

void MagneticExciterProcessor::releaseResources() {}

// The host asks for silence (transport restart, plug-in reset): no string may ring on (A-001).
void MagneticExciterProcessor::reset() {
    impl_->engine.reset();
    impl_->publish();
}

// Bypassed: the engine keeps following the MIDI stream, so that a note-off sent while bypassed is not lost (A-002),
// but nothing is heard.
void MagneticExciterProcessor::processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
    processBlock(buffer, midi);
    buffer.clear();
}

bool MagneticExciterProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    const auto out = layouts.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo()) &&
           layouts.getMainInputChannelSet().isDisabled();
}

void MagneticExciterProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples(), numChannels = buffer.getNumChannels();
    if (numChannels == 0 || numSamples == 0) {
        midi.clear();
        return;
    }
    impl_->pushChanged();
    float* out = buffer.getWritePointer(0);
    int pos = 0;
    for (const auto meta : midi) {
        const int at = std::clamp(meta.samplePosition, pos, numSamples);
        if (at > pos) {
            impl_->engine.process(out + pos, at - pos);
            pos = at;
        }
        impl_->handle(meta.data, meta.numBytes);
    }
    if (pos < numSamples) impl_->engine.process(out + pos, numSamples - pos);
    for (int c = 1; c < numChannels; ++c) buffer.copyFrom(c, 0, buffer, 0, 0, numSamples);
    midi.clear();
    impl_->publish();
}

juce::AudioProcessorEditor* MagneticExciterProcessor::createEditor() { return new MagneticExciterEditor(*this); }
bool MagneticExciterProcessor::hasEditor() const { return true; }
const juce::String MagneticExciterProcessor::getName() const { return "Magnetic Exciter"; }
bool MagneticExciterProcessor::acceptsMidi() const { return true; }
bool MagneticExciterProcessor::producesMidi() const { return false; }
bool MagneticExciterProcessor::isMidiEffect() const { return false; }
double MagneticExciterProcessor::getTailLengthSeconds() const { return 1.0; }

int MagneticExciterProcessor::getNumPrograms() { return 1; }
int MagneticExciterProcessor::getCurrentProgram() { return 0; }
void MagneticExciterProcessor::setCurrentProgram(int) {}
const juce::String MagneticExciterProcessor::getProgramName(int) { return {}; }
void MagneticExciterProcessor::changeProgramName(int, const juce::String&) {}

void MagneticExciterProcessor::getStateInformation(juce::MemoryBlock& destData) {
    mxg::ParamValues v{};
    // a NaN set through the host would be saved as 'nan' and make the whole state unreadable (A-003)
    for (std::size_t i = 0; i < kParamCount; ++i)
        v[i] = mxg::sanitiseParam(static_cast<mxg::ParamId>(i), impl_->raw[i]->load());
    const std::string text = mxg::serialiseState(v);
    destData.replaceAll(text.data(), text.size());
}

void MagneticExciterProcessor::setStateInformation(const void* data, int sizeInBytes) {
    if (data == nullptr || sizeInBytes <= 0) return;
    const auto parsed = mxg::parseState(std::string_view(static_cast<const char*>(data), static_cast<std::size_t>(sizeInBytes)));
    if (!parsed) return;  // malformed state leaves every parameter unchanged (D-020)
    for (const auto& s : mxg::parameterTable()) {
        auto* prm = impl_->apvts.getParameter(juce::String(std::string(s.key)));
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(prm))
            ranged->setValueNotifyingHost(ranged->convertTo0to1((*parsed)[static_cast<std::size_t>(s.id)]));
    }
}

juce::AudioProcessorValueTreeState& MagneticExciterProcessor::parameters() { return impl_->apvts; }

mxg::EngineView MagneticExciterProcessor::latestView() const {
    std::array<std::uint32_t, kViewWords> w{};
    for (;;) {
        const auto before = impl_->seq.load(std::memory_order_acquire);
        if (before & 1u) continue;
        for (std::size_t i = 0; i < kViewWords; ++i) w[i] = impl_->words[i].load(std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_acquire);
        if (impl_->seq.load(std::memory_order_relaxed) == before) break;
    }
    return unpack(w);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new MagneticExciterProcessor(); }
