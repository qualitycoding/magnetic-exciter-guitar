# Research round 2 (2026-12-05)

Steps: R5 (adversarial pass by a fresh-context T2 agent; report in `round-2-adversarial.md`), R3 on its findings, R6 (spikes 03 re-run, 04b, 09 and 10).

## R5 findings and what was done

| Finding (R5) | Verdict | Action |
|---|---|---|
| (e) EBow position as a fraction of the sounding length is unphysical; the guide holds the EBow near the neck pickup | accepted | D-017 changed: EBow fixed at a fraction of the **open** scale (default 0.30 → 0.194 m guitar, 0.259 m bass); mode weights are zero beyond the fret; matrix re-run (spike 03, second run) |
| C-033 margin "> 10 dB after 2.5 s" not met | accepted | C-033 reworded to the 6 s measurement (spike 03b long run); T-CORE-032 already uses 6 s |
| C-016 "non-negative" clause false at E4 fret 19 (σ₀ < 0 when T60_high < T60_low/h²) | accepted | C-016 reworded: σ₁ ≥ 0 always; σ₀ may be negative while every γ_p > 0; D-015 states it; T-CORE-002's sign checks apply only to its listed cases, which satisfy the condition |
| C-027 counted still-growing cases as locked | accepted | matrix runs 2.5 s and records growth; make_golden rejects any case with growth < 20 dB or 70 % bloom > 2.0 s |
| C-029 mass scaling contradicts research document s.1; wrong for Lorentz | partly accepted | D-014: exponent 0.5 (spike 10) keeps the document's slower bass bloom while every string sustains; Lorentz force itself is mass-independent, the per-string current trim carries the exponent. Listed for the owner in the Phase 5 report |
| C-028 efficiency 0.02 not pinned by a source | accepted | C-028 downgraded to `inferred` calibration; the `Drive` and `DriverBandwidth` parameters expose the trade-off; realism judged at G-LISTEN |
| C-030 benchmark timed unstable (NaN) coefficients | accepted | spike 04b uses real coefficients, complex-float state, flush-to-zero; C-030 replaced |
| Float32 modal recursions lose pitch; use double | rejected for the chosen form | spike 08 shows the loss is a property of the two-term recursion; the complex-rotation form in float errs by 0.0001 cent (C-039); T-CORE-020 gates it |
| Denormals 60× slower without flush-to-zero | accepted | D-021: flush-to-zero/denormals-are-zero set at the start of `Engine::process` (x86 MXCSR, arm64 FPCR.FZ), and `juce::ScopedNoDenormals` in `processBlock` |
| ubuntu-24.04 image has clang 16-18 only | accepted | S-MUTATE installs `clang-19` and `llvm-19` from Ubuntu 24.04 universe before Mull |
| pluginval v1.0.4 has no Linux arm64 binary | accepted | D-005: pluginval runs on the four other jobs; the arm64 Linux job is waived for pluginval only (D-007) |
| Mull 0.39.1 has `--mutation-score-threshold` (default 100) | noted | the gate still reads the SQLite report (skill mutation-testing-in-ci s.3); the runner flag is set to 0 so the runner itself does not decide |
| macos-15-intel ends with the macOS 15 image in Fall 2027 | noted | risk R-011 (low) |
| (d) sense sign opposite to the document's literal Faraday sign | accepted | D-013 states it as a decision with the spike 03 evidence |
| Oracle: `set_fret` reset `qm1`; unused `leak_m0`; sense coil reuses the SSL-5 fit | accepted | fixed in tools/oracle/mxg_ref.py; leakage not modelled (A-022); sense-coil shape recorded as assumption A-022 |
| JUCE licence not in the claim register | accepted | C-040 |

## Sources checked
The R5 agent's sources are listed in `round-2-adversarial.md` (Sources checked). Sources opened by the planner in this round:

| Source | Accessed | Outcome | Reason |
|---|---|---|---|
| research/spikes/* (own spikes) | 2026-12-05 | used | not external |
