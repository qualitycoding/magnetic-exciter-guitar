// FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256)
// Enforces: D-021 "Engine::process, setParam, noteOn/noteOff/noteOnString, pitchBend, modWheel and view() do not
// allocate after prepare()". Method: knowledge item subject:sanitizers-ci — replace global operator new/delete
// with versions that count calls made by the current thread while a flag is set; a self-test shows that a
// deliberate allocation is counted (the check can fail).
#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <cstdlib>
#include <new>
#include <vector>

#include "mxg/engine.h"

namespace {
thread_local bool g_watch = false;
thread_local long g_count = 0;
}  // namespace

void* operator new(std::size_t n) {
    if (g_watch) ++g_count;
    if (void* p = std::malloc(n ? n : 1)) return p;
    throw std::bad_alloc();
}
void* operator new[](std::size_t n) { return operator new(n); }
// The nothrow forms are replaced too: libstdc++ (std::stable_sort via get_temporary_buffer, as used by Catch2) calls
// them, and under AddressSanitizer an unreplaced nothrow new paired with the free() below is an alloc-dealloc-mismatch
// (owner-authorised amendment 2026-12-09, TEST_CHALLENGE.md).
void* operator new(std::size_t n, const std::nothrow_t&) noexcept {
    if (g_watch) ++g_count;
    return std::malloc(n ? n : 1);
}
void* operator new[](std::size_t n, const std::nothrow_t& t) noexcept { return operator new(n, t); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }

TEST_CASE("T-RT-000 the allocation counter detects an allocation", "[rt]") {
    g_count = 0;
    g_watch = true;
    auto* v = new std::vector<int>(100);
    g_watch = false;
    delete v;
    CHECK(g_count >= 1);
}

TEST_CASE("T-RT-001 no allocation on the audio path after prepare", "[rt]") {
    for (int topo = 0; topo < 4; ++topo)
        for (int inst = 0; inst < 3; ++inst) {
            mxg::Engine e;
            e.prepare(48000.0, 512);
            std::vector<float> buf(512);
            g_count = 0;
            g_watch = true;
            e.setParam(mxg::ParamId::Topology, static_cast<float>(topo));
            e.setParam(mxg::ParamId::Instrument, static_cast<float>(inst));
            e.setParam(mxg::ParamId::PluckAmount, 0.5f);
            for (int b = 0; b < 200; ++b) {
                if (b % 20 == 0) e.noteOn(40 + b / 10, 0.8f);
                if (b % 30 == 0) e.noteOff(40 + b / 15);
                if (b == 50) e.noteOnString(0, 3, 1.f);
                if (b % 7 == 0) e.pitchBend((b % 3) - 1.f);
                if (b % 11 == 0) e.modWheel((b % 5) / 4.f);
                if (b == 120) e.setParam(mxg::ParamId::Mode, 1.f);
                if (b == 150) e.setParam(mxg::ParamId::Tone, 0.2f);
                e.process(buf.data(), 512);
                (void)e.view();
            }
            e.allNotesOff();
            g_watch = false;
            INFO("topology " << topo << " instrument " << inst);
            CHECK(g_count == 0);
        }
}
