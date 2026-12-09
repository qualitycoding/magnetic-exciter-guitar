// STUB (planning red verification). The implementer replaces this file in S-010.
#include "PluginEditor.h"
#include "PluginProcessor.h"

#include <stdexcept>

struct MagneticExciterEditor::Impl {};
MagneticExciterEditor::MagneticExciterEditor(MagneticExciterProcessor& p) : AudioProcessorEditor(p) {
    throw std::logic_error("not implemented");
}
MagneticExciterEditor::~MagneticExciterEditor() = default;
void MagneticExciterEditor::paint(juce::Graphics&) {}
void MagneticExciterEditor::resized() {}
int MagneticExciterEditor::controlCount() const { throw std::logic_error("not implemented"); }
void MagneticExciterEditor::timerCallback() {}
