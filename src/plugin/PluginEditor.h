// Editor (A-011, D-020): grouped controls generated from mxg::parameterTable() plus a fretboard strip.
#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class MagneticExciterProcessor;

class MagneticExciterEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit MagneticExciterEditor(MagneticExciterProcessor&);
    ~MagneticExciterEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
    // Number of parameter controls created (one per mxg::parameterTable() row).
    int controlCount() const;

private:
    void timerCallback() override;
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
