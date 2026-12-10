// JUCE glue for the mxg engine (D-010, D-020, D-021). The processor owns an mxg::Engine and mirrors
// mxg::parameterTable() into an AudioProcessorValueTreeState; it holds no DSP of its own.
#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

#include <atomic>

#include "mxg/engine.h"

class MagneticExciterProcessor : public juce::AudioProcessor {
public:
    MagneticExciterProcessor();
    ~MagneticExciterProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void reset() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlockBypassed(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int) override;
    const juce::String getProgramName(int) override;
    void changeProgramName(int, const juce::String&) override;

    // State is mxg::serialiseState text (D-020).
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& parameters();
    // Snapshot for the editor, written at the end of each block (lock-free, D-021).
    mxg::EngineView latestView() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MagneticExciterProcessor)
};
