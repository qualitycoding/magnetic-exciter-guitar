// mxg core DSP building blocks. JUCE-free. See plan/DECISIONS.md D-010..D-019.
// Every function here has a Python counterpart in tools/oracle/mxg_ref.py that generates the golden fixtures.
#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace mxg {

// ---- Instruments (D-011) ---------------------------------------------------------------------
enum class Instrument { Guitar6 = 0, Bass4 = 1, Bass5 = 2 };

struct StringSpec {
    const char* name;  // e.g. "E2"
    double fOpen;      // Hz, open-string tuning frequency
    double mu;         // kg/m, linear mass density
    double tension;    // N, open-string tension in the research document's table
    double ei;         // N m^2, effective bending stiffness
    double coreD;      // m, core (or plain) diameter for EA
};

// Scale length in metres: 0.6477 (guitar) or 0.8636 (bass).
double scaleLength(Instrument inst);
// Strings low to high (index 0 = lowest). Guitar6: E2..E4; Bass4: E1..G2; Bass5: B0, E1..G2.
std::span<const StringSpec> strings(Instrument inst);
// Tension that tunes the open string to fOpen at the given scale: mu (2 L fOpen)^2.
double tensionForTuning(const StringSpec& s, double scale);

// ---- Damping (D-015) -------------------------------------------------------------------------
// sigma0 (1/s) and sigma1 (m^2/s) from T60 at the fundamental and at partial h.
// Throws std::invalid_argument unless t60Low > t60High > 0 and h >= 2 and length > 0.
std::pair<double, double> dampingFromT60(double t60Low, double t60High, double length, int h);

// ---- Modal string (D-010, D-012, D-022) ------------------------------------------------------
struct ModalCoeffs {
    std::vector<double> omega;   // rad/s, undamped, increasing
    std::vector<double> gamma;   // 1/s
    std::vector<double> lambda;  // (p pi / L)^2
};
// Modes p = 1..P with omega_p/(2 pi) < min(fCut, 0.45 fs) and gamma_p < omega_p (stops at the first that fails).
ModalCoeffs modalCoeffs(double length, double mu, double tension, double ei, double s0, double s1,
                        double fs, double fCut);
// Same, writing into `out` without allocating when each of its vectors already has capacity >= the mode count
// (D-021: the engine reserves capacity in prepare() and calls this form on the audio thread).
void modalCoeffsInto(ModalCoeffs& out, double length, double mu, double tension, double ei, double s0, double s1,
                     double fs, double fCut);
// Aperture-averaged mode shapes sin(p pi x/L) sinc(p w/(2L)) for p = 1..n (normalised sinc).
std::vector<double> modeWeights(double x, double width, double length, std::size_t n);
// Non-allocating forms (D-021): write out.size() values.
void modeWeightsInto(std::span<float> out, double x, double width, double length);

// One string, two polarisations (z toward the pickups, y parallel to the fretboard).
// State update is the complex-rotation form of the impulse-invariant recursion (D-012):
//   z[n+1] = P (z[n] + k f[n]),  P = exp((-gamma + i omega_d) k),  q = Im z / omega_d.
// Coefficients are computed in double; per-sample state is float.
class ModalString {
public:
    ModalString() = default;
    // Allocates for at most maxModes modes. Must be called before configure(); not real-time safe.
    void prepare(std::size_t maxModes);
    // Sets modes from coefficients (real-time safe: no allocation). Keeps the amplitudes of modes that
    // exist before and after (index preserved), zeroes the rest.
    void configure(const ModalCoeffs& c, double fs, double mu, double length, double ea);
    std::size_t numModes() const;
    // Advances one sample. fz/fy: point forces (N) spread with weights w (size >= numModes()); mode p receives
    // the modal input (2/(mu L)) f w_p minus the Kirchhoff-Carrier term (EA/(4 mu)) lambda_p q_p sum_m lambda_m
    // (q_zm^2 + q_ym^2) (research document s.4). read() after step n returns the state at time (n+1) k.
    void step(float fz, float fy, std::span<const float> w);
    // Displacement (m) read through weights w: returns {u_z, u_y}.
    std::pair<float, float> read(std::span<const float> w) const;
    // Modal amplitudes q_p of polarisation 0 (z) or 1 (y).
    std::span<const float> amplitudes(int polarisation) const;
    // Sets the displacement amplitudes of polarisation pol (velocity zero), e.g. a pluck.
    void setAmplitudes(int polarisation, std::span<const float> q);
    // Adds displacement dq (zero added velocity) to polarisation pol, e.g. a pluck on a string that already vibrates.
    void addAmplitudes(int polarisation, std::span<const float> dq);
    // Multiplies every mode's per-sample decay by exp(-extraGamma k) (release damping). extraGamma >= 0.
    void setExtraDamping(double extraGamma);
    void reset();

// Private members below are a planning sketch; the implementer may change them (only the public API is the contract).
private:
    // Structure of arrays, one entry per mode: P = exp((-gamma + i wd) k) as pRe_/pIm_ (base) and pRe_e_/pIm_e_
    // (with the release damping applied), wd and gamma for continuity on reconfiguration, state z = zr + i zi per
    // polarisation (q = zi / wd).
    std::vector<float> pRe_, pIm_, pReE_, pImE_, invWd_, wd_, gam_, lam_, lamInv_, lamInv2_, zr_[2], zi_[2];
    mutable std::vector<float> q_[2];
    std::size_t n_ = 0;
    float k_ = 0.f, fScale_ = 0.f, kcScale_ = 0.f;
    bool yActive_ = false;  // the y polarisation holds energy or has been forced (D-042: otherwise its update is skipped)
};

// Triangular pluck of peak amplitude amp (m) at xPluck from the bridge: q_p = 2 amp sin(p pi a)/((p pi)^2 a (1-a)).
std::vector<float> pluckAmplitudes(double xPluck, double length, double amp, std::size_t n);
void pluckAmplitudesInto(std::span<float> out, double xPluck, double length, double amp);

// ---- Nonlinear and filter blocks (D-013, D-016, D-019) ----------------------------------------
// Novak et al. DAFx-18 eq. (6) shape with A = 1; z in metres. Derivative is eq. (9).
double novakPsi(double z, double lEq, double rEq);
double novakDpsi(double z, double lEq, double rEq);
// ln cosh x in the overflow-safe form |x| + log1p(exp(-2|x|)) - ln 2.
double logCosh(double x);

// First-order antiderivative antialiased tanh (eps = 1e-5).
class Adaa1Tanh {
public:
    float process(float x);
    void reset();
private:
    double x1_ = 0.0;
};

// Bilinear first-order high-pass s/(s + wc), prewarped; corner clamped to 0.45 fs.
class OnePoleHP {
public:
    void setup(double fc, double fs);
    float process(float x);
    void reset();
private:
    double b0_ = 0, a1_ = 0, x1_ = 0, y1_ = 0;
};

// Bilinear first-order all-pass (s - wa)/(s + wa): -1 at DC, +1 at Nyquist; corner clamped to 0.45 fs.
class OnePoleAP {
public:
    void setup(double fc, double fs);
    float process(float x);
    void reset();
private:
    double c_ = 0, x1_ = 0, y1_ = 0;
};

// RBJ constant-0-dB-peak band-pass; centre clamped to 0.45 fs. setup() keeps state (coefficient change only).
class BandPass {
public:
    void setup(double fc, double q, double fs);
    float process(float x);
    void reset();
private:
    double b0_ = 0, b2_ = 0, a1_ = 0, a2_ = 0, x1_ = 0, x2_ = 0, y1_ = 0, y2_ = 0;
};

// Trapezoidal L di/dt + R i = V (research document s.2).
class RLCoil {
public:
    void setup(double inductance, double resistance, double fs);
    float process(float v);
    void reset();
private:
    double den_ = 1, c_ = 0, v1_ = 0, i1_ = 0;
};

// Phase lag (rad) of drive-coil RL and sense roll-off at f.
double loopLagRad(double f, double coilL, double coilR, double senseLpHz);
// Band-pass centre above fTarget giving `lag` of lead at fTarget for two cascaded sections sharing it
// (each section supplies lag/2; capped at 75 degrees per section). Returns fc.
double compensatedCentre(double fTarget, double q, double lagPerSection);
// Normal -> {1, sign}; Harmonic -> {2 unless |c2| < 0.3 |c3| then 3, sign}; sign = +1 if Phi_s Phi_a >= 0.
std::pair<int, float> choosePartial(bool harmonic, std::span<const double> ws, std::span<const double> wa);

// Passive pickup network (research document s.3): continuous-time coefficients, highest power first.
struct Analog3 { std::array<double, 4> num, den; };
Analog3 pickupNetwork(double rs, double lp, double cTot, double rLoad, double rTone, double cTone);
// Bilinear transform (no prewarp) of a third-order analog filter; a[0] normalised to 1.
struct Digital3 { std::array<double, 4> b, a; };
Digital3 bilinear3(const Analog3& h, double fs);
class Iir3 {
public:
    void setup(const Digital3& c);
    float process(float x);
    void reset();
private:
    Digital3 c_{};
    double z_[3] = {0, 0, 0};
};

// Half-band 2:1 decimator, 65 taps, linear phase: latency 32 input samples = 16 output samples (D-012).
class HalfBandDecimator {
public:
    static constexpr int kTaps = 65;
    static constexpr int kLatencyOut = 16;
    // Pushes input samples x[2n] = x0 and x[2n+1] = x1 and returns y[n] = sum_k taps[k] x[2n+1-k]
    // (k = 0..64, x[<0] = 0). An impulse at x[1] therefore peaks at y[16] with value taps[32] (0.4999973).
    float process(float x0, float x1);
    void reset();
    static const std::array<double, kTaps>& taps();
private:
    static constexpr int kRing = 128;  // power of two >= kTaps
    std::array<float, kRing> buf_{};
    int pos_ = 0;                      // index of the next sample to write
};

}  // namespace mxg
