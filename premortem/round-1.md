# Pre-mortem, round 1 (Phase 4)

- Date: 2026-12-09. Reviewer: fresh-context T2 agent (Claude Opus 5.5), not the plan's author.
- Plan under review: branch `gen-20261205T104110Z-magnetic-exciter-vst-plan` at dd3f107.
- Read: HANDOFF.md and its reading order (PROFILE, ASSUMPTIONS, DECISIONS, PLAN, GATES, ENVIRONMENT, TRACEABILITY, tests/README), `research/claims.json`, `research/PRIOR_KNOWLEDGE.md` (Critical/High checklist and lesson-application table), `research/rounds/*.md`, `research/coldread/*.md`, every frozen test, `tests/meta/*.py`, `CMakeLists.txt`, `src/core/include/mxg/engine.h`, `src/plugin/PluginProcessor.h`, `tools/oracle/make_golden.py`, `tools/oracle/mxg_ref.py` (exciter loop) and the committed regime-matrix data.
- Checks I ran (nothing in the repository was changed apart from `premortem/`; outputs and scratch files lived outside the working tree, and a `__pycache__` created by one run was removed):
  1. Analysis of `tools/oracle/data/regime_matrix*.jsonl`: topology and instrument coverage, frets sampled, tail-EMF levels, growth and bloom. Result: no Sustainer and no Bass4 rows; frets {0, 3, 5, 7, 12, 15, 19}; tail EMF spans 3.3e-5 V to 1.26 V; 15 cases needed 6 s or 10 s runs.
  2. Oracle runs (`simulate_single`, 2.5 s, 96 kHz, defaults, EBow Normal):

     | String, fret | Tail EMF RMS | Growth | Outcome |
     |---|---|---|---|
     | E4 fret 19 | 0.281 V | 94.5 dB | sustains |
     | E4 fret 20 | 4.5e-7 V | 2.6 dB | not established |
     | E4 fret 21 | 1.7e-8 V | decays | silent |
     | G3 fret 22 | exactly 0 | — | silent |

  3. `tools/oracle/make_golden.py` run twice on one AVX-512 machine (numpy 2.5.3), the second time with `NPY_DISABLE_CPU_FEATURES="AVX512_SPR AVX512_ICL X86_V4"`. The outputs differ byte-wise in the Novak flux arrays. The normal run reproduces the frozen `golden_data.inc` exactly, so the frozen fixture is tied to the AVX-512 code path.

---

## 4.1 Incident report: "Six months after release, the plug-in has failed catastrophically, despite perfect adherence to the plan"

**Date of report:** June 2027. **Release:** the pull request from `pr-<run_id>` was merged by the owner in late December 2026 (route `pull-request`, A-015). There is no binary release (A-014). The owner and two people who found the public repository build it themselves.

**Summary.** The plug-in crashed two hosts during offline bounces and corrupted one unsaved session. It is silent or near-silent on several common notes, and its loudness jumps by tens of decibels between exciter types. CI on `main` has been red intermittently since January for reasons unrelated to any code change. Every planned step's Done-when was met and every gate was answered with an allowed response.

**What users hit.**
1. *Crash on bounce (R-001).* The owner's DAW renders offline with 2048-sample buffers after `prepareToPlay(…, 256)`. `processBlock` passed each MIDI-split sub-block straight to `Engine::process`. The engine's per-block scratch and oversampling buffers were sized for 256 host samples (512 internal). The heap was overwritten, and the host crashed after a few seconds of render, losing 40 minutes of unsaved edits. A second host crashed only when "render in place" was used. The crash reports show the faulting frame in `mxg::HalfBandDecimator::process` called from `mxg::Engine::process`, with a corrupted `std::array` size in a neighbouring allocation.
2. *Dead notes at the top of the neck (R-004, R-015).* With the default EBow, C6 to E6 on guitar (and E♭4 to G4 on the bass G string) produce nothing. With the mod wheel pushed up, everything from the 14th fret up on every string goes silent mid-phrase. Users report that "high notes don't work" and that "the mod wheel kills the sound".
3. *Inaudible low bass on the polyphonic sustainer (R-005).* Open B and E on the 5-string, Polyphonic topology: −90 and −82 dBFS after ten seconds. People assumed the bass preset was broken.
4. *Loudness jumps and distortion (R-006).* EBow Harmonic at the 12th fret sits around −50 dBFS. Switching the same patch to Lorentz drives the soft clip into saturation near 0 dBFS, a jump of about 50 dB. One user wrote that they "nearly blew their headphones" after turning up the quiet harmonic patch. The Lorentz and Polyphonic upper strings are audibly fuzzy at default settings.
5. *Mod wheel and CC80 do nothing in some hosts (R-014).* In one DAW the processor re-pushed the `position` parameter whenever the host re-sent an unchanged automation value. The CC1 override was cancelled every block. Nothing tested the processor's MIDI path.
6. *Zipper noise when automating Tone and Volume (R-017), and dropouts while bending (R-018).*

**What the logs and CI show.**
- `golden` (T-META-002) on `main`: red on roughly two thirds of runs since January. The log says "golden fixtures differ from the generator output". The runner's `/proc/cpuinfo` (printed by the perf job in the same workflow) shows AMD EPYC on the failing runs and Intel Xeon with AVX-512 on the passing ones (R-002). The decision rule told the implementer to "restore the pins", which were never wrong.
- `perf-linux-x64`: `realtime_fraction` between 0.22 and 0.29 on identical commits; red about one run in four (R-025, R-007).
- `mutation.yml` weekly full run: cancelled at the 6 h limit every week since January. The job opened one issue per week (R-012, R-022). The owner has since disabled the schedule.
- No job has `timeout-minutes`. One standalone-under-xvfb hang in March consumed 6 h on each of four runners (R-022).

**Which Done-when passed anyway.**
- **S-006** (engine): T-CORE-030 passed on all 276 sampled cases. The matrix samples frets {0, 3, 5, 7, 12, 15, 19}, no Sustainer, no Bass4, defaults only, and its "established" test is relative, so a −90 dB oscillation counts. T-CORE-037 checks the mod wheel's `exciterFraction` value, not the sound at that position.
- **S-009** (processor): T-PLUG-001..003 passed. T-PLUG-003 prepares and processes at 512 samples and sends only a note-on. No CC, no pitch wheel, no oversize buffer.
- **S-011** (full CI): pluginval at strictness 8 passed on four platforms. It does not call `processBlock` with more samples than prepared, and it does not send CC1 or CC80. The run that went green happened to land on an AVX-512 runner, so `golden` passed.
- **S-007** (performance): one green run at 0.23 was recorded. Later runs straddle 0.25.
- **S-008 / S-LISTEN** (demos and gate): T-META-005 passed (format, determinism, peak ≤ 1, not silent). The ten demos, written by the implementer, played frets ≤ 12 with the EBow, a guitar Polyphonic chord, and bass with EBow and Lorentz only. The owner answered `proceed` in round 1. No demo reached a dead region or switched topology at constant settings, and no question asked about level balance or distortion.
- **S-MUTATE**: the first full run was sharded per file. `engine.cpp` ran 5 h 50 min and completed by luck, and the floor was set from it. Every later weekly run timed out.

**Root causes across the incident.**
1. Contracts stated in a header (`n <= maxBlock`) with no matching obligation or test on the caller (R-001).
2. Realism and usability rest on one listening gate whose evidence is chosen by the implementer and has no reference (D-030; R-009). The quantitative tests check only the lock and the bloom on a narrow sample, with no absolute level (R-004, R-005, R-006, R-016).
3. Floating-point fixtures compared byte for byte across CPUs (R-002).
4. Calibration constants with no source (C-028, C-029) are frozen into the golden data, so listening feedback cannot change them without an amendment (R-008).
5. The engine was specified by prose and the oracle and was never sketched in C++ (R-003).

---

## 4.2 Lens-by-lens findings

### Technical correctness
- **R-001 (Critical):** there is no obligation to chunk host buffers to `maxBlock`, and no test of oversize blocks.
- **R-003 (High):** the engine is unsketched. It is the largest residual risk, as cold reads 3 and 4 also said.
- **R-010 (Medium):** the regime and bloom bounds come from oracle EMF or displacement, but the tests measure output after the network, decimator and clip.
- **R-019 (Medium):** T-CORE-034 never runs under ASan/UBSan, and T-RT-001 does not exercise D-021's worst-case sizing.
- The frozen tests themselves are internally consistent with D-012..D-022 as now worded. I found no test that a correct implementation could not pass, beyond the marginal cases of R-010.

### Dependency and supply-chain drift
- **R-002 (High):** numpy's run-time SIMD dispatch makes T-META-002 CPU-dependent. **Verified.**
- **R-020 (Medium, remote):** JUCE and Catch2 are fetched by mutable tag although D-001 records commits; the Kitware CMake tarball is executed without a hash; the Mull .deb hash is trust-on-first-use; pip installs have no hashes.
- **R-026 (Low):** runner-image drift.

### Invalid research assumptions
I reviewed every claim whose confidence is not `verified` or `corroborated`: C-028, C-029, C-030, C-036 and C-037. These are the only five.

| Claim | Confidence | What the plan rests on | Finding | Risks |
|---|---|---|---|---|
| C-028 | inferred | η = 0.02 gives sub-millimetre amplitudes and a guitar EBow bloom of 1.2–1.7 s | No external calibration target. Bloom depends on the arbitrary noise floor. The same calibration leaves poly bass at −90 dBV and spreads levels by about 92 dB. | R-005, R-006, R-008 |
| C-029 | inferred | Force ∝ (μ/μ_D3)^0.5 keeps the slower bass bloom while every string sustains | "Every string sustains" holds only by the relative growth test. Poly bass5 open B0 and E1 take 8–9 s and stay near −85 dB. The exponent is an owner calibration that the freeze makes expensive to change. | R-005, R-008 |
| C-030 | single-source | String core 0.17–0.27 of a 2.1 GHz core (guitar6, 96 kHz); target at risk | Two noisy runs on one machine. The whole engine was never measured. Bass5 and 192 kHz internal are beyond 0.5 for the core alone and are not gated. | R-007, R-025, R-018 |
| C-036 | inferred | T60 8 s / 1 s defaults | Exposed as parameters; it affects tails and loop margin. | R-030 |
| C-037 | single-source | EBow coil values (2.5 mH, 24 Ω; sense roll-off 2 kHz) | Sets `loopLagRad`; the lock is robust, but attack and brightness realism are unverifiable. | R-031 |

Also checked among the stronger claims:
- **C-027** (verified) is overstated in its own text: "each with growth ≥ 20 dB and bloom within 2.0 s" is false for 15 cases (R-023). Its scope is narrower than SC-3: no Sustainer, no Bass4, 7 of 25 frets, defaults only (R-016). Frets ≥ 20 on the EBow are silent (R-004, verified).
- **C-009** says the plan sets `--mutation-score-threshold 0`; the plan does not (R-032).

### Implementer misinterpretation
- **R-001:** the processor calls `process` with an oversize buffer.
- **R-014:** MIDI glue. The plan text itself once re-pushed every value per block, and nothing tests it.
- **R-015:** a position change does not re-derive the target partial or the polarity, because D-013 lists only note-on, fret change and bend.
- **R-008:** the G-LISTEN iterate path conflicts with the frozen oracle.
- **R-032:** the Mull threshold flag.
- The remaining guesses from cold read 4 L-9 were resolved in dd3f107 (seed fixed at `prepare()`, velocities 0..1 in the event format, tail 1.0 s, bus layouts).

### Integrity (plan claims against evidence)
- **R-023 (Medium):**
  - C-027 wording;
  - the stale T-PERF-001 header figure;
  - PRIOR_KNOWLEDGE claims T-META-004 cross-checks header and fixture constants (it does not, so lesson L-20261004T150200Z is unapplied);
  - HANDOFF's "T-META-002 passes at hand-over" holds only on AVX-512 hosts.
- **R-021 (Medium):** evidence for G-LISTEN is force-pushed to a mutable branch, and the gate links a branch zip, so what the owner hears may not be the commit recorded.
- **R-032:** a claim describes a plan action that does not exist.

### Past lessons (sampled: all 4 Critical and all High rows of the checklist)

| Lesson (severity) | Plan's application | Would it recur? | Risk |
|---|---|---|---|
| PK-001 unique job names (Critical) | applied (D-005) | no | — |
| PK-002 checks run against fail and pass inputs (Critical) | applied for meta checks | partly: `check_golden` was never run on a different CPU | R-002 |
| PK-003, PK-004 (Critical) | applied or N/A | no | — |
| PK-011 CI guard shown passing on a known-good run (High) | S-001/S-011 | the golden guard's pass depends on the runner | R-002 |
| PK-015 glue untested below pure helpers (High) | "T-PLUG-* execute the processor" | **yes**: no MIDI or CC or oversize-block path is executed | R-014, R-001 |
| PK-018 / PK-029 oracle on the test's exact input (High) | golden from the oracle | **yes**: different signal chain (cold reads 2–3, still open) | R-010 |
| PK-021 frozen metric names the audible property (High) | README rule | **yes**: the "established" metric admits −90 dB | R-005, R-006 |
| PK-030 simulate every (fingering, mode) (High) | spike 03, 276 cases | **yes**: frets 20–24, Sustainer and Bass4 missing | R-004, R-016 |
| PK-031 control mapping run across its full range (High) | `driveGain` and `positionFraction` values frozen | **yes**: behaviour across Position (wheel → 1) and velocity never simulated | R-015, R-028 |
| PK-027 / PK-028 figures measured before stated (High) | spike 04b | partly: whole-engine cost unmeasured | R-007 |
| PK-037 sketch every declared function (High) | spike 11 except Engine | **yes**, recorded as R-003 | R-003 |
| PK-038 header default vs fixture (High) | claimed via T-META-004 | **yes**: the claimed check does not exist | R-023 |
| PK-050 timeout from collection size (Medium) | checklist only | yes: no `timeout-minutes` | R-022 |

### Untrusted content
- **R-020:** unhashed downloads and mutable tags.
- **R-024:** new store lessons are appended at S-000 without the Rule 16 screen.
- **R-021:** a credential in a URL in the evidence job.
- The pluginval zips are hash-checked (good). External skills are read at a pinned commit (good). The Apache licence text is fetched as text only.

### Integration
- The route is `pull-request` with the owner merging (A-015, D-003): recorded.
- G-LISTEN `stop` routes the work to stay on `impl-<run_id>` via BLOCKED.md: recorded.
- **R-027 (Low):** G-PERF `stop` lacks the "S-RETRO and S-KNOW still run" clause, so a halted run could end without its closing steps.
- `evidence/G-LISTEN` is an orphan branch that stays on the public remote by design (D-002/D-030). It holds only the plug-in's own renders.
- No work is left off the default branch without a recorded decision, apart from R-027's gap.

### Scale and performance (25 % target, C-030)
- **R-007 (High, plausible):** the margin is unknown, and bass and 96 kHz sessions are ungated.
- **R-025 (Medium):** single-shot measurement noise of about ±30 %.
- **R-018 (Medium):** event-driven recomputation spikes are outside the steady-state harness.

### Security (state parsing, MIDI floods, host automation)
- State parsing is well covered (T-CORE-053/054 and T-PLUG-002: header, NUL, oversize, NaN or inf, junk, random soup), so there is no new risk there.
- **R-001 (Critical):** oversize host buffers.
- **R-018:** MIDI floods and dense controllers cost CPU.
- **R-017:** automation clicks.
- **R-019:** hostile tests are not under the sanitizer.
- **R-006:** a sudden loud output after a topology switch is a user-safety issue (hearing and speakers).

### Operational realities
- **R-011 (Low):** `macos-15-intel` retirement in Fall 2027.
- **R-012 (Medium):** Mull runtime against the 6 h job limit, and the install is unverified.
- **R-022 (Medium):** no job timeouts.
- **R-025:** perf flakiness on `main`.
- **R-002:** `golden` flakiness on `main`.
- **R-026:** image drift.
- **R-013 (Low):** pluginval is waived on Linux arm64.
- Maintenance burden for a hobby project (A-019): eleven CI jobs per push, plus the weekly mutation run that opens issues on failure. Without R-002, R-012, R-022 and R-025 fixed, the owner will mostly see red CI that says nothing about the code.

### Audio module lenses
- **Realism without references (D-030), R-009 (High):** the evidence the gate sees is chosen by the implementer, and the iterate procedure cannot run as written without a reference.
- **Calibrations judged only by listening (D-014), R-008 (High):** any change requested at G-LISTEN collides with the freeze.
- **Level balance, R-006 (High):** a spread of about 92 dB, and the clip is active at defaults.
- **Coverage, R-004, R-005, R-016:** dead and near-dead notes.
- **Position sweeps, R-015.**
- **Velocity, R-028:** it barely changes loudness.
- **Raw modes, R-029:** accepted by design.

---

## Summary

32 risks: **1 Critical, 9 High, 13 Medium, 9 Low**.

| Severity | expected | plausible | remote | total |
|---|---|---|---|---|
| Critical | 0 | 1 | 0 | 1 |
| High | 5 | 4 | 0 | 9 |
| Medium | 3 | 9 | 1 | 13 |
| Low | 2 | 5 | 2 | 9 |
| **Total** | 10 | 19 | 3 | **32** |

Accepted as they stand: R-011, R-013, R-026, R-029, R-030, R-031. All other rows have a proposed mitigation with its cost.

The known risks the planner asked me to include are all real:
- R-003: engine not sketched.
- R-007: CPU target margin.
- R-008: calibrations judged only by listening.
- R-010: regime tests measured on output against oracle EMF.
- R-012: Mull install unverified, plus runtime.
- R-013: pluginval missing on Linux arm64.
- R-011 keeps the number that `research/rounds/round-2.md` gave the `macos-15-intel` risk.

Mitigations that need a re-freeze (amendment or Phase 2 re-entry) before hand-over:
- R-001 and R-014: new T-PLUG tests.
- R-002: golden generation and check.
- R-004, R-005, R-010 and R-016: oracle re-runs and an absolute-level criterion.
- R-006: level-window test.
- R-015, R-017, R-018 and R-019: one test each.

The rest are text, workflow or decision edits.
