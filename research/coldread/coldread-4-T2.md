# Cold read 4 (T2): magnetic-exciter-guitar @ gen-20261205T104110Z-magnetic-exciter-vst-plan (4c8a670)

Read in HANDOFF order: PROFILE, ASSUMPTIONS, DECISIONS, PLAN, GATES, ENVIRONMENT (incl. section 4 workflow), TRACEABILITY,
tests/README, every frozen test, golden_data.inc (params/alloc/regime parts), dsp.h, engine.h, src/plugin/*.h,
CMakeLists.txt, mxg_ref.py (exciter loop). Ran check_freeze, check_headers, check_workflows (all exit 0) and
`sha256sum -c tests/FROZEN_MANIFEST.sha256` (all OK). check_golden was not run (no venv). Nothing modified.
Cold-read 2/3 items that are now resolved are not repeated: N1, N2a-c, N3, N4, N6, N8, N9, C1-C4, H1, H4-H6, M1, M4, M6.

## Frozen tests that a correct implementation could not pass
None found. Every engine, rt, plugin and perf test is consistent with D-012..D-022 as now worded. N7/H7 (bloom through the
soft clip; T-CORE-032 bounds taken from oracle displacement but measured on EMF) remain unmeasured risks, not contradictions.

## High
**H-1. The "amendment machinery (2E.4)" that five places depend on is defined nowhere in the repository.**
It is invoked at DECISIONS.md:101 (security/adversarial fix), GATES.md:25 (G-PERF `relax-to`), PLAN.md:236 (S-REVIEW),
PLAN.md:252 (S-ADVERSARIAL) and PLAN.md:275 (S-MUTATE). But HANDOFF.md:34,38 says "never edit the test or the manifest".
check_freeze.py:19-23 also fails on any file under tests/ that the manifest does not list, so I cannot add even a new test
file without breaking T-META-001. PRIOR_KNOWLEDGE.md:287 names "Amendment procedure (2E.4)", but its text is not in
HANDOFF. As the implementer I would have to invent who may append to the manifest, how, and with what review.
*Fix:* restate 2E.4 verbatim in HANDOFF:
- who writes the new test and who reviews it (fresh T2);
- that only appended manifest lines are allowed, never changed ones;
- the TRACEABILITY row and the header rules (T-META-003);
- the commit-message form;
- that `TEST_CHALLENGE.md` is the route for changing an existing test.

## Medium
**M-1. The legato state mapping in S-003 contradicts its own claim (PLAN.md:80).** dsp.h:57-58 uses
z[n+1] = P(z[n] + k f) with real f and q = Im z/ω_d. That gives Im z = ω_d q and Re z = q̇ + γq, and Re z does not
depend on ω_d. The plan says "rescales Re z by the ratio of the new to the old ω_d, so displacement and velocity stay
continuous". That rescale multiplies q̇ by ω_d'/ω_d, for example a 12 % velocity jump on a 2-fret legato. No test catches
it (T-CORE-022 checks displacement only). *Fix:* Im z' = (ω_d'/ω_d)·Im z; Re z' = Re z + (γ' − γ)·q. Also state that
setAmplitudes' "velocity zero" (dsp.h:77) means Re z = γq, not 0.

**M-2. The S-005 tap command cannot be pasted as the plan says (PLAN.md:114).** Under numpy ≥ 2.0 (pinned 2.3.5),
`print(list(signal.firwin(...)))` prints `[np.float64(-0.0), np.float64(...), ...]` (checked with numpy 2.5.3 here). The
output then has to be edited by hand, which is the defect lesson L-20261007T150300Z (cited in the same step) forbids.
*Fix:* `print(', '.join(repr(float(x)) for x in signal.firwin(65, 0.5, window=('kaiser', 9.0))))`.

**M-3. D-020 asks for "the C locale" but gives no way to get it inside a host (DECISIONS.md:47).** `%.9g` and `std::strtof`
both use the process-global locale. A host running with LC_NUMERIC=de_DE writes and reads "0,6". Calling `setlocale` is
process-wide and not thread-safe, so it cannot be used inside get/setStateInformation. The tests run under "C", so they
pass and never expose this. *Fix:* name the mechanism:
- writing: `std::to_chars(float)` (available in Xcode 16.4 libc++; only from_chars for float is missing);
- reading: `strtof_l`/`_strtof_l` with a cached "C" `locale_t`, or a small locale-free parser;
- add a T-CORE case through H-1 that sets `setlocale(LC_NUMERIC, "de_DE.UTF-8")` when it is available.

**M-4. CC80 is contradictory, has no engine entry point, and is untested.**
- DECISIONS.md:43 says CC80 overrides Mode "(Normal/Harmonic of the current assisted/raw family)", then "CC 80 … in
  assisted modes". So does CC80 act in the raw modes or not?
- PLAN.md:131 lists CC80 under the *engine* (S-006), but engine.h:102-111 has no CC80 or mode-override method.
- PLAN.md:185 puts CC80 in the processor.
- TRACEABILITY.md:12 (SC-6) claims CC80, yet no test sends CC80 or checks that the mod-wheel override survives
  `processBlock` (cold read 3's proposed T-PLUG case was not added).
*Fix:* one sentence in D-018 settling raw-mode behaviour and saying that the processor implements CC80 as
`setParam(Mode, family + harm)`. Remove CC80 from S-006. Add the T-PLUG case via H-1, or mark SC-6's CC80 untested.

**M-5. `gh` GraphQL is blocked in this sandbox, and CI `gh` has no token.**
- In this Claude Code session, `gh release view …` returned 403 "GitHub GraphQL is not available from Claude Code
  sessions; use the REST API".
- So S-INTEGRATE's `gh pr create` (PLAN.md:311) fails, and so does ENVIRONMENT.md:265 `gh release view` when run
  locally. S-MUTATE action 1 "on ubuntu-24.04" (PLAN.md:269) is ambiguous: the sandbox is ubuntu-24.04 too.
- In a workflow, `gh` also needs `env: GH_TOKEN: ${{ github.token }}`, which section 5 omits.
*Fix:*
- S-INTEGRATE: `gh api repos/qualitycoding/magnetic-exciter-guitar/pulls -f title=… -f head=pr-$RUN -f base=main -F body=@pr.md`.
- Section 5: say it runs in a workflow step with GH_TOKEN; list assets with `gh api repos/mull-project/mull/releases/tags/0.39.1`.

**M-6. Several "passes in CI" Done-when lines cannot be read.**
- S-009 (PLAN.md:189) asks for T-PLUG-001..003 green in CI. But the `plugin tests` step (ENVIRONMENT.md:119-123) runs the
  whole binary, including T-PLUG-004, which stays red until S-010, and it writes no junit report. Only core-tests.xml is
  uploaded (:146-154).
- S-002..S-005 (PLAN.md:66,85,101,117) "in CI on all five platforms" still do not say to read core-tests.xml. That rule
  appears only in S-011:223.
*Fix:* add `--reporter junit::out=plugin-tests.xml` (and rt-tests.xml) and upload both. In S-002..S-005 and S-009, say
that per-test outcomes are read from `reports-<id>/*.xml`.

## Low
- L-1 (still open, M2/cr3): DECISIONS.md:15 names jobs `perf` and `meta (T-META-001..004)`. The workflow has
  `perf-linux-x64`, and `meta` also runs T-META-005 (ENVIRONMENT.md:198,225).
- L-2 (still open, M3): S-001's Done-when (PLAN.md:47) asks for "every job's build step green". sanitizers,
  oldest-toolchain, alpine, perf and meta build and test in one step, so that step is red at S-001.
- L-3 (still open, L5): the build/venv location in PLAN.md:21 ("working copy's parent") contradicts HANDOFF.md:15-18 and
  ENVIRONMENT.md:34,41 (`./build`, `.venv`). Also, the .gitignore in PLAN.md:40 lacks `.venv/`, so `git add -A` would
  commit the venv. *Fix:* choose one location and add `.venv/` to .gitignore.
- L-4: HANDOFF.md:23 says check_freeze runs in `meta` "including on Windows line endings". meta runs only on ubuntu-24.04,
  and `.gitattributes` does not exist until S-001. *Fix:* add a check_freeze step to build-test-windows-x64, or drop the
  claim.
- L-5 (L8 residual): A-022 (ASSUMPTIONS.md:28) says the EBow sense coil uses the SSL-5 shape. The oracle uses the selected
  pickup's shape (mxg_ref.py:484 `leq_s, req_s = pu.leq, pu.req`). D-013/D-016 say nothing. *Fix:* state which one in
  D-013.
- L-6: D-021 (DECISIONS.md:71) sizes buffers for "the largest instrument at the highest internal rate", but the mode
  count is capped at 10 kHz, so the worst case is the lowest f0. That is B0 bent down by BendRange 12, at 15.4 Hz, about
  2× the open-B0 mode count. modalCoeffsInto then allocates (dsp.h:47). *Fix:* size for f0 = 30.87/2 Hz, or clamp the
  mode count to capacity. Also say whether a bend recomputes damping (D-015 says only "fret change").
- L-7: ENVIRONMENT.md:48 runs `python3 tests/meta/check_golden.py`, which lacks numpy. HANDOFF.md:18 uses
  `.venv/bin/python`. Use the venv path in both.
- L-8: G-LISTEN `stop` → "S-INTEGRATE with route `leave-on-branch`" (GATES.md:17, PLAN.md:300). That route is defined
  nowhere (A-015/D-003 define only `pull-request`). *Fix:* define it as "push impl branch, no PR, BLOCKED.md, then S-RETRO".
- L-9 (still open, L8): guesses still required.
  - The velocity scale of demo `on <midi> <velocity>` (DECISIONS.md:81).
  - The noise seed: S-008 says "seed 1" (PLAN.md:166), but engine.h has no seed API.
  - getTailLengthSeconds and isBusesLayoutSupported.
  - Whether `allNotesOff` on an Instrument/Topology change is release-damped or a hard stop (DECISIONS.md:71).
  - exciterFraction/excitedString for non-EBow topologies (engine.h:85-86).
  - Whether D-017's "open scale" includes ScaleFactor.
- L-10: the pluginval step uses `sha256sum` on macos-15 (ENVIRONMENT.md:134). It is unverified that macOS images ship
  it. *Fix:* on macOS use `shasum -a 256 -c` (`case` on `runner.os`).
- L-11 (still open): tracked `tools/oracle/__pycache__/*.pyc`; `contents: write` workflow-wide; no sha256 for the Mull
  .deb; no command for the S-000 action 2 lesson listing; PluginEditor.h:1 cites D-019 (should be D-020).
- L-12: the working tree has six uncommitted `lessons/L-20261209T16*.md` and `research/rounds/round-3.md`. Rule 6 says
  commit and push them before hand-over.

## Summary
Zero Critical. 1 High (H-1: the amendment procedure is referenced five times but never defined, and it conflicts with
the freeze rules). 6 Medium: M-1 legato velocity mapping, M-2 tap command output, M-3 locale, M-4 CC80, M-5 gh GraphQL
and token, M-6 CI per-test readability. 12 Low. All fixes are text changes to HANDOFF, DECISIONS, PLAN or ENVIRONMENT;
none needs a re-freeze.
