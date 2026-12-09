// Nonlinear and filter blocks (D-013, D-016, D-019): Novak flux shape, ADAA1 tanh, first-order filters, band-pass,
// RL coil and the exciter-loop helpers. Each matches the oracle function of the same name in
// tools/oracle/mxg_ref.py. Every prewarped corner is clamped to 0.45 fs (D-012; lesson
// L-20261120T150000Z-bilinear-prewarp-unguarded-near-nyquist). State and arithmetic are double; only the values
// passed between blocks are float.
#include <algorithm>
#include <cmath>
#include <numbers>

#include "mxg/dsp.h"

namespace mxg {
namespace {
constexpr double kPi = std::numbers::pi;
double prewarp(double fc, double fs) { return std::tan(kPi * std::min(fc, 0.45 * fs) / fs); }
}  // namespace

double novakPsi(double z, double lEq, double rEq) {
    const double a = z + lEq;
    return a / std::cbrt(rEq * rEq + a * a) - z / std::cbrt(rEq * rEq + z * z);
}

double novakDpsi(double z, double lEq, double rEq) {
    const double a = z + lEq;
    return ((a * a + 3.0 * rEq * rEq) / std::pow(a * a + rEq * rEq, 4.0 / 3.0) -
            (z * z + 3.0 * rEq * rEq) / std::pow(z * z + rEq * rEq, 4.0 / 3.0)) /
           3.0;
}

double logCosh(double x) {
    const double a = std::fabs(x);
    return a + std::log1p(std::exp(-2.0 * a)) - std::log(2.0);
}

float Adaa1Tanh::process(float xf) {
    const double x = static_cast<double>(xf), d = x - x1_;
    const double y = std::fabs(d) > 1e-5 ? (logCosh(x) - logCosh(x1_)) / d : std::tanh(0.5 * (x + x1_));
    x1_ = x;
    return static_cast<float>(y);
}
void Adaa1Tanh::reset() { x1_ = 0.0; }

void OnePoleHP::setup(double fc, double fs) {
    const double k = prewarp(fc, fs);
    b0_ = 1.0 / (1.0 + k);
    a1_ = (1.0 - k) / (1.0 + k);
}
float OnePoleHP::process(float xf) {
    const double x = static_cast<double>(xf);
    const double y = b0_ * (x - x1_) + a1_ * y1_;
    x1_ = x;
    y1_ = y;
    return static_cast<float>(y);
}
void OnePoleHP::reset() { x1_ = y1_ = 0.0; }

void OnePoleAP::setup(double fc, double fs) {
    const double k = prewarp(fc, fs);
    c_ = (k - 1.0) / (k + 1.0);
}
float OnePoleAP::process(float xf) {
    // H(z) = (c + z^-1)/(1 + c z^-1) has H(1) = 1; the sign flip gives -1 at DC like (s - w)/(s + w)
    const double x = static_cast<double>(xf);
    const double y = c_ * x + x1_ - c_ * y1_;
    x1_ = x;
    y1_ = y;
    return static_cast<float>(-y);
}
void OnePoleAP::reset() { x1_ = y1_ = 0.0; }

void BandPass::setup(double fc, double q, double fs) {
    const double w0 = 2.0 * kPi * std::min(fc, 0.45 * fs) / fs;
    const double al = std::sin(w0) / (2.0 * q), a0 = 1.0 + al;
    b0_ = al / a0;
    b2_ = -al / a0;
    a1_ = -2.0 * std::cos(w0) / a0;
    a2_ = (1.0 - al) / a0;
}
float BandPass::process(float xf) {
    const double x = static_cast<double>(xf);
    const double y = b0_ * x + b2_ * x2_ - a1_ * y1_ - a2_ * y2_;
    x2_ = x1_;
    x1_ = x;
    y2_ = y1_;
    y1_ = y;
    return static_cast<float>(y);
}
void BandPass::reset() { x1_ = x2_ = y1_ = y2_ = 0.0; }

void RLCoil::setup(double inductance, double resistance, double fs) {
    den_ = resistance + 2.0 * fs * inductance;
    c_ = 2.0 * fs * inductance - resistance;
}
float RLCoil::process(float vf) {
    const double v = static_cast<double>(vf);
    const double i = (v + v1_ + c_ * i1_) / den_;
    v1_ = v;
    i1_ = i;
    return static_cast<float>(i);
}
void RLCoil::reset() { v1_ = i1_ = 0.0; }

double loopLagRad(double f, double coilL, double coilR, double senseLpHz) {
    return std::atan(2.0 * kPi * f * coilL / coilR) + std::atan(f / senseLpHz);
}

double compensatedCentre(double fTarget, double q, double lagPerSection) {
    const double lag = std::min(lagPerSection, 75.0 * kPi / 180.0);
    const double t = std::tan(lag) / q;
    return (t + std::sqrt(t * t + 4.0)) / 2.0 * fTarget;
}

std::pair<int, float> choosePartial(bool harmonic, std::span<const double> ws, std::span<const double> wa) {
    int p = 1;
    if (harmonic && ws.size() >= 2 && wa.size() >= 2) {
        const double c2 = std::fabs(ws[1] * wa[1]);
        const double c3 = ws.size() > 2 && wa.size() > 2 ? std::fabs(ws[2] * wa[2]) : 0.0;
        p = c2 >= 0.3 * c3 ? 2 : 3;
    }
    const std::size_t i = static_cast<std::size_t>(p - 1);
    const double c = i < ws.size() && i < wa.size() ? ws[i] * wa[i] : 0.0;
    return {p, c >= 0.0 ? 1.f : -1.f};
}
}  // namespace mxg
