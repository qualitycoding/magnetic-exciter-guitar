// mxg_render <events> <out.wav>: renders an event file (D-031) headlessly at 48 kHz, mono, 128-sample blocks, to a
// RIFF WAVE float32 file with a hand-written header. Deterministic: the engine's noise generator is seeded in prepare().
//   Event file: one event per line, "<time_s> <type> <args...>"; '#' starts a comment.
//   types: param <key> <value> | on <midi> <velocity> | string <index> <fret> <velocity> | off <midi> | bend <-1..1>
//          | wheel <0..1> | end
// Exit codes: 0 ok, 1 I/O error, 2 malformed or unknown event.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "mxg/engine.h"

namespace {
struct Event {
    double time = 0.0;
    std::size_t order = 0;
    std::string type;
    std::vector<std::string> args;
};

bool toDouble(const std::string& s, double& v) {
    char* end = nullptr;
    v = std::strtod(s.c_str(), &end);
    return end != s.c_str() && *end == '\0' && std::isfinite(v);
}

// Limits that keep every conversion defined and the memory use bounded (F-006): a render is at most ten minutes long
// (28.8 million samples, 115 MB as floats), and numeric arguments stay within +-1e6.
constexpr double kMaxSeconds = 600.0;
constexpr double kMaxArgument = 1.0e6;

int fail(const std::string& msg, int code) {
    std::fprintf(stderr, "mxg_render: %s\n", msg.c_str());
    return code;
}

void put32(std::vector<unsigned char>& b, std::uint32_t v) {
    for (int i = 0; i < 4; ++i) b.push_back(static_cast<unsigned char>((v >> (8 * i)) & 0xffu));
}
void put16(std::vector<unsigned char>& b, std::uint16_t v) {
    b.push_back(static_cast<unsigned char>(v & 0xffu));
    b.push_back(static_cast<unsigned char>(v >> 8));
}
}  // namespace

int main(int argc, char** argv) {
    if (argc != 3) return fail("usage: mxg_render <events> <out.wav>", 2);
    std::ifstream in(argv[1]);
    if (!in) return fail(std::string("cannot read ") + argv[1], 1);

    std::vector<Event> events;
    std::string line;
    int lineNo = 0;
    double endTime = -1.0;
    while (std::getline(in, line)) {
        ++lineNo;
        if (const auto h = line.find('#'); h != std::string::npos) line.erase(h);
        std::istringstream ss(line);
        Event e;
        std::string t;
        if (!(ss >> t)) continue;
        if (!toDouble(t, e.time) || e.time < 0.0 || e.time > kMaxSeconds)
            return fail("line " + std::to_string(lineNo) + ": bad time (0.." + std::to_string(static_cast<int>(kMaxSeconds)) + " s)", 2);
        if (!(ss >> e.type)) return fail("line " + std::to_string(lineNo) + ": missing event type", 2);
        for (std::string a; ss >> a;) e.args.push_back(a);
        const std::size_t want = e.type == "param" ? 2 : e.type == "on" ? 2 : e.type == "string" ? 3 : e.type == "off" ? 1
                                : e.type == "bend" ? 1 : e.type == "wheel" ? 1 : e.type == "end" ? 0 : 99;
        if (want == 99) return fail("line " + std::to_string(lineNo) + ": unknown event type '" + e.type + "'", 2);
        if (e.args.size() != want) return fail("line " + std::to_string(lineNo) + ": wrong argument count", 2);
        e.order = events.size();
        if (e.type == "end") endTime = e.time;
        events.push_back(e);
    }
    std::stable_sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.time < b.time; });
    if (endTime < 0.0) endTime = std::min((events.empty() ? 0.0 : events.back().time) + 2.0, kMaxSeconds);

    const double fs = 48000.0;
    const int block = 128;
    mxg::Engine engine;
    engine.prepare(fs, block);
    const std::size_t total = static_cast<std::size_t>(std::llround(endTime * fs));
    std::vector<float> out(total, 0.f);

    auto apply = [&](const Event& e, int lineHint) -> int {
        auto num = [&](std::size_t i, double& v) { return toDouble(e.args[i], v); };
        double a = 0, b = 0, c = 0;
        if (e.type == "param") {
            if (!num(1, a)) return fail("bad parameter value '" + e.args[1] + "'", 2);
            bool found = false;
            for (const auto& s : mxg::parameterTable())
                if (s.key == e.args[0]) { engine.setParam(s.id, static_cast<float>(a)); found = true; break; }
            if (!found) return fail("unknown parameter key '" + e.args[0] + "'", 2);
        } else if (e.type == "on") {
            if (!num(0, a) || !num(1, b)) return fail("bad 'on' arguments", 2);
            engine.noteOn(static_cast<int>(a), static_cast<float>(b));
        } else if (e.type == "string") {
            if (!num(0, a) || !num(1, b) || !num(2, c)) return fail("bad 'string' arguments", 2);
            engine.noteOnString(static_cast<int>(a), static_cast<int>(b), static_cast<float>(c));
        } else if (e.type == "off") {
            if (!num(0, a)) return fail("bad 'off' argument", 2);
            engine.noteOff(static_cast<int>(a));
        } else if (e.type == "bend") {
            if (!num(0, a)) return fail("bad 'bend' argument", 2);
            engine.pitchBend(static_cast<float>(a));
        } else if (e.type == "wheel") {
            if (!num(0, a)) return fail("bad 'wheel' argument", 2);
            engine.modWheel(static_cast<float>(a));
        }
        (void)lineHint;
        return 0;
    };

    // Validate every event before rendering so that malformed input never produces a partial file.
    {
        mxg::Engine probe;
        probe.prepare(fs, block);
        for (const auto& e : events) {
            if (e.type == "param") {
                double v;
                bool found = false;
                for (const auto& s : mxg::parameterTable()) found = found || s.key == e.args[0];
                if (!found) return fail("unknown parameter key '" + e.args[0] + "'", 2);
                if (!toDouble(e.args[1], v) || std::fabs(v) > kMaxArgument)
                    return fail("bad parameter value '" + e.args[1] + "'", 2);
            } else if (e.type != "end") {
                double v;
                for (const auto& a : e.args)
                    if (!toDouble(a, v) || std::fabs(v) > kMaxArgument)
                        return fail("bad numeric argument '" + a + "' in '" + e.type + "'", 2);
            }
        }
    }

    std::size_t pos = 0, next = 0;
    while (pos < total) {
        // apply every event whose sample position has been reached
        while (next < events.size() &&
               static_cast<std::size_t>(std::llround(events[next].time * fs)) <= pos) {
            if (const int rc = apply(events[next], 0)) return rc;
            ++next;
        }
        std::size_t n = std::min<std::size_t>(block, total - pos);
        if (next < events.size()) {
            const auto at = static_cast<std::size_t>(std::llround(events[next].time * fs));
            if (at > pos) n = std::min(n, at - pos);
        }
        engine.process(out.data() + pos, static_cast<int>(n));
        pos += n;
    }

    std::vector<unsigned char> wav;
    wav.reserve(44 + total * 4);
    const std::uint32_t dataBytes = static_cast<std::uint32_t>(total * 4);
    wav.insert(wav.end(), {'R', 'I', 'F', 'F'});
    put32(wav, 36 + dataBytes);
    wav.insert(wav.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
    put32(wav, 16);
    put16(wav, 3);  // IEEE float
    put16(wav, 1);
    put32(wav, 48000);
    put32(wav, 48000 * 4);
    put16(wav, 4);
    put16(wav, 32);
    wav.insert(wav.end(), {'d', 'a', 't', 'a'});
    put32(wav, dataBytes);
    for (float x : out) {
        std::uint32_t u;
        static_assert(sizeof(u) == sizeof(x));
        std::memcpy(&u, &x, sizeof u);
        put32(wav, u);
    }
    std::ofstream f(argv[2], std::ios::binary);
    if (!f) return fail(std::string("cannot write ") + argv[2], 1);
    f.write(reinterpret_cast<const char*>(wav.data()), static_cast<std::streamsize>(wav.size()));
    return f ? 0 : 1;
}
