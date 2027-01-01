// Instrument tables (D-011) and damping calibration (D-015). Numbers are the research document's table, as
// reproduced by tools/oracle/mxg_ref.py (GUITAR6, BASS4, BASS5) and checked by T-CORE-001.
#include <cmath>
#include <stdexcept>

#include "mxg/dsp.h"

namespace mxg {
namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kInch = 0.0254;

constexpr StringSpec kGuitar6[] = {
    {"E2", 82.41, 6.825e-3, 77.8, 5.33e-4, 0.018 * kInch}, {"A2", 110.00, 4.279e-3, 86.9, 3.33e-4, 0.016 * kInch},
    {"D3", 146.83, 2.263e-3, 81.9, 1.95e-4, 0.014 * kInch}, {"G3", 196.00, 1.143e-3, 73.7, 3.53e-4, 0.017 * kInch},
    {"B3", 246.94, 0.669e-3, 68.4, 1.21e-4, 0.013 * kInch}, {"E4", 329.63, 0.396e-3, 72.1, 4.23e-5, 0.010 * kInch}};
constexpr StringSpec kBass4[] = {
    {"E1", 41.20, 32.06e-3, 162.4, 2.60e-3, 0.028 * kInch}, {"A1", 55.00, 20.70e-3, 186.8, 1.40e-3, 0.024 * kInch},
    {"D2", 73.42, 14.19e-3, 228.2, 8.53e-4, 0.021 * kInch}, {"G2", 98.00, 6.64e-3, 190.4, 3.82e-4, 0.018 * kInch}};
constexpr StringSpec kBass5[] = {
    {"B0", 30.87, 57.89e-3, 164.6, 4.43e-3, 0.032 * kInch}, {"E1", 41.20, 32.06e-3, 162.4, 2.60e-3, 0.028 * kInch},
    {"A1", 55.00, 20.70e-3, 186.8, 1.40e-3, 0.024 * kInch}, {"D2", 73.42, 14.19e-3, 228.2, 8.53e-4, 0.021 * kInch},
    {"G2", 98.00, 6.64e-3, 190.4, 3.82e-4, 0.018 * kInch}};
}  // namespace

double scaleLength(Instrument inst) { return inst == Instrument::Guitar6 ? 0.6477 : 0.8636; }

std::span<const StringSpec> strings(Instrument inst) {
    switch (inst) {
        case Instrument::Guitar6: return kGuitar6;
        case Instrument::Bass4: return kBass4;
        case Instrument::Bass5: break;
    }
    return kBass5;
}

double tensionForTuning(const StringSpec& s, double scale) {
    const double x = 2.0 * scale * s.fOpen;
    return s.mu * x * x;
}

std::pair<double, double> dampingFromT60(double t60Low, double t60High, double length, int h) {
    if (!(t60Low > t60High && t60High > 0.0) || h < 2 || !(length > 0.0))
        throw std::invalid_argument("dampingFromT60: need t60Low > t60High > 0, h >= 2 and length > 0");
    const double ln1000 = 3.0 * std::log(10.0);
    const double b1 = kPi / length, bh = h * kPi / length;
    const double g1 = ln1000 / t60Low, gh = ln1000 / t60High;
    const double s1 = (gh - g1) / (bh * bh - b1 * b1);
    const double s0 = g1 - s1 * b1 * b1;
    return {s0, s1};
}
}  // namespace mxg
