// Level measurement for tools/calibrate_levels.py (D-019). Renders every (topology, instrument, mode family, string,
// fret 0/12) case with default parameters for 4 s at 48 kHz and prints the tail RMS in dBFS, one case per line:
//   topology instrument harmonic string fret level_dB peak
// Run with the make-up table of engine.cpp set to 1.0 so the printed levels are the raw ones.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

#include "mxg/engine.h"

int main() {
    const double fs = 48000.0;
    const int total = static_cast<int>(4.0 * fs), tail = static_cast<int>(0.5 * fs);
    for (int topo = 0; topo < 4; ++topo)
        for (int inst : {0, 2})
            for (int harm = 0; harm < 2; ++harm) {
                const int n = static_cast<int>(mxg::strings(static_cast<mxg::Instrument>(inst)).size());
                for (int s = 0; s < n; ++s)
                    for (int fret : {0, 12}) {
                        mxg::Engine e;
                        e.prepare(fs, 128);
                        e.setParam(mxg::ParamId::Instrument, static_cast<float>(inst));
                        e.setParam(mxg::ParamId::Topology, static_cast<float>(topo));
                        e.setParam(mxg::ParamId::Mode, static_cast<float>(harm));
                        e.noteOnString(s, fret, 1.f);
                        std::vector<float> out(static_cast<std::size_t>(total));
                        e.process(out.data(), total);
                        double acc = 0;
                        float pk = 0.f;
                        for (int i = total - tail; i < total; ++i) acc += static_cast<double>(out[i]) * out[i];
                        for (float x : out) pk = std::max(pk, std::fabs(x));
                        std::printf("%d %d %d %d %d %.4f %.4f\n", topo, inst, harm, s, fret,
                                    20.0 * std::log10(std::max(std::sqrt(acc / tail), 1e-12)), static_cast<double>(pk));
                    }
            }
}
