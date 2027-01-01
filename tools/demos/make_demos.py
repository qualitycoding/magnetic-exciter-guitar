#!/usr/bin/env python3
"""Writes demos/*.events (D-031). Usage: python3 tools/demos/make_demos.py. The files are committed; this script is
kept so that they can be regenerated and reviewed as code."""
import pathlib

OUT = pathlib.Path(__file__).resolve().parents[2] / "demos"


class Demo:
    def __init__(self, name, comment):
        self.name, self.lines = name, [f"# {comment}"]

    def param(self, t, key, value):
        self.lines.append(f"{t:.3f} param {key} {value}")

    def on(self, t, midi, vel=0.8):
        self.lines.append(f"{t:.3f} on {midi} {vel}")

    def off(self, t, midi):
        self.lines.append(f"{t:.3f} off {midi}")

    def string(self, t, s, fret, vel=0.8):
        self.lines.append(f"{t:.3f} string {s} {fret} {vel}")

    def bend(self, t, v):
        self.lines.append(f"{t:.3f} bend {v:.3f}")

    def wheel(self, t, v):
        self.lines.append(f"{t:.3f} wheel {v:.3f}")

    def end(self, t):
        self.lines.append(f"{t:.3f} end")
        (OUT / f"{self.name}.events").write_text("\n".join(self.lines) + "\n")


def melody(d, notes, step, t0=0.5, vel=0.8, legato=False):
    """Monophonic line; each note is released as the next starts (EBow) unless legato (next note on first)."""
    t = t0
    prev = None
    for n in notes:
        d.on(t, n, vel)
        if prev is not None and legato:
            d.off(t + 0.01, prev)
        elif prev is not None:
            d.off(t, prev)
        prev = n
        t += step
    return t, prev


# 01 guitar melody, EBow Normal (A minor)
d = Demo("01-melody-ebow", "guitar melody, EBow Normal")
t, last = melody(d, [57, 60, 64, 62, 60, 57, 55, 57, 59, 57], 1.6)
d.off(t, last); d.end(t + 2.0)

# 02 fast passage, EBow
d = Demo("02-fast-ebow", "fast EBow passage, high drive")
d.param(0.0, "drive", 0.9)
seq = [57, 59, 60, 62, 64, 62, 60, 59] * 3 + [57]
t, last = melody(d, seq, 0.4)
d.off(t, last); d.end(t + 1.5)

# 03 slow sustained passage with mod-wheel sweeps
d = Demo("03-sustained-modwheel", "slow sustained notes with exciter-position sweeps")
d.on(0.5, 52, 0.9)
for i in range(40):
    d.wheel(2.0 + i * 0.1, 0.5 + 0.5 * (i / 39))
for i in range(40):
    d.wheel(6.0 + i * 0.1, 1.0 - (i / 39))
d.off(10.5, 52); d.on(11.0, 59, 0.9)
for i in range(40):
    d.wheel(12.5 + i * 0.1, i / 39)
d.off(17.0, 59); d.end(18.0)

# 04 dynamics, softest to loudest
d = Demo("04-dynamics", "velocity from 0.1 to 1.0")
vels = [0.1, 0.2, 0.35, 0.5, 0.65, 0.8, 0.9, 1.0]
t = 0.5
for v in vels:
    d.on(t, 57, v)
    d.off(t + 1.9, 57)
    t += 2.0
d.end(t + 1.0)

# 05 harmonic mode phrase
d = Demo("05-harmonic", "Harmonic mode phrase")
d.param(0.0, "mode", 1)
t, last = melody(d, [52, 57, 59, 64, 57, 52, 59, 57], 1.8)
d.off(t, last); d.end(t + 2.0)

# 06 bends and legato, then three plucks at 0/30/90 degrees (D-045)
d = Demo("06-bends-legato", "bends, legato and three plucks")
d.param(0.0, "bend_range", 2)
d.on(0.5, 57, 0.9)
for i in range(30):
    d.bend(2.0 + i * 0.05, i / 29)
for i in range(30):
    d.bend(3.5 + i * 0.05, 1 - i / 29)
d.on(5.5, 60, 0.9); d.off(5.51, 57)
d.on(7.0, 64, 0.9); d.off(7.01, 60)
for i in range(30):
    d.bend(8.5 + i * 0.05, -i / 29)
for i in range(20):
    d.bend(10.0 + i * 0.05, -1 + i / 19)
d.off(11.5, 64)
d.param(12.0, "drive", 0.0); d.param(12.0, "pluck", 1); d.param(12.0, "bend_range", 2)
t = 12.5
for ang in (0, 30, 90):
    d.param(t, "pluck_angle", ang)
    d.string(t + 0.01, 3, 0, 0.9)
    d.off(t + 1.9, 55)
    t += 2.0
d.end(t + 0.5)

# 07 sustainer chord (mono capture)
d = Demo("07-sustainer-chord", "Sustainer, chord built one note at a time")
d.param(0.0, "topology", 1); d.param(0.0, "pluck", 1)
for i, n in enumerate([45, 52, 57, 60, 64]):
    d.on(0.5 + i * 0.4, n, 0.9)
d.end(14.0)

# 08 polyphonic chord, all six strings
d = Demo("08-poly-chord", "Polyphonic, six strings")
d.param(0.0, "topology", 2)
for i, n in enumerate([40, 47, 52, 56, 59, 64]):
    d.string(0.5 + i * 0.05, i, 0 if i != 3 else 1, 0.8)
d.end(12.0)

# 09 bass, EBow and Lorentz, plus polyphonic open strings
d = Demo("09-bass-low", "five-string bass: EBow, Lorentz, Polyphonic open strings")
d.param(0.0, "instrument", 2)
t, last = melody(d, [28, 31, 33, 31], 1.8)
d.off(t, last)
d.param(t + 0.2, "topology", 3)
t, last = melody(d, [28, 33, 35, 33], 1.6, t0=t + 0.5)
d.off(t, last)
d.param(t + 0.2, "topology", 2)
for i in range(5):
    d.string(t + 0.7 + i * 0.1, i, 0, 0.8)
d.end(t + 3.5)

# 10 raw modes on open strings
d = Demo("10-raw-modes", "raw normal and raw harmonic, open strings")
d.param(0.0, "mode", 2)
t = 0.5
for s in (1, 2, 3):
    d.string(t, s, 0, 0.9); d.off(t + 2.2, [45, 50, 55][s - 1]); t += 2.4
d.param(t, "mode", 3)
for s in (1, 2, 3):
    d.string(t + 0.2, s, 0, 0.9); d.off(t + 2.4, [45, 50, 55][s - 1]); t += 2.4
d.end(t + 1.0)

# 11 high frets: EBow guitar and bass, then frets 22-24 on Polyphonic and Lorentz
d = Demo("11-high-frets", "frets 15-24 (the weak region)")
d.param(0.0, "drive", 0.8)
t = 0.5
for f in (15, 18, 20, 22, 23, 24):
    d.string(t, 5, f, 0.9); t += 1.0
d.param(t, "instrument", 2)
t += 0.2
for f in (15, 18, 21, 24):
    d.string(t, 3, f, 0.9); t += 1.0
d.param(t, "instrument", 0); d.param(t, "topology", 2)
t += 0.2
for f in (22, 23, 24):
    d.string(t, 4, f, 0.9); t += 1.2
d.param(t, "topology", 3)
t += 0.2
for f in (22, 23, 24):
    d.string(t, 4, f, 0.9); t += 1.2
d.end(t + 1.0)

# 12 level balance: one phrase per topology in Normal and Harmonic (fret 0 and 12), then a harmonic sweep
d = Demo("12-level-balance", "same phrase on every topology, Normal then Harmonic; mod-wheel sweep in Harmonic")
t = 0.5
for mode in (0, 1):
    for topo in range(4):
        d.param(t, "mode", mode); d.param(t, "topology", topo)
        t += 0.05
        for fret in (0, 12):
            d.string(t, 2, fret, 0.8); t += 0.8
d.param(t, "topology", 0); d.param(t, "mode", 1)
t += 0.05
d.string(t, 2, 0, 0.9)
for i in range(60):
    d.wheel(t + 0.5 + i * 0.07, i / 59)
t += 5.0
d.end(t)
