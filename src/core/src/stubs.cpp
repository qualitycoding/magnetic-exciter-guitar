// STUB IMPLEMENTATIONS (planning red verification). Every function throws until the implementer replaces
// this file with the real sources listed in plan/PLAN.md (S-003..S-007). Delete this file in S-003.
#include <stdexcept>

#include "mxg/dsp.h"
#include "mxg/engine.h"

#define MXG_NI throw std::logic_error("not implemented")

namespace mxg {
double scaleLength(Instrument) { MXG_NI; }
std::span<const StringSpec> strings(Instrument) { MXG_NI; }
double tensionForTuning(const StringSpec&, double) { MXG_NI; }
std::pair<double, double> dampingFromT60(double, double, double, int) { MXG_NI; }
ModalCoeffs modalCoeffs(double, double, double, double, double, double, double, double) { MXG_NI; }
std::vector<double> modeWeights(double, double, double, std::size_t) { MXG_NI; }
void modalCoeffsInto(ModalCoeffs&, double, double, double, double, double, double, double, double) { MXG_NI; }
void modeWeightsInto(std::span<float>, double, double, double) { MXG_NI; }
void pluckAmplitudesInto(std::span<float>, double, double, double) { MXG_NI; }
void ModalString::prepare(std::size_t) { MXG_NI; }
void ModalString::configure(const ModalCoeffs&, double, double, double, double) { MXG_NI; }
std::size_t ModalString::numModes() const { MXG_NI; }
void ModalString::step(float, float, std::span<const float>) { MXG_NI; }
std::pair<float, float> ModalString::read(std::span<const float>) const { MXG_NI; }
std::span<const float> ModalString::amplitudes(int) const { MXG_NI; }
void ModalString::setAmplitudes(int, std::span<const float>) { MXG_NI; }
void ModalString::setExtraDamping(double) { MXG_NI; }
void ModalString::reset() { MXG_NI; }
std::vector<float> pluckAmplitudes(double, double, double, std::size_t) { MXG_NI; }
double novakPsi(double, double, double) { MXG_NI; }
double novakDpsi(double, double, double) { MXG_NI; }
double logCosh(double) { MXG_NI; }
float Adaa1Tanh::process(float) { MXG_NI; }
void Adaa1Tanh::reset() { MXG_NI; }
void OnePoleHP::setup(double, double) { MXG_NI; }
float OnePoleHP::process(float) { MXG_NI; }
void OnePoleHP::reset() { MXG_NI; }
void OnePoleAP::setup(double, double) { MXG_NI; }
float OnePoleAP::process(float) { MXG_NI; }
void OnePoleAP::reset() { MXG_NI; }
void BandPass::setup(double, double, double) { MXG_NI; }
float BandPass::process(float) { MXG_NI; }
void BandPass::reset() { MXG_NI; }
void RLCoil::setup(double, double, double) { MXG_NI; }
float RLCoil::process(float) { MXG_NI; }
void RLCoil::reset() { MXG_NI; }
double loopLagRad(double, double, double, double) { MXG_NI; }
double compensatedCentre(double, double, double) { MXG_NI; }
std::pair<int, float> choosePartial(bool, std::span<const double>, std::span<const double>) { MXG_NI; }
Analog3 pickupNetwork(double, double, double, double, double, double) { MXG_NI; }
Digital3 bilinear3(const Analog3&, double) { MXG_NI; }
void Iir3::setup(const Digital3&) { MXG_NI; }
float Iir3::process(float) { MXG_NI; }
void Iir3::reset() { MXG_NI; }
float HalfBandDecimator::process(float, float) { MXG_NI; }
void HalfBandDecimator::reset() { MXG_NI; }
const std::array<double, HalfBandDecimator::kTaps>& HalfBandDecimator::taps() { MXG_NI; }

std::span<const ParamSpec> parameterTable() { MXG_NI; }
const ParamSpec& paramSpec(ParamId) { MXG_NI; }
float sanitiseParam(ParamId, float) { MXG_NI; }
double driveGain(float) { MXG_NI; }
double positionFraction(float) { MXG_NI; }
ParamValues defaultParams() { MXG_NI; }
std::string serialiseState(const ParamValues&) { MXG_NI; }
std::optional<ParamValues> parseState(std::string_view) { MXG_NI; }
std::optional<StringFret> allocateString(Instrument, int, std::span<const int>) { MXG_NI; }

struct Engine::Impl {};
Engine::Engine() : impl_(nullptr) {}
Engine::~Engine() = default;
void Engine::prepare(double, int) { MXG_NI; }
double Engine::internalRate() const { MXG_NI; }
int Engine::latencySamples() const { MXG_NI; }
void Engine::setParam(ParamId, float) { MXG_NI; }
void Engine::noteOn(int, float) { MXG_NI; }
void Engine::noteOff(int) { MXG_NI; }
void Engine::noteOnString(int, int, float) { MXG_NI; }
void Engine::pitchBend(float) { MXG_NI; }
void Engine::modWheel(float) { MXG_NI; }
void Engine::allNotesOff() { MXG_NI; }
void Engine::process(float*, int) { MXG_NI; }
EngineView Engine::view() const { MXG_NI; }
void Engine::reset() { MXG_NI; }
}  // namespace mxg
