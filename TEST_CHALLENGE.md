# Test challenge

## T-RT-000 / T-RT-001 (tests/rt/test_realtime.cpp) under AddressSanitizer

- Item: `tests/rt/test_realtime.cpp`, global allocation hooks (lines 21-29).
- Evidence: CI job `sanitizers`, run 48411838771: `AddressSanitizer: alloc-dealloc-mismatch (operator new vs free)`,
  raised inside Catch2's `enforceNoDuplicateTestCases` (`std::stable_sort` -> `std::get_temporary_buffer`, which calls the
  nothrow `operator new`). The test replaces `operator new(size_t)`, `operator new[]` and the plain and sized
  `operator delete`, but not `operator new(size_t, std::nothrow_t const&)`; under ASan the nothrow form is ASan's own
  allocator while `operator delete` is the test's `std::free`, so the pair mismatches before any test runs. Without ASan
  both forms reach glibc malloc and the test runs normally (all assertions pass locally and in the other jobs).
- Not a defect of the engine: the failure occurs in test registration, before `Engine` is constructed.
- Proposed fix (either one): also replace `operator new(std::size_t, const std::nothrow_t&) noexcept` and the array
  nothrow form (counting, then `std::malloc`); or run `mxg_rt_tests` in the `sanitizers` job with
  `ASAN_OPTIONS=...:alloc_dealloc_mismatch=0` for that one binary (weakens one ASan check, so it needs the planner's
  approval; I did not apply it).
- Resolution (2026-12-09, owner instruction "make the cleaner change"): `tests/rt/test_realtime.cpp` now also replaces
  `operator new(size_t, nothrow_t)` and the array form (count, then `std::malloc`), and its line in
  `tests/FROZEN_MANIFEST.sha256` was replaced in place. `python3 tests/meta/check_freeze.py` passes; `mxg_rt_tests` passes
  with and without AddressSanitizer locally. The workflow is unchanged. The planner should record this amendment as a
  `D-###` and re-run its review of the changed test (HANDOFF rule 2); I did not do that part.

## T-PLUG-010 success line `ALL TESTS PASSED` (PLAN S-011 step 1; .github/workflows/ci.yml, `pluginval` step)

- Item: `grep -q "ALL TESTS PASSED" pluginval.log` (ENVIRONMENT.md line 146, PLAN.md line 222, knowledge item subject:pluginval).
- Evidence: CI run 48501960711 (commit 4300686), jobs `build-test-windows-x64` and `build-test-macos-arm64`: pluginval v1.0.4
  at `--strictness-level 8` runs every test (Fuzz parameters last) and prints the single line `SUCCESS`, then the step exits 1
  at the grep. The string `ALL TESTS PASSED` never appears in either log (`grep -c` finds none; `SUCCESS` appears once).
  pluginval's own exit code is 0; with `set -o pipefail` and `tee` a failing pluginval would already fail the step.
- Applied on the owner's instruction (2026-12-10): see Resolution below.
- Proposed fix: replace the grep with `grep -qx "SUCCESS" pluginval.log` (and keep pipefail so a non-zero pluginval exit still
  fails), and amend PLAN.md line 222 and the knowledge item. A negative check for Rule 14: run the step against a plug-in
  that fails one test and confirm the step is red.
- Effect meanwhile: the three `build-test-*` jobs that run pluginval stay red at that last step; every other step of those jobs
  (core, rt and plug-in tests, pluginval itself) passed on Windows and macOS.
- Resolution (2026-12-10, owner instruction "make the change yourself"): the step now ends with
  `tr -d "\r" < pluginval.log | grep -qx "SUCCESS"` (the `tr` makes the whole-line match independent of CRLF logs on
  Windows). `tests/meta/check_workflows.py` passes. Rule 14 check, run locally on three logs: a log without `SUCCESS`
  fails the match, a log with a `SUCCESS` line passes, a CRLF log with `SUCCESS` passes. pluginval's own non-zero exit
  still fails the step through `pipefail`. PLAN.md line 222, ENVIRONMENT.md line 146 and the knowledge item still say
  `ALL TESTS PASSED`; the planner should amend them (D-###). I did not touch plan/.
