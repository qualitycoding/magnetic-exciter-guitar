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
