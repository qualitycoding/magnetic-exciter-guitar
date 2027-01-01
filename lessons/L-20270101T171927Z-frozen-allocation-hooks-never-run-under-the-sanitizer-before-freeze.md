---
id: L-20270101T171927Z-frozen-allocation-hooks-never-run-under-the-sanitizer-before-freeze
title: A frozen test that replaces global allocation functions was never run under AddressSanitizer before the freeze, and failed in test registration
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:cpp, tech:github-actions, phase:specification, kind:verification-gap]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:27Z
---
## Trigger
A frozen real-time test counts allocations by replacing `operator new` and `operator delete`, and the CI `sanitizers` job runs the same binary under ASan and UBSan.
## What went wrong
tests/rt/test_realtime.cpp replaced the plain, array and sized forms but not the nothrow forms. Under ASan, Catch2's registration (`std::stable_sort` temporary buffer) called ASan's nothrow `operator new` and the test's `std::free` released it: `alloc-dealloc-mismatch` before any test ran (sanitizers job, run 48411838771). The engine was not involved. Planning had compiled the frozen tests against stubs (cold read 5, spike 06) and pre-mortem R-019 examined what the sanitizers job runs, but nobody ran the frozen binary under the sanitizer.
## Correction
Owner-authorised amendment: the nothrow and array nothrow forms were added, the manifest line was replaced in place (commit ccc32b3), both the suite and T-RT-000/001 pass with and without ASan, and the planner recorded and reviewed it as D-046 (commit 52de9a9).
## Prevention rule
Before the freeze, build every frozen test executable against the stubs with each sanitizer the CI will run on it and require the stub-red result to be the only failure; when a test replaces global allocation functions, replace the whole set (plain, nothrow, array, aligned, sized).
## Detection check
The plan's red-verification record shows one sanitizer build per frozen executable that the CI runs under a sanitizer.
## Evidence
TEST_CHALLENGE.md item 1; DEVIATIONS.md 2026-12-09 (two S-006 entries); EXECUTION_LOG.md S-006 attempt 2; premortem/RISK_REGISTER.md R-019; commits c40f22c, ccc32b3, 52de9a9.
