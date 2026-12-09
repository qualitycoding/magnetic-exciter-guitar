// FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256)
// T-PERF-001 (A-009, D-012): six guitar strings sustaining (Polyphonic topology, Normal, default drive) at a host
// rate of 48 kHz (internal 96 kHz), 128-sample blocks, must use at most 25 % of one core on the CI runner class
// named in plan/ENVIRONMENT.md (ubuntu-24.04 x64). Usage: mxg_perf [max_fraction] ; prints
// "realtime_fraction=<x>" and exits 1 when x > max_fraction (default 0.25). Spike 04 measured the string core
// alone at 0.12-0.19 under load; this harness runs the whole engine (lesson L-20261101T041800Z: a harness must
// exercise what it reports).
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "mxg/engine.h"

int main(int argc, char** argv) {
    const double maxFrac = argc > 1 ? std::atof(argv[1]) : 0.25;
    const double fs = 48000.0;
    const int block = 128;
    mxg::Engine e;
    e.prepare(fs, block);
    e.setParam(mxg::ParamId::Instrument, 0.f);
    e.setParam(mxg::ParamId::Topology, 2.f);
    e.setParam(mxg::ParamId::PluckAmount, 1.f);
    for (int s = 0; s < 6; ++s) e.noteOnString(s, 3, 1.f);
    std::vector<float> buf(block);
    // warm-up 2 s so every loop has bloomed, then measure 10 s of audio
    for (int i = 0; i < static_cast<int>(2 * fs / block); ++i) e.process(buf.data(), block);
    const int blocks = static_cast<int>(10 * fs / block);
    volatile float sink = 0.f;
    const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < blocks; ++i) { e.process(buf.data(), block); sink = sink + buf[0]; }
    const double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    const double frac = el / (blocks * block / fs);
    int sounding = 0;
    for (const auto& v : e.view().strings) sounding += v.sounding ? 1 : 0;
    std::printf("realtime_fraction=%.4f max=%.4f sounding=%d\n", frac, maxFrac, sounding);
    if (sounding != 6) { std::printf("FAIL: expected 6 sounding strings\n"); return 1; }
    return frac <= maxFrac ? 0 : 1;
}
