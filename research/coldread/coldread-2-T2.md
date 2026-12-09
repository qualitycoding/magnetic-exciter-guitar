# Cold read 2 (T2, protocol 3.6 step 2): magnetic-exciter-guitar, branch gen-20261205T104110Z-magnetic-exciter-vst-plan

Read: HANDOFF, plan/*, tests/README.md, research/PRIOR_KNOWLEDGE.md, every frozen test, golden_data.inc, dsp.h, engine.h,
src/plugin/*.h, CMakeLists.txt, and tools/oracle + spike outputs as background. I ran check_freeze, check_headers and
check_workflows (all exit 0), plus two throwaway numeric checks in /tmp (float-P modal error; decimator overshoot).
Nothing in the repository was modified.

## A. Critical: frozen tests that a correct implementation cannot pass, and jobs that can never go green

C1. **T-CORE-002 contradicts its own fixture and D-015.** tests/core/test_tables_blocks.cpp:64 runs `CHECK(s0 >= 0.0)` for
every `golden::damp_cases` row. golden_data.inc:33 holds `{30.0, 0.1, 0.3238, 2, -22.718839584207913, ...}`, where s0 is
negative. D-015 (DECISIONS.md:37) explicitly allows a negative σ₀. So a correct `dampingFromT60` fails T-CORE-002 at S-002.
The comment's "physical sign" claim is also false, which breaks PK-017.
*Fix:* amend the test to check `s1 >= 0` and `s0 + s1*lambda_1 > 0` (γ₁ > 0), or drop row 4. Re-freeze.

C2. **T-CORE-034, T-PLUG-003 and T-META-005 ask for |out| ≤ 1.0, but D-019 puts the soft clip before the decimator.**
D-019 (DECISIONS.md:45) says "|out| ≤ 1.0 by construction", but the 65-tap half-band has Σ|h| = 1.676. I fed tanh(16·sin)
at 96 kHz through `golden::halfband_taps`. The decimated peaks were 1.000056 at 330 Hz, 1.0218 at 1 kHz and 1.031 at
2 kHz. T-CORE-034 (test_engine.cpp:298) uses +24 dB OutputGain with Drive 1 at host rates of 96 kHz and below, so a
D-019-faithful engine overshoots 1.0. *Fix:* change D-019 so the ADAA-tanh (or a final clamp) runs after decimation at
the host rate. No test needs to change.

C3. **The `alpine` job can never pass.** ENVIRONMENT.md:66-68 sets the workflow-wide default `shell: bash`. The first
alpine step, `apk add ... bash` (line 189), therefore tries to run under bash, which is not in `alpine:3.22` yet.
*Fix:* add `shell: sh` to that step. Also check that checkout v7's node runtime runs on musl. If not, install with
`apk` and use `git clone`.

C4. **T-META-002 (job `golden`) will fail on the S-INTEGRATE pull request.** make_golden.py:183-186 globs
`research/spikes/03-regime/*.jsonl`. D-040 and S-INTEGRATE (PLAN.md:311) delete `research/` from `pr-$RUN`. With no
records, `regime_cases` comes out empty, the bytes differ and the job goes red. S-INTEGRATE's "every check green" is then
impossible, and later runs on `main` fail too. *Fix:* move the matrix jsonl files the generator needs to
`tools/oracle/data/`, which travels to main, and re-freeze. Or keep `research/spikes/03-regime/` on main.

C5. **No frozen test was ever run against a real (sketch) implementation.** Spike 06 is red-only
(research/spikes/06-red/output.txt). C1, C2, H1 and H2 are exactly the defects a green sketch would have exposed. This
breaks PK-037; the PK table at PRIOR_KNOWLEDGE.md:308 claims a sketch existed in spike 06, and none does.
*Fix:* before hand-over, implement a quick sketch of the core (the oracle ported) and run every T-CORE test green once.

## B. High

H1. **Lorentz force: D-014 contradicts the oracle that generated the golden regime cases.** D-014 (DECISIONS.md:35)
says f = 0.0025 N/A × i_a × (μ/μ_D3)^**0.5**. mxg_ref.py:356 has `lorentz_trim_exp = 1.0`, and matrix.py never overrides
it. `research/spikes/03-regime/superseded/lorentz-trim-0p5/` shows the 0.5 version was superseded. So 66 Lorentz
regime_cases (61 at 2.5 s, 5 at 6 s) were generated with exponent 1. An implementer who follows D-014 may fail T-CORE-030
on bass, and the decision rule "engine matches oracle" leaves it unclear which of the two to match.
*Fix:* correct D-014 to exponent 1, or regenerate the fixtures. Breaks PK-038.

H2. **When is a parameter set just before a note applied? D-021 does not say, but T-CORE-030/031/032/037 and T-PERF-001
depend on the answer.** D-021 (DECISIONS.md:71) says parameters are "stored and applied at the next block boundary".
Several tests call `setParam(Instrument/Topology/PluckAmount/Drive)` and then immediately call `noteOnString`/`noteOn`
before any `process()` (test_engine.cpp:182-185, 236-239, 362-363; perf_main.cpp:20-23).
- If the change is deferred, Bass5 string 0 is allocated on Guitar6.
- Under the EBow topology the first two chord notes are released, because EBow is monophonic.
- The pluck is skipped.
- Drive 0 is ignored if gain is latched at note-on.
Nothing defines what an Instrument or Topology change does to sounding strings (T-CORE-034 also changes it mid-note).
*Fix:* add to D-021: "noteOn/noteOnString/noteOff first apply pending parameters. An Instrument or Topology change
releases all strings (or keeps string index and fret)."

H3. **Mod wheel and CC80 are overwritten every block in the plug-in.** S-009 (PLAN.md:185) pushes every parameter with
`setParam` at each block start. D-018 says the mod wheel overrides Position "while it has been moved since the last
parameter change", so every block cancels the override. CC80 → Mode is likewise overwritten by the APVTS Mode value.
Neither is tested at plug-in level, so this would ship broken. *Fix:* push only changed values (compare with the last
pushed value), and route CC80 through the APVTS parameter or a separate engine override. Add a T-PLUG test.

H4. **D-015 has no rule for Brightness ≥ Sustain.** Both are user parameters: Sustain 1..30, Brightness 0.1..10.
`dampingFromT60` throws `std::invalid_argument` unless t60Low > t60High (dsp.h:35). T-CORE-034 randomises both, so an
unguarded engine throws on the audio path. *Fix:* state the clamp in D-015 (e.g. t60High = min(Brightness,
0.9·Sustain)) and require noexcept on the audio path.

H5. **The header API forces allocation on the audio path.** `modalCoeffs`, `modeWeights` and `pluckAmplitudes` return
`std::vector` by value (dsp.h:45-48, 85). Yet D-022 and D-018 require recomputing modes and weights at fret changes,
bends and note-on inside `process`/`noteOn`, which T-RT-001 checks for allocation. The implementer has to invent private
non-allocating variants. `ModalString::amplitudes()` returns a span of q that no declared member stores (dsp.h:70, 78).
*Fix:* declare `modalCoeffsInto(ModalCoeffs&, ...)` and `modeWeightsInto(std::span<float>, ...)`, and state that private
members of dsp.h classes may change.

H6. **The S-010 screenshot command cannot work.** PLAN.md:205 runs `xvfb-run -a <app> & sleep 5; import -window root`.
`import` runs outside the Xvfb display (no DISPLAY), and the app is never killed. *Fix:* `xvfb-run -a sh -c '"./build/
MagneticExciter_artefacts/Release/Standalone/Magnetic Exciter" & p=$!; sleep 5; import -window root docs/editor.png;
kill $p'`. Then check that the PNG is non-empty and not uniformly black.

H7. **T-CORE-032 passes for wrong implementations.** Lesson L-20261205T112000Z (mono capture trivially true) recurs.
If the pluck is not applied (see H2), the "off" run is silent, so db(off) = −240 dB and both CHECKs pass trivially.
Any implementation that never excites the non-tracked strings also passes the second CHECK.
The bounds also come from oracle *displacement*, with bias off and drive_gain 0 (mono_long.py:15-16, mxg_ref.py:606).
The test instead measures EMF-RMS `view().level` with Drive=0 and the bias still on. That breaks PK-029.
*Fix:* add floors, e.g. `db(off.strings[1].level) > -120` and others' level > −140 dB in the on run. Regenerate the
bounds with the oracle on EMF using the test's exact settings.

## C. Medium

M1. **The S-011 negative test may not fail.** PLAN.md:220 makes `getTailLengthSeconds` return NaN. I see no evidence
that pluginval v1.0.4 checks the tail length, and PK-002 requires showing the guard fails first.
*Fix:* plant a fault pluginval verifiably catches, such as NaN audio output or a broken state round trip. Cite its
source.

M2. **The S-011 pluginval command differs from the workflow.** PLAN.md:219 includes `--validate-in-process`;
ENVIRONMENT.md:144 omits it. S-011 also names jobs `pluginval-*` that do not exist (pluginval is a step of
build-test-*), and D-005 names the job `perf` while the workflow calls it `perf-linux-x64`. *Fix:* pick one and use it
everywhere.

M3. **S-001's expected CI result contradicts the workflow.**
- Action 5 (PLAN.md:44) says "the meta jobs pass", but the `meta` job exits 1 before S-008 by design (ENVIRONMENT.md:226,
  259).
- Done-when asks for "every job's build step green". sanitizers, oldest-toolchain, alpine and perf build and test in
  one step, and build-test-* stops at the core-tests step, so plugin tests are never reached while stubs exist.
*Fix:* list the expected outcome per job and step for the stub phase.

M4. **Windows build: `M_PI` is undefined under MSVC.** test_tables_blocks.cpp:105 uses `M_PI`, and nothing defines
`_USE_MATH_DEFINES`. S-001 will get a red Windows build step. *Fix:* in CMakeLists.txt, add
`if(MSVC) target_compile_definitions(mxg_core_tests PRIVATE _USE_MATH_DEFINES) endif()` and note it in the plan.

M5. **"Passes in CI on all five platforms" cannot be read from step status during S-002..S-005.** The core-tests step
stays red until S-006. *Fix:* say the per-test outcome is read from the uploaded `reports-<id>/core-tests.xml` (junit),
and name the command.

M6. **T-CORE-020's amplitude bound (1e-4·peak) has no derivation.** That breaks README rule 3; spike 08 measured
frequency only. My /tmp check gave max error/peak = 7.6e-5 with P stored in float (as dsp.h:78 `pr_, pi_` implies) and
7.8e-6 with P in double. That is a 1.3× margin, platform-sensitive. *Fix:* state in D-012 that P is kept in double (or
cite a spike), or loosen the bound with a measured derivation.

M7. **D-022 and S-003 describe state carry-over in two-term-recursion terms.** S-003 action 1 says "keeps the
displacement and the previous-sample displacement", but the complex-rotation state has no previous sample. The oracle
keeps q and q[n−1] (mxg_ref.py:416-423), which is velocity-continuous. dsp.h:59 says "keeps the amplitudes".
*Fix:* specify the mapping: keep q_p and q̇_p, then set z = q̇+γq + iω_d' q (or whatever spike 08 used).

M8. **T-CORE-037's "Drive 0 → RMS < 1e-6" threshold has no derivation, and whether the bias I_off applies at Drive 0
is unspecified** (D-014). With the bias on, the 30 ms ramp of the static pull rings the string. My estimate is about
8e-7 RMS after 2 s at the pickup, which is marginal. *Fix:* state "Drive 0 disables bias and drive", or derive the bound
from the oracle.

M9. **The D-021 "seqlock-free double buffer with an atomic index" races.** The writer can overwrite the slot the editor
is reading. *Fix:* use a triple buffer, or a seqlock with a retry, as stated in S-009.

M10. **The output chain differs between the oracle and the test.** The oracle's `dominant_partial` and growth figures use
raw EMF at the internal rate. T-CORE-030/031/033 measure decimated output after the RLC network (resonance ~5 kHz) and
the tanh soft clip. Spike tail EMF reaches 1.26 V RMS, so the clip is active at default settings. That breaks PK-018
and PK-029. *Fix:* re-run the oracle through network, clip and decimator for the frozen cases, or measure the test on
the engine's pre-network EMF.

M11. **External files the plan requires are not in the repository.**
- `protocols/modules/ephemeral.md` "module item 6" (S-000 action 5).
- The skill references `scripts/mull_score.py` and the mutation.yml "three tiers" (S-MUTATE 5-6).
- `skills/audio-blind-listening-validation` iterate procedure (S-LISTEN 3).
- The lesson-store listing method in S-000 action 2: no command is given for "list lessons tagged X newer than c281f55".
*Fix:* restate the needed text in HANDOFF, or give exact repo paths and commit SHAs plus commands.

M12. **S-MUTATE and ENVIRONMENT §5 cannot be run as written** (`<asset URL ...>` placeholder; the plugin path
`/usr/lib/mull-ir-frontend-19` is a guess). This is acknowledged as CI-first, but there is no hash check for the .deb.

M13. **Legato (D-022) is undefined under allocation (D-018).** A new note goes to a *free* string, so when does "a new
note on a sounding string" happen: only on steal, or only under EBow monophony? *Fix:* define it.

## D. Low

- L1. HANDOFF.md:8 lists `premortem/RISK_REGISTER.md` (item 11), which does not exist.
- L2. PRIOR_KNOWLEDGE.md:272-308 cites IDs that do not exist, which breaks PK-022: T-CORE-040 (it is T-CORE-011),
  T-REGIME-001/T-REGIME-*, spike 07, `scripts/check_plan_refs.py`. The 272 claim "T-META-002 checks the declaration"
  and the 307 "HANDOFF rule" (full suite after shared change) also do not exist.
- L3. `tools/oracle/__pycache__/*.cpython-313.pyc` is tracked. The plan pins Python 3.12, the sandbox has 3.13, and the
  .pyc files travel to main per D-040. *Fix:* `git rm --cached` them and record the Python deviation.
- L4. FetchContent pins JUCE and Catch2 by tag (`GIT_TAG 9.0.6`, `v3.16.1`), not by the commit SHAs in D-001. The
  Kitware CMake tarball and the Mull .deb are not hash-checked.
- L5. The build-tree location is inconsistent. S-000 action 5 puts build trees in "the working copy's parent", but
  HANDOFF and ENVIRONMENT §3 use `./build/...` (spike 06 used /home/claude/build-*). Pick one.
- L6. Stale comments:
  - test_engine.cpp:175 says "2.5 s, or 6 s", but regime_cases include 10 s cases.
  - test_engine.cpp:316 cites D-022 for the release; it is D-015.
  - PluginEditor.h:1 cites D-019; it should be D-020.
- L7. `permissions: contents: write` is set for the whole workflow, including `pull_request`. Grant it only to
  `listening-evidence`. That job also does not depend on the tests passing.
- L8. Unspecified details:
  - `getTailLengthSeconds` value; `isBusesLayoutSupported` policy.
  - Velocity scale in demo `on <midi> <velocity>` (0..1 or 0..127).
  - Engine noise RNG and seed: no API, yet S-008 says "seed 1".
  - Whether the EBow/sustainer sense coil follows PickupType.
  - Whether "open scale" in D-017 includes ScaleFactor.
- L9. S-000 action 5's probe needs "the next turn", which an autonomous implementer may not have. Define it as a
  re-check after N minutes.
- L10. The "sanitizer job" in S-006 Done-when skips [slow] tests. Say so.
- L11. G-PERF evidence asks for `perf record` on GitHub runners, which needs linux-tools that the plan does not install.

## E. PRIOR_KNOWLEDGE High/Critical rules visibly violated

| Rule | Where violated |
|---|---|
| PK-002 (check shown failing and passing) | S-011 NaN-tail negative test unproven (M1). S-010 screenshot command never run (H6). No frozen test shown passing (C5). |
| PK-011 (guard shown passing on known-good) | The core-tests `test -s core-tests.xml` guard and the pluginval `grep -q "ALL TESTS PASSED"` guard have never been run against a passing run. |
| PK-017 (sign from first principles) | T-CORE-002's s0 ≥ 0 claim (C1). |
| PK-018 / PK-029 (oracle on the test's exact input) | T-CORE-032 bounds (H7); T-CORE-030/033 measured on a different signal chain (M10); T-CORE-037 drive-0 bound (M8). |
| PK-022 (resolve every referenced ID) | Dangling IDs in PRIOR_KNOWLEDGE (L2); missing RISK_REGISTER (L1). |
| PK-037 (sketch implementation before freezing headers) | C5, H5. |
| PK-038 (constant in decision vs fixture) | Lorentz exponent (H1); σ₀ sign (C1). |
| PK-012 (Done-when traceable) | Mostly satisfied. The exception is that S-001's Done-when assumes red/green outcomes the workflow cannot produce (M3). |

## F. Done-when items no earlier step provides

- S-INTEGRATE "every check green": not possible after research/ is removed (C4). Alpine is never green (C3).
- S-011 "every job green": blocked by C2 (T-CORE-034), C3 and C4. On the impl branch C4 is fine, but C2 and C3 block.
- S-002 "T-CORE-002 passes": impossible (C1).
- S-006 "every test in mxg_core_tests passes": blocked by C1 and C2, and at risk from H1 and M10.
- S-010 `docs/editor.png`: the command as written cannot produce it (H6). It is also a G-LISTEN evidence item.
- S-001: the expected "meta passes" cannot happen (M3); the Windows build fails without the M4 fix.

## Summary

There are 5 Critical findings: two frozen tests are unsatisfiable (C1, C2), one CI job can never run (C3), the
integration PR cannot pass the golden check (C4), and no test was ever run green (C5). These need a re-freeze before
hand-over. There are 7 High findings: one decision contradicts the oracle (H1), and the rest are underspecified engine
and plug-in semantics the tests depend on (H2-H5), an unrunnable command (H6) and a test that can pass trivially (H7).
