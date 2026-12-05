"""Spike 01: check the research document's closed-form equations symbolically and numerically.

Each check prints PASS or FAIL with the quantity compared. Exit status is the number of FAILs.
Run: /home/claude/venv/bin/python research/spikes/01-equations/check_equations.py
"""
import math
import sys

import numpy as np
import sympy as sp

fails = 0


def report(name, ok, detail=""):
    global fails
    print(f"{'PASS' if ok else 'FAIL'}  {name}  {detail}")
    fails += 0 if ok else 1


# --- 1. Reluctance force harmonic ratio A2/A1 = 1/(4 alpha) (doc s.2) -----------------------
t, w, Ioff, Isig = sp.symbols("t omega I_off I_sig", positive=True)
i2 = sp.expand((Ioff + Isig * sp.cos(w * t)) ** 2)
i2 = sp.expand(sp.expand_trig(i2.rewrite(sp.cos)))
i2 = i2.subs(sp.cos(w * t) ** 2, (1 + sp.cos(2 * w * t)) / 2)
a1 = sp.expand(i2).coeff(sp.cos(w * t))
a2 = sp.expand(i2).coeff(sp.cos(2 * w * t))
report("reluctance A2/A1 == I_sig/(4 I_off)", sp.simplify(a2 / a1 - Isig / (4 * Ioff)) == 0, f"A2/A1={sp.simplify(a2/a1)}")

# --- 2. Trapezoidal RL coil recurrence (doc s.2) ---------------------------------------------
L, R, fs = 2.5e-3, 24.0, 96000.0
k = 1 / fs
V = np.sin(2 * np.pi * 1000 * np.arange(2000) * k)
i = np.zeros_like(V)
for n in range(1, len(V)):
    i[n] = (V[n] + V[n - 1] + (2 * fs * L - R) * i[n - 1]) / (R + 2 * fs * L)
# steady-state amplitude against analytic |1/(R + j w L)|
amp = np.max(np.abs(i[1000:]))
w0 = 2 * np.pi * 1000
# bilinear warps frequency: compare with prewarped analytic value
wd = 2 * fs * np.tan(w0 * k / 2)
ref = 1 / abs(R + 1j * wd * L)
report("RL trapezoid steady amplitude == |1/(R+j w_d L)|", abs(amp - ref) / ref < 2e-3, f"amp={amp:.6g} ref={ref:.6g}")

# --- 3. Modal impulse-invariant update (doc s.4 option B) ------------------------------------
g, om = 1.3, 2 * np.pi * 110.0
omd = math.sqrt(om * om - g * g)
a1c = 2 * math.exp(-g * k) * math.cos(omd * k)
a2c = -math.exp(-2 * g * k)
b1 = k / omd * math.exp(-g * k) * math.sin(omd * k)
N = 9600
q = np.zeros(N + 1)
f = np.zeros(N + 1)
f[0] = 1.0 / k  # unit impulse of area 1
for n in range(N):
    qm1 = q[n - 1] if n >= 1 else 0.0
    q[n + 1] = a1c * q[n] + a2c * qm1 + b1 * f[n]
tt = np.arange(N + 1) * k
h = np.exp(-g * tt) * np.sin(omd * tt) / omd
report("impulse-invariant modal response == continuous h(t)", np.max(np.abs(q - h)) < 1e-12 * 1 + 1e-9 * np.max(np.abs(h)), f"maxerr={np.max(np.abs(q-h)):.3g}")

# --- 4. Kirchhoff-Carrier modal coupling coefficient EA/(4 mu) (doc s.4) ----------------------
x, Ls, E, A, mu = sp.symbols("x L E A mu", positive=True)
q1, q2, q3 = sp.symbols("q1 q2 q3")
qs = [q1, q2, q3]
u = sum(qq * sp.sin((m + 1) * sp.pi * x / Ls) for m, qq in enumerate(qs))
I = sp.integrate(sp.diff(u, x) ** 2, (x, 0, Ls))
FKC = E * A / (2 * Ls) * I * sp.diff(u, x, 2)
p = 2
proj = sp.simplify(2 / (mu * Ls) * sp.integrate(FKC * sp.sin(p * sp.pi * x / Ls), (x, 0, Ls)))
lam = [((m + 1) * sp.pi / Ls) ** 2 for m in range(3)]
doc = -E * A / (4 * mu) * lam[p - 1] * qs[p - 1] * sum(lam[m] * qs[m] ** 2 for m in range(3))
report("KC modal force == -(EA/4mu) lam_p q_p sum lam_m q_m^2", sp.simplify(proj - doc) == 0)

# --- 5. Pole-width projection sinc(p w/(2L)) (doc s.4) ----------------------------------------
xa, wa = sp.symbols("x_a w_a", positive=True)
pp = sp.symbols("p", positive=True, integer=True)
avg = sp.integrate(sp.sin(pp * sp.pi * x / Ls), (x, xa - wa / 2, xa + wa / 2)) / wa
target = sp.sin(pp * sp.pi * xa / Ls) * sp.sin(sp.pi * pp * wa / (2 * Ls)) / (sp.pi * pp * wa / (2 * Ls))
report("pole-width average == sin(p pi xa/L) sinc(p wa/2L)", sp.simplify(sp.expand_trig(avg - target)) == 0)

# --- 6. omega_p = 2 pi p f0 sqrt(1 + B p^2) with B = pi^2 EI/(T L^2) --------------------------
T0, EI = sp.symbols("T0 EI", positive=True)
lp = (pp * sp.pi / Ls) ** 2
wp = sp.sqrt(T0 / mu * lp + EI / mu * lp ** 2)
f0 = sp.sqrt(T0 / mu) / (2 * Ls)
B = sp.pi ** 2 * EI / (T0 * Ls ** 2)
report("omega_p == 2 pi p f0 sqrt(1+B p^2)", sp.simplify(wp ** 2 - (2 * sp.pi * pp * f0) ** 2 * (1 + B * pp ** 2)) == 0)

# --- 7. Damping calibration from two T60 values (doc s.1) -------------------------------------
Lg = 0.6477
T60l, T60h, H = 6.0, 1.0, 20
b1w, bHw = math.pi / Lg, H * math.pi / Lg
g1, gH = 3 * math.log(10) / T60l, 3 * math.log(10) / T60h
s1 = (gH - g1) / (bHw ** 2 - b1w ** 2)
s0 = g1 - s1 * b1w ** 2
ok = abs(s0 + s1 * b1w ** 2 - g1) < 1e-12 and abs(s0 + s1 * bHw ** 2 - gH) < 1e-12 and s0 >= 0 and s1 >= 0
report("sigma0/sigma1 reproduce both T60s and are non-negative", ok, f"s0={s0:.4g} s1={s1:.4g}")

# --- 8. Novak equivalent-magnet flux derivative (doc s.3) -------------------------------------
z, req, Leq, Aa = sp.symbols("z r_eq L_eq A", positive=True)
psi = Aa * ((z + Leq) / (req ** 2 + (z + Leq) ** 2) ** sp.Rational(1, 3) - z / (req ** 2 + z ** 2) ** sp.Rational(1, 3))
dpsi_doc = Aa / 3 * (((z + Leq) ** 2 + 3 * req ** 2) / ((z + Leq) ** 2 + req ** 2) ** sp.Rational(4, 3) - (z ** 2 + 3 * req ** 2) / (z ** 2 + req ** 2) ** sp.Rational(4, 3))
report("d psi/dz matches the document's closed form", sp.simplify(sp.diff(psi, z) - dpsi_doc) == 0)

# --- 9. Passive RLC network coefficients a0..a3 (doc s.3) -------------------------------------
s, Rs, Lp, Ct, RL, Rt, Cn = sp.symbols("s R_s L_p C_tot R_L R_tone C_tone", positive=True)
Y = 1 / RL + s * Ct + s * Cn / (1 + s * Rt * Cn)
H = sp.simplify(1 / (1 + (Rs + s * Lp) * Y))
num, den = sp.fraction(sp.together(H))
den = sp.expand(den)
num = sp.expand(num)
a3 = Lp * Rt * Cn * Ct
a2 = Lp * (Ct + Cn) + Rt * Cn * (Rs * Ct + Lp / RL)
a1x = Lp / RL + Rs * (Ct + Cn) + Rt * Cn * (1 + Rs / RL)
a0 = 1 + Rs / RL
docH = (1 + s * Rt * Cn) / (a3 * s ** 3 + a2 * s ** 2 + a1x * s + a0)
report("H_elec(s) == document's 3rd-order rational form", sp.simplify(H - docH) == 0)

# --- 10. Tone-down example: L=4.08 H, Rs=9.7k, C=22n -> ~532 Hz, Q ~1.41 ----------------------
f0e = 1 / (2 * math.pi * math.sqrt(4.08 * 22e-9))
Qe = 2 * math.pi * f0e * 4.08 / 9.7e3
report("tone-down example f0~532 Hz, Q~1.41", abs(f0e - 532) < 3 and abs(Qe - 1.41) < 0.02, f"f0={f0e:.1f} Q={Qe:.3f}")

# --- 11. ADAA1 antiderivatives (doc s.5) ------------------------------------------------------
xs = np.linspace(-30, 30, 20001)
F1 = lambda v: np.abs(v) + np.log1p(np.exp(-2 * np.abs(v))) - math.log(2)
ok = np.allclose(np.gradient(F1(xs), xs), np.tanh(xs), atol=2e-5) and abs(F1(0.0)) < 1e-15
report("ln cosh stable form differentiates to tanh, F1(0)=0", ok)
hard = lambda v: 0.5 * (np.abs(v + 1) - np.abs(v - 1))
Fh = lambda v: 0.25 * ((v + 1) ** 2 * np.sign(v + 1) - (v - 1) ** 2 * np.sign(v - 1) - 2)
report("hard-clip antiderivative differentiates to the clipper", np.allclose(np.gradient(Fh(xs), xs), hard(xs), atol=2e-3))

# --- 12. Inharmonicity scaling: 34 -> 37 in lowers B by ~29 % ---------------------------------
r = 1 - (34 / 37) ** 4
report("B ratio 34->37 in about 29 %", abs(r - 0.287) < 0.005, f"reduction={r*100:.1f}%")

# --- 13. Small-signal loop: damping and frequency shift signs (doc s.2) -----------------------
qq, gam, omg, K, Hr, Hi, phis, phia = sp.symbols("q gamma omega K H_r H_i Phi_s Phi_a", real=True)
# q'' + 2 gam q' + w^2 q = (2K/(mu L)) Phi_s Phi_a H * q'  with H = Hr + j Hi acting on e^{j w t}
lamb = sp.symbols("lambda")
# substitute q = e^{lambda t}; H j-term acts on a sinusoid at omega: j*Hi*q' = j*Hi*(j omega q) = -Hi*omega*q
char = lamb ** 2 + 2 * gam * lamb + omg ** 2 - (2 * K / (mu * Ls)) * phis * phia * (Hr * lamb - Hi * omg)
gam_eff = gam - K / (mu * Ls) * phis * phia * Hr
w2_eff = omg ** 2 + 2 * K * omg / (mu * Ls) * phis * phia * Hi
report("loop gamma_eff and omega_eff^2 match the document", sp.simplify(char - (lamb ** 2 + 2 * gam_eff * lamb + w2_eff)) == 0)

print(f"\n{fails} failure(s)")
sys.exit(fails)
