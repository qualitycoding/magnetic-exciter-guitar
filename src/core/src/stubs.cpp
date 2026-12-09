// STUB IMPLEMENTATIONS (planning red verification). Every function throws until the implementer replaces
// this file with the real sources listed in plan/PLAN.md (S-003..S-007). Engine stubs remain until S-006; this file is deleted there.
#include <stdexcept>

#include "mxg/dsp.h"
#include "mxg/engine.h"

#define MXG_NI throw std::logic_error("not implemented")

namespace mxg {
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
