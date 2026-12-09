---
id: K-20261205T113050Z-float-modal-recursion-precision
statement: "In float32 the two-term impulse-invariant recursion q[n+1] = a1 q[n] + a2 q[n-1] detunes low modes badly at high rates (B0 30.87 Hz: -6.1 cents at 96 kHz, -6.9 at 192 kHz, +132 at 384 kHz); the complex-rotation form z[n+1] = P(z[n] + k f[n]), q = Im z / w_d, errs by about 0.0001 cent with decay error under 1.2 %."
status: current
supersedes: []
tags: [subject:modal-resonator-implementation, domain:audio, tech:cpp, phase:research]
applies_to_version: version-independent
source: { url: "research/spikes/08-precision/output.txt", doi: "", title: "spike 08", locator: "", accessed: "2026-12-05", tier: 1 }
confidence: verified
derived_from: [C-039]
discovered_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:30:50Z
---
Reason: a1 = 2 e^{-gk} cos(wk) sits within float spacing of 2 when w k is about 1e-3.
