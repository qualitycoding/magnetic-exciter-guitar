# Pre-mortem round 3

Reviewer: fresh-context T2 agent that did not write the plan. Branch `gen-20261205T104110Z-magnetic-exciter-vst-plan` at 5ae8b4b; round-2 response checked with `git diff bcc2979 5ae8b4b`. Severity and likelihood use the definitions in `premortem/RISK_REGISTER.md`. No plan file other than this one was edited.

## What was checked, and how

- `sha256sum -c tests/FROZEN_MANIFEST.sha256`: all OK. `make_golden.py` re-run with `/home/claude/venv/bin/python` (3.13, numpy 2.3.5): output byte-identical to `tests/golden/golden_data.inc`.
- T-CORE-039 against the oracle data: per-set medians and spreads recomputed from `regime_matrix*.jsonl`. The pickup network (D-016 defaults, Tone 1) was evaluated analytically at each case's dominant-partial frequency to see whether the engine's post-network output can move a set's calibrated median compared with the oracle's EMF.
- T-PLUG-006 CC 80 case: the oracle was run (`simulate_single`, guitar6 string 3 fret 0, EBow, Normal and Harmonic, 2.45 s, the test's block count) and the test's zero-crossing estimator applied to the last 0.5 s.
- D-013/R-035 lock exception: the oracle was run on Polyphonic and Lorentz, guitar E4 (string 5), Harmonic, frets 19–23 (2.5 s each). The matrix has none of these frets.
- Listening-evidence job: its git sequence was run locally against a bare repository (first run creates the orphan branch; second run fetches, replaces the tree, commits and pushes without force).
- D-017 mounted clamp compared with `mxg_ref.py` lines 431–437; LOCK_EXCEPTIONS (`make_golden.py:198`) compared with D-013, D-023 and C-027; D-021 `sounding` compared with T-CORE-037, T-PLUG-006 and T-PERF-001.

## Round-2 response: verified

| Item | Result |
|---|---|
| T-CORE-039 feasibility (per-set calibrated median ±6 dB, window −54.3..−3 dBFS, peak ≤ 0.9) | **Feasible.** The network changes every case by −0.4..+0.4 dB, so a faithful engine's set medians differ from the golden medians by at most 0.1 dB (computed). Each set has the size the test iterates (guitar6 12, bass5 10). Python's `statistics.median` and the test's two-middle average agree. The slow-bloom cases in the sets bloom to 70 % by 1.9 s, so a 4 s render is close to steady state. Consistent with D-019 and PLAN S-006 action 4 (`min(−18 − median, −9 − max)`). |
| T-PLUG-006 onset (exact silence before sample 300, sound from 316, latency 16) | **Feasible.** At 48 kHz the internal rate is 96 kHz, and D-012 gives a 65-tap half-band with latency 16. The note-on at host sample 300 is internal sample 600. A causal decimator's output at host sample 299 uses internal samples ≤ 599, all zero (no note, no noise: D-013), and ADAA1 tanh maps 0 to 0. With Pluck = 1 there is output from the event onward. |
| T-PLUG-006 CC 80 (octave ±20 cents, APVTS `mode` stays 0) | **Feasible.** Oracle: Normal 196.020 Hz, Harmonic 392.102 Hz by the test's estimator, a difference of 1200.3 cents. Partial 2 holds the whole tail (others below −34 dB), and the Harmonic case blooms to 70 % at 1.11 s, well before the 1.95–2.45 s window. The expected octave is right. |
| D-017 mounted clamp vs oracle | **Consistent.** `min(0.25·scale, 0.9·L − 4.65 mm)`, and `coil_width/2` = 4.65 mm in `mxg_ref.py`. The clamp is active from about fret 22 on guitar. |
| LOCK_EXCEPTIONS vs D-013/D-023/C-027 | **Consistent for the sampled frets**: two cases, and the generator fails if they change. The exception is narrower than its own cause, though; see R-046. |
| D-021 Drive gating and `sounding` | **Consistent** with T-CORE-037 (velocity 0, Drive 0 exactly silent, wheel case), T-PLUG-006 CC 123 and T-PERF-001 (held notes). Side effects: R-047 and R-048. |
| Listening-evidence job | **Correct.** It is append-only, sends the token in a header, `needs: [build-test, meta]` names real job ids, and `concurrency` serialises runs. Tested locally. Error handling is coarse; see R-051. |
| Twelve demos, archive/<sha> zip link, bench-spike on push, mutation timeouts, S-006 numbering | Present and consistent across PLAN, GATES, DECISIONS and ENVIRONMENT. No stale "ten demos", `refs/heads` zip URL or `[-24, -12]` text remains. |

## Findings

### R-045 — Switching mode mid-note steps the make-up gain by up to 9.3 dB while the old partial is still ringing, and the soft clip saturates for seconds
- **Lens:** audio realism; security / user safety (sudden loudness); MIDI/automation abuse.
- **Severity:** Medium. **Likelihood:** expected whenever CC 80 or Mode automation flips Normal→Harmonic on a sounding note. On a real EBow this switch is a core playing gesture.
- **Root cause:** D-019 (`plan/DECISIONS.md:45`) makes M depend on the mode family, and D-021 (`:71`) smooths OutputGain, Volume, electronics gain and PickupPosition but not M. D-018 makes CC 80 call `setParam(Mode, …)` at once. Computed from the golden data: M_Harmonic − M_Normal = +9.3 dB (EBow guitar6), +5.3 (Polyphonic guitar6), +4.2/+4.5 (bass5 EBow/Polyphonic). Normal's loudest case is calibrated to −9 dBFS RMS. Round-2 proposal V-R-006 (3), a guard that a Mode switch never raises the 50 ms RMS by more than 12 dB, was not adopted. The round-2 fix created this mechanism.
- **Failure story:** The user sustains open E4 with the EBow in Normal at about −9 dBFS RMS and presses the CC 80 footswitch. M jumps by +9.3 dB immediately. Partial 1 is no longer the loop target but decays only at its natural rate (T60 of several seconds), so the output sits near 0 dBFS RMS and the ADAA tanh clips audibly for 1–3 s while partial 2 blooms. Switching back drops the level 9 dB in one sample, which clicks. T-CORE-039 renders each mode from note-on, and T-PLUG-006 starts the CC 80 case before the note, so no test sees a switch on a sounding string.
- **Mitigation (cost: 2 decision sentences, 1 frozen test through the amendment machinery, about 1–2 h):** (1) D-019: apply M per string to the string's pickup EMF before summing (the network is linear, so this is equivalent). Each string keeps the M of the mode family in force at its note-on until its next note-on; alternatively, ramp a string's M over 1 s on a mode change. (2) New frozen T-CORE case: EBow guitar6 E4 open, Normal, 3 s; `setParam(Mode, 1)`; over the next 2 s the peak stays ≤ 0.9 and no 50 ms RMS exceeds the pre-switch RMS by more than 6 dB.

### R-046 — Mounted-topology Harmonic on guitar E4 locks to partial 3 from fret 20–21 upward, not only at fret 24, and drops 10–15 dB; the plan records only fret 24
- **Lens:** invalid research assumptions; integrity (C-027 "two exceptions"); audio realism.
- **Severity:** Medium. **Likelihood:** expected. The behaviour is deterministic in the oracle, and a faithful engine reproduces it.
- **Root cause:** D-013 (`plan/DECISIONS.md:30`) and `make_golden.py:195–198` describe the exception's cause as partial 2 lying beyond the 2 kHz sense roll-off. E4's partial 2 already passes 2 kHz at fret 20 (2.09 kHz), but the mounted matrix samples only frets 0/7/12/24. Oracle runs in this round (E4, Harmonic, 2.5 s):

  | fret | Polyphonic dominant / tail dBV | Lorentz dominant / tail dBV |
  |---|---|---|
  | 19 | 2 / −19.9 | 2 / −22.4 |
  | 20 | 2 / −20.6 | **3** / −33.5 |
  | 21 | **3** / −30.0 | **3** / −32.8 |
  | 22 | **3** / −31.6 | **3** / −34.4 |
  | 23 | **3** / −35.3 | **3** / −38.1 |

  D-013's target rule still names partial 2 at these frets, so the band-pass is centred on a partial the loop does not sustain.
- **Failure story:** A player runs a Harmonic phrase up the E string on the Polyphonic or Lorentz topology. Between fret 19 and 21 the sustained note jumps from the octave to the twelfth and drops 10–15 dB. The plan calls this an isolated fret-24 artefact, so G-LISTEN Q6 primes the owner to dismiss it. Demo 11 does not say that it plays frets 22–24 in Harmonic. T-CORE-030 has no case there, so S-006 is green.
- **Mitigation (cost: about 1–2 h, 1 re-freeze):** (1) Decide the rule rather than discover it. For example, D-013 picks partial 3 on the mounted topologies when f₂ is above 0.95 × the 2 kHz sense roll-off, so the band-pass is centred on the partial that locks (this may also restore level). Otherwise state the fret range of the exception (guitar E4 frets 20/21–24). (2) Re-run the oracle for mounted topologies at frets 19–23 on the top two strings of both instruments, Normal and Harmonic (about 40 cases, about 15 min on 2 cores). Add them to `regime_matrix.jsonl`, replace LOCK_EXCEPTIONS with the rule, and re-freeze. (3) Update C-027, the SC-3 case count and G-LISTEN Q6. Demo 11 plays frets 19–24 in Harmonic on Polyphonic and Lorentz.

### R-047 — Drive crossing zero switches the bias force and the loop without a ramp
- **Lens:** audio realism (automation).
- **Severity:** Low. **Likelihood:** plausible (Drive automation to 0 as a fade-out gesture).
- **Root cause:** D-021 (`plan/DECISIONS.md:71`) turns bias, loop and noise on or off from the raw Drive value. D-014 (`:35`) ramps only at note-on and note-off. `driveGain(0⁺)` ≈ 132 against 0 at 0 (R-034's discontinuity). The electronics-gain smoother therefore never reaches 0 before the hard cut.
- **Failure story:** Automating Drive from 0.3 to 0 cuts a loop that is still sustaining. Raising it from 0 applies the bias as a step. Estimate: bias force K·i² / g² ≈ 1.6 × 10⁻⁴ N gives about 0.3 µm of static deflection, about 55 dB below a sustained 0.19 mm note, so the thump is faint. The abrupt end of sustain is audible as a change of envelope, not a click.
- **Mitigation (cost: 1 sentence):** D-014: "a Drive transition across 0 on a sounding string uses the same 30 ms engage/disengage ramp as note-on/off". No test is needed.

### R-048 — T-PERF-001's "6 sounding" check no longer shows that the loops are running
- **Lens:** integrity; past lessons (L-20261101T041800Z: a harness must exercise what it reports).
- **Severity:** Low. **Likelihood:** remote (T-CORE-030 separately requires the Polyphonic loops to work).
- **Root cause:** D-021 now defines `sounding` as "holds a note" (`engine.h` VoiceView). `tests/perf/perf_main.cpp:22–37` therefore passes its `sounding != 6` guard with six held notes whatever the engine renders. Its comment says "so every loop has bloomed".
- **Failure story:** An optimisation that skips the exciter for strings whose level is below a threshold, or a Polyphonic regression found later, gives a fast, near-silent perf run that reports green.
- **Mitigation (cost: frozen-test amendment, 10 min):** Also require the RMS of the last measured 0.5 s to be at least −40 dBFS, or each `view().strings[s].level` to be above a floor.

### R-049 — D-018 does not say how the "last value pushed" starts, so a CC 80 or CC 1 override sent in the first block can be cancelled
- **Lens:** implementer misinterpretation.
- **Severity:** Low. **Likelihood:** plausible; T-PLUG-006's CC 80 case (CC at sample 0 of the first block) catches it, so the cost is rework only.
- **Root cause:** D-018 (`plan/DECISIONS.md:41`) says the plug-in pushes only changed values. It does not say that `prepareToPlay` (or the first block, before any event) pushes and records every parameter, nor whether changed values are pushed before or after the events at a sub-block start.
- **Mitigation (cost: 1 sentence):** "`prepareToPlay` pushes every parameter and records it; each sub-block pushes changed values before handling the MIDI events at its start."

### R-050 — Text inconsistencies left by the round-2 edits
- **Lens:** implementer misinterpretation.
- **Severity:** Low. **Likelihood:** plausible.
- **Root cause and fix (cost: 3 edits, 10 min):**
  - (a) D-019's formula still reads `M(topology, instrument)` (`plan/DECISIONS.md:45`), while the next clause says per (topology, instrument, mode family).
  - (b) `make_golden.py:231` says the −9 dBFS cap means "soft-clip gain reduction under 1 dB"; the frozen test comment (`tests/core/test_engine.cpp:408`) says "under 4.3 dB" for peak 0.9. State which bound is the requirement (R-038).
  - (c) D-017 now clamps the mounted driver per string, so the driver position differs between strings at high frets. "`exciterFraction` is the driver position / open scale" no longer names a single value for Polyphonic or Lorentz; say "the unclamped 0.25" or "the most recently played string's".

### R-051 — The listening-evidence job treats every fetch failure as "branch absent"
- **Lens:** operational realities.
- **Severity:** Low. **Likelihood:** remote (transient network or authentication failure).
- **Root cause:** `plan/ENVIRONMENT.md:277–280`: `if git … fetch …; then … else git checkout --orphan …`. A failed fetch for any reason creates an orphan commit, and the non-force push is then rejected as non-fast-forward. In `git checkout … && git rm …` and `git add . && git commit …`, a failure before the last command does not stop `set -e`; the job then fails later with "src refspec … does not match any". This fails safe: earlier rounds' history is never lost. The cost is a confusing red job.
- **Mitigation (cost: 3 lines):** Test for the branch with `git ls-remote --exit-code --heads "$URL" evidence/G-LISTEN` (exit 2 = absent, anything else = abort). Put each command of the `&&` chains on its own line.

### R-052 — Raw modes reuse their family's make-up gain with no level data
- **Lens:** audio realism.
- **Severity:** Low. **Likelihood:** plausible.
- **Root cause:** D-019 groups Raw normal with Normal and Raw harmonic with Harmonic. The raw loop has no regime guarantee (D-013, C-026), and no raw-mode level was ever measured. Only T-CORE-034's |out| ≤ 1 applies.
- **Failure story:** Raw harmonic locks to a high partial on some strings and sits 20+ dB away from the Harmonic calibration, either clipped or nearly inaudible. R-029 (accepted) covers the lock behaviour, not the level.
- **Mitigation (cost: 1 sentence):** Add "Raw-mode levels are not calibrated" to G-LISTEN Q5, and demo 10 plays the same strings in Normal and Raw normal back to back.

## Summary

| ID | Description | Lens | Severity | Likelihood |
|---|---|---|---|---|
| R-045 | Mode switch mid-note steps M by up to +9.3 dB with the old partial ringing; clip saturates for seconds | audio realism; safety; automation | Medium | expected |
| R-046 | Mounted Harmonic on E4 locks to partial 3 from fret 20/21, not only fret 24; −10..−15 dB; plan records fret 24 only | research assumptions; integrity; realism | Medium | expected |
| R-047 | Drive crossing 0 switches bias and loop without a ramp | audio realism | Low | plausible |
| R-048 | T-PERF-001 "6 sounding" is met by held notes; does not show the loops run | integrity; lessons | Low | remote |
| R-049 | Start-up value of "last pushed" unspecified; first-block overrides can be cancelled | misinterpretation | Low | plausible |
| R-050 | D-019 formula, clip-reduction comments, mounted `exciterFraction` inconsistent | misinterpretation | Low | plausible |
| R-051 | Evidence job: any fetch failure leads to orphan, then a rejected push; `&&` chains under `set -e` | operational | Low | remote |
| R-052 | Raw modes reuse family M with no level data | audio realism | Low | plausible |

Counts: Critical 0, High 0, Medium 2, Low 6. Every round-2 mitigation checked was present and correct (table above); no V-R item failed verification.

**No Critical or High item was found in this round.**
