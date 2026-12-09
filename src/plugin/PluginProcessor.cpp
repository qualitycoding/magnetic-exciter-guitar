// STUB (planning red verification). The implementer replaces this file in S-009.
#include "PluginProcessor.h"
#include "PluginEditor.h"

#include <stdexcept>

#define MXG_NI throw std::logic_error("not implemented")

struct MagneticExciterProcessor::Impl {};
MagneticExciterProcessor::MagneticExciterProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)) {}
MagneticExciterProcessor::~MagneticExciterProcessor() = default;
void MagneticExciterProcessor::prepareToPlay(double, int) { MXG_NI; }
void MagneticExciterProcessor::releaseResources() {}
bool MagneticExciterProcessor::isBusesLayoutSupported(const BusesLayout&) const { MXG_NI; }
void MagneticExciterProcessor::processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) { MXG_NI; }
juce::AudioProcessorEditor* MagneticExciterProcessor::createEditor() { MXG_NI; }
bool MagneticExciterProcessor::hasEditor() const { return true; }
const juce::String MagneticExciterProcessor::getName() const { return "Magnetic Exciter"; }
bool MagneticExciterProcessor::acceptsMidi() const { return true; }
bool MagneticExciterProcessor::producesMidi() const { return false; }
bool MagneticExciterProcessor::isMidiEffect() const { return false; }
double MagneticExciterProcessor::getTailLengthSeconds() const { MXG_NI; }
int MagneticExciterProcessor::getNumPrograms() { return 1; }
int MagneticExciterProcessor::getCurrentProgram() { return 0; }
void MagneticExciterProcessor::setCurrentProgram(int) {}
const juce::String MagneticExciterProcessor::getProgramName(int) { return {}; }
void MagneticExciterProcessor::changeProgramName(int, const juce::String&) {}
void MagneticExciterProcessor::getStateInformation(juce::MemoryBlock&) { MXG_NI; }
void MagneticExciterProcessor::setStateInformation(const void*, int) { MXG_NI; }
juce::AudioProcessorValueTreeState& MagneticExciterProcessor::parameters() { MXG_NI; }
mxg::EngineView MagneticExciterProcessor::latestView() const { MXG_NI; }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new MagneticExciterProcessor(); }
