# Cold read 5 (T2, last permitted pass): magnetic-exciter-guitar @ gen-20261205T104110Z-magnetic-exciter-vst-plan (203ad98)

I read the files in HANDOFF order: HANDOFF, PLAN, DECISIONS, GATES, ENVIRONMENT (including the section 4 YAML), ASSUMPTIONS, TRACEABILITY, TEMPLATES, tests/README, every frozen test, golden_data.inc, dsp.h, engine.h, src/plugin/*.h, CMakeLists.txt, stubs.cpp and tools/oracle/make_golden.py.

**Checks run** (outside the tree; nothing in the repository was changed apart from this file):
- `check_freeze`, `check_headers` and `check_workflows` all exit 0.
- `check_golden` passes with the pinned numpy, scipy, sympy and soundfile (venv at /root/cr5venv): "golden fixtures reproduce".
- The core, rt and perf targets were configured and built against the stubs (`-DMXG_BUILD_PLUGIN=OFF`, in /root/cr5build). They compile with no errors, so the frozen tests and the header contract agree on every signature. T-RT-000 passes, and `--list-tests` shows 30 core cases.
- The 376 regime cases were counted in the golden file (EBow 200; mounted topologies 176 = 44 each at frets 0, 7, 12 and 24).
- The 12 `level_sets` were checked against D-019 (EBow Guitar6 Harmonic median −31.3 dBFS).
- The golden `param_rows` were checked against the D-020 table and the ParamId order.
- The twelve-demo count matches across D-031, S-008, S-LISTEN, GATES, the YAML and check_render.
- The five platforms match across D-005, the matrix and TRACEABILITY.
- Every D-, A- and R-ID referenced in the documents exists.
- Every test ID in PLAN and TRACEABILITY exists in tests/, and the reverse holds too.
- S-000 → S-KNOW numbering and the Depends-on chains match HANDOFF's "Steps at a glance".

Items raised in cold reads 2–4 and since fixed are not repeated.

## Items

**CR5-01 — blocking (S-INTEGRATE cannot reach its Done-when).**
- The `bench-spike` job is added to `ci.yml` "run on push" (PLAN.md:44), compiling `research/spikes/04-perf/bench2.cpp`. Nothing ever removes it or gates it with an `if:`.
- S-INTEGRATE removes `research` from `pr-$RUN` (PLAN.md:314; D-040, DECISIONS.md:85). It then requires "every check on its head commit is green" (PLAN.md:317).
- On `pr-$RUN`, `bench-spike` cannot find bench2.cpp, so it fails on both `push` and `pull_request`. This is the same class of defect as lesson L-20261209T160200Z (golden generator read a path removed before merge).
- The job's YAML is also not given, although ENVIRONMENT.md:56 says ci.yml is written "exactly as follows". The implementer has to invent the job's steps, timeout and shell.
- The round-2 mitigation (premortem/round-2.md:57: `if: contains(github.event.head_commit.message, '[bench-spike]')`) was not carried into PLAN.

*Fix:* add the `bench-spike` job to the ENVIRONMENT section 4 YAML with that `if:` condition, `timeout-minutes` and `set -euo pipefail`; a skipped job counts as passing. Alternatively, say in S-001 action 5 that the job is deleted once its fraction is recorded.

**CR5-02 — contradiction (the amendment procedure breaks T-META-001).**
- HANDOFF.md:47 says the planning agent "**appends** lines to `tests/FROZEN_MANIFEST.sha256` (changed lines only for a challenged test)".
- check_freeze.py:8-18 checks every manifest line. If a new line is appended for a challenged (rewritten) test, the old line for that path stays and reports "hash mismatch", so T-META-001 fails.

*Fix:* "append lines for new tests; for a challenged test, replace that file's existing line in place (no other line changes)".

**CR5-03 — guess (the D-019 output formula is garbled and points to the wrong action).**
- DECISIONS.md:45 reads "out = soft clip(OutputGain · Volume² · Σ_strings M_s · string output) · decimated network output)". The parentheses do not balance, and as written it multiplies two signals.
- The same line says "procedure in PLAN S-006 action 3". Action 3 is "Delete stubs.cpp" (PLAN.md:133); the calibration procedure is action 4 (PLAN.md:134).

*Fix:* out = softclip_ADAA1( OutputGain · Volume² · decimate( network( Σ_s M_s · EMF_s ) ) ), and change "action 3" to "action 4".

**CR5-04 — contradiction (`/tmp`).**
- S-000 action 5 (PLAN.md:21): in ephemeral mode "nothing is placed under `/tmp`".
- S-001 action 4 (PLAN.md:43): "copy `ci.yml` to `/tmp/bad.yml`".

*Fix:* copy `ci.yml` straight to `.github/workflows/zz-bad.yml` and add the planted line there.

**CR5-05 — guess (the G-PERF evidence bundle has no defined source).**
- GATES.md:24 asks for "`perf.txt` from the last three `perf-linux-x64` runs" and "the profile (`perf record` top 20 symbols)".
- The perf job (ENVIRONMENT.md:207-221) writes perf.txt in the runner workspace but uploads no artefact.
- No step, command, place (sandbox or CI) or package for `perf record` is defined. `linux-tools` is not in ENVIRONMENT.md:26-28.

*Fix:*
- Either add an `upload-artifact` step for `perf.txt` (`if: always()`) to the perf job, or say "the three `realtime_fraction` lines copied from each job log".
- Name the profile command and its package, and where it runs (for example a CI step that installs `linux-tools-$(uname -r)` and runs `perf record -g ./build/mxg_perf 100; perf report --stdio | head -40`), or drop the profile from the bundle.

**CR5-06 — contradiction (the evidence README).**
- PLAN.md:295 says `listening-evidence` adds "`README.md` (demo list, settings)".
- The YAML that S-001 must copy exactly (ENVIRONMENT.md:282) writes a one-line README with neither the demo list nor the settings.

*Fix:* either drop "(demo list, settings)" from PLAN.md:295, or extend the YAML to list `demos/*.events` and the render settings (48 kHz, mono, float32, block 128).

**CR5-07 — guess (demo file names).**
- S-008 action 2 (PLAN.md:169) says "the twelve demo event files `demos/01-melody-ebow.events` … `demos/12-…` per D-031 (names as listed there)".
- D-031 (DECISIONS.md:81) lists only descriptions; no file name except 01's appears anywhere.

*Fix:* list the twelve slugs, or say "slug free-form `NN-<short-description>`; only the NN order is binding".

**CR5-08 — contradiction (tests/README.md is stale; it is not frozen, see check_freeze.py:21).**
- tests/README.md:17 says "`[slow]` marks T-CORE-030, -032, -034". But T-CORE-039 is tagged `[slow]` (test_engine.cpp:404), and PLAN.md:275 and TRACEABILITY.md:50 count it.
- tests/README.md:20 says `mxg_plugin_tests` holds "T-PLUG-001..004". T-PLUG-005 and -006 exist (test_plugin.cpp:95,112; TRACEABILITY.md:64-65).
- An implementer building the S-MUTATE fast list from the README would include T-CORE-039.

*Fix:* change :17 to "-030, -032, -034, -039" and :20 to "T-PLUG-001..006".

**CR5-09 — contradiction (how `min_growth_db` is derived).**
- D-023 (DECISIONS.md:75) and the test comment (test_engine.cpp:194-196) say "the oracle's growth − 6 dB, capped at 20 dB".
- make_golden.py:223 also floors the value at 0 dB: `max(0.0, min(20.0, growth − 6))`. Some fixture cases carry 0.0, which means "late ≥ early" rather than the negative requirement the decision implies.

*Fix:* add "and floored at 0 dB" to D-023 (a text change; no re-freeze).

**CR5-10 — guess (the trigger for `mutation-install-check`).**
- S-MUTATE action 1 (PLAN.md:272) puts the job in `mutation.yml` but names no trigger.
- `workflow_dispatch` cannot work before the workflow reaches `main` (PLAN.md:44; premortem/round-2.md:55-57, which asked that action 1 name the trigger).
- Action 6 (PLAN.md:277) later rewrites `mutation.yml` into three tiers, but does not say whether the install-check job stays, which would make it a check on the pull request.

*Fix:* "on `push` with `if: contains(github.event.head_commit.message, '[mutation-install-check]')`; kept in action 6 under the same condition".

## Summary
- Blocking: 1 (CR5-01)
- Guess: 4 (CR5-03, -05, -07, -10)
- Contradiction: 5 (CR5-02, -04, -06, -08, -09)

Every fix is a text change to HANDOFF, PLAN, DECISIONS, GATES, ENVIRONMENT or tests/README.md (not frozen). None changes a frozen test or the manifest.

Items: 10

FAIL
