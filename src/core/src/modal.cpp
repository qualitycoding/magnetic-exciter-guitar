// Modal string (D-010, D-012, D-022): coefficients in double, per-sample state in float in the complex-rotation form
//   z[n+1] = P (z[n] + k f[n]),  P = exp((-gamma + i wd) k),  q = Im z / wd,
// with the Kirchhoff-Carrier tension term of the research document s.4. Structure of arrays, branch-free loops.
#include <algorithm>
#include <cmath>
#include <numbers>

#include "mxg/dsp.h"

#if defined(_MSC_VER)
#define MXG_RESTRICT __restrict
#else
#define MXG_RESTRICT __restrict__
#endif

namespace mxg {
namespace {
constexpr double kPi = std::numbers::pi;

double sincNormalised(double x) { return x == 0.0 ? 1.0 : std::sin(kPi * x) / (kPi * x); }
}  // namespace

// ---- coefficients, weights, pluck ---------------------------------------------------------------------------

void modalCoeffsInto(ModalCoeffs& out, double length, double mu, double tension, double ei, double s0, double s1,
                     double fs, double fCut) {
    out.omega.clear();
    out.gamma.clear();
    out.lambda.clear();
    const double limit = std::min(fCut, 0.45 * fs);
    for (int p = 1;; ++p) {
        const double b = p * kPi / length, lam = b * b;
        const double w = std::sqrt(tension / mu * lam + ei / mu * lam * lam);
        if (w / (2.0 * kPi) >= limit) break;
        const double g = s0 + s1 * lam;
        if (g >= w) break;  // over-damped: not representable as an oscillator (oracle behaviour)
        out.omega.push_back(w);
        out.gamma.push_back(g);
        out.lambda.push_back(lam);
    }
}

ModalCoeffs modalCoeffs(double length, double mu, double tension, double ei, double s0, double s1, double fs,
                        double fCut) {
    ModalCoeffs c;
    modalCoeffsInto(c, length, mu, tension, ei, s0, s1, fs, fCut);
    return c;
}

std::vector<double> modeWeights(double x, double width, double length, std::size_t n) {
    std::vector<double> v(n, 0.0);
    if (!(x > 0.0 && x < length)) return v;  // beyond the fret or the bridge: the sounding string is not there (D-017)
    for (std::size_t p = 1; p <= n; ++p)
        v[p - 1] = std::sin(static_cast<double>(p) * kPi * x / length) *
                   sincNormalised(static_cast<double>(p) * width / (2.0 * length));
    return v;
}

void modeWeightsInto(std::span<float> out, double x, double width, double length) {
    const bool inside = x > 0.0 && x < length;
    for (std::size_t p = 1; p <= out.size(); ++p) {
        out[p - 1] = inside ? static_cast<float>(std::sin(static_cast<double>(p) * kPi * x / length) *
                                                 sincNormalised(static_cast<double>(p) * width / (2.0 * length)))
                            : 0.f;
    }
}

void pluckAmplitudesInto(std::span<float> out, double xPluck, double length, double amp) {
    const double a = xPluck / length;
    for (std::size_t p = 1; p <= out.size(); ++p) {
        const double pp = static_cast<double>(p) * kPi;
        out[p - 1] = static_cast<float>(2.0 * amp * std::sin(pp * a) / (pp * pp * a * (1.0 - a)));
    }
}

std::vector<float> pluckAmplitudes(double xPluck, double length, double amp, std::size_t n) {
    std::vector<float> v(n);
    pluckAmplitudesInto(v, xPluck, length, amp);
    return v;
}

// ---- ModalString --------------------------------------------------------------------------------------------

void ModalString::prepare(std::size_t maxModes) {
    for (auto* v : {&pRe_, &pIm_, &pReE_, &pImE_, &invWd_, &wd_, &gam_, &lam_, &lamInv_, &lamInv2_, &zr_[0], &zr_[1], &zi_[0], &zi_[1],
                    &q_[0], &q_[1]})
        v->assign(maxModes, 0.f);
    n_ = 0;
    yActive_ = false;
}

void ModalString::configure(const ModalCoeffs& c, double fs, double mu, double length, double ea) {
    const std::size_t n = std::min(c.omega.size(), pRe_.size());
    const double k = 1.0 / fs;
    const std::size_t kept = std::min(n, n_);
    for (std::size_t i = 0; i < n; ++i) {
        const double g = c.gamma[i], wd = std::sqrt(c.omega[i] * c.omega[i] - g * g);
        if (i < kept) {
            // keep displacement q = Im z / wd and velocity qdot = Re z - gamma q continuous (D-022)
            const double ratio = wd / static_cast<double>(wd_[i]), dg = g - static_cast<double>(gam_[i]);
            for (int pol = 0; pol < 2; ++pol) {
                const double im = static_cast<double>(zi_[pol][i]), re = static_cast<double>(zr_[pol][i]);
                const double q = im * static_cast<double>(invWd_[i]);
                zi_[pol][i] = static_cast<float>(im * ratio);
                zr_[pol][i] = static_cast<float>(re + dg * q);
            }
        } else {
            zr_[0][i] = zr_[1][i] = zi_[0][i] = zi_[1][i] = 0.f;
        }
        const double e = std::exp(-g * k);
        pRe_[i] = static_cast<float>(e * std::cos(wd * k));
        pIm_[i] = static_cast<float>(e * std::sin(wd * k));
        pReE_[i] = pRe_[i];
        pImE_[i] = pIm_[i];
        wd_[i] = static_cast<float>(wd);
        gam_[i] = static_cast<float>(g);
        invWd_[i] = static_cast<float>(1.0 / wd);
        lam_[i] = static_cast<float>(c.lambda[i]);
        lamInv_[i] = static_cast<float>(c.lambda[i] / wd);            // lambda / wd: q term per unit Im z
        lamInv2_[i] = static_cast<float>(c.lambda[i] / (wd * wd));    // lambda / wd^2: tension sum per unit (Im z)^2
    }
    for (std::size_t i = n; i < n_; ++i) zr_[0][i] = zr_[1][i] = zi_[0][i] = zi_[1][i] = 0.f;
    n_ = n;
    k_ = static_cast<float>(k);
    fScale_ = static_cast<float>(2.0 / (mu * length));
    kcScale_ = static_cast<float>(ea / (4.0 * mu));
}

std::size_t ModalString::numModes() const { return n_; }

void ModalString::step(float fz, float fy, std::span<const float> w) {
    const std::size_t n = n_;
    if (n == 0) return;
    if (fy != 0.f) yActive_ = true;
    const float* MXG_RESTRICT wp = w.data();
    const float* MXG_RESTRICT lamInv = lamInv_.data();
    const float* MXG_RESTRICT lamInv2 = lamInv2_.data();
    const float* MXG_RESTRICT pr = pReE_.data();
    const float* MXG_RESTRICT pi = pImE_.data();
    float* MXG_RESTRICT zr0 = zr_[0].data();
    float* MXG_RESTRICT zi0 = zi_[0].data();
    const float k = k_;

    // tension term: S = sum_m lambda_m (q_zm^2 + q_ym^2) = sum lambda_m/wd_m^2 ((Im z_zm)^2 + (Im z_ym)^2), eight
    // interleaved partial sums so that the loop vectorises without reassociation flags and the result does not
    // depend on the target
    float acc[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    const float* MXG_RESTRICT zi1 = zi_[1].data();
    {
        std::size_t i = 0;
        if (yActive_) {
            for (; i + 8 <= n; i += 8)
                for (int j = 0; j < 8; ++j) acc[j] += lamInv2[i + j] * (zi0[i + j] * zi0[i + j] + zi1[i + j] * zi1[i + j]);
            for (int j = 0; i < n; ++i, ++j) acc[j] += lamInv2[i] * (zi0[i] * zi0[i] + zi1[i] * zi1[i]);
        } else {
            for (; i + 8 <= n; i += 8)
                for (int j = 0; j < 8; ++j) acc[j] += lamInv2[i + j] * (zi0[i + j] * zi0[i + j]);
            for (int j = 0; i < n; ++i, ++j) acc[j] += lamInv2[i] * (zi0[i] * zi0[i]);
        }
    }
    const float s = ((acc[0] + acc[4]) + (acc[1] + acc[5])) + ((acc[2] + acc[6]) + (acc[3] + acc[7]));
    const float kSk = k * (kcScale_ * s);  // k * (EA/(4 mu)) * S
    const float kf = k * (fScale_ * fz);   // k * 2 f/(mu L)

    // a = Re z + k u with u = (2 f/(mu L)) w - (EA/(4 mu)) S lambda q
    for (std::size_t i = 0; i < n; ++i) {
        const float a = zr0[i] + kf * wp[i] - kSk * lamInv[i] * zi0[i];
        const float b = zi0[i];
        zr0[i] = pr[i] * a - pi[i] * b;
        zi0[i] = pr[i] * b + pi[i] * a;
    }
    if (yActive_) {
        float* MXG_RESTRICT zr1 = zr_[1].data();
        float* MXG_RESTRICT zi1w = zi_[1].data();
        const float kfy = k * (fScale_ * fy);
        for (std::size_t i = 0; i < n; ++i) {
            const float a = zr1[i] + kfy * wp[i] - kSk * lamInv[i] * zi1w[i];
            const float b = zi1w[i];
            zr1[i] = pr[i] * a - pi[i] * b;
            zi1w[i] = pr[i] * b + pi[i] * a;
        }
    }
}

namespace {
// Dot product sum_i z[i] invWd[i] w[i] with eight interleaved partial sums: vectorises without reassociation flags
// and gives the same result on every target.
float readDot(const float* MXG_RESTRICT z, const float* MXG_RESTRICT invWd, const float* MXG_RESTRICT w, std::size_t n) {
    float acc[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    std::size_t i = 0;
    for (; i + 8 <= n; i += 8)
        for (int j = 0; j < 8; ++j) acc[j] += z[i + j] * invWd[i + j] * w[i + j];
    for (int j = 0; i < n; ++i, ++j) acc[j] += z[i] * invWd[i] * w[i];
    return ((acc[0] + acc[4]) + (acc[1] + acc[5])) + ((acc[2] + acc[6]) + (acc[3] + acc[7]));
}
}  // namespace

std::pair<float, float> ModalString::read(std::span<const float> w) const {
    const std::size_t n = std::min(n_, w.size());
    const float a = readDot(zi_[0].data(), invWd_.data(), w.data(), n);
    const float b = yActive_ ? readDot(zi_[1].data(), invWd_.data(), w.data(), n) : 0.f;
    return {a, b};
}

std::span<const float> ModalString::amplitudes(int polarisation) const {
    const int pol = polarisation == 0 ? 0 : 1;
    for (std::size_t i = 0; i < n_; ++i) q_[pol][i] = zi_[pol][i] * invWd_[i];
    return {q_[pol].data(), n_};
}

void ModalString::setAmplitudes(int polarisation, std::span<const float> q) {
    const int pol = polarisation == 0 ? 0 : 1;
    for (std::size_t i = 0; i < n_; ++i) {
        const double qi = i < q.size() ? static_cast<double>(q[i]) : 0.0;
        zi_[pol][i] = static_cast<float>(static_cast<double>(wd_[i]) * qi);  // zero velocity: qdot = Re z - gamma q = 0
        zr_[pol][i] = static_cast<float>(static_cast<double>(gam_[i]) * qi);
    }
    if (pol == 1) {
        for (std::size_t i = 0; i < n_ && !yActive_; ++i) yActive_ = zi_[1][i] != 0.f || zr_[1][i] != 0.f;
    }
}

void ModalString::addAmplitudes(int polarisation, std::span<const float> dq) {
    const int pol = polarisation == 0 ? 0 : 1;
    const std::size_t n = std::min(n_, dq.size());
    for (std::size_t i = 0; i < n; ++i) {
        const double d = static_cast<double>(dq[i]);
        zi_[pol][i] = static_cast<float>(static_cast<double>(zi_[pol][i]) + static_cast<double>(wd_[i]) * d);
        zr_[pol][i] = static_cast<float>(static_cast<double>(zr_[pol][i]) + static_cast<double>(gam_[i]) * d);
    }
    if (pol == 1)
        for (std::size_t i = 0; i < n && !yActive_; ++i) yActive_ = zi_[1][i] != 0.f || zr_[1][i] != 0.f;
}

void ModalString::setExtraDamping(double extraGamma) {
    const float f = static_cast<float>(std::exp(-std::max(extraGamma, 0.0) * static_cast<double>(k_)));
    for (std::size_t i = 0; i < n_; ++i) {
        pReE_[i] = pRe_[i] * f;
        pImE_[i] = pIm_[i] * f;
    }
}

void ModalString::reset() {
    for (int p = 0; p < 2; ++p) {
        std::fill(zr_[p].begin(), zr_[p].end(), 0.f);
        std::fill(zi_[p].begin(), zi_[p].end(), 0.f);
    }
    for (std::size_t i = 0; i < n_; ++i) {
        pReE_[i] = pRe_[i];
        pImE_[i] = pIm_[i];
    }
    yActive_ = false;
}
}  // namespace mxg
