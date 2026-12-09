# Pre-mortem round 2

Reviewer: fresh-context T2 agent that wrote no part of the plan. Branch `gen-20261205T104110Z-magnetic-exciter-vst-plan` at bcc2979, 2026-12-09. Protocol: `qualitycoding/skills/protocols/planning-protocol.md` Phase 4 (4.3 "Known risks": each finding is `new` or `residual`; `V-R-0xx` marks a residual whose claimed mitigation is absent, incomplete or wrong).

Severity: **Critical** = the deliverable is unusable or harms the user or their data; **High** = a success criterion fails or major rework is needed; **Medium** = degraded quality or notable rework; **Low** = cosmetic or minor. Likelihood: expected / plausible / remote, with the conditions named.

## What was checked, and how

Read-only checks run in this round (no build of large targets):

- `python3 tests/meta/check_freeze.py` → `freeze manifest OK`; `check_headers.py` → OK; `check_golden.py` with numpy 2.3.5 / scipy 1.16.3 → `golden fixtures reproduce (to 1e-12 relative)`, 332 regime cases. R-002 mitigation works as stated.
- Decimator taps: `scipy.signal.firwin(65, 0.5, window=('kaiser', 9.0))` gives taps[0] = −1.78e-20, taps[1] = −2.53e-5. Simulating the `dsp.h` convention (`y[n] = Σ taps[k] x[2n+1−k]`, `dsp.h` lines 181–182) for a signal that starts at internal sample 600 (host sample 300): first non-zero output at host sample **300**, peak at 316 (used in R-033).
- Oracle (`tools/oracle/mxg_ref.py`, `simulate_single`, 2.5 s, Normal, defaults): Polyphonic guitar E4 fret 22 → −17.6 dBV, fret 23 → −27.8 dBV, **fret 24 → exactly 0 (dominant partial 0)**; Lorentz guitar E4 fret 24 → 0; Polyphonic bass5 G2 fret 24 → 0 (used in R-035).
- Oracle mono capture (`simulate_mono_capture`, spike 03b guitar chord, 6 s) with `drive_gain` 20 000 (D-014's ×10 for Sustainer): tracked string −78.5 dB, others −100.3 / −109.9 dB, identical to the committed ×1 run, so T-CORE-032's bounds are unaffected by the ×10 change (R-041).
- Regime matrix statistics from `tools/oracle/data/regime_matrix.jsonl` (normal vs harmonic tail EMF per case, per-set medians; used in V-R-006).
- GitHub documentation (manually running a workflow, docs.github.com): "To trigger the `workflow_dispatch` event, your workflow must be in the default branch." `main` (a94ae9a) holds only `docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf` (used in V-R-007).

## 4.1 Incident report (six months after release)

The plug-in shipped from the pull request after one listening round. Three complaints dominate the issue tracker. (1) "Harmonic mode is broken at the 12th fret": on guitar with the EBow, every string at fret 12 in Harmonic mode is about 35 dB quieter than the same note in Normal; a player who turned up the monitor to hear it and pressed CC80 back to Normal got a 40–47 dB jump. No test measured Harmonic-mode levels, and demo 05 did not play fret 12. (2) "The top note is dead": E6 on guitar and G3 on bass make no sound at all on Sustainer, Polyphonic and Lorentz, because the driver sits exactly at the fret-24 node. (3) Before release, S-009 had stalled for two days: T-PLUG-006 demanded exact silence for 16 samples after a note-on, which a linear-phase decimator cannot give; the implementer wrote TEST_CHALLENGE.md and waited for an amendment. Earlier, S-001's `bench-spike` dispatch failed with HTTP 422 because `ci.yml` was not on `main`, so the vectorise-early decision (R-007) was taken without its evidence.

## Findings

### R-033 (new) — T-PLUG-006's sample-accurate check cannot pass with the decimator the plan specifies
- **Lens:** technical correctness; implementer misinterpretation; past lessons (L-20261209T160500Z: a test assumed an idealised filter property, same class).
- **Severity:** High. **Likelihood:** expected (deterministic for any implementation that follows D-012 and `dsp.h`).
- **Root cause:** `tests/plugin/test_plugin.cpp` lines 114–128 require `buf.getSample(0, i) == 0.f` for every `i < 300 + latency` (latency 16) after a note-on at sample 300. D-012 (`plan/DECISIONS.md` line 27) and `dsp.h` lines 177–183 specify a 65-tap linear-phase half-band FIR with `y[n] = Σ taps[k] x[2n+1−k]`. Its outer taps are non-zero (taps[1] = −2.53e-5, taps[0] = −1.78e-20), so a signal entering at host sample 300 produces non-zero output from sample 300 (pre-ringing). The peak arrives at 316. Simulated in this round: the first non-zero output is at host sample 300 for both decimator phases. The ADAA1 soft clip after it (D-019) keeps tiny values non-zero. No sketch exercised the plug-in tests: spike 11 covered only the non-engine core.
- **Failure story:** S-009 Done-when requires T-PLUG-006 green on five platforms. A faithful processor and engine fail the first block with about 15 non-zero samples of order 1e-8 in 300..315. The implementer cannot change the frozen test. The options are a TEST_CHALLENGE amendment (a planning round: cold read plus pre-mortem) or a non-compliant hack, such as delaying every note-on by 16 samples or zeroing output, which shifts every note by 0.33 ms and contradicts the reported latency.
- **Mitigation (cost: 1 frozen-test amendment, about 30 min; no new step):** Amend case 1 to (a) require exact zero for `i < 300` only, and (b) require that the output equal a direct `mxg::Engine` render with pluck 1 in which `noteOn(55, 1)` is issued after exactly 300 processed samples (sample-exact equality, the same seed). Optionally (c) require that the absolute peak of samples 300..315 be below 1e-3 × the peak of samples 316..511. Before re-freezing, run the case against a minimal decimator plus pluck sketch, as lesson L-20261209T160300Z's prevention rule demands.

### V-R-006 (residual of R-006, with R-005's absolute-level gap) — Harmonic mode is uncalibrated and untested for level; at the 12th fret it is about 35 dB below Normal, and switching modes jumps up to 47 dB
- **Lens:** audio realism; security / user safety (hearing, speakers); integrity (R-006 is marked "mitigated").
- **Severity:** High. **Likelihood:** expected (the data are committed oracle outputs).
- **Root cause:** D-019's make-up gain M and T-CORE-039 (`test_engine.cpp` lines 403–440; window from `make_golden.py` line 224: `d["mode"] != "normal" … continue`) cover only Normal mode at frets 0 and 12. R-006's level-change guard (proposal 3), the clip gain-reduction test and R-005's absolute floor in the regime assertion were not adopted. From `regime_matrix.jsonl`: EBow guitar fret 12 Harmonic tail EMF is −48.4 to −52.2 dBV on every string, against Normal −3.6 to −15.5 dBV on the same fingerings (differences −36.7 to −46.8 dB). Ten Normal/Harmonic pairs differ by more than 20 dB. With M set from the Normal median (−14.8 dBV becomes −18 dBFS), fret-12 Harmonic notes land near −52 dBFS. T-CORE-030 still passes, because its growth check is relative (`min_growth_db` 3.0–16 dB for these cases).
- **Failure story:** As in the incident report. The 12th-fret harmonic is the most common place to use an EBow's harmonic mode. Demo 05 ("Harmonic mode phrase") is written by the implementer and need not include fret 12. G-LISTEN Q6 asks about level balance only for demos 11, 12 and 09, none of which is required to contain Harmonic at fret 12 (demo 12 sweeps the wheel in Harmonic but at an unspecified fret). The user turns the monitor up to hear the note, then switches to Normal by CC80 or a topology change: the output jumps by about 40 dB to near −4 dBFS RMS. The soft clip bounds the peak at 1.0, not the loudness.
- **Mitigation (cost: 1 oracle spike of about 15 min over existing data plus a few runs, 1 decision, 1 test amendment, 1 demo line):** (1) Spike: explain the fret-12 Harmonic deficit (choosePartial picks 3 at fret 12; check the drive-coil coupling of partial 3 at the clamped EBow position and the pickup coupling at 0.16 m). Decide between a per-mode make-up gain (M(topology, instrument, mode)), a partial choice that accounts for drive coupling, or a documented limitation with a UI hint. (2) Extend T-CORE-039 to Harmonic mode, frets 0/7/12, with a per-case floor, for example ≥ −40 dBFS. (3) Add a frozen check that switching Mode (Normal↔Harmonic) or Topology on a sounding note never raises the 50 ms RMS by more than 12 dB (R-006 proposal 3). (4) D-031: demo 05 must include fret 12 on two strings.

### V-R-014 (residual) — CC80 and MIDI velocity-0 are still untested; TRACEABILITY claims otherwise
- **Lens:** integrity; implementer misinterpretation.
- **Severity:** Medium. **Likelihood:** plausible (needs a processor that mishandles CC80; cold read 3 already found the plan's own text did so once).
- **Root cause:** T-PLUG-006 (`test_plugin.cpp` lines 112–180) covers the note-on position, CC1, CC123 and the pitch wheel. It has no CC80 case and no MIDI note-on with velocity 0. `plan/TRACEABILITY.md` line 12 lists SC-6 "… mod wheel, CC80" as covered by T-PLUG-006. R-014's proposal (b) was not implemented, yet the register says "mitigated: T-PLUG-006".
- **Failure story:** A processor that maps CC80 to the APVTS `mode` parameter (changing the saved state), or that re-pushes `mode` every block and cancels the override, passes S-009. pluginval does not send CC80. The owner's EBow-style harmonic footswitch does not work.
- **Mitigation (cost: 1 frozen-test amendment, can share the R-033 amendment):** Add to T-PLUG-006: CC80 = 127 with `mode` = Normal. After 2.5 s, the dominant partial of guitar string 3 fret 0 is 2 (reuse `dominantPartial`), and `parameters().getParameter("mode")->getValue()` is unchanged. Then CC80 = 0 restores partial 1. Also a MIDI note-on with velocity 0 releases the note. Correct the SC-6 row until then.

### V-R-016 (residual) — "matrix widened" is not true; SC-3 still claims every fingering
- **Lens:** integrity; invalid research assumptions.
- **Severity:** Medium. **Likelihood:** expected (the statement is in the repository now).
- **Root cause:** R-016 is marked "mitigated: matrix widened; C-027 states exact coverage". The matrix (`research/spikes/03-regime/matrix.py` lines 17–21; 332 cases) still has no Sustainer topology and no Bass4. It has no Drive, Position, Scale or pickup variation, and Polyphonic and Lorentz cover only frets {0, 7, 12}. The widening proposed in R-016 (1) was not done. C-027 now states the limits honestly, but `plan/TRACEABILITY.md` line 9 still reads "Normal/Harmonic lock for every fingering". R-016 (3) asked for this to be reworded. Sustainer Harmonic has no test at all (T-CORE-032 is Normal only).
- **Failure story:** The Phase 5 report and README repeat SC-3 as met. A Bass4 string-index error, or a mounted-topology failure at high frets (see R-035, found by this round in a region the matrix does not sample), ships.
- **Mitigation (cost: about 40 min of oracle on 2 cores, re-freeze, 1 sentence):** Either run the widening that R-016 proposed (mounted topologies at frets {3, 19, 22, 23}; Bass4 at frets {0, 7, 12} for EBow and Polyphonic; Sustainer single-note Normal and Harmonic through a single-note `simulate_mono_capture`), or change R-016's status to "accepted (coverage limited as C-027 states)" and reword SC-3 to "every fingering in the regime matrix (C-027)".

### V-R-007 (residual) — the `bench-spike` job cannot be dispatched before `main` has a workflow
- **Lens:** operational realities; implementer misinterpretation.
- **Severity:** Medium. **Likelihood:** expected (`main` at a94ae9a contains only the research PDF).
- **Root cause:** PLAN S-001 action 5 (line 44) says "Add a manual-dispatch job `bench-spike` … dispatch it once". GitHub requires a workflow to be on the default branch for `workflow_dispatch`, and `ci.yml` reaches `main` only at S-INTEGRATE. The same applies to any `workflow_dispatch` tier that S-MUTATE might use for `mutation-install-check` before merge.
- **Failure story:** `gh workflow run ci.yml --ref impl-$RUN` fails. The implementer either skips the measurement, losing the evidence for S-003's "vectorise from the start" fork (R-007's mitigation), or improvises a trigger and logs a deviation. There is no decision rule for this.
- **Mitigation (cost: 2 lines in PLAN and ENVIRONMENT):** Run `bench-spike` on `push` with `if: contains(github.event.head_commit.message, '[bench-spike]')`, the pattern `listening-evidence` already uses. Do the same for `mutation-install-check`, whose S-MUTATE action 1 should name the trigger.

### R-034 (new) — Drive smoothing contradicts "Drive 0 turns the exciter off", and `driveGain` is discontinuous at 0
- **Lens:** implementer misinterpretation; technical correctness; security (host automation).
- **Severity:** Medium. **Likelihood:** plausible (needs an implementer who gates the exciter on the smoothed value, a natural reading of D-021).
- **Root cause:** D-021 (line 71) smooths Drive with a 20 ms one-pole "at the host rate". D-014 (line 35) says that with Drive = 0 there is no bias, no loop and no noise. D-021 also says that values "are stored immediately by `setParam`, so a following `noteOn` uses them". `driveGain(d)` (D-018; `engine.h` line 56) is 0 at d = 0 but 2000 × 10^(−1.2) ≈ 126 for any d > 0. A one-pole smoother starting from the default 0.6 approaches 0 only asymptotically. It reaches float zero only after about 1.7 s (with FTZ), and during that time the loop runs at gain ≥ 126 with the bias on.
- **Failure story:** T-CORE-037 (lines 368–377: `setParam(Drive, 0)`, `noteOn`, require tail RMS < 1e-6 after 2 s) fails, because the bias step and roughly 1.7 s of loop excite the string (D-014 itself notes that the bias transient alone sits only 6 % below this bound). T-CORE-032's "off" run is driven for its first ~1.7 s. The implementer spends one of S-006's two amendment slots (DECISIONS line 102) or tunes the engine. In use, automating Drive from 0.01 to 0 gives a gain step of 126 → 0, which is a click, so R-017 is not fully met.
- **Mitigation (cost: 2 sentences in D-014/D-021; no test change):** "The on/off state follows the raw Drive value (0 = off at once, no bias, loop or noise). Smoothing applies to the electronics gain `driveGain(Drive)` × velocity, from its current value. A smoother whose string is not sounding snaps to its target." Optionally redefine `driveGain` to be continuous at 0, which would be an amendment to T-CORE-052, so only if the owner wants it.

### R-035 (new) — the highest note of each instrument is silent on Sustainer, Polyphonic and Lorentz
- **Lens:** audio realism; invalid research assumptions (the matrix does not sample mounted topologies above fret 12).
- **Severity:** Medium. **Likelihood:** expected (deterministic geometry; verified with the oracle in this round).
- **Root cause:** D-017 places the mounted driver at 0.25 × scale, which equals the sounding length at fret 24 (0.161925 m guitar; 0.2159 m bass). "A coil point beyond the fret (x ≥ sounding length) has zero coupling", so the driver couples nothing, and with Pluck 0 (default) the note is exactly silent. Oracle: Polyphonic and Lorentz guitar E4 fret 24 give EMF ≡ 0, as does Polyphonic bass5 G2 fret 24. Fret 23 is already about 10 dB below fret 22. `allocateString` sends guitar MIDI 88 and bass MIDI 55 to fret 24, because no other string can play them. Related: with the EBow, guitar fret 24 sits 18–20 dB below fret 22 (`regime_matrix.jsonl`: E2 fret 24 −42.3 dBV) because the default neck pickup (0.16 m) lies at that fret's node.
- **Failure story:** The user plays the top note in Polyphonic and hears nothing. No test covers it (T-CORE-030 samples frets 0/7/12 for these topologies; T-CORE-039 frets 0/12). Demo 11 is EBow-only.
- **Mitigation (cost: 1 decision, 1 demo line, 1 G-LISTEN clause; optional oracle run of 12 cases, about 2 min):** Record the limitation as a decision (a real neck-position driver cannot sustain notes fretted at or past it), show "no sustain" on the fretboard strip for frets where the driver is not inside the sounding length, add fret 23/24 notes on mounted topologies to demo 11, and name them in G-LISTEN Q6. Alternatively place the driver at 0.24 × scale and re-run the mounted cases (re-freeze).

### R-036 (new) — make-up gain M has no calibration rule for Sustainer or Bass4 (6 of 12 pairs)
- **Lens:** implementer misinterpretation; audio realism.
- **Severity:** Medium. **Likelihood:** expected (the procedure cannot produce these values).
- **Root cause:** D-019 (line 45) defines M per (topology, instrument) pair. PLAN S-006 action 3 (line 134) computes M only "on the T-CORE-039 case set", which is topologies {EBow, Polyphonic, Lorentz} × instruments {Guitar6, Bass5} (`test_engine.cpp` lines 411–413). Sustainer × 3 instruments and Bass4 × 3 topologies have no rule and no level test. The mono-capture oracle returns pickup displacement, not EMF (see R-041), so no reference level for Sustainer exists.
- **Failure story:** The implementer picks M = 1 for the missing pairs (Default rule), or copies values. Sustainer bass or Bass4 then sits 10–15 dB from the other pairs (bass5 medians are about 15 dB below guitar's), which is the R-006 level jump on a topology switch. No test catches it.
- **Mitigation (cost: 2 sentences, optionally a T-CORE-039 amendment):** D-019: "Bass4 uses Bass5's M for the same topology (identical strings, C-027); Sustainer is calibrated in `calibrate_levels.py` on single-note Sustainer renders of the same fret 0/12 set". Add those cases to T-CORE-039 in the next amendment.

### R-037 (new) — `VoiceView::sounding` has no defined meaning, but three frozen tests depend on it
- **Lens:** implementer misinterpretation.
- **Severity:** Medium. **Likelihood:** plausible (needs the reading "sounding while the release tail rings", which the release design invites).
- **Root cause:** `engine.h` line 79 declares `bool sounding;` without a definition. D-015 makes note-off a damping release (−60 dB in 0.23 s, "never a hard stop"). T-PLUG-006 (lines 142–148) requires every `sounding` to be false about 10.7 ms after CC123. T-CORE-037 requires false immediately after a velocity-0 note-on and true while held. T-PERF-001 requires `sounding=6` after 12 s. D-018's legato rule ("a note on a string that is already sounding re-frets it") also depends on the meaning.
- **Failure story:** An implementer defines `sounding` as "voice active until its level falls below a threshold", so that the release keeps being processed and drawn. T-PLUG-006 then fails 10 ms after CC123 (the string is still about 2.6 dB down). Alternatively, "sounding = key held" makes legato into a released string restart rather than re-fret. Either reading costs a TEST_CHALLENGE or rework.
- **Mitigation (cost: 1 sentence in D-021 or `engine.h`, a header comment that does not change the contract):** "`sounding` = the string holds a note (key down, not released). A releasing string reports `sounding = false` but is still rendered until it falls below −120 dB; legato applies only to a string whose note is held."

### R-038 (new) — T-CORE-039's "peak ≤ 0.9" does not show that the soft clip is inactive
- **Lens:** integrity; audio realism.
- **Severity:** Low. **Likelihood:** plausible.
- **Root cause:** The comment at `test_engine.cpp` line 406 says peak ≤ 0.9 means "the soft clip is not saturating". The peak is measured after the tanh clip: an output of 0.9 means an input of atanh(0.9) = 1.47, which is 4.3 dB of gain reduction. R-006 proposed "gain reduction < 1 dB" (input below about 0.58, output below about 0.52). The window also spans 34.75 dB (level_min_db −37.75 to level_max_db −3.0) against R-006's proposed 24 dB.
- **Failure story:** The loudest default notes (+11.7 dB above the set median, about −6 dBFS RMS) sit in the tanh's audibly compressing region. A heavier-than-expected engine level passes the test while distorting.
- **Mitigation (cost: next amendment, 1 line):** Require peak ≤ 0.5 (clip gain reduction < about 1 dB), or expose the pre-clip peak through a test hook.

### V-R-017 / V-R-018 / V-R-015 (residual, Low) — three "mitigated" items rest on a decision sentence only, and two texts disagree
- **Lens:** integrity; implementer misinterpretation. **Severity:** Low. **Likelihood:** plausible.
- **Root cause:** R-017 (smoothing), R-018 (coalesced recomputation, report-only perf line) and R-015 (position retune) each proposed a frozen or report-only test. None was added: there is no click test, no T-PERF-002 or dense-event perf line in ENVIRONMENT lines 205–219, and no position-sweep regime test. Text conflicts: `engine.h` lines 102–103 say coefficients are recomputed "at the next block boundary", D-021 says "at most once per 32 host samples" (with block size 1 these differ); D-013 (line 30) lists retune triggers "note-on, fret change and bend" without the position change that D-017 adds.
- **Mitigation (cost: comment edits; the tests are optional):** Align the `engine.h` comment and D-013 with D-021 and D-017. Mark R-015, R-017 and R-018 "mitigated by decision; no test", so the owner sees that the behaviour is unverified, or add the proposed report-only perf line (3 workflow lines).

### V-R-021 (residual) — three of the four listening-evidence defects remain
- **Lens:** integrity. **Severity:** Low. **Likelihood:** plausible (at a second G-LISTEN round).
- **Root cause:** ENVIRONMENT line 274 still uses `push -f`, so round N overwrites round N−1. The job has no `needs:`. PLAN S-LISTEN action 2 (line 296) and GATES line 9 still link the mutable branch zip (`refs/heads/evidence/G-LISTEN.zip`) rather than a commit archive. Only the token-in-URL defect (a) was fixed.
- **Mitigation (cost: 3 workflow lines, 1 template line):** As R-021 proposed: no `-f` (fetch and append), the gate records the evidence commit SHA and links `archive/<sha>.zip`, and `needs: [build-test, meta]`.

### V-R-020 (residual) — only the FetchContent part of R-020 was done
- **Lens:** dependency and supply-chain drift; untrusted content. **Severity:** Low. **Likelihood:** remote.
- **Root cause:** `CMakeLists.txt` lines 41 and 59 now pin commits (verified). The CMake 3.22.6 tarball (ENVIRONMENT line 185) still has no hash check, the `golden` job's pip install (line 248) has no `--require-hashes`, and the Mull .deb hash is still trust-on-first-use. The status says "mitigated".
- **Mitigation (cost: 2 lines):** `echo "<sha256>  cm.tgz" | sha256sum -c -` using Kitware's published SHA-256 file; a hashed `requirements-oracle.txt`. Or mark the status "mitigated in part".

### V-R-023 (residual) — stale or unsupported statements remain, and two new ones entered frozen tests
- **Lens:** integrity; past lessons (L-20261209T160300Z frozen-test-outlived-the-decision, recurrence). **Severity:** Low. **Likelihood:** expected.
- **Root cause:** (a) `research/PRIOR_KNOWLEDGE.md` line 309 still says L-20261004T150200Z is applied by "T-META-004 compares constants shared between core headers and golden fixtures"; T-META-004 (`check_workflows.py`) does not. (b) The stale T-PERF-001 figure (0.12–0.19) is not noted in DECISIONS as R-023 (b) asked. (c) New: T-CORE-030's frozen comment (`test_engine.cpp` lines 180–181) still says every case grew ≥ 20 dB, but the criterion is now `min_growth_db` (as low as 3.0 dB) or 10 mV of tail EMF. (d) New: T-CORE-039's comment (line 409) cites `research/spikes/13-levels/output.txt`, which does not exist (spikes stop at 12). The window is in fact computed by `make_golden.py` lines 221–237. (e) R-010's status "tests follow the oracle's full chain" is false: D-023 (line 75) states that the oracle measures EMF at the internal rate.
- **Mitigation (cost: text edits, plus comment fixes at the next amendment):** Correct PRIOR_KNOWLEDGE line 309 to "not applied (R-023)". Add a DECISIONS note on the stale figures and the missing spike-13 path. Fix the R-010 status.

### V-R-025 (residual, Low) — the decision rule still says "re-run once"
- **Root cause:** DECISIONS line 95 begins "re-run once", although the perf job now takes a median of three (ENVIRONMENT lines 217–219) and R-025 asked for "investigate if the median exceeds the target". **Lens:** operational. **Likelihood:** plausible. **Mitigation:** 1 sentence.

### V-R-012 (residual, Low) — mutation runtime is still unbounded for `engine.cpp`
- **Root cause:** R-012's shard rule ("if one shard exceeds 5 h …") and `timeout-minutes` for `mutation.yml` were not added. The fast list now includes T-CORE-038 and the whole engine at `-O0`: about 30 s of audio per mutant (T-CORE-031 6 × 2.5 s, -033 3 s, -035 4 s, -037 about 5.5 s). **Lens:** operational. **Likelihood:** plausible. **Mitigation:** the R-012 (1) decision-rule row and `timeout-minutes: 330` on mutation jobs (2 lines).

### R-039 (new, Low) — demo count: ten in PLAN and GATES, twelve in D-031 and the checks
- **Root cause:** PLAN S-008 action 2 (line 169: "the ten demo event files … 01 … 10"), S-LISTEN action 1 (line 295: "the ten demos") and GATES line 9 ("ten demo WAVs") disagree with D-031 (twelve), `check_render.py` (`len(demos) < 12` fails) and the workflow (line 267: `-ge 12`). **Lens:** implementer misinterpretation. **Likelihood:** plausible. **Failure:** an implementer following S-008 writes ten files, and T-META-005 fails, costing one cycle. **Mitigation:** 3 word edits.

### R-040 (new, Low) — `check_golden.py`'s tolerance is absolute below 1, not relative as documented
- **Root cause:** `abs(x − y) <= 1e-12 * max(1.0, |x|, |y|)` is a 1e-12 absolute tolerance for |x| < 1. The values with magnitude below 1e-12 (taps 1e-19 to 1e-20, pluck amplitudes 2.8e-21) are therefore not compared at all, and values around 1e-6 are compared only to 1e-6 relative, while the docstring and D-023 say "1e-12 relative". **Lens:** integrity. **Likelihood:** remote (needs an oracle change confined to tiny constants). **Mitigation:** `<= 1e-12 * max(abs(x), abs(y)) or abs(x - y) <= 1e-300` (re-freeze at the next amendment), or correct the wording.

### R-041 (new, Low) — the mono-capture oracle omits D-014's ×10 mounted gain and mislabels its output
- **Root cause:** `mxg_ref.py` line 501 applies `mounted_gain` in `simulate_single`, but `simulate_mono_capture` (line 602) uses `ex.drive_gain` only. Its docstring (line 555) says "Returns per-string pickup EMF", but it returns displacement (`out[j, n] = uzp`). This round's re-run with ×10 gain gave identical T-CORE-032 levels, so no bound is affected. The decision rule "compare with the oracle" will still show a gain mismatch to the implementer. **Lens:** implementer misinterpretation. **Likelihood:** plausible. **Mitigation:** note both facts in D-023 (1 sentence; the oracle is frozen).

### R-042 (new, Low) — golden data regenerated under Python 3.13, and `__pycache__` committed to a path that travels to `main`
- **Root cause:** `tools/oracle/__pycache__/*.cpython-313.pyc` are tracked (commit bcc2979), and D-040 sends `tools/oracle/` to `main`. D-001 pins Python 3.12, and the `.gitignore` entry planned for S-001 will not untrack these files. Results agree (T-META-002 passes), but the pin was not followed. **Lens:** dependency drift; integrity. **Likelihood:** expected. **Mitigation:** `git rm --cached tools/oracle/__pycache__`, and record the interpreter used for the regeneration in ENVIRONMENT.

### R-043 (new, Low) — step text left behind by the round-1 edits
- **Root cause:** S-006's actions are numbered 1, 0, 2, 3, 3 (PLAN lines 131–135), so milestone 0 appears after "implement everything". S-MUTATE action 4 (line 275) lists the slow tests as T-CORE-030, -032 and -034, omitting T-CORE-039. **Lens:** implementer misinterpretation. **Likelihood:** remote. **Mitigation:** renumber, and add T-CORE-039 to the list.

### R-044 (new, Low) — MIDI CC normalisation unspecified, while T-PLUG-006 has a 1e-4 tolerance
- **Root cause:** D-018 does not say whether CC1 maps value/127 or value/128. T-PLUG-006 (line 141) requires `exciterFraction` = 0.45 ± 1e-4 at CC 127; /128 gives 0.4473. **Lens:** implementer misinterpretation. **Likelihood:** remote (/127 is the common choice). **Mitigation:** D-018: "CC values map as v/127; pitch wheel (v − 8192)/8192, clamped to [−1, 1]".

## Round-1 mitigations confirmed present and correct

- R-001: D-021 (line 71), `engine.h` lines 112–115, T-CORE-038 (`test_engine.cpp` 380–401, not `[slow]`, so it runs under the sanitizers), T-PLUG-005 (`test_plugin.cpp` 95–110; checks finiteness only, not ≤ 1.0, which is acceptable).
- R-002: `check_golden.py` re-frozen, and it passes here (see R-040 on the tolerance wording).
- R-003 (in part): S-006 milestone 0 (PLAN line 132); two-amendment escalation (DECISIONS line 102).
- R-004: D-017 clamp (line 41), matching the oracle at `mxg_ref.py` line 431. The matrix covers EBow frets 19–24 (guitar) and 20, 24 (bass5); all lock and bloom.
- R-005: D-014 ×10 mounted gain, matching `mxg_ref.py` line 501 and spike 12.
- R-008: decision rule (DECISIONS line 103).
- R-019: ENVIRONMENT line 174. R-022: `timeout-minutes: 90` on all eight ci.yml jobs. R-024: PLAN line 18. R-025: ENVIRONMENT lines 217–219. R-027: GATES line 26. R-032: PLAN line 276.
- `min_growth_db` fixture field vs `tests/core/test_engine.cpp`: consistent (struct at `golden_data.inc`, emitted at `make_golden.py` line 213, used at `test_engine.cpp` line 198); 332 rows equal `regime_case_count`; 330 cases at 2.5 s, 2 at 6 s.
- TRACEABILITY rows exist for T-CORE-038/039 and T-PLUG-005/006 (lines 49–50, 64–65), and PLAN S-006 and S-009 Done-when name them. The only mismatch is SC-6's CC80 (V-R-014).

## Summary

| Severity | expected | plausible | remote | total |
|---|---|---|---|---|
| Critical | 0 | 0 | 0 | 0 |
| High | 2 (R-033, V-R-006) | 0 | 0 | 2 |
| Medium | 4 (V-R-016, V-R-007, R-035, R-036) | 3 (V-R-014, R-034, R-037) | 0 | 7 |
| Low | 2 (V-R-023, R-042) | 7 (R-038, R-039, V-R-015/017/018, V-R-021, V-R-025, V-R-012, R-041) | 4 (V-R-020, R-040, R-043, R-044) | 13 |
| **Total** | 8 | 10 | 4 | **22** |

New: R-033 to R-044 (12). Residual: V-R-006, V-R-007, V-R-012, V-R-014, V-R-015/017/018, V-R-016, V-R-020, V-R-021, V-R-023, V-R-025 (10 entries).

**This round found two High items at `expected` likelihood: R-033 (T-PLUG-006 is unpassable because of decimator pre-ringing) and V-R-006 (Harmonic-mode level about 35 dB low at fret 12, with up to 47 dB jumps on mode switches). No Critical item was found. Under protocol 4.5 the pre-mortem has not converged: both High items need mitigation (one frozen-test amendment, one oracle spike with a decision and test amendment), followed by the cold read and round 3.**
