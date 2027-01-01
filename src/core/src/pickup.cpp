// Pickup network and half-band decimator (D-012, D-016). Tested by T-CORE-009 and T-CORE-010.
#include <cmath>

#include "mxg/dsp.h"

namespace mxg {

Analog3 pickupNetwork(double rs, double lp, double cTot, double rLoad, double rTone, double cTone) {
    // Continuous-time H(s) of the passive pickup, cable, volume load and tone branch (research document s.3,
    // oracle rlc_coeffs), highest power first.
    Analog3 h{};
    h.num = {0.0, 0.0, rTone * cTone, 1.0};
    h.den = {lp * rTone * cTone * cTot,
             lp * (cTot + cTone) + rTone * cTone * (rs * cTot + lp / rLoad),
             lp / rLoad + rs * (cTot + cTone) + rTone * cTone * (1.0 + rs / rLoad),
             1.0 + rs / rLoad};
    return h;
}

Digital3 bilinear3(const Analog3& h, double fs) {
    // s = c (1 - z^-1)/(1 + z^-1), multiplied through by (1 + z^-1)^3; rows are the coefficients of
    // (1 - z^-1)^p (1 + z^-1)^(3 - p) for p = 0..3 in powers of z^-1
    static constexpr double kRows[4][4] = {{1, 3, 3, 1}, {1, 1, -1, -1}, {1, -1, -1, 1}, {1, -3, 3, -1}};
    const double c = 2.0 * fs;
    auto transform = [&](const std::array<double, 4>& co) {
        std::array<double, 4> out{};
        for (int k = 0; k < 4; ++k) {
            const int pw = 3 - k;
            const double scale = co[static_cast<std::size_t>(k)] * std::pow(c, pw);
            for (int j = 0; j < 4; ++j) out[static_cast<std::size_t>(j)] += scale * kRows[pw][j];
        }
        return out;
    };
    const auto b = transform(h.num), a = transform(h.den);
    Digital3 d{};
    for (std::size_t j = 0; j < 4; ++j) {
        d.b[j] = b[j] / a[0];
        d.a[j] = a[j] / a[0];
    }
    return d;
}

void Iir3::setup(const Digital3& c) { c_ = c; }  // coefficient change only: state is kept

float Iir3::process(float xf) {
    // direct form II transposed, double state
    const double x = static_cast<double>(xf);
    const double y = c_.b[0] * x + z_[0];
    z_[0] = c_.b[1] * x - c_.a[1] * y + z_[1];
    z_[1] = c_.b[2] * x - c_.a[2] * y + z_[2];
    z_[2] = c_.b[3] * x - c_.a[3] * y;
    return static_cast<float>(y);
}
void Iir3::reset() { z_[0] = z_[1] = z_[2] = 0.0; }

const std::array<double, HalfBandDecimator::kTaps>& HalfBandDecimator::taps() {
    // Generated once with the pinned scipy 1.16.3 and pasted unchanged (lesson
    // L-20261007T150300Z-hand-typed-frozen-constant):
    //   .venv/bin/python -c "from scipy import signal; print(', '.join(repr(float(x)) for x in
    //       signal.firwin(65, 0.5, window=('kaiser', 9.0))))"
    static constexpr std::array<double, kTaps> kTapValues = {
    -1.7822944959851662e-20, -2.5276193530590496e-05, 2.841768504247993e-19, 9.590342417683701e-05,
    -2.7482229082869614e-19, -0.00025250675128883046, -7.458120165555296e-19, 0.0005530846504466897,
    -1.1479739473474318e-18, -0.0010766548015729604, 7.120393779781401e-18, 0.0019260952827693197,
    -3.0769616794835874e-18, -0.0032317393093437958, 4.524864069902122e-18, 0.0051579645005499644,
    -6.287557684399814e-18, -0.007917641597061416, 8.312967131224017e-18, 0.011805115640391991,
    -1.0509844650991666e-17, -0.017273153965379973, 1.2752619476818922e-17, 0.02512302563610025,
    -1.4891898666138234e-17, -0.03703266522061578, 1.676955824679069e-17, 0.057364553088354815,
    -1.8236474760219233e-17, -0.10221284183736991, 1.9170355740224712e-17, 0.31699537927063226,
    0.5000027163654823, 0.31699537927063226, 1.9170355740224712e-17, -0.10221284183736991,
    -1.8236474760219233e-17, 0.057364553088354815, 1.676955824679069e-17, -0.03703266522061578,
    -1.4891898666138234e-17, 0.02512302563610025, 1.2752619476818922e-17, -0.017273153965379973,
    -1.0509844650991666e-17, 0.011805115640391991, 8.312967131224017e-18, -0.007917641597061416,
    -6.287557684399814e-18, 0.0051579645005499644, 4.524864069902122e-18, -0.0032317393093437958,
    -3.0769616794835874e-18, 0.0019260952827693197, 7.120393779781401e-18, -0.0010766548015729604,
    -1.1479739473474318e-18, 0.0005530846504466897, -7.458120165555296e-19, -0.00025250675128883046,
    -2.7482229082869614e-19, 9.590342417683701e-05, 2.841768504247993e-19, -2.5276193530590496e-05,
    -1.7822944959851662e-20,
    };
    return kTapValues;
}

float HalfBandDecimator::process(float x0, float x1) {
    // y[n] = sum_k taps[k] x[2n+1-k], k = 0..64, x[<0] = 0 (dsp.h convention)
    buf_[static_cast<std::size_t>(pos_)] = x0;
    pos_ = (pos_ + 1) & (kRing - 1);
    buf_[static_cast<std::size_t>(pos_)] = x1;
    const int newest = pos_;
    pos_ = (pos_ + 1) & (kRing - 1);
    const auto& t = taps();
    double y = 0.0;
    for (int k = 0; k < kTaps; ++k) y += t[static_cast<std::size_t>(k)] * static_cast<double>(buf_[static_cast<std::size_t>((newest - k) & (kRing - 1))]);
    return static_cast<float>(y);
}

void HalfBandDecimator::reset() {
    buf_.fill(0.f);
    pos_ = 0;
}
}  // namespace mxg
