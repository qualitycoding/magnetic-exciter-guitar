# RETROSPECTIVE for run 20261205T104110Z-magnetic-exciter-vst-plan (protocol 3.7.1, S-RETRO)

Written 2027-01-01T17:25Z on branch `impl-20261205T104110Z-magnetic-exciter-vst-plan` by a fresh-context retrospective agent that read only the records (EXECUTION_LOG.md, DEVIATIONS.md, TEST_CHALLENGE.md, GATE-*.md, TEST_PROPOSALS.md, reviews/, premortem/, research/, plan/, the digest at /home/claude/retro/DIGEST.md, git history and the CI history in the digest). Nothing was re-run and no deliverable was changed (nothing under src, tests, tools, .github or plan). Where the records do not say, this document says 'not recorded'.

## Implementation results

### Code review (S-REVIEW, `reviews/CODE_REVIEW.md`, 15 findings)

| Severity | Found | Fixed | Mitigated, proposed or deferred | Accepted or recorded as R-### |
|---|---|---|---|---|
| Critical | 0 | 0 | 0 | 0 |
| High | 1 (F-001) | 1 | 0 | 0 |
| Medium | 6 (F-002 to F-007) | 3 (F-004, F-005, F-006) | 3 (F-002 mitigated, R-053; F-003 proposed as T-CORE-041; F-007 deferred to the planner, R-054) | 2 (R-053 and R-054 are the Medium residuals) |
| Low | 8 (F-008 to F-015) | 3 (F-008, F-009, F-010) | 1 (F-014 deferred, R-058) | 4 (F-011 R-055, F-012 R-056, F-013 R-057, F-015 R-059) |

Total: 7 fixed, 1 mitigated, 1 proposed as a test, 2 deferred to the planner, 4 accepted as R-###; residual risks R-053 to R-059 (7) are in `reviews/REVIEW_RISKS.md`. No open Critical or High. Records: `L-20261210T130000Z-output-guard-hides-poisoned-state` (F-001 to F-003), `L-20261210T130100Z-audio-thread-glue-not-covered-by-core-rt-test` (F-004, F-005), `L-20261210T130200Z-cli-tool-numeric-input-unbounded` (F-006), `K-20270101T172234Z-juce-9-0-7-hardening-release-2026-12-07` (F-007), `L-20270101T171937Z-review-harnesses-kept-in-tmp-not-in-the-repository-again` (how the review evidence was kept).

### Adversarial review (S-ADVERSARIAL, `reviews/ADVERSARIAL_REVIEW.md`)

- Breaks confirmed: 9 (0 Critical, 0 High, 4 Medium: A-001 reset, A-002 bypass, A-003 NaN in saved state, A-004 pickup beyond the string; 5 Low: A-005 to A-009).
- Disposition: fixed 3 (A-001, A-002, A-003), part fixed 1 (A-009; remainder R-064), open for a planner decision 1 (A-004, R-065), accepted as R-### 4 (A-005 R-060, A-006 R-061, A-007 R-062, A-008 R-063). Residual risks R-060 to R-065 are in `reviews/REVIEW_RISKS.md`.
- 14 attack classes were run with no break in the classes listed (section 3 of the report), and all 7 fixes of the earlier review held on re-verification.
- Records: `L-20261210T150000Z-host-lifecycle-callbacks-and-saved-state-unchecked` (A-001 to A-003), `L-20270101T171939Z-dead-zone-fix-was-applied-to-the-exciter-position-but-not-to-the-pickup` (A-004), `K-20270101T172235Z-juce-9-0-6-vst3-host-callbacks-reset-bypass-nan-and-midi-allocation`, `L-20270101T171937Z-review-harnesses-kept-in-tmp-not-in-the-repository-again`.

### Mutation testing (S-MUTATE, `reviews/MUTATION.md`)

- Whole-project score **62.37 percent** (877 mutants, 547 killed, 330 survived; run 52621353024, commit ded2293) against a **floor of 57**, gate green. First full run: 62.69 percent (871 mutants, 546 killed, run 48602592928); weakest file engine.cpp, 37.1 percent in that run. The planted floor of 101 failed as required.
- The incremental gate failed once (run 52614750237) because it scored engine.cpp alone against the whole-project floor: `L-20270101T171929Z-mutation-gate-compared-one-files-score-with-the-whole-project-floor`. Survivors were listed (`reviews/mutation-survivors.txt`, 325 entries from the first full run) and proposed as T-CORE-045; none was worked: `L-20270101T172045Z-protocol-mutation-survivors-have-no-owner-after-the-freeze`.
- Records: `K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check`, `K-20270101T172225Z-mull-mxg-core-shards-timings-memory-cap-and-scores`, `L-20270101T171929Z-mutation-gate-compared-one-files-score-with-the-whole-project-floor`, `L-20270101T171936Z-workflow-additions-and-timeouts-not-in-the-environment-document-were-not-logged`.

## 1. What went wrong, and what was corrected

Every row links its record. Rows marked 'existing' were recorded by the planner or the implementer during the run and are not duplicated.

| # | What went wrong | Correction | Record |
|---|---|---|---|
| 1 | `build/` and a venv were committed with `git add -A` before `.gitignore` existed (S-000) | tracking stopped in 910779a | `L-20261209T212700Z-build-directory-committed-before-gitignore` (existing) |
| 2 | S-000 cloned the private lesson and knowledge stores anonymously and failed | stores attached through the session tool | `L-20270101T171941Z-s-000-planned-an-anonymous-clone-of-private-stores`, `K-20270101T172237Z-claude-code-session-proxy-blocked-operations-2026-12` |
| 3 | The frozen real-time test's allocation hooks failed under ASan in test registration (sanitizers run 48411838771) | owner-authorised amendment, D-046 | `L-20270101T171927Z-frozen-allocation-hooks-never-run-under-the-sanitizer-before-freeze` |
| 4 | First CI perf measure 0.2522 against a limit of 0.25 | modal update restructured; 0.1574 in CI | planned contingency (R-007), no lesson; `K-20270101T172240Z-mxg-engine-cpu-cost-measures-2026-12` |
| 5 | `mxg_core` was not position independent, so the VST3 module did not link on linux-x64 | `POSITION_INDEPENDENT_CODE ON` | `L-20261210T082500Z-plugin-targets-not-built-locally-before-push` (existing) |
| 6 | The pluginval step asserted `ALL TESTS PASSED`; pluginval 1.0.4 prints `SUCCESS`; windows-x64 and macos-arm64 stayed red for about 3 hours | owner-authorised change to `grep -qx "SUCCESS"`, negative run | `L-20270101T171926Z-plan-cited-pluginval-lesson-yet-asserted-a-different-success-string`, `K-20270101T172223Z-pluginval-1-0-4-prints-success-not-all-tests-passed` |
| 7 | S-REVIEW: one High (engine poisoned for good by one non-finite value) and six Medium | fixed, mitigated or proposed (see the results header) | `L-20261210T130000Z-output-guard-hides-poisoned-state`, `L-20261210T130100Z-audio-thread-glue-not-covered-by-core-rt-test`, `L-20261210T130200Z-cli-tool-numeric-input-unbounded`, `K-20270101T172234Z-juce-9-0-7-hardening-release-2026-12-07` (all existing or new) |
| 8 | S-ADVERSARIAL: reset, bypass and NaN in saved state; pickup dead zone | A-001 to A-003 fixed; A-004 left to the planner | `L-20261210T150000Z-host-lifecycle-callbacks-and-saved-state-unchecked` (existing), `L-20270101T171939Z-dead-zone-fix-was-applied-to-the-exciter-position-but-not-to-the-pickup`, `K-20270101T172235Z-juce-9-0-6-vst3-host-callbacks-reset-bypass-nan-and-midi-allocation` |
| 9 | Mull install took three attempts (asset name case; the plug-in package depends on the runner package) | exact names, both packages installed together | `K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check` |
| 10 | The first modal mutation shard starved its runner | `ulimit -v 3000000` per test process | `K-20270101T172225Z-mull-mxg-core-shards-timings-memory-cap-and-scores` |
| 11 | The incremental mutation gate compared one file's score with the whole-project floor | `[mull-full]` commit to get the whole-project score; workflow unchanged | `L-20270101T171929Z-mutation-gate-compared-one-files-score-with-the-whole-project-floor`, `L-20270101T172043Z-protocol-a-floor-gate-must-state-the-scope-of-the-score-it-compares` |
| 12 | Log and lesson times were estimates (S-011, S-REVIEW, S-ADVERSARIAL, S-MUTATE rows) | four rows corrected to commit times; two rows still out of order | `L-20270101T171935Z-log-times-were-estimates-not-clock-readings-again` |
| 13 | The reference pool filter was never dry-run: 3 of 19 files pass, so 3 blind pairs instead of 12 | pairs built from the 3, threshold scaled to at most 2 of 3, owner told | `L-20261229T014600Z-reference-pool-filter-never-dry-run` (existing), `K-20270101T172228Z-ebow-references-19-files-3-pass-the-pitch-check`, `K-20270101T172229Z-freesound-ebow-references-cc0-page-evidence-and-access` |
| 14 | An unquoted heredoc ran the backticks of a markdown line as commands | line restored and read back | `L-20261229T014800Z-unquoted-heredoc-runs-backticks` (existing) |
| 15 | The Windows runner image lost `unzip` after all tests passed | PowerShell `Expand-Archive` on Windows | `L-20261229T014700Z-runner-image-tool-assumed-present` (existing), `K-20270101T172236Z-github-hosted-runner-image-facts-unzip-and-macos-arm64-shortage` |
| 16 | The blind pairs scored 0 of 3 and the listener's cue ('softer') was first read as a defect of the render | asked the owner which way to move; the owner chose to keep it soft | `L-20261229T211137Z-listener-cue-read-as-defect` (existing), `K-20270101T172230Z-ebow-references-have-20-db-more-energy-above-2-khz-than-the-normal-mode-render`, `L-20270101T172046Z-protocol-a-blind-pair-pass-rule-must-be-two-sided` |
| 17 | At G-LISTEN round 1 the owner asked for more loudness range with velocity and a purer Harmonic mode | round 2: velocity scales the exciter rail; Harmonic output band-pass | `L-20270101T171938Z-accepted-low-risk-on-velocity-was-the-owners-first-change-request`, `K-20270101T172232Z-mxg-velocity-scales-the-exciter-rail-about-6-db-per-halving`, `K-20270101T172231Z-mxg-harmonic-mode-output-band-pass-q1-limits-purity` |
| 18 | D-043 (4) named a test path that `check_freeze.py` refuses | test kept in scripts/, proposed as T-META-007 | `L-20270101T171930Z-plan-named-a-test-path-that-the-freeze-check-refuses`, `L-20270101T172044Z-protocol-every-path-the-plan-asks-for-is-simulated-against-the-freeze-rule` |
| 19 | A curl download timed out in CI (S-INTEGRATE, exit 28, 132 s); no retry policy existed | job re-run once | `L-20270101T171931Z-ci-download-steps-had-no-bounded-retry` |
| 20 | The hosted macOS arm64 job was cancelled for lack of a runner twice in gate evidence runs | jobs re-run, green run named | `L-20270101T171932Z-hosted-macos-arm64-job-cancelled-for-lack-of-a-runner`, `K-20270101T172236Z-github-hosted-runner-image-facts-unzip-and-macos-arm64-shortage` |
| 21 | The negative-run branch could not be deleted from the session | recorded; owner to delete | `L-20270101T171942Z-plan-step-required-deleting-a-branch-the-session-proxy-refuses`, `K-20270101T172237Z-claude-code-session-proxy-blocked-operations-2026-12` |
| 22 | The owner's `done` at G-REFS came while the four REF-02 audio files were still missing (web upload, `.0` placeholders) | implementer checked the tree, continued with REF-01 and REF-03, files arrived later | `K-20270101T172239Z-github-web-upload-left-dot-zero-placeholders-and-arrived-as-seven-commits` |
| 23 | Cold read and assumption audit never reached a clean pass | fixes in text; Phase 5 report said so | `L-20261209T230000Z-late-hardening-left-gates-unconverged` (existing) |

## 1a. Completeness: EXECUTION_LOG.md, DEVIATIONS.md and the diff against plan/ENVIRONMENT.md

**Diff of `.github/workflows/ci.yml` against plan/ENVIRONMENT.md section 4** (mechanical `diff`): two hunks only. Both are logged in DEVIATIONS.md: PowerShell extraction on Windows (2026-12-29) and the `SUCCESS` grep (2026-12-10). The temporary `bench-spike.yml` planned in S-001 was removed as planned.

**Other workflows and manifests:**

| Difference | Logged? |
|---|---|
| `CMakeLists.txt`: `POSITION_INDEPENDENT_CODE` on `mxg_core` | lesson `L-20261210T082500Z-plugin-targets-not-built-locally-before-push`, not in DEVIATIONS.md (recorded as a lesson only) |
| `CMakeLists.txt`: `mxg_calibrate` target | yes (S-006) |
| Python 3.13 in the sandbox; `soundfile` 0.14.0 installed for the blind-pair scripts | yes (S-000, S-LISTEN) |
| `mutation.yml` (new file, no ENVIRONMENT.md text; PLAN S-MUTATE action 6 describes it) | partly: two Mull packages, asset names, shards, `ulimit`, fast list yes |
| `mutation.yml`: `actions/download-artifact` v8.0.2 at 9000827c, not pinned in ENVIRONMENT.md section 0; existence check not recorded | **no** |
| `mutation.yml`: `timeout-minutes` 20, 10, 15 and 5 on four jobs where PLAN S-MUTATE action 6 says every mutation job has 330 | **no** |
| `mutation.yml`: `ninja-build cmake` added to the apt line of ENVIRONMENT.md section 5 | **no** |

These three unlogged differences are one finding: `L-20270101T171936Z-workflow-additions-and-timeouts-not-in-the-environment-document-were-not-logged`.

**EXECUTION_LOG.md** has 33 rows (35 lines with the header). It is not complete as one entry per step attempt: S-MUTATE has 8 commits in three tagged phases and one row; S-LISTEN has 12 rows of which 8 are 'attempt 1'; the CI history has 27 failed and 2 cancelled `ci` push runs on the implementation branch (plus 1 failed on the throwaway branch, which is logged), and the records explain 12 of the 27 failures (10 red against stubs on 2026-12-09, planned, and 2 at S-010). The other 15 failed runs (4 on 2026-12-10 on S-MUTATE commits; 11 between 2026-12-28T23:57Z and 2026-12-29T01:46Z) and the 2 cancelled runs have no recorded cause. The commit column names the previous step's commit in rows S-000 to S-005. Two rows are out of time order. Record: `L-20270101T171933Z-execution-log-has-rows-per-step-not-per-attempt-and-red-runs-are-unexplained`, `L-20270101T171935Z-log-times-were-estimates-not-clock-readings-again`, `L-20270101T172049Z-protocol-the-retrospective-digest-joins-ci-history-to-log-rows`.

**DEVIATIONS.md** has 24 entries (S-000 2, S-006 5, S-007 1, S-011 2, S-REVIEW 1, S-MUTATE 4, a correction 1, S-LISTEN 8). Substitutions missing from it are the three differences above. Two entries record a change to a plan file that the planner still owes (the pluginval line, the velocity behaviour).

## 2. What was overlooked

| Overlooked | Where it mattered | Record |
|---|---|---|
| A guard was never run against a real pass of the tool it matches | pluginval `SUCCESS` | `L-20270101T171926Z-plan-cited-pluginval-lesson-yet-asserted-a-different-success-string`, `L-20270101T172042Z-protocol-lessons-applied-claims-need-a-mechanical-check-against-the-plan-text` |
| Running frozen test binaries under the sanitizers the CI uses | rt test hooks | `L-20270101T171927Z-frozen-allocation-hooks-never-run-under-the-sanitizer-before-freeze` |
| The scope of a score against its floor | incremental mutation gate | `L-20270101T171929Z-mutation-gate-compared-one-files-score-with-the-whole-project-floor`, `L-20270101T172043Z-protocol-a-floor-gate-must-state-the-scope-of-the-score-it-compares` |
| The spike that R-028 itself proposed (minutes) was declined | velocity range at G-LISTEN | `L-20270101T171938Z-accepted-low-risk-on-velocity-was-the-owners-first-change-request` |
| A same-class sweep of every position parameter | pickup dead zone | `L-20270101T171939Z-dead-zone-fix-was-applied-to-the-exciter-position-but-not-to-the-pickup` |
| Host lifecycle callbacks and the save path as a pre-mortem lens | reset, bypass, NaN state | `L-20261210T150000Z-host-lifecycle-callbacks-and-saved-state-unchecked` (existing) |
| Recovery from a non-finite internal value | F-001 | `L-20261210T130000Z-output-guard-hides-poisoned-state` (existing) |
| Freeze-rule simulation of planned paths | T-META-007 | `L-20270101T171930Z-plan-named-a-test-path-that-the-freeze-check-refuses`, `L-20270101T172044Z-protocol-every-path-the-plan-asks-for-is-simulated-against-the-freeze-rule` |
| Retry and cancelled-job policy for network steps and scarce runners | S-INTEGRATE, gate evidence | `L-20270101T171931Z-ci-download-steps-had-no-bounded-retry`, `L-20270101T171932Z-hosted-macos-arm64-job-cancelled-for-lack-of-a-runner` |
| A probe of branch deletion and of anonymous store access at S-000 | S-011, S-000 | `L-20270101T171942Z-plan-step-required-deleting-a-branch-the-session-proxy-refuses`, `L-20270101T171941Z-s-000-planned-an-anonymous-clone-of-private-stores` |
| Who works mutation survivors after the freeze | S-MUTATE action 7 | `L-20270101T172045Z-protocol-mutation-survivors-have-no-owner-after-the-freeze` |
| A two-sided pass rule for blind pairs | G-LISTEN | `L-20270101T172046Z-protocol-a-blind-pair-pass-rule-must-be-two-sided` |
| Joining CI history to log rows | S-RETRO digest | `L-20270101T172049Z-protocol-the-retrospective-digest-joins-ci-history-to-log-rows`, `L-20270101T171933Z-execution-log-has-rows-per-step-not-per-attempt-and-red-runs-are-unexplained` |
| Knowledge rediscovered: the pluginval `SUCCESS` line (already a lesson in another project), the Windows `unzip` gap, the Mull package pair | | `K-20270101T172223Z-pluginval-1-0-4-prints-success-not-all-tests-passed`, `K-20270101T172236Z-github-hosted-runner-image-facts-unzip-and-macos-arm64-shortage`, `K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check` |

## 3. Lessons loaded in R0 that were not applied or recurred

R0 loaded 270 active lessons and 352 knowledge items by tag; `research/PRIOR_KNOWLEDGE.md` carries a 254-item checklist.

- **`L-20261122T124000Z-pluginval-success-marker` (the lesson the caller asked about).** It was read in R0 (PK-057, 'Checklist item' in the application table) and was named under 'Lessons applied' in PLAN S-011, so it was not unread. It was **not applied in content**: the plan's guard asserted `ALL TESTS PASSED`. Same tool, same version (1.0.4). It recurred: `L-20270101T171926Z-plan-cited-pluginval-lesson-yet-asserted-a-different-success-string`, with `recurrence_of` set. The related PK-011 and PK-002 (a guard shown passing on a known-good result) recurred with it.
- PK-042 (fill each log row with the time it is written) recurred: `L-20270101T171935Z-log-times-were-estimates-not-clock-readings-again`.
- PK-041 (review evidence kept in scratch) recurred in both reviews: `L-20270101T171937Z-review-harnesses-kept-in-tmp-not-in-the-repository-again`.
- PK-031 (every control mapping run across its full range) recurred for velocity: `L-20270101T171938Z-accepted-low-risk-on-velocity-was-the-owners-first-change-request`.
- PK-033 (compute a reference-comparison threshold on the reference data before freezing it) recurred in the pool filter: `L-20261229T014600Z-reference-pool-filter-never-dry-run`.
- PK-084 (a host-style stress test in CI) was not applied: the only randomised automation, reset and bypass harnesses lived in the reviewers' /tmp; proposals T-PLUG-007 to -009 and -011 are owed. Related: `L-20261210T130100Z-audio-thread-glue-not-covered-by-core-rt-test`, `L-20261210T150000Z-host-lifecycle-callbacks-and-saved-state-unchecked`, `L-20270101T171937Z-review-harnesses-kept-in-tmp-not-in-the-repository-again`.
- PK-020 (compare references and candidates on features such as spectral centroid before listening): no such comparison of the references against the Normal-mode render is recorded before the blind pairs; the references proved about 20 dB brighter above 2 kHz. See `K-20270101T172230Z-ebow-references-have-20-db-more-energy-above-2-khz-than-the-normal-mode-render` and `L-20261229T211137Z-listener-cue-read-as-defect`.
- PK-091 (start mutation review at the lowest file) could not be applied: `L-20270101T172045Z-protocol-mutation-survivors-have-no-owner-after-the-freeze`.
- PK-128 (audio-thread lens in the pre-mortem) was applied to the core and missed the plug-in glue: `L-20261210T130100Z-audio-thread-glue-not-covered-by-core-rt-test`.
- PK-071 (a licence label is usable only when read on the page) was applied to 19 of 20 Freesound pages; 43471 was not readable: `K-20270101T172229Z-freesound-ebow-references-cc0-page-evidence-and-access`.
- PK-122 and PK-098 (probe the stores): the anonymous clone in S-000 still failed: `L-20270101T171941Z-s-000-planned-an-anonymous-clone-of-private-stores`.

## 4. New facts about the Subject now recorded as knowledge items

`K-20270101T172223Z-pluginval-1-0-4-prints-success-not-all-tests-passed`; `K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check`; `K-20270101T172225Z-mull-mxg-core-shards-timings-memory-cap-and-scores`; `K-20270101T172226Z-catch2-tag-comma-means-or-and-a-flag-stops-at-first-failure`; `K-20270101T172228Z-ebow-references-19-files-3-pass-the-pitch-check`; `K-20270101T172229Z-freesound-ebow-references-cc0-page-evidence-and-access`; `K-20270101T172230Z-ebow-references-have-20-db-more-energy-above-2-khz-than-the-normal-mode-render`; `K-20270101T172231Z-mxg-harmonic-mode-output-band-pass-q1-limits-purity`; `K-20270101T172232Z-mxg-velocity-scales-the-exciter-rail-about-6-db-per-halving`; `K-20270101T172234Z-juce-9-0-7-hardening-release-2026-12-07` (supersedes `K-20261205T113000Z-juce-9-0-6-latest`); `K-20270101T172235Z-juce-9-0-6-vst3-host-callbacks-reset-bypass-nan-and-midi-allocation`; `K-20270101T172236Z-github-hosted-runner-image-facts-unzip-and-macos-arm64-shortage`; `K-20270101T172237Z-claude-code-session-proxy-blocked-operations-2026-12`; `K-20270101T172239Z-github-web-upload-left-dot-zero-placeholders-and-arrived-as-seven-commits`; `K-20270101T172240Z-mxg-engine-cpu-cost-measures-2026-12`.

## 5. Sources checked after R7 and missing from the register

Added to `research/SOURCES.md` (section 'Added at S-RETRO'), with the source register item left for the planner to supersede: the 20 Freesound sound pages and pack readmes, the JUCE 9.0.7 tag and change list, the PyPI version check, the runner-images README snapshot of 2026-11-18, Alpine and CMake versions (source not named by the reviewer), the Mull release asset list read in CI, `actions/download-artifact` v8.0.2 (existence check and licence not recorded), Debian's Apache-2.0 text, the pinned skills commit and the owner's CC0 statement. Licence never read from the source: Freesound 43471 (page returned 403; evidence is the pack readme and the owner's statement, see `K-20270101T172229Z-freesound-ebow-references-cc0-page-evidence-and-access`), the two pack pages (read on the sound pages instead), and 18 register rows whose licence cell says 'not read', 'unknown' or 'as seen by R5' (listed by row number in SOURCES.md).

## Owed by the planner

| Item | Source | Record |
|---|---|---|
| A-004 / R-065: clamp the pickup centre to the sounding string, or document the dead zone | ADVERSARIAL_REVIEW.md A-004; REVIEW_RISKS.md | `L-20270101T171939Z-dead-zone-fix-was-applied-to-the-exciter-position-but-not-to-the-pickup` |
| JUCE pin 9.0.6 to 9.0.7 (`ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a`), D-001 amendment, CI and pluginval re-run: F-007 / R-054 | CODE_REVIEW.md | `K-20270101T172234Z-juce-9-0-7-hardening-release-2026-12-07` |
| Test proposals T-CORE-041 to T-CORE-047 (041/042 review, 043/044 adversarial, 045 mutation, 046 velocity, 047 Harmonic filter); T-PLUG-007 (review), T-PLUG-008, -009 and -011 (adversarial); T-META-006 (`mxg_render` limits) and T-META-007 (publication check). T-PLUG-010 is the existing pluginval check, whose success line is in the next row | TEST_PROPOSALS.md; ADVERSARIAL_REVIEW.md | `L-20261210T130000Z-output-guard-hides-poisoned-state`, `L-20261210T130100Z-audio-thread-glue-not-covered-by-core-rt-test`, `L-20261210T130200Z-cli-tool-numeric-input-unbounded`, `L-20261210T150000Z-host-lifecycle-callbacks-and-saved-state-unchecked`, `L-20270101T172045Z-protocol-mutation-survivors-have-no-owner-after-the-freeze` |
| Oracle update for the velocity rail and the Harmonic output filter (oracle unchanged; it has no velocity input) | DEVIATIONS.md round 2 entry | `L-20270101T171938Z-accepted-low-risk-on-velocity-was-the-owners-first-change-request`, `K-20270101T172232Z-mxg-velocity-scales-the-exciter-rail-about-6-db-per-halving`, `K-20270101T172231Z-mxg-harmonic-mode-output-band-pass-q1-limits-purity` |
| plan/GATES.md question 7 and the R-028 text (still describe velocity as swell only) | DEVIATIONS.md round 2 entry | `L-20270101T171938Z-accepted-low-risk-on-velocity-was-the-owners-first-change-request` |
| ENVIRONMENT.md line 146 and PLAN.md line 222: the pluginval success line; the knowledge-store pluginval item; ENVIRONMENT.md section 4 (Windows extraction) | TEST_CHALLENGE.md; DEVIATIONS.md | `L-20270101T171926Z-plan-cited-pluginval-lesson-yet-asserted-a-different-success-string`, `K-20270101T172223Z-pluginval-1-0-4-prints-success-not-all-tests-passed` |
| ENVIRONMENT.md section 5 and PLAN S-MUTATE: two Mull packages, exact asset names, per-file shards, `ulimit`, timeouts, the `download-artifact` pin | DEVIATIONS.md S-MUTATE entries | `K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check`, `K-20270101T172225Z-mull-mxg-core-shards-timings-memory-cap-and-scores`, `L-20270101T171936Z-workflow-additions-and-timeouts-not-in-the-environment-document-were-not-logged` |
| Merge R-053 to R-065 into `premortem/RISK_REGISTER.md`; R-058 (persist-credentials, hashed pip installs) and the mutation incremental tier are workflow decisions | REVIEW_RISKS.md | `L-20270101T171929Z-mutation-gate-compared-one-files-score-with-the-whole-project-floor`, `L-20270101T172043Z-protocol-a-floor-gate-must-state-the-scope-of-the-score-it-compares` |
| Owner actions: delete the throwaway branch `impl-20261205T104110Z-magnetic-exciter-vst-plan-neg` (commit 48ded1c); optionally confirm the licence of Freesound 43471 on its page | DEVIATIONS.md | `L-20270101T171942Z-plan-step-required-deleting-a-branch-the-session-proxy-refuses`, `K-20270101T172229Z-freesound-ebow-references-cc0-page-evidence-and-access` |

## Protocol performance

| Measure | Value |
|---|---|
| Protocol core and module versions; rigour level | core v4.0; modules software-ci v1.0, audio v1.0, ephemeral v1.0 (read 2026-12-09); rigour `standard` (plan/PROFILE.md) |
| Research rounds run; the round in which the last new load-bearing claim appeared | 3 rounds (minimum 3, maximum 6 for `standard`). `claims.json` has no round field. By the round records, the last new load-bearing claims (C-039, C-040) came from the round-2 adversarial review (R5); round 3 states that it produced corrections to the plan's model but no new external source or claim that changes a pin. The round of C-028 and C-029: not recorded |
| Cold-read passes; items found in each | 6 passes: pass 1 no report (items not recorded; fixes in commit f8d2907); pass 2: 36 (5 Critical, 7 High, 13 Medium, 11 Low); pass 3: 9 new (3 High, 4 Medium, 2 Low) plus 5 earlier items only partly resolved; pass 4: 19 (0 Critical, 1 High, 6 Medium, 12 Low); pass 5: 10 (1 blocking, 4 guess, 5 contradiction), FAIL; pass 6 (owner-authorised extra): 12 (2 blocking, 4 guess, 6 contradiction), FAIL. No pass was clean: `L-20261209T230000Z-late-hardening-left-gates-unconverged` |
| Pre-mortem rounds; new Critical and High risks in each; mitigations added (tests, steps, gates) | 3 rounds (converged at round 3 of 5). Round 1: 32 risks, 1 Critical (R-001) and 9 High (R-002 to R-009, R-014). Round 2: 12 new and 10 residual, 0 Critical, 1 new High (R-033) and 1 residual High (V-R-006). Round 3: 8 new, 0 Critical, 0 High. Register of 52 risks: 32 mitigated, 6 mitigated in part, 14 accepted. Mitigations by type (tests, steps, gates): not recorded as a count; the records name new frozen tests T-CORE-038, T-CORE-039, T-PLUG-005 and T-PLUG-006, decisions D-017, D-019, D-021 and later, and gate G-REFS |
| Assumption-audit verdicts (confirmed, falsified, unverifiable) | Class names in the records: VERIFIED / UNSUPPORTED-CONTRADICTED / REASONABLE-UNVERIFIED. Pass 1: 17 / 3 / 26. Pass 2: 19 / 4 / 26. Pass 3: 19 / 2 / 29. Pass 4 (owner-authorised beyond the bound; rows changed since pass 3 only): 4 / 6 / 5. All four verdicts FAIL |
| Implementation halts (`BLOCKED.md`), amendments (`TEST_CHALLENGE.md`) and `DEVIATIONS.md` entries | 0 BLOCKED.md files; 5 log rows with outcome 'blocked' (waits at G-REFS and G-LISTEN); 2 TEST_CHALLENGE.md items (frozen rt test hooks; pluginval success line), both owner-authorised; 24 DEVIATIONS.md entries (1 is a correction of log times) |
| Rounds at each gate | G-REFS 1 (no limit; `done`, with REF-02 audio arriving later); G-LISTEN 2 of 3 (`iterate`, then `proceed`); G-PERF not triggered; G-003 not yet opened (S-KNOW follows); G-002 and G-INT not required (plan) |
| Problems first found during implementation, each with the planning phase that should have caught it | 20, plus 3 implementer-only slips (below) |
| Planning checks that found nothing in this run | S-000 store comparison: 0 new lessons since c281f55, so nothing to screen under Rule 16; research round 3: 0 new load-bearing external claims; pre-mortem round 3: 0 Critical and 0 High; 2 of 13 sampled past-lesson rows in pre-mortem round 1 found no risk; G-PERF never triggered; 0 BLOCKED.md; adversarial review: 14 attack classes with no break in the classes listed and 7 of 7 earlier fixes held |

**Problems first found during implementation (row 8 in detail)**

| # | Problem | Found at | Planning phase that should have caught it | Record |
|---|---|---|---|---|
| 1 | pluginval success string | S-010 CI | cold read 3.6 and R0 checklist | `L-20270101T171926Z-plan-cited-pluginval-lesson-yet-asserted-a-different-success-string` |
| 2 | frozen rt hooks under ASan | S-006 CI | red verification (2E) | `L-20270101T171927Z-frozen-allocation-hooks-never-run-under-the-sanitizer-before-freeze` |
| 3 | `mxg_core` not PIC for the VST3 module | S-010 CI | environment spike (1.3.6) built only test targets | `L-20261210T082500Z-plugin-targets-not-built-locally-before-push` |
| 4 | F-001 engine poisoned by one non-finite value | S-REVIEW | pre-mortem 4.2 and T-CORE-034 (output-only check) | `L-20261210T130000Z-output-guard-hides-poisoned-state` |
| 5 | plug-in glue on the audio thread (F-004, F-005) | S-REVIEW | pre-mortem audio lens (PK-128) | `L-20261210T130100Z-audio-thread-glue-not-covered-by-core-rt-test` |
| 6 | reset, bypass, NaN in saved state (A-001 to A-003) | S-ADVERSARIAL | pre-mortem 4.2 (R-014 named untested glue) | `L-20261210T150000Z-host-lifecycle-callbacks-and-saved-state-unchecked` |
| 7 | pickup dead zone (A-004) | S-ADVERSARIAL | pre-mortem 4.2 (R-004 same class) | `L-20270101T171939Z-dead-zone-fix-was-applied-to-the-exciter-position-but-not-to-the-pickup` |
| 8 | unbounded CLI input (F-006, A-008) | S-REVIEW, S-ADVERSARIAL | specification of the render tool (2E) | `L-20261210T130200Z-cli-tool-numeric-input-unbounded` |
| 9 | Mull asset name and package dependency | S-MUTATE | environment research (1.3.6); planned CI-first contingency (R-012) | `K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check` |
| 10 | mutation shard memory starvation | S-MUTATE | pre-mortem 4.2 (R-012 covered run time, not memory) | `K-20270101T172225Z-mull-mxg-core-shards-timings-memory-cap-and-scores` |
| 11 | incremental mutation floor scope | S-LISTEN round 2 | cold read 3.6 of PLAN S-MUTATE action 6 | `L-20270101T171929Z-mutation-gate-compared-one-files-score-with-the-whole-project-floor`, `L-20270101T172043Z-protocol-a-floor-gate-must-state-the-scope-of-the-score-it-compares` |
| 12 | reference pool filter | S-LISTEN | assumption audit 4.7 and D-043 step 3 | `L-20261229T014600Z-reference-pool-filter-never-dry-run` |
| 13 | velocity range and Harmonic purity | G-LISTEN round 1 | pre-mortem 4.2 (R-028, R-008) | `L-20270101T171938Z-accepted-low-risk-on-velocity-was-the-owners-first-change-request` |
| 14 | test path refused by the freeze check | S-LISTEN | cold read 6 and assumption audit 4 | `L-20270101T171930Z-plan-named-a-test-path-that-the-freeze-check-refuses`, `L-20270101T172044Z-protocol-every-path-the-plan-asks-for-is-simulated-against-the-freeze-rule` |
| 15 | anonymous clone of private stores | S-000 | cold read 3.6 | `L-20270101T171941Z-s-000-planned-an-anonymous-clone-of-private-stores` |
| 16 | branch deletion refused | S-011 | cold read 3.6 (environment probe in S-000) | `L-20270101T171942Z-plan-step-required-deleting-a-branch-the-session-proxy-refuses` |
| 17 | Windows `unzip` missing | S-LISTEN | none foreseeable; a runner-image change on a later date | `L-20261229T014700Z-runner-image-tool-assumed-present` |
| 18 | macOS arm64 runner shortage | S-LISTEN, gates | pre-mortem 4.2 operational lens | `L-20270101T171932Z-hosted-macos-arm64-job-cancelled-for-lack-of-a-runner` |
| 19 | CI download timeout | S-INTEGRATE | cold read 3.6 against Rule 14 (bounded retry) | `L-20270101T171931Z-ci-download-steps-had-no-bounded-retry` |
| 20 | listener cue read as a defect | S-LISTEN | audio module: no rule for a wrong-way blind result | `L-20261229T211137Z-listener-cue-read-as-defect`, `L-20270101T172046Z-protocol-a-blind-pair-pass-rule-must-be-two-sided` |

Implementer-only slips with no planning phase: `build/` committed before `.gitignore` (`L-20261209T212700Z-build-directory-committed-before-gitignore`); backticks in an unquoted heredoc (`L-20261229T014800Z-unquoted-heredoc-runs-backticks`); estimated log times (`L-20270101T171935Z-log-times-were-estimates-not-clock-readings-again`).

**Five-line answer**

1. Prevented a real problem: Rule 14's negative runs (the NaN plug-in failed the pluginval step with 150 of 450 tests failed; the planted floor of 101 failed the mutation gate) and the fresh-context reviews (F-001 would have silenced the plug-in until the host re-prepared it; 10 Medium and 13 Low findings before merge); no change proposed.
2. Cost effort and found nothing: the checks in the last row of the table; they stay, with their counts recorded so that runs can be compared: `L-20270101T172048Z-protocol-checks-that-found-nothing-in-this-run-are-kept-and-counted`.
3. No rule covered: a cited lesson contradicted by the plan text (`L-20270101T172042Z-protocol-lessons-applied-claims-need-a-mechanical-check-against-the-plan-text`), and a floor compared with a score of another scope (`L-20270101T172043Z-protocol-a-floor-gate-must-state-the-scope-of-the-score-it-compares`).
4. No rule covered: a planned file path refused by the freeze check (`L-20270101T172044Z-protocol-every-path-the-plan-asks-for-is-simulated-against-the-freeze-rule`), and mutation survivors that only the planner can test (`L-20270101T172045Z-protocol-mutation-survivors-have-no-owner-after-the-freeze`).
5. No rule covered: a one-sided blind-pair pass rule that 0 of 3 passes twice (`L-20270101T172046Z-protocol-a-blind-pair-pass-rule-must-be-two-sided`), and unexplained red CI runs that the digest does not join to the log (`L-20270101T172049Z-protocol-the-retrospective-digest-joins-ci-history-to-log-rows`).

## What could not be determined

- The cause of the 15 failed and 2 cancelled `ci` runs listed in 1a: not recorded in any file read.
- The source of the string `ALL TESTS PASSED` in the plan: the plan cites a knowledge item tagged subject:pluginval that is in the knowledge store, which was not available here; a lesson of the lesson store uses that string for a different test executable (`L-20261031T100000Z-actions-run-steps-have-no-pipefail`).
- Which clock is right where EXECUTION_LOG.md times and git author times disagree.
- Cold-read pass 1 items; the round of claims C-028 and C-029; a count of pre-mortem mitigations by type; the per-file mutation scores of run 52621353024; image versions of the runners at the times of the failures.
