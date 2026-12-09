# Prior knowledge loaded in R0

Lesson store `qualitycoding/Lessons` at c281f55a7a542aab145275f9e527d6203b153388; knowledge store `qualitycoding/knowledge` at 0c243bd1bade68f09209007b45ca3f9107d57602. Matching tags: `domain:audio`, `domain:music-perception`, `tech:juce`, `tech:cpp`, `tech:cmake`, `tech:github-actions`, `tech:pluginval`, `tech:git`, `tech:github`, `tech:python`, `tech:bash`, `tech:shell`, and `applies:all`. Lessons are listed by severity, then most recent first.

## Prevention-rule checklist (254 items)

The cold read (3.6) and pre-mortem (Phase 4) work from this list.

- **PK-001** [Critical] Make every job name unique across workflows, run the tests in the deploying workflow itself, and name each expected check-run in the Done-when. _(L-20261204T210600Z-release-checks-did-not-prove-what-they-named)_
- **PK-002** [Critical] Before writing any check command into a plan, run it once against an input that must fail and once against an input that must pass, and commit both outputs. _(L-20261204T210100Z-plan-checks-that-cannot-fail)_
- **PK-003** [Critical] Blind-listening references must be correlated against sources before the round is issued _(L-20261106T010000Z-verify-blind-references-against-sources)_
- **PK-004** [Critical] When a model defines more than one reference value for the same unit (here two different frequencies both called a "reference"), every fixture using that unit must declare which reference it used, and a cheap, dependency-free test must assert the declaration is present before any value-level test runs. _(L-20261004T150300Z-fixture-cents-reference-undeclared)_
- **PK-005** [High] Write every figure that a plan record cites to a committed spike output file in the same command that produces it, with the command and exit status, and re-run it after any change to its inputs. _(L-20261204T213000Z-evidence-cited-but-not-committed)_
- **PK-006** [High] For every assertion in a frozen test, quote the DECISIONS sentence that requires it; a passing prototype does not show the decisions are complete. _(L-20261204T210200Z-decisions-did-not-state-what-the-frozen-tests-assert)_
- **PK-007** [High] Anchor every verbatim extraction at its section heading and print the first line of each extracted block for comparison with the rule's title before committing. _(L-20261204T210000Z-verbatim-rule-extraction-matched-the-wrong-numbered-list)_
- **PK-008** [High] When a listener names a cue, measure it at a resolution finer than the cue's duration (here 1 ms for a 10 ms event) on both the reference and the candidate before changing the engine. _(L-20261203T101300Z-coarse-onset-metrics-hid-the-heard-cue)_
- **PK-009** [High] Cut listening clips at an onset detected in the audio itself and assert the detected onset in the test; never trust annotation times for alignment. _(L-20261203T101100Z-blind-pair-clip-cut-at-midi-time-not-onset)_
- **PK-010** [High] Every file in a listening bundle that derives from a source recording is checked against an independently decoded and resampled source (correlation >= 0.99) in a frozen test, and the check runs before any round is issued. _(L-20261203T101000Z-blind-pair-reference-sample-rate-mislabelled)_
- **PK-011** [High] Show every CI guard passing on a known-good result before relying on it: run it once against a run where the tested thing succeeds, and never carry state between lines of an action's multi-line script. _(L-20261130T175845Z-ci-guard-written-inline-never-run-against-a-pass)_
- **PK-012** [High] For every test named in a step's Done-when, trace every production symbol it calls to the step that implements it, and require that step to be the named step or one of its dependencies. _(L-20261130T172523Z-done-when-tests-need-later-steps-stubs)_
- **PK-013** [High] After the freeze, list every numeric target of the intake block and name for each the test or CI step that fails when it is missed, or the human observation that replaces it and its gate. _(L-20261130T165503Z-intake-performance-targets-without-a-gate)_
- **PK-014** [High] Re-read `default_branch` from the API after the first push and again immediately before any step that depends on it; never infer it from a probe made when the repository was empty. _(L-20261130T165500Z-default-branch-assumed-from-empty-repo)_
- **PK-015** [High] When a success criterion is delivered by page glue code, freeze at least one test that executes the page script itself (a minimal fake DOM is enough, with no dependency) for each degraded condition the criterion allows; helper-level tests are not sufficient. _(L-20261128T175500Z-page-wiring-untested-below-pure-helpers)_
- **PK-016** [High] For every filter derived from user-controlled analog parameters, compute pole radius over the full accepted sample-rate range and parameter corners before closing the step, and clamp any prewarp or warp frequency below Nyquist. _(L-20261120T150000Z-bilinear-prewarp-unguarded-near-nyquist)_
- **PK-017** [High] For every frozen threshold on a physical mechanism, write the mechanism's sign or monotonicity from first principles in the test comment and check that the asserted inequality has that sign before calibrating its magnitude. _(L-20261120T120000Z-v1-test-encoded-an-impossible-direction)_
- **PK-018** [High] For every rendered test, write the events with every routing field explicit (channel, string) and confirm the engine's choice by calling its inspection function on the exact events before freezing the expected value. _(L-20261120T090000Z-oracle-premise-not-run-on-the-tests-actual-input)_
- **PK-019** [High] Before stating that a frozen test survives an amendment, (1) grep every hashed test file for each constant, count and identifier the amendment changes — including derived quantities such as the number of tests, jobs, files or parameters, and literal tool output the tests expect (for example `Ran 30 tests`) — and classify every hit; and (2) run the oracle on each affected test's exact configuration and compare the predicted value with its threshold. Cite both outputs in the decision. _(L-20261119T130000Z-test-validity-asserted-before-prediction)_
- **PK-020** [High] Run a feature comparison (spectral centroid, band decay, tail level) between references and candidates before round 1; record the mismatches. _(L-20261106T180200Z-reference-fit-before-listening)_
- **PK-021** [High] For every frozen numeric target, name the audible property it constrains and the reference value; if the reference breaks the target, escalate before round 1. _(L-20261106T180100Z-frozen-metric-caps-the-property-under-listening)_
- **PK-022** [High] Before freezing a plan, mechanically resolve every referenced ID and simulate every blocked path through its defined gate. _(L-20261106T123000Z-cold-read-explicit-references)_
- **PK-023** [High] Run boundary inputs and pitch-matched architecture spikes before converting any DSP assumption into a frozen test. _(L-20261104T014600Z-spike-caught-filter-and-bandwidth-defects)_
- **PK-024** [High] Cross-check every generated path and identifier against the frozen adapter assertions before declaring the plan internally consistent. _(L-20261104T013500Z-plan-evidence-branch-contract-mismatch)_
- **PK-025** [High] For every metric a harness reports, the harness must contain the exercising action (click, key press, call); a `?? 0`/null-fallback on an unexercised metric fails review. _(L-20261101T041800Z-perf-harness-must-exercise-what-it-reports)_
- **PK-026** [High] Before adding any upload of built binaries, check the repository's visibility with `gh api repos/<owner>/<repo> --jq .visibility`. For a public repository, treat the upload as publication and gate it behind the external-action gate. _(L-20261015T090000Z-public-repo-artifacts-are-publication)_
- **PK-027** [High] Before a plan states an equivalence level, a block size or a performance multiple as a requirement, run a spike that measures it on the real engine and cite the spike output file next to the number; until then write the figure as 'unmeasured default'. _(L-20261009T234100Z-intake-defaults-and-draft-numbers-stated-before-measurement)_
- **PK-028** [High] Set numeric acceptance targets after measuring the old and new implementations once, and say in the plan which targets are expectations rather than gates. _(L-20261009T120011Z-numeric-realism-targets-set-before-attainable-range)_
- **PK-029** [High] Every expected value that results from running an algorithm on an input must be produced by executing the reference implementation on the exact test input. A formula derived by hand is never accepted, even inside the generator script. _(L-20261008T151500Z-reasoned-expected-value-wrong)_
- **PK-030** [High] In planning, simulate every (fingering, intended mode) pair with the chosen exciter at default settings and record which mode it locks to; any wrong lock is a decision or a risk before freezing. _(L-20261007T150700Z-regime-selection-per-note)_
- **PK-031** [High] Every formula in DECISIONS.md that maps a control to model parameters must be run in a planning spike across the control's full range, and its default output must equal the spike's verified operating point. _(L-20261007T150600Z-control-mapping-formulas-unverified)_
- **PK-032** [High] In planning, run a spike of the chosen exciter + resonator on at least 3 notes x 3 dynamics and compare its harmonic levels with the reference recordings using the frozen metric; if the spike misses by more than the threshold, change the architecture (e.g. add nonlinear propagation or radiation filtering) before freezing. _(L-20261007T150500Z-linear-bore-realism-ceiling)_
- **PK-033** [High] Before freezing any reference-comparison threshold, compute the metric on the reference data in a planning spike and show that a single plausible synthetic value (or the reference median itself) passes the frozen criterion. _(L-20261007T150400Z-threshold-not-checked-against-reference-spread)_
- **PK-034** [High] Measure pitch-invariance of a nonlinear voice at the nonlinearity's output (harmonic levels relative to the fundamental), separately from the fixed-frequency stages after it; never use whole-chain brightness as the invariant. _(L-20261004T162213Z-timbre-invariance-measured-on-whole-chain)_
- **PK-035** [High] Freeze a test only together with its executable form and the recorded baseline that sets its threshold; route any later threshold change through the reset rule and log the old and new values. _(L-20261004T162211Z-frozen-tests-drifted-from-harness)_
- **PK-036** [High] After any change to shared or general-purpose scoring code motivated by fixing one specific failing case, re-run the complete test suite before considering the fix validated -- especially when the change alters a computed numeric value rather than only a branch condition, since a value-level change can silently shift other, previously-correct cases. _(L-20261004T150500Z-cross-library-float-fix-regressed-passing-cases)_
- **PK-037** [High] Before freezing a C++ (or any strongly-typed) interface header, write a throwaway sketch implementation of every declared function against the header alone, not just enough to let stub-based red verification pass -- red verification proves the header compiles, not that it is sufficient. _(L-20261004T150400Z-interface-gap-found-only-by-implementing)_
- **PK-038** [High] When a numeric constant appears in both a frozen header and a frozen fixture, grep both for that constant's name/role and diff the values before freezing either. _(L-20261004T150200Z-frozen-header-default-contradicted-fixture)_
- **PK-039** [High] For every parameter that defines the scored state, add a test asserting how many notes the energy function receives before writing calibration or demo code. _(L-20261004T102003Z-window-semantics-off-by-one)_
- **PK-040** [Medium] After any scripted insertion into a structured document, assert that every heading ID occurs exactly once and that no line contains two headings, and make the edit replace exactly one occurrence (fail if the anchor occurs more than once). _(L-20261204T235900Z-anchor-text-duplicated-by-insert-edit)_
- **PK-041** [Medium] Allow a review step to commit its scripts and outputs under reviews/evidence/, or state in the report that the numbers are single-source and not reproducible. _(L-20261204T234400Z-review-evidence-kept-in-scratch-outside-the-repository)_
- **PK-042** [Medium] Fill the commit column with the previous commit's hash plus a note, never a placeholder; stamp each row with the time it is written; check the column count of every table row with a script before committing. _(L-20261204T234100Z-run-records-written-with-placeholders-and-back-dated-times)_
- **PK-043** [Medium] After each review step, write one lesson per fixed finding class, or state in the review the Rule 11 clause that excludes each unfixed finding. _(L-20261204T233600Z-review-caught-defects-not-recorded-as-lessons)_
- **PK-044** [Medium] After applying any review finding that corrects your own work, write its lesson in the same commit as the fix. _(L-20261204T210900Z-planning-lessons-recorded-late)_
- **PK-045** [Medium] Calibrate a relative level in at least two structurally different configurations and compare against measured output, not only the configuration used to choose the constant. _(L-20261203T101400Z-level-estimate-ignored-a-downstream-stage)_
- **PK-046** [Medium] Before a held-out listening test, compare the spectral balance of calibration and held-out sets at matched pitch and fit any configuration on held-out notes that are not in the listening set. _(L-20261203T101200Z-reference-sets-differ-in-recording-configuration)_
- **PK-047** [Medium] Do not accept an untested path that every first-time user executes; write the test (Phase 2) before relying on a manual smoke test to catch it. _(L-20261130T203002Z-accepted-untested-path-was-the-first-use-flow)_
- **PK-048** [Medium] At every turn start compare the resume note's last commit with `git log -1`; if the note is behind, rebuild it from the log before any other action. Update the note in the same commit as each chunk of work. _(L-20261130T165504Z-stale-resume-note-after-many-commits)_
- **PK-049** [Medium] Never send a gate and the command it guards in the same batch of parallel tool calls. Send the gate alone, read its result, then send the guarded command; or put both in one script whose gate exits non-zero. Use parallel calls only for independent reads. _(L-20261129T005500Z-gate-and-push-sent-as-parallel-calls)_
- **PK-050** [Medium] At intake, ask the owner for the size of any collection the job will read, derive the run time from it at the documented request spacing, and state the result in the plan with a `timeout-minutes` value set from that figure. _(L-20261129T002458Z-collection-size-and-run-time-assumption-too-low)_
- **PK-051** [Medium] Load `verify-before-reporting` before the first state-changing command of a task. Write every precondition as `if ! check; then exit 1; fi`, or run it as its own command and read the output before the next one; never as `check && echo ok`. _(L-20261128T210500Z-precondition-in-and-list-ignored-by-set-e)_
- **PK-052** [Medium] When writing any outbound call, pass an abort signal with an explicit timeout before writing the retry logic, and use the existing helper for every update of a map that has a "later wins" rule. _(L-20261128T172500Z-network-calls-written-without-timeouts)_
- **PK-053** [Medium] Run status edits as their own command, never after a `&&` chain whose earlier parts can fail. After any status change, read back every file that records status (plan/PLAN.md header, .checkpoints/state.json status and pending, RESUME.md) and check they agree before pushing. _(L-20261128T165500Z-checkpoint-status-not-verified-after-write)_
- **PK-054** [Medium] When arguing that a self-triggering job terminates, check the argument in every mode the job has (normal, degraded, error), and prefer a structural guard (trigger filters) over an idempotency argument. _(L-20261128T150000Z-fallback-argument-not-checked-in-degraded-mode)_
- **PK-055** [Medium] In any script that matches relative paths against literal prefixes/suffixes (exclusions, allowlists, manifest filters), normalize with `.as_posix()` (or match on `path.parts`). A check that passes on Linux and fails only on Windows is a portability bug in the check, not a Windows problem. _(L-20261122T126000Z-backslash-paths-break-startswith-exclusions)_
- **PK-056** [Medium] When a CI step discovers built binaries by glob, assert the discovered path is executable-shaped (suffix allowlist) and print candidates on mismatch. rglob order is filesystem-dependent: never let `next()` over an unfiltered glob choose what to run. _(L-20261122T125000Z-glob-discovery-picks-project-files)_
- **PK-057** [Medium] Assert on a tool's documented/observed output for its exact pinned version, captured once from a real run — never on strings "it probably prints". When a validator step fails, the first question is "what did it actually print": capture everything, every time. _(L-20261122T124000Z-pluginval-success-marker)_
- **PK-058** [Medium] For any CMake project that will ever pull in JUCE (or other C-implementing dependencies), declare `LANGUAGES C CXX` from the start; the headless engine phase is not proof the full build is C-free. _(L-20261122T121000Z-juce-needs-c-language)_
- **PK-059** [Medium] Pitch-estimation windows must contain at least ~4 cycles of the lowest tested frequency before a measurement is called decidable; when a test cannot fail against any implementation, fix the test, not the analyser. _(L-20261122T033000Z-pitch-window-too-short-to-measure)_
- **PK-060** [Medium] For pinned GitHub raw content, pre-approve the jsdelivr mirror URL form (rewrite host, insert `@` before the commit) and always verify content hashes from the mirror exactly as for the primary source; never weaken pins because a host is flaky. _(L-20261122T032000Z-raw-github-unreachable-jsdelivr-mirror)_
- **PK-061** [Medium] Before recording an absence-of-evidence claim, run at least two searches phrased around the specific comparison (for example 'X vs Y measurement study'), list them in the round log, and word the claim as 'none found in the searches listed'. _(L-20261119T160200Z-absence-of-evidence-without-targeted-search)_
- **PK-062** [Medium] Record agent availability as 'tool present, capacity unverified' at intake, and give every step that needs a fresh-context agent a written fallback (retry after reset, then a disclosed separated pass). _(L-20261119T150000Z-review-agents-assumed-available)_
- **PK-063** [Medium] Before writing a test that touches an existing class, open its header and one existing test that uses it, and copy the call pattern. _(L-20261119T130100Z-test-written-against-guessed-processor-api)_
- **PK-064** [Medium] Before writing an oracle assertion or a measurement helper, compute its quantity on the source's own worked case and on a synthetic signal with the dynamic range of the real material (for audio bands: a strong low partial at least 60 dB above the measured band), and confirm both reproduce the known answer; express bounds as physical plausibility limits, never as expected operating ranges. _(L-20261113T210500Z-comb-check-measured-standing-wave-ratio)_
- **PK-065** [Medium] When a design relies on one workflow causing another, on a bot pushing to a protected branch, or on a scheduled alarm, check GitHub's documented behaviour for GITHUB_TOKEN, workflow_run and the 60-day rule before fixing the design. _(L-20261107T201004Z-github-actions-rules-about-github-token-workflow-triggers-and-schedule)_
- **PK-066** [Medium] Before specifying a control, ask which identity can execute and which can approve it. If the same identity does both, record the control as procedural and the consequences as an accepted risk; do not write a test that presumes two identities. _(L-20261107T201003Z-tests-were-specified-for-owner-only-controls-that-an-agent-holding-the)_
- **PK-067** [Medium] After every amendment batch, search the whole plan for the phrases the batch superseded and fix or mark each hit, and add those phrases to the mechanical checker so the next batch is covered automatically. _(L-20261107T201002Z-amendment-rounds-left-stale-wording-that-contradicted-the-new-decision)_
- **PK-068** [Medium] Do not read a change in score between rounds as an effect unless the draw is held fixed or at least 30 pairs are used. _(L-20261106T180300Z-twelve-pairs-too-noisy-to-steer-iteration)_
- **PK-069** [Medium] Detached retry loops must live on durable storage _(L-20261105T233000Z-detached-loops-need-durable-storage)_
- **PK-070** [Medium] Probe each host the plan depends on at the start of the step that needs it, record the time, and give every download a human fallback. _(L-20261105T220500Z-probe-reachability-and-reprobe-before-download-steps)_
- **PK-071** [Medium] Treat a licence label as usable only when the page also names the creator or links the original release, and the licence is read there; otherwise list the source as a lead. _(L-20261105T221500Z-aggregator-licence-label-without-creator)_
- **PK-072** [Medium] Write each source into the round log's 'Sources checked' section as it is opened, with its outcome and licence, so that a context reset cannot erase it. _(L-20261105T221000Z-source-facts-lost-in-context-reset)_
- **PK-073** [Medium] A bootstrap or resume script must never reset, force-checkout or delete a branch; it fast-forwards or stops with a distinct exit code. _(L-20261105T215500Z-bootstrap-branch-reset-is-not-idempotent)_
- **PK-074** [Medium] Stage every executable helper onto executable local storage and run a trivial invocation before using it for Git. _(L-20261105T213000Z-mount-credential-helper-exec)_
- **PK-075** [Medium] Launch anything longer than about two minutes with `setsid nohup sh script.sh > log 2>&1 < /dev/null &` and poll the log; keep deliverables and downloads on the persistent mount; never combine `curl -C -` with `-r`, append the missing tail of a fixed range explicitly. _(L-20261104T101500Z-detached-jobs-survive-tool-timeouts)_
- **PK-076** [Medium] When a check fails for reasons that do not add up, extract the exact code path into a minimal standalone reproducer first; do not assume the harness, environment or data are at fault and do not add defensive changes to unrelated code. _(L-20261104T100000Z-reproduce-latent-parsers-standalone)_
- **PK-077** [Medium] Never expand a credential into a command line, URL, header argument or file; require an authenticated client or secret-injection channel before GitHub writes. _(L-20261104T014500Z-credentials-in-command-lines)_
- **PK-078** [Medium] Before launching an interpreted audio sample loop, compute total sample iterations and keep each foreground run within a measured small workload; use deterministic pairwise extreme cases and checkpoint independent stages rather than an exhaustive control-product run. _(L-20261104T010000Z-spike-workload-exceeded-call-lifetime)_
- **PK-079** [Medium] When restaging Python-provided CMake from a no-exec mount, copy the complete `cmake/data` tree, restore executable bits only in its `bin` directory, and invoke the staged binary directly rather than relying on a module entry point. _(L-20261104T004100Z-cmake-package-needs-data-and-exec-bits)_
- **PK-080** [Medium] Place Git credential-cache sockets in a mode-0700 temporary directory, never in repository artifacts or on a mount whose permissions cannot be tightened. _(L-20261103T231500Z-credential-cache-socket-mount)_
- **PK-081** [Medium] Write every piece of prose and every language rule for this person in British English (-ise/-yse, -our, -re, single quotation marks, day-month-year dates), and cite British academic or publisher sources (the Oxford English Dictionary, Oxford and Cambridge University Press works, university and learned-society style guides) instead of American ones, unless the person asks for another variety. _(L-20261102T232000Z-american-conventions-and-us-sources-for-british-english-user)_
- **PK-082** [Medium] In the first reply of any task that needs a new repository or a hosting setting, probe the call (or assume it is refused in a Claude cloud session) and ask the owner for every such human action in one message, with the exact setting. _(L-20261102T225600Z-new-repo-and-pages-settings-refused-mid-run)_
- **PK-083** [Medium] When a controller pins audited source commits but a rollout phase publishes artifacts onto the same branches, expect uniform one-commit drift and verify parentage instead of comparing SHAs; write the observed SHA and the parent-chain evidence into the per-repository deviation record. _(L-20261102T085700Z-rollout-addendum-commits-cause-predictable-tip-drift)_
- **PK-084** [Medium] For any change that touches threading or the audio path, add or run a host-style stress test (random parameter automation at several block sizes, re-prepare mid-run) in CI before merging; treat an intermittent pluginval failure as a reproducible bug to be captured by such a test, not as a flake. _(L-20261101T140000Z-intermittent-host-failure-needs-a-stress-test)_
- **PK-085** [Medium] Never assume the primary unity file is the whole module; check for split units, headless cores, and amalgamated C units before first compile. _(L-20261101T130000Z-mount-build-cache-and-split-units)_
- **PK-086** [Medium] Caches of expensive third-party checkouts live on the durable mount (`/mnt/agents/<name>-cache`), never only in `/tmp`; after any recycle, re-run the restage check before building. _(L-20261101T124000Z-sandbox-recycle-mid-build)_
- **PK-087** [Medium] Treat only the mount as durable, never as a build surface: stage builds in /tmp, copy artifacts back, retry lock-file operations, chmod after every copy from the mount. _(L-20261101T042200Z-portal-mount-no-symlinks-or-exec-bits)_
- **PK-088** [Medium] The commit that applies a gate response also adds/updates the gate record file on the branch that will merge; the merge checklist includes "GATE-*.md for every gate passed". _(L-20261101T042000Z-commit-gate-records-with-the-response)_
- **PK-089** [Medium] Treat a "DONE" in a prior review as a hypothesis: for each item run the grep, read the exit path, or open the run, and record the evidence next to the verdict. _(L-20261031T100100Z-verify-conformance-claims-against-the-tree)_
- **PK-090** [Medium] Before the first build step of any run, classify the environment as stable or ephemeral with observed evidence and record it in the environment document; if ephemeral, put the restaging script and durable-surface layout in place before the first configure. _(L-20261031T000000Z-probe-environment-class-at-run-start)_
- **PK-091** [Medium] Treat a file with a very low mutation score as "this stage may be untested or broken", and write a test from the stage's documentation before reading its mutants one by one. _(L-20261029T020000Z-start-mutation-review-at-lowest-file)_
- **PK-092** [Medium] Time the unit executable before wiring up Mull; budget mutants x suite time / workers against the job limit, and choose the test subset up front. _(L-20261029T010000Z-mull-reruns-whole-suite-per-mutant)_
- **PK-093** [Medium] Before the final planning commit, verify the target remote and run an authenticated `git ls-remote` with a non-secret ephemeral credential path; if either is unavailable, report the persistence limitation rather than claiming a push. _(L-20261029T004636Z-final-push-preflight)_
- **PK-094** [Medium] Verify Git smart-HTTP access with a non-mutating push through an ephemeral credential helper before relying on repository write access. _(L-20261028T233100Z-git-auth-header)_
- **PK-095** [Medium] Run pluginval (strictness 5 or higher) in CI from the first build that produces a plugin binary; do not rely on unit tests for host-contract rules. _(L-20261028T215000Z-vst3-validator-not-in-local-suite)_
- **PK-096** [Medium] Resolve every pinned version against the upstream tag/release list (`gh api repos/<o>/<r>/releases`, `git ls-remote --tags`) when writing the plan, and check the defaults of any wrapper action that downloads a second artifact. _(L-20261028T200000Z-pinned-tool-version-does-not-exist)_
- **PK-097** [Medium] For any framework with a paid tier, read the current EULA/licensing page for the pinned major version before writing the license assumption; never carry a licensing premise across major versions. _(L-20261027T123000Z-juce-license-assumption)_
- **PK-098** [Medium] When the intake batch includes a knowledge store, always present the proposed location explicitly as its own numbered intake item and probe its existence (`git ls-remote` / repo API) before recording it; never silently adopt the protocol default. _(L-20261027T121000Z-wrong-knowledge-store)_
- **PK-099** [Medium] After applying triage proposals, render the record from where each was applied (file and section), not from the proposal; label any proposal that was not adopted in full as "partly applied" with the reason, and grep the record for paths that do not exist in the plan. _(L-20261023T223300Z-r0-table-quoted-proposals-not-adopted-text)_
- **PK-100** [Medium] Make S-000 the first plan step: clone qualitycoding/Lessons and qualitycoding/knowledge, list the lessons matching the task's tags, record the commits read in state.json, and start no research until it is done. _(L-20261009T234124Z-addendum-adopted-after-run-and-stores-not-read-again)_
- **PK-101** [Medium] If a tool result says NOT RUN, call the tool again before writing any closing text, and end a turn only when the user's request has an answer. _(L-20261009T234116Z-add-repo-came-back-not-run-and-turn-ended)_
- **PK-102** [Medium] After any push that used a pasted token, run `git config --get-regexp 'url|remote'` and grep the repository for `github_pat_` and `ghp_`, and clean what you find before the turn ends. _(L-20261009T234112Z-token-url-left-in-git-config-after-unsetting-insteadof)_
- **PK-103** [Medium] In a setup script, run `apt-get update || echo 'warning: update failed'` before the first install, then check that each required package is installed with `dpkg -s`. _(L-20261009T234108Z-apt-install-before-update-and-set-e-aborted-on-unrelated-repo-error)_
- **PK-104** [Medium] Before freezing any test, run it against an independent oracle implementation of the decision and fix every test the oracle cannot pass. _(L-20261009T234102Z-draft-test-unsatisfiable-found-by-oracle-t-021)_
- **PK-105** [Medium] Add a first plan step S-000 that clones qualitycoding/Lessons and qualitycoding/knowledge, lists the lessons matching the task's tags and records the commits read, and do not start research until it is done. _(L-20261009T232008Z-addendum-adopted-after-run-stores-not-read)_
- **PK-106** [Medium] Commit every spike that backs a deviation or a claim to research/spikes/<name>/ together with its output before citing it, and never cite a path under /tmp. _(L-20261009T232004Z-deviation-evidence-cited-lost-tmp-spikes)_
- **PK-107** [Medium] On the first turn of any task, before research, clone or ls-remote qualitycoding/Lessons and qualitycoding/knowledge (anonymously or with the session credentials), load the lessons whose tags match the task, and tell the human which tags and commits were used, whether or not the addendum was supplied. _(L-20261009T193619Z-addendum-adopted-after-run-again)_
- **PK-108** [Medium] Strengthened (add_repo was not available this time): at intake (0.3.7), probe 'gh api repos/<owner>/<repo>' for every repository the task names; if access is not enabled, tell the human immediately which repositories to attach instead of discovering it at the closing step. _(L-20261009T193618Z-repo-not-attached-probe-first)_
- **PK-109** [Medium] Ship every upload bundle with an UPLOAD.md that states the target branch, each path, and whether it overwrites, adds or deletes, and verify afterwards by comparing tree hashes of the fetched tip with the expected tree. _(L-20261009T193617Z-manual-upload-bundle-hygiene)_
- **PK-110** [Medium] Install a check (pre-commit or Makefile target) that fails when src/ changes while results/*.json carry an older provenance.git_commit, and run it at every step after S-009. _(L-20261009T193614Z-src-change-after-production-run-d025)_
- **PK-111** [Medium] Before any job above N=5e3, estimate peak memory from nnz and compare with 'free -m' and the cgroup limit, abort if the estimate exceeds 60 percent, and never run two heavy jobs concurrently. _(L-20261009T193613Z-heavy-jobs-without-memory-preflight)_
- **PK-112** [Medium] Any number printed as a bound must be rounded in the safe direction (up for upper bounds, down for lower bounds), and a unit test must check bound >= value for a value that rounds down. _(L-20261009T193609Z-sci-bound-round-to-nearest)_
- **PK-113** [Medium] Before sending any upload bundle, compare 'unzip -l <zip>' to 'git diff --name-status <remote-tip>..HEAD' and require an exact match, including dot-directories. _(L-20261009T193604Z-zip-exclude-dotfiles-dropped-checkpoints)_
- **PK-114** [Medium] Make every long study resumable from saved state and run it in slices shorter than the tool limit; test survival with a heartbeat before relying on a background process. _(L-20261009T192617Z-solver-studies-exceeded-tool-limit-and-background-runs-died)_
- **PK-115** [Medium] When a host is reported unreachable, read `$HTTPS_PROXY/__agentproxy/status` and the allowlist configuration before attributing the failure to either. _(L-20261009T192613Z-codeberg-called-not-allowlisted-without-checking-the-live-proxy)_
- **PK-116** [Medium] Before a history rewrite, record the remote HEAD from `git ls-remote` and use it as the explicit lease; never fall back to --force. _(L-20261009T192612Z-filter-branch-rewrite-then-force-push-with-the-wrong-lease)_
- **PK-117** [Medium] State a scheme's order only as measured in a manufactured-solution test, with the norm named. _(L-20261009T192609Z-van-leer-correction-claimed-second-order-measured-1-55)_
- **PK-118** [Medium] After any change to the model formulation, regenerate every table and figure that cites it, and list each data file's formulation in the manifest. _(L-20261009T192606Z-results-from-superseded-ramp-stayed-in-the-thermal-table)_
- **PK-119** [Medium] When a point in a series does not converge, inspect its residual history for periodicity before assigning a cause, and state the evidence in the report. _(L-20261009T192605Z-limit-cycle-described-as-ran-out-of-time)_
- **PK-120** [Medium] Do not report an order from fewer than four meshes or from meshes that do not show monotone behaviour; report the extended range first. _(L-20261009T192604Z-order-fitted-from-pre-asymptotic-meshes-then-withdrawn)_
- **PK-121** [Medium] Fit convergence orders only to integral or otherwise smooth functionals, never to point extrema or interpolated isotherms. _(L-20261009T192602Z-point-extrema-and-interpolated-isotherm-gave-nonsense-orders)_
- **PK-122** [Medium] On the first turn of any task, before research, run `git ls-remote https://github.com/qualitycoding/Lessons HEAD` and the same for `knowledge`; if both answer, load the lessons whose tags match the task and tell the person which tags were used, whether or not the addendum was supplied. _(L-20261009T192000Z-lessons-addendum-adopted-after-implementation-and-follow-on-research)_
- **PK-123** [Medium] Commit once per plan step, rewrite `.checkpoints/state.json` in that commit, and open DEVIATIONS.md at the first departure from the plan with one line per changed assertion or decision. _(L-20261009T191900Z-implementation-reported-in-one-66-file-commit-with-no-deviations-or-execution-log)_
- **PK-124** [Medium] At the start of each turn that continues a run, run `git -C <dir> rev-parse HEAD` and `git fetch origin && git log --oneline HEAD..origin/main`; before numbering any spike, decision or test, list the existing IDs on origin. _(L-20261009T191800Z-local-clone-fell-behind-origin-and-was-later-lost-in-a-sandbox-reset)_
- **PK-125** [Medium] After the first step that adds a browser test, push the branch and run the CI browser job; until a CI run id is recorded in .checkpoints/state.json, list every browser test as 'implemented, unverified' in the handoff. _(L-20261009T191300Z-browser-suite-first-ran-after-the-whole-implementation-was-pushed)_
- **PK-126** [Medium] Before recording a dependency as unavailable in the planning sandbox, run the clone or install command and keep its error output in research/; if it works, compile the frozen tests against it before the freeze. _(L-20261009T161600Z-integration-tests-frozen-as-compile-unverified-juce-reachable-later)_
- **PK-127** [Medium] After implementing a UI section, tick each bullet of the plan section as built, deviated (with a DEVIATIONS.md entry) or not built; a bullet with no entry blocks the commit message from saying 'per plan'. _(L-20261009T161200Z-edocontrol-differs-from-plan-3-3-and-nothing-logged)_
- **PK-128** [Medium] In every pre-mortem for an audio plugin, add a lens 'what does the audio thread lock, allocate, or wait on' and mitigate by lock-free reads of a preallocated snapshot. _(L-20261009T161100Z-audio-thread-takes-mutex-and-copies-vectors-not-in-premortem)_
- **PK-129** [Medium] Compute every displayed pitch by calling the same engine function that produces the sound; add a test that, for each tuning mode, equates the label frequency to the engine frequency within 0.01 cent. _(L-20261009T161000Z-ji-labels-computed-with-12-tet-maths-in-the-editor)_
- **PK-130** [Medium] Before using a JUCE API, grep the checked-out JUCE headers for it, and when a newer API is used add a minimum-version check (static_assert on JUCE_MAJOR_VERSION) to the project in the same commit. _(L-20261009T160900Z-juce-api-assumed-from-memory-compile-caught-and-version-floor-unchecked)_
- **PK-131** [Medium] Commit once per plan step and rewrite .checkpoints/state.json in that commit; open DEVIATIONS.md at the first departure from the plan, and list in it every changed assertion, dropped test, or section-3.3 behaviour not built. _(L-20261009T160600Z-protocol-records-not-kept-one-implementation-commit)_
- **PK-132** [Medium] At Phase 0, if the knowledge store is not named in intake, ask for it once, and until it is named load the default store (a repository called Lessons or knowledge owned by the target repo's owner) before research starts. _(L-20261009T160500Z-lessons-addendum-adopted-after-implementation-again)_
- **PK-133** [Medium] When asked to push to a GitHub repo, call add_repo with access=push for it before trying any user-supplied token; if a token is pasted anyway, never write it to any file and treat it as exposed (advise revoking it). _(L-20261009T160400Z-pasted-token-rejected-401-add-repo-not-tried-first)_
- **PK-134** [Medium] When UI code cannot be run, list every UI behaviour from the plan (PLAN section 3.3) in the checkpoint's `unverified` array, each mapped to an operational test ID, and move any decision that can be computed without a window (label culling, font fit, cache key) into a pure function with a unit test. _(L-20261009T160200Z-ui-compiled-but-never-run-and-smoke-test-abandoned)_
- **PK-135** [Medium] When a file must exist on main early, commit the same final content in both places, or bootstrap a minimal workflow that the branch does not override; diff before choosing a merge strategy. _(L-20261009T151301Z-workflow-files-were-pushed-straight-to-main-which-diverged-h)_
- **PK-136** [Medium] Probe scopes with read endpoints or a GET of /user, /repos and the permissions field, or on a throwaway object created for the purpose; never write to a live object to test. _(L-20261009T151201Z-a-permission-probe-overwrote-the-body-of-pr-1)_
- **PK-137** [Medium] If a manual dispatch is on the critical path, put a minimal dispatchable workflow on the default branch in the bootstrap step and state the exact UI path to the person. _(L-20261009T151001Z-the-plan-s-mitigation-for-workflow-dispatch-needing-the-defa)_
- **PK-138** [Medium] Dry-run the release workflow, including the rollback input, on a throwaway ref before the release gate, and give every input a non-empty default. _(L-20261009T150901Z-the-deploy-workflow-broke-on-an-empty-ref-input-and-its-depl)_
- **PK-139** [Medium] When the sandbox cannot run browsers, push a branch and trigger CI after the first UI step rather than after the last, and report 'implemented, unverified' per test until CI is green. _(L-20261009T150601Z-browser-tests-could-not-run-in-the-sandbox-so-four-defects-i)_
- **PK-140** [Medium] Load relevant lessons at intake of every task and note which were loaded in the intake file. _(L-20261009T140015Z-the-lessons-and-knowledge-addendum-was-adopted-after-plannin)_
- **PK-141** [Medium] Ask at intake whether the session has repository access with push rights, and plan all pushes together so the credential is used once. _(L-20261009T140013Z-a-token-pasted-in-chat-was-needed-three-times-in-one-run-eac)_
- **PK-142** [Medium] Include the build backend in the lock inputs from the start, and run pip-audit on the final lock before treating the environment as done. _(L-20261009T140003Z-the-hash-locked-environment-omitted-the-build-backend-and-th)_
- **PK-143** [Medium] At intake, ask whether the lessons and knowledge repositories exist and attach them before any research, even if the addendum has not been supplied. _(L-20261009T123015Z-addendum-adopted-after-run-again)_
- **PK-144** [Medium] Create pyproject.toml, list the build backend in the input file, run pip-audit and a clean-room install in one step before any code is written. _(L-20261009T123010Z-build-backend-pin-and-pyproject-order)_
- **PK-145** [Medium] Write the checkpoint file at the time of each checkpoint from what exists at that moment, and append to a log as each step finishes. After a reset, add a dated note rather than rewriting earlier entries. _(L-20261009T123004Z-checkpoints-back-filled-no-execution-log)_
- **PK-146** [Medium] When a reply from hardware is indexed, define what an empty reply means (an error type or a default) and test it. Make the fake adapter able to return an empty list for any command. _(L-20261009T123002Z-unguarded-first-element-indexing)_
- **PK-147** [Medium] Bytes from a device are untrusted. Either catch decoding errors at the parser boundary and raise the project's own error type, or make the CLI catch ValueError. Add a test with a non-ASCII VIN payload. _(L-20261009T123001Z-non-ascii-vin-uncaught)_
- **PK-148** [Medium] Every resource opened by a tool must be released in the same finally block, or owned by a context manager. Add a test that the log file is closed (or flushed) after both a normal run and a run that raises. _(L-20261009T123000Z-transcript-log-never-closed)_
- **PK-149** [Medium] Load lessons whose domain: or tech: tags match the task before planning, even without a protocol requirement; the store README states the matching rule. _(L-20261009T120019Z-protocol-adopted-mid-run-without-before-run-step)_
- **PK-150** [Medium] Run each edit as its own call and confirm it with grep or a diff before starting the slow step. _(L-20261009T120014Z-chained-sed-edit-skipped-after-timed-out-call)_
- **PK-151** [Medium] Check that a calibration target lies on the sloped part of the transfer curve (derivative well above zero) before iterating, and cap iterations with an explicit failure message. _(L-20261009T120010Z-calibration-nonlinearity-from-plan-did-not-converge)_
- **PK-152** [Medium] Re-derive any plan constant from the cited measurement and check its sign and direction before coding it. _(L-20261009T120009Z-plate-stretch-direction-taken-from-plan)_
- **PK-153** [Medium] For decay measurements on impact sounds use an analysis window that is full at t = 0 (falling half-window) and test it on a synthetic exponentially decaying sinusoid of known T60. _(L-20261009T120008Z-analyser-hann-window-erased-fast-decaying-modes)_
- **PK-154** [Medium] A code generator must format every number through one function that guarantees a valid literal for the target type, and tests the result by compiling it. _(L-20261009T120007Z-emitted-float-literals-invalid-or-subnormal)_
- **PK-155** [Medium] When a check against a published table fails by a large factor but some cells match, check the table's index orientation before suspecting the model. _(L-20261009T120004Z-published-table-orientation-misread)_
- **PK-156** [Medium] Run every new acceptance test against the old implementation first; a test that the old code passes is not evidence of improvement, so add the band or measure that fails it. _(L-20261009T120003Z-roll-correlation-metric-passed-on-legacy-engine)_
- **PK-157** [Medium] Define a peak counter against a local noise floor, and check it on two synthetic inputs (a known number of sinusoids, and white noise, which must give about zero) before using it on renders. _(L-20261009T120002Z-partial-counter-counted-noise-floor)_
- **PK-158** [Medium] Before sending JUCE code, syntax-check it against the pinned JUCE headers (`git clone --depth 1 --branch <tag>` of juce-framework/JUCE, then `g++ -std=c++17 -fsyntax-only` with the module include paths), or label every file NOT COMPILED in the reply and the README. _(L-20261009T092006Z-juce-code-delivered-uncompiled-again)_
- **PK-159** [Medium] After a multi-file change is sent as snippets, ask for the files or read the repository and grep for each new write (here `currentNumStrings.store`) before building the next feature on it; prefer returning whole files over snippets. _(L-20261009T092003Z-multi-file-patch-sent-as-snippets-partly-applied)_
- **PK-160** [Medium] Before fixing a project that has a named repository, clone it first (or ask the user for the path) and compare its current state with the files being fixed; say in the first reply which of the two the fixes are for. _(L-20261008T223321Z-fixed-a-snapshot-without-checking-the-project-repo)_
- **PK-161** [Medium] For every cymbal or hat voice, compute the energy above 2 kHz and the frequency below which 95% of the energy lies, print them beside a reference recording or K-20261004T162314Z, and do not call a voice metallic from partial positions alone. _(L-20261008T173535Z-cymbals-checked-against-own-recipe-not-realism)_
- **PK-162** [Medium] On the first turn of a build, `git init` the work directory and commit after each file group; copy an archive or bundle of the whole tree (tools and scripts included, not only deliverables) to /mnt/user-data/outputs after each milestone; at the start of every later turn, run `git -C <dir> rev-parse HEAD` before anything else. Strengthens L-20261004T102007Z, whose rule was not followed. _(L-20261008T173534Z-build-directory-vanished-between-turns)_
- **PK-163** [Medium] Subtract excluded intervals from every analysis window explicitly and assert that no window intersects any excluded interval at either edge; when an overlap is found, measure its effect on the results rather than reason about it. _(L-20261007T150832Z-analysis-windows-overlapped-dropout-and-contaminated-profile)_
- **PK-164** [Medium] Before freezing interfaces, list every value the plugin layer must read from the core (latency, UI state snapshot, tuning, parameter ranges) and give each an accessor in the stub header. _(L-20261007T150800Z-host-facing-accessors-missing)_
- **PK-165** [Medium] Never expand a credential into a command line, URL, header argument or file; use the tool's own authenticated client. _(L-20261007T150100Z-no-credentials-in-command-lines)_
- **PK-166** [Medium] In a sandbox without sudo, create Python venvs with `--without-pip` plus get-pip.py and take build tools from release binaries; never assume apt or system pip. _(L-20261007T150000Z-sandbox-no-pip-no-sudo)_
- **PK-167** [Medium] When editing several branches, commit or stash and confirm 'git branch --show-current' before each branch's edits, and run multi-branch scripts with 'set -e' so a failed checkout stops them. _(L-20261004T162222Z-multi-branch-edit-loop-ran-on-wrong-branch)_
- **PK-168** [Medium] When measuring harmonic levels of a source with detuned oscillators, average over an integer number of beat periods with a rectangular window, or disable the detuned layer, before comparing pitches. _(L-20261004T162220Z-beat-phase-biased-harmonic-levels)_
- **PK-169** [Medium] When a user's description of their system conflicts with the code, state what the code does and ask which meaning they intend before calling the premise wrong or designing tests around either reading. _(L-20261004T162210Z-user-premise-dismissed-instead-of-asked)_
- **PK-170** [Medium] For any threshold-based onset or offset detector, use two thresholds (a confirmation level and a lower extension level) and test it on a synthetic input with a slow fade before accepting it. _(L-20261004T161500Z-fade-in-onset-clipped-by-single-threshold)_
- **PK-171** [Medium] After fixing the root cause of a script crash, re-run that exact script to completion (not just a different validator) before committing its output, and verify any generated/derived file's basic invariant (e.g. entry count matches source file count) against a fresh clone, not the local working copy, before considering a push complete. _(L-20261004T153000Z-index-regen-skipped-after-crash-fix)_
- **PK-172** [Medium] After any push performed via a non-git-push mechanism (the GitHub API, a bundle import, etc.), treat the local branch as stale: fetch and reset to the remote tip before making further commits, rather than continuing to build on the pre-push local HEAD. _(L-20261004T150900Z-local-head-diverged-from-api-pushed-remote)_
- **PK-173** [Medium] Before bulk-deleting any directory in a git working tree to clean up stray files, run git status --short on that path first and delete only what shows as untracked (??); never rm -rf a directory that might contain tracked content without checking first. _(L-20261004T150800Z-bulk-delete-removed-tracked-file)_
- **PK-174** [Medium] After any non-interactive search-and-replace edit, immediately diff or grep the target file to confirm the expected change landed, rather than trusting a script's own completion message; prefer a replace primitive that fails loudly on a non-match over one (like Python's str.replace) that silently returns the input unchanged. _(L-20261004T150700Z-scripted-str-replace-silently-no-opped)_
- **PK-175** [Medium] If git push fails with a server-side unpack/index-pack error that persists across retries with different refs, content, and credentials, stop retrying the pack-transport path (it is very likely a sandbox/proxy transport issue, not a repository or permissions problem) and fall back to the GitHub REST Git Data API for the push. _(L-20261004T150600Z-git-push-pack-transport-failed-reproducibly)_
- **PK-176** [Medium] Before closing implementation, map every plan step and pre-mortem control to a file or test that delivers it, and list each unmapped one in DEVIATIONS.md. _(L-20261004T102010Z-plan-controls-not-traced-to-delivery)_
- **PK-177** [Medium] Before adding a module, grep the package for one with the same responsibility and extend it; if two exist, name the unused one in DEVIATIONS.md before the push. _(L-20261004T102008Z-duplicate-pitch-modules-shipped)_
- **PK-178** [Medium] At the start of each turn that continues a run, verify the working tree with git -C <dir> rev-parse HEAD, restore from the remote if it fails, and refresh the exported bundle after every push. _(L-20261004T102007Z-sandbox-reset-lost-working-tree)_
- **PK-179** [Medium] In any rotate-to-backup routine, validate the file being rotated, never replace a backup with an unvalidated file, and test a save that follows a corrupted current file. _(L-20261004T102004Z-checkpoint-rotated-corrupt-file)_
- **PK-180** [Low] Resolve every placeholder in a plan by substitution and fail the cold read on any resulting name that does not exist on the remote (`git ls-remote`). _(L-20261204T234300Z-run-id-placeholder-doubled-the-gen-prefix)_
- **PK-181** [Low] Before editing any user-facing text, grep `tests/` for the phrase and change it only by appending or prepending outside the matched substring. _(L-20261204T223000Z-text-edit-broke-a-frozen-substring-check)_
- **PK-182** [Low] Read the step's Actions in plan/PLAN.md before running the first git command of that step. _(L-20261204T220100Z-branch-name-taken-from-habit)_
- **PK-183** [Low] Call the checkpoint helper only with a step id that exists in plan/PLAN.md, and only after the step's Done-when has been checked. _(L-20261204T220200Z-step-helper-recorded-a-sub-step-as-complete)_
- **PK-184** [Low] Run a new test once against the correct code and read every failure before freezing it; a failure there is a test defect until shown otherwise. _(L-20261204T220300Z-new-test-written-with-an-unchecked-helper)_
- **PK-185** [Low] Do not use POSIX-only calls in code that CMake builds on every platform; build or compile-check new targets for the other platforms' APIs before pushing. _(L-20261203T101900Z-popen-breaks-the-windows-build)_
- **PK-186** [Low] Report a CI result only together with the head SHA it belongs to; poll until a run for that SHA exists and is completed. _(L-20261203T101700Z-ci-run-must-be-matched-to-the-head-sha)_
- **PK-187** [Low] Never symlink shared state into a temporary worktree; add named files only; copy instead of link. _(L-20261203T101600Z-worktree-removal-followed-a-symlink)_
- **PK-188** [Low] When a pin or flag is added to the catalog or a workflow, add it to ENVIRONMENT.md or DEVIATIONS.md in the same commit. _(L-20261130T203015Z-environment-doc-lagged-the-catalog-and-workflow)_
- **PK-189** [Low] Counts in a register statement or status text come from a command run on the table in the same turn, never from memory or typing. _(L-20261130T203014Z-source-register-counts-typed-not-computed)_
- **PK-190** [Low] After each hardening round, grep the assumption and decision tables for every identifier the round changed and re-read those rows, including the rejected-alternative column. _(L-20261128T150200Z-records-not-updated-when-design-changed)_
- **PK-191** [Low] Run `git config user.email || git config user.email <noreply address>` as part of the branch-creation step, before the first commit. _(L-20261111T151000Z-fresh-clone-has-no-commit-identity)_
- **PK-192** [Low] In that environment, prefer gh api REST routes over commands that use GraphQL. In any other environment, do not assume the restriction: try the normal command once and read the error before switching. _(L-20261107T201006Z-github-graphql-calls-failed-in-one-claude-code-remote-session-while-th)_
- **PK-193** [Low] Ask the owner early which data is already public, and verify what can be verified (repository visibility through the API), before choosing what outputs must hide. _(L-20261107T201005Z-output-restrictions-were-set-on-a-privacy-assumption-before-asking-wha)_
- **PK-194** [Low] When freezing a cap on rounds, freeze the extension route with it and require each use to be recorded. _(L-20261106T180500Z-owner-extension-needs-a-recorded-route)_
- **PK-195** [Low] Scan metadata and file names; never raw sample bytes. _(L-20261106T180400Z-scan-for-leaks-must-skip-audio-payload)_
- **PK-196** [Low] Before relying on any compression/archival CLI in a build, check `which <tool>` and, if absent but the library exists, build a tiny shim on executable storage. _(L-20261106T063000Z-zstd-cli-shim)_
- **PK-197** [Low] Check the executing shell and enforce a private socket directory before any non-interactive credential-cache operation. _(L-20261104T021500Z-credential-cache-shell-and-socket)_
- **PK-198** [Low] During red verification, invoke the stub before any optional downloaded fixture access, and require every reported error to be the explicit planning-stub exception. _(L-20261104T012000Z-red-test-reached-fixture-before-stub)_
- **PK-199** [Low] Before a broad research staging operation, inspect the staged file list and ignore `__pycache__/`, `*.py[cod]` and local build outputs; commit only source, deterministic outputs and intended evidence. _(L-20261104T011700Z-generated-python-cache-staged)_
- **PK-200** [Low] When a package-index DNS or connection failure occurs, identify the configured index and switch explicitly to the verified public PyPI index without changing package pins; do not treat the failure as evidence that a package version is unavailable. _(L-20261104T004000Z-configured-package-index-unreachable)_
- **PK-201** [Low] After a Git index-lock write failure, verify that no Git process is active and inspect the lock before retrying; remove only a confirmed stale lock, never an active operation's lock. _(L-20261104T000900Z-stale-git-index-lock-after-mount-error)_
- **PK-202** [Low] At intake, verify the knowledge store is reachable and record its location + commit + readability in .checkpoints/state.json; if it postdates the work or is unreadable, record that in research/PRIOR_KNOWLEDGE.md — never assume the default silently. _(L-20261101T042300Z-probe-knowledge-store-dont-adopt-defaults)_
- **PK-203** [Low] On the second git-transport failure to github.com, switch to the codeload tarball for reads and record push as environment-blocked with a bundle fallback — do not keep retrying git. _(L-20261101T042100Z-github-git-flaky-use-codeload-tarball)_
- **PK-204** [Low] Bound generated artifact-ID search patterns so a reference cannot begin inside a longer uppercase alphanumeric technical token, and test the checker against cryptographic names before treating its output as a plan defect. _(L-20261029T002439Z-artifact-id-boundaries)_
- **PK-205** [Low] Check repository visibility before choosing authenticated or anonymous clone commands; default to ephemeral authentication for private stores. _(L-20261028T233130Z-private-knowledge-clone)_
- **PK-206** [Low] Before every Git network command, construct the URL directly from the user-supplied owner/repository pair and compare it character-for-character. _(L-20261028T222647Z-malformed-clone-url)_
- **PK-207** [Low] At the last implementation step, update state.json (phase, steps done, tag) and run `git ls-remote --symref origin HEAD`; the symref must name the branch you released. _(L-20261009T234122Z-checkpoint-state-stale-after-implementation-and-main-not-default)_
- **PK-208** [Low] Write evidence logs outside any directory the run cleans, and have the step say where the file survives. _(L-20261009T234110Z-test-script-make-clean-deleted-the-log-directory)_
- **PK-209** [Low] Start every command that uses braces, arrays, PIPESTATUS, `time`, `[[ ]]` or process substitution with `bash -c`, or write a script with a bash shebang. _(L-20261009T234106Z-dash-has-no-brace-expansion-pipestatus-or-time-keyword)_
- **PK-210** [Low] At intake, list every licence file the plan needs and check that its full text is obtainable in the sandbox (/usr/share/common-licenses or an allowed host); if not, ask the owner for the text before S-001. _(L-20261009T232011Z-licence-text-not-obtainable-offline-pointer-left)_
- **PK-211** [Low] Before a commit that adds a new directory, run git status --short and add files by name, or ignore the directory's build output first. _(L-20261009T232010Z-built-binaries-committed-no-gitignore)_
- **PK-212** [Low] After each implementation step, regenerate the artifacts hash map and updated_at in .checkpoints/state.json from git ls-files and append one line to EXECUTION_LOG.md, with a make target so it is one command. _(L-20261009T232009Z-checkpoint-state-stale-after-implementation)_
- **PK-213** [Low] Change 'subphase' only in the checkpoint call made at the start of the step it names; completion/N-A patches must not touch it. _(L-20261009T193605Z-premature-checkpoint-subphase)_
- **PK-214** [Low] Compute every count quoted in a report or prompt from the repository at that moment; never type one. _(L-20261009T192611Z-tracked-file-count-typed-in-a-prompt-was-wrong)_
- **PK-215** [Low] After writing or changing .gitignore, run `git ls-files` against every file the manifest names and fail on any missing one. _(L-20261009T192610Z-gitignore-log-pattern-left-manifest-logs-untracked)_
- **PK-216** [Low] Print the effective parameter values at the start of every study run and compare them with the intended values before the run proceeds. _(L-20261009T192607Z-patch-assumed-applied-mushy-width-default-was-0-02)_
- **PK-217** [Low] Give every sentence-level assertion in a claim its own entry and its own status, and never mark an entry `verified` unless the cited source contains the assertion. _(L-20261009T192200Z-verified-label-on-a-claim-whose-cited-sources-covered-only-half)_
- **PK-218** [Low] When a tool result says 'NOT RUN' or is empty, re-issue the call once, or tell the person what did not run; never close a turn with 'No response requested' while a user request is open. _(L-20261009T192100Z-tool-call-came-back-not-run-and-the-turn-ended-with-no-response-requested)_
- **PK-219** [Low] After writing or editing .gitignore, run `git check-ignore -v` on every fixture path the tests read and `git status --short --ignored`; every needed file must print nothing from check-ignore. _(L-20261009T191500Z-gitignore-model-pattern-excluded-the-tiny-test-fixtures)_
- **PK-220** [Low] Commit a script (tools/bootstrap_test_env.sh) that clones the pinned JUCE tag and configures the test targets, and run it as the first command of every turn that needs a build. _(L-20261009T161500Z-work-and-build-directories-vanished-between-turns)_
- **PK-221** [Low] When a status changes, edit every row that states it; when a test is retired, replace its FROZEN header with 'RETIRED - not built' in the same commit and note it in FROZEN.md. _(L-20261009T161300Z-stale-compile-unverified-statements-and-frozen-headers-on-retired-tests)_
- **PK-222** [Low] Validate any derived naming or tuning rule against every cell of the published table, in a script committed with the research, before the rule enters the plan or a frozen test. _(L-20261009T160800Z-naming-rule-first-draft-failed-14-of-217-oracle-cells)_
- **PK-223** [Low] For any build that may exceed 250 s, start it with `setsid nohup <cmd> > log 2>&1 < /dev/null &` and poll the log, or build one target per call with `timeout 280`; never start a long build without one of these two. _(L-20261009T160300Z-single-core-sandbox-builds-exceeded-tool-limit-background-jobs-died)_
- **PK-224** [Low] Update state.json at the end of every implementation step and append to an execution log with step, commit, time and run id. _(L-20261009T152201Z-the-checkpoint-state-was-never-updated-after-planning-and-th)_
- **PK-225** [Low] Check the returned PR object's `draft` field after any state-change request, and use the GraphQL mutation for draft changes. _(L-20261009T151401Z-a-draft-pr-could-not-be-marked-ready-through-the-rest-api)_
- **PK-226** [Low] Parse delivered workflow files with a YAML loader and, if available, actionlint before the plan is marked ready; prefer block-style mappings for any line containing ${{ }}. _(L-20261009T150801Z-the-plan-s-ci-workflow-template-failed-to-parse-because-gha-)_
- **PK-227** [Low] Check log reachability in the environment spike; if blocked, scope the write permission to the diagnostics step only, run it only on workflow_dispatch or a named branch, and delete the branches at the end. _(L-20261009T150701Z-actions-logs-and-artifacts-were-unreachable-from-the-sandbox)_
- **PK-228** [Low] Namespace gate IDs by source (for example PUSH-1) or allocate the next free number. _(L-20261009T140014Z-the-addendum-s-gate-id-g-003-collided-with-the-plan-s-own-g-)_
- **PK-229** [Low] When the spec cites a protocol rule (padding, compact mode), add a test for each variant it names at the freeze, not at implementation. _(L-20261009T140010Z-parsing-slips-found-only-by-the-implementation-compact-frame)_
- **PK-230** [Low] Stage by explicit file list and read `git diff --cached --stat` before every commit; add .gitignore entries when a tool first writes a log. _(L-20261009T140008Z-a-blanket-git-add-a-committed-emulator-log-files-again)_
- **PK-231** [Low] For a simulator you will drive from tests, check at the first spike that the in-process API exposes every handle you need, and prefer it over the CLI. _(L-20261009T140001Z-the-emulator-s-cli-batch-mode-does-not-print-the-pty-path-so)_
- **PK-232** [Low] In the sandbox use a for loop (or bash -c) instead of brace expansion, and list the tree after creating it. _(L-20261009T123009Z-dash-brace-expansion-created-literal-directory)_
- **PK-233** [Low] Before writing an oracle spike, print dir() of the module and the signature of the call to be used. _(L-20261009T123008Z-oracle-spike-assumed-library-api)_
- **PK-234** [Low] Try add_repo first for any GitHub repository the task names; never use or store a pasted token when that works, and tell the person to revoke tokens pasted in chat. _(L-20261009T120018Z-pat-in-chat-did-not-grant-repo-access-in-session)_
- **PK-235** [Low] Stage by explicit file list and read `git diff --cached --stat` before every commit. _(L-20261009T120016Z-blanket-git-add-swept-in-foreign-file)_
- **PK-236** [Low] Start long jobs with setsid nohup and redirected stdin, poll the log, and wrap bash-only syntax in `bash -c`. _(L-20261009T120013Z-background-builds-killed-when-shell-call-ended)_
- **PK-237** [Low] Choose the search bound from the required count (Weyl estimate N ~ lambda^2/4) with margin, and assert the row count after generation. _(L-20261009T120006Z-plate-table-too-short-for-mode-budget)_
- **PK-238** [Low] Read the compiler path and version from the person's log before naming a Visual Studio version or generator, and ask for the output of `cmake --help` (generator list) when a generator name is needed. _(L-20261009T092005Z-assumed-visual-studio-2022-log-said-18)_
- **PK-239** [Low] When the user's notes list a project repository that matches the request's subject, clone it first and say in the first reply whether the work is for that repository or for a separate file. _(L-20261009T090806Z-built-new-app-without-checking-the-named-project-repo)_
- **PK-240** [Low] Create the .gitignore (build output directories) before the first `git add -A` in a directory where a build will run, and read `git status --short` before committing. _(L-20261008T223321Z-git-add-all-committed-build-directories)_
- **PK-241** [Low] Before sending an archive, extract every file name a packaged document mentions and check each against `unzip -l` of the archive and the names of the other delivered files. This strengthens L-20261004T162226Z, which only covered `git ls-files` in a repository. _(L-20261008T173533Z-readme-names-files-not-in-the-zip)_
- **PK-242** [Low] Plan audio gate evidence on a dedicated orphan branch (`evidence/<gate>`), git-ignore renders on the implementation branch, and keep only SHA256SUMS on it. _(L-20261007T151000Z-large-evidence-off-impl-branch)_
- **PK-243** [Low] In frozen bash scripts, hash files via stdin (`sha256sum < file`) so the output never contains an escaped path. _(L-20261007T150900Z-windows-sha256sum-backslash)_
- **PK-244** [Low] When told to restart, use only the remote repository and the current conversation as inputs; do not open other sessions' scratchpads. _(L-20261007T150200Z-restart-means-fresh-state)_
- **PK-245** [Low] In the sandbox bash tool, avoid bash-only syntax (process substitution, [[ ]], arrays) or wrap the command in bash -c; write intermediate results to temporary files. _(L-20261004T162223Z-bash-only-syntax-in-dash)_
- **PK-246** [Low] Measure the reference's spectral centroid and band-energy distribution before choosing a fitting range, and fit at least up to the frequency below which about 95% of its energy lies. _(L-20261004T162221Z-fit-range-chosen-before-reference-bandwidth)_
- **PK-247** [Low] Locate a file in a third-party repository (code search, tree listing, or a pinned release tag) before fetching it by raw path, and prefer the tag matching the user's version over master. _(L-20261004T161505Z-guessed-raw-github-path-404)_
- **PK-248** [Low] On the first push to a new repository, include a LICENSE: use the owner's stated standard license, or check their other repositories and ask if it is not known. _(L-20261004T161504Z-new-repo-pushed-without-license)_
- **PK-249** [Low] Send every api.github.com request with the task's token when one is available, and check the HTTP status before parsing the JSON. _(L-20261004T161502Z-unauthenticated-github-api-call)_
- **PK-250** [Low] Compare detector output with ground truth numerically in code (assert the difference is within a tolerance) and format times with divmod, never by eye from rounded strings. _(L-20261004T161501Z-synthetic-ground-truth-misprinted)_
- **PK-251** [Low] Before setting a user-facing range for any target fed to a directed/weighted sampler, check the knowledge store (or run a quick attainable-range measurement) for the specific configuration being used, not the model's nominal or published range; this is now the second occurrence of this exact mistake in this codebase's history -- treat 'range = model's published range' as a default to actively distrust, not a safe shortcut. _(L-20261004T151000Z-parameter-range-set-without-attainable-range-check)_
- **PK-252** [Low] Label any causal explanation not backed by a run in the same session as a hypothesis and name the test that would check it. _(L-20261004T102011Z-untested-causal-explanation-stated-as-fact)_
- **PK-253** [Low] Write the intended expression directly and grep the staged diff for multiply-by-zero, TODO and FIXME before committing. _(L-20261004T102006Z-placeholder-arithmetic-left-in-code)_
- **PK-254** [Low] Estimate the attainable score range for each sonority size by random search before choosing calibration targets, and print that range beside the targets. _(L-20261004T102005Z-calibration-targets-before-attainable-range)_

## How each lesson is applied (270 lessons)

| Lesson | Severity | Applied as |
|---|---|---|
| L-20261204T210600Z-release-checks-did-not-prove-what-they-named | Critical | D-005 (unique job names; Done-when names each expected check-run); no release step exists (D-002) |
| L-20261204T210100Z-plan-checks-that-cannot-fail | Critical | T-META-001 (every gate check run once against a failing input; outputs committed under research/spikes/06-red/) |
| L-20261106T010000Z-verify-blind-references-against-sources | Critical | D-030 (no blind pairs without verified references); S-LISTEN step 2 hash check |
| L-20261009T192601Z-convection-omitted-vortex-stretching-and-was-non-conservative | Critical | N/A: CFD-specific; the analogous energy check is T-CORE-020 (bounded energy, finiteness sweep) |
| L-20261004T150300Z-fixture-cents-reference-undeclared | Critical | Golden fixtures name their reference explicitly (tables carry f_open per string; T-CORE-031 compares with modalCoeffs' omega_p, not equal temperament); T-META-002 regenerates them |
| L-20261204T213000Z-evidence-cited-but-not-committed | High | Every figure in DECISIONS cites a committed spike output (research/spikes/*/output*.txt) |
| L-20261204T210200Z-decisions-did-not-state-what-the-frozen-tests-assert | High | Each frozen test file quotes the DECISIONS sentence it enforces (tests/README.md rule; T-META-003) |
| L-20261204T210000Z-verbatim-rule-extraction-matched-the-wrong-numbered-list | High | HANDOFF.md verbatim rules extracted by section heading; first line printed and compared (cold read item) |
| L-20261203T101300Z-coarse-onset-metrics-hid-the-heard-cue | High | S-LISTEN iterate procedure: 1 ms resolution on named cues |
| L-20261203T101100Z-blind-pair-clip-cut-at-midi-time-not-onset | High | S-LISTEN: clips cut at detected onset (if references exist, D-030) |
| L-20261203T101000Z-blind-pair-reference-sample-rate-mislabelled | High | S-LISTEN step 2: independent decode/resample correlation >= 0.99 check (if references exist) |
| L-20261130T175845Z-ci-guard-written-inline-never-run-against-a-pass | High | S-001/S-011: every CI guard shown passing on a known-good run and failing on a planted failure |
| L-20261130T172523Z-done-when-tests-need-later-steps-stubs | High | Cold read: each Done-when test traced to symbols implemented in the step or its dependencies (TRACEABILITY.md column 'implemented in') |
| L-20261130T165503Z-intake-performance-targets-without-a-gate | High | TRACEABILITY.md maps A-009 to T-PERF-001 gating in CI job perf-linux-x64 |
| L-20261130T165500Z-default-branch-assumed-from-empty-repo | High | S-000 and S-INTEGRATE re-read default_branch via the API |
| L-20261128T175500Z-page-wiring-untested-below-pure-helpers | High | T-PLUG-* execute the processor itself (JUCE test executable), not only core helpers |
| L-20261120T150000Z-bilinear-prewarp-unguarded-near-nyquist | High | D-012: every prewarped corner clamped to 0.45 fs; T-CORE-011 sweeps 22.05-192 kHz and corner extremes and asserts bounded outputs |
| L-20261120T120000Z-v1-test-encoded-an-impossible-direction | High | Each physical-mechanism threshold states its sign from first principles in the test comment (tests/README.md rule) |
| L-20261120T090000Z-oracle-premise-not-run-on-the-tests-actual-input | High | Golden fixtures generated by tools/oracle/make_golden.py on the exact test inputs (string, fret, mode written explicitly) |
| L-20261119T130000Z-test-validity-asserted-before-prediction | High | Amendment procedure (2E.4) greps hashed tests for every changed constant before claiming survival |
| L-20261107T213401Z-provider-swap-done-by-annotation-without-re-deriving-the-operating-model | High | N/A: no provider swap in this plan |
| L-20261106T180200Z-reference-fit-before-listening | High | D-030: no reference set; metric comparison replaced by frozen engine metrics; recorded |
| L-20261106T180100Z-frozen-metric-caps-the-property-under-listening | High | Each frozen numeric target names the audible property it constrains (tests/README.md) |
| L-20261106T123000Z-cold-read-explicit-references | High | 3.6 T4 check: every ID resolved mechanically by the T4 cold-read script (research/coldread/checks.py) |
| L-20261104T014600Z-spike-caught-filter-and-bandwidth-defects | High | Spikes 01, 03, 04 run before freezing DSP tests |
| L-20261104T013500Z-plan-evidence-branch-contract-mismatch | High | S-LISTEN evidence branch paths cross-checked against the evidence script |
| L-20261101T041800Z-perf-harness-must-exercise-what-it-reports | High | T-PERF-001 harness runs the full engine (exciter, pickup, downsampler), not only the core |
| L-20261015T090000Z-public-repo-artifacts-are-publication | High | D-002: repository is public; CI uploads no plug-in binaries |
| L-20261009T234100Z-intake-defaults-and-draft-numbers-stated-before-measurement | High | A-009 measured in spike 04 before freezing T-PERF-001; numbers cite output files |
| L-20261009T192616Z-fixed-width-mushy-ramp-left-a-free-parameter | High | N/A: no regularised interface |
| L-20261009T120011Z-numeric-realism-targets-set-before-attainable-range | High | Bloom and level bounds in T-CORE-032/033 set from the spike 03/03b outputs, marked as expectations where not gates |
| L-20261008T151500Z-reasoned-expected-value-wrong | High | All expected values come from tools/oracle on the exact inputs; none hand-derived |
| L-20261007T150700Z-regime-selection-per-note | High | Spike 03 matrix: every (string, fret, mode, topology) simulated; T-CORE-030 freezes the outcome |
| L-20261007T150600Z-control-mapping-formulas-unverified | High | D-018 control mappings frozen as golden values across their range (T-CORE-052) |
| L-20261007T150500Z-linear-bore-realism-ceiling | High | Spike 03 ran the chosen exciter+resonator on all notes; realism judged at S-LISTEN (no reference, D-030) |
| L-20261007T150400Z-threshold-not-checked-against-reference-spread | High | No reference-comparison threshold is frozen (D-030) |
| L-20261004T162217Z-nonstationary-recording-analysed-as-one-note | High | N/A until references exist (D-030 upgrade path requires segmentation) |
| L-20261004T162213Z-timbre-invariance-measured-on-whole-chain | High | T-CORE tests measure at stage outputs (force, EMF) separately from the RLC filter |
| L-20261004T162211Z-frozen-tests-drifted-from-harness | High | Tests frozen with their executable form and the generator script; thresholds cite generator outputs |
| L-20261004T150500Z-cross-library-float-fix-regressed-passing-cases | High | Implementer runs the full suite after any shared-code change (HANDOFF rule) |
| L-20261004T150400Z-interface-gap-found-only-by-implementing | High | Spike 11: a sketch implementation of every declared core function except Engine compiled and run green against the frozen tests before the re-freeze; Engine behaviour rests on the oracle (spike 03) — partial, recorded as R-003 |
| L-20261004T150200Z-frozen-header-default-contradicted-fixture | High | not applied as a test: T-META-004 checks workflows only; header constants are compared with the fixtures by the frozen T-CORE tests that use both (pre-mortem R-023) |
| L-20261004T102003Z-window-semantics-off-by-one | High | not applied as a test; the analysis windows of T-CORE-030..033 state their sample ranges explicitly in code |
| L-20261204T235900Z-anchor-text-duplicated-by-insert-edit | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T234400Z-review-evidence-kept-in-scratch-outside-the-repository | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T234100Z-run-records-written-with-placeholders-and-back-dated-times | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T233600Z-review-caught-defects-not-recorded-as-lessons | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T210900Z-planning-lessons-recorded-late | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261203T101400Z-level-estimate-ignored-a-downstream-stage | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261203T101200Z-reference-sets-differ-in-recording-configuration | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261130T203002Z-accepted-untested-path-was-the-first-use-flow | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261130T165504Z-stale-resume-note-after-many-commits | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261129T005500Z-gate-and-push-sent-as-parallel-calls | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261129T002458Z-collection-size-and-run-time-assumption-too-low | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261128T210500Z-precondition-in-and-list-ignored-by-set-e | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261128T172500Z-network-calls-written-without-timeouts | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261128T165500Z-checkpoint-status-not-verified-after-write | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261128T150000Z-fallback-argument-not-checked-in-degraded-mode | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261122T126000Z-backslash-paths-break-startswith-exclusions | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261122T125000Z-glob-discovery-picks-project-files | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261122T124000Z-pluginval-success-marker | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261122T121000Z-juce-needs-c-language | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261122T033000Z-pitch-window-too-short-to-measure | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261122T032000Z-raw-github-unreachable-jsdelivr-mirror | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261119T160200Z-absence-of-evidence-without-targeted-search | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261119T150000Z-review-agents-assumed-available | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261119T130100Z-test-written-against-guessed-processor-api | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261113T210500Z-comb-check-measured-standing-wave-ratio | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261107T201004Z-github-actions-rules-about-github-token-workflow-triggers-and-schedule | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261107T201003Z-tests-were-specified-for-owner-only-controls-that-an-agent-holding-the | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261107T201002Z-amendment-rounds-left-stale-wording-that-contradicted-the-new-decision | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261106T180300Z-twelve-pairs-too-noisy-to-steer-iteration | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261105T233000Z-detached-loops-need-durable-storage | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261105T220500Z-probe-reachability-and-reprobe-before-download-steps | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261105T221500Z-aggregator-licence-label-without-creator | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261105T221000Z-source-facts-lost-in-context-reset | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261105T215500Z-bootstrap-branch-reset-is-not-idempotent | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261105T213000Z-mount-credential-helper-exec | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T101500Z-detached-jobs-survive-tool-timeouts | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T100000Z-reproduce-latent-parsers-standalone | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T014500Z-credentials-in-command-lines | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T010000Z-spike-workload-exceeded-call-lifetime | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T004100Z-cmake-package-needs-data-and-exec-bits | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261103T231500Z-credential-cache-socket-mount | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261102T232000Z-american-conventions-and-us-sources-for-british-english-user | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261102T225600Z-new-repo-and-pages-settings-refused-mid-run | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261102T085700Z-rollout-addendum-commits-cause-predictable-tip-drift | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T140000Z-intermittent-host-failure-needs-a-stress-test | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T130000Z-mount-build-cache-and-split-units | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T124000Z-sandbox-recycle-mid-build | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T042200Z-portal-mount-no-symlinks-or-exec-bits | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T042000Z-commit-gate-records-with-the-response | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T041500Z-verify-worker-bundle-before-freezing-architecture | Medium | N/A: lesson concerns domain:audio, tech:vite, tech:web-workers not used here |
| L-20261031T100100Z-verify-conformance-claims-against-the-tree | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261031T000000Z-probe-environment-class-at-run-start | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261029T020000Z-start-mutation-review-at-lowest-file | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261029T010000Z-mull-reruns-whole-suite-per-mutant | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261029T004636Z-final-push-preflight | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261028T233100Z-git-auth-header | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261028T215000Z-vst3-validator-not-in-local-suite | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261028T200000Z-pinned-tool-version-does-not-exist | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261027T123000Z-juce-license-assumption | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261027T121000Z-wrong-knowledge-store | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261023T223300Z-r0-table-quoted-proposals-not-adopted-text | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234124Z-addendum-adopted-after-run-and-stores-not-read-again | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234120Z-readme-claims-not-tied-to-a-test-or-to-the-segmentation-condition | Medium | N/A: lesson concerns domain:audio, tech:vcv-rack not used here |
| L-20261009T234116Z-add-repo-came-back-not-run-and-turn-ended | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234112Z-token-url-left-in-git-config-after-unsetting-insteadof | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234108Z-apt-install-before-update-and-set-e-aborted-on-unrelated-repo-error | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234102Z-draft-test-unsatisfiable-found-by-oracle-t-021 | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T232008Z-addendum-adopted-after-run-stores-not-read | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T232004Z-deviation-evidence-cited-lost-tmp-spikes | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193619Z-addendum-adopted-after-run-again | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193618Z-repo-not-attached-probe-first | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193617Z-manual-upload-bundle-hygiene | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193614Z-src-change-after-production-run-d025 | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193613Z-heavy-jobs-without-memory-preflight | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193609Z-sci-bound-round-to-nearest | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193604Z-zip-exclude-dotfiles-dropped-checkpoints | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192617Z-solver-studies-exceeded-tool-limit-and-background-runs-died | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192613Z-codeberg-called-not-allowlisted-without-checking-the-live-proxy | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192612Z-filter-branch-rewrite-then-force-push-with-the-wrong-lease | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192609Z-van-leer-correction-claimed-second-order-measured-1-55 | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192606Z-results-from-superseded-ramp-stayed-in-the-thermal-table | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192605Z-limit-cycle-described-as-ran-out-of-time | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192604Z-order-fitted-from-pre-asymptotic-meshes-then-withdrawn | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192602Z-point-extrema-and-interpolated-isotherm-gave-nonsense-orders | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192000Z-lessons-addendum-adopted-after-implementation-and-follow-on-research | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T191900Z-implementation-reported-in-one-66-file-commit-with-no-deviations-or-execution-log | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T191800Z-local-clone-fell-behind-origin-and-was-later-lost-in-a-sandbox-reset | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T191300Z-browser-suite-first-ran-after-the-whole-implementation-was-pushed | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T161600Z-integration-tests-frozen-as-compile-unverified-juce-reachable-later | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T161200Z-edocontrol-differs-from-plan-3-3-and-nothing-logged | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T161100Z-audio-thread-takes-mutex-and-copies-vectors-not-in-premortem | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T161000Z-ji-labels-computed-with-12-tet-maths-in-the-editor | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T160900Z-juce-api-assumed-from-memory-compile-caught-and-version-floor-unchecked | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T160700Z-layout-rules-frozen-before-owner-confirmed-three-resets | Medium | N/A: lesson concerns domain:audio, domain:microtonal-tuning not used here |
| L-20261009T160600Z-protocol-records-not-kept-one-implementation-commit | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T160500Z-lessons-addendum-adopted-after-implementation-again | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T160400Z-pasted-token-rejected-401-add-repo-not-tried-first | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T160200Z-ui-compiled-but-never-run-and-smoke-test-abandoned | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T151301Z-workflow-files-were-pushed-straight-to-main-which-diverged-h | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T151201Z-a-permission-probe-overwrote-the-body-of-pr-1 | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T151001Z-the-plan-s-mitigation-for-workflow-dispatch-needing-the-defa | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T150901Z-the-deploy-workflow-broke-on-an-empty-ref-input-and-its-depl | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T150601Z-browser-tests-could-not-run-in-the-sandbox-so-four-defects-i | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T150301Z-zoom-cost-was-measured-with-inter-raf-deltas-which-headless- | Medium | N/A: lesson concerns domain:audio, tech:playwright not used here |
| L-20261009T140015Z-the-lessons-and-knowledge-addendum-was-adopted-after-plannin | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T140013Z-a-token-pasted-in-chat-was-needed-three-times-in-one-run-eac | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T140003Z-the-hash-locked-environment-omitted-the-build-backend-and-th | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123015Z-addendum-adopted-after-run-again | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123010Z-build-backend-pin-and-pyproject-order | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123004Z-checkpoints-back-filled-no-execution-log | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123002Z-unguarded-first-element-indexing | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123001Z-non-ascii-vin-uncaught | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123000Z-transcript-log-never-closed | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120019Z-protocol-adopted-mid-run-without-before-run-step | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120014Z-chained-sed-edit-skipped-after-timed-out-call | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120010Z-calibration-nonlinearity-from-plan-did-not-converge | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120009Z-plate-stretch-direction-taken-from-plan | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120008Z-analyser-hann-window-erased-fast-decaying-modes | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120007Z-emitted-float-literals-invalid-or-subnormal | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120004Z-published-table-orientation-misread | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120003Z-roll-correlation-metric-passed-on-legacy-engine | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120002Z-partial-counter-counted-noise-floor | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T092006Z-juce-code-delivered-uncompiled-again | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T092003Z-multi-file-patch-sent-as-snippets-partly-applied | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T090805Z-generative-audio-claims-made-without-listening-or-rendering | Medium | N/A: lesson concerns domain:audio, tech:web-audio not used here |
| L-20261009T090804Z-master-compressor-without-ceiling-in-void-choir-app | Medium | N/A: lesson concerns domain:audio, tech:web-audio not used here |
| L-20261009T090803Z-waveshaper-curve-reassigned-again-in-void-choir-app | Medium | N/A: lesson concerns domain:audio, tech:web-audio not used here |
| L-20261009T090802Z-guitars-too-clean-overdrive-not-measured | Medium | N/A: lesson concerns domain:audio, tech:web-audio not used here |
| L-20261009T090801Z-tremolo-lead-arpeggiated-every-pick-sounded-like-synth | Medium | N/A: lesson concerns domain:audio, tech:web-audio not used here |
| L-20261008T223321Z-fixed-a-snapshot-without-checking-the-project-repo | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261008T173535Z-cymbals-checked-against-own-recipe-not-realism | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261008T173534Z-build-directory-vanished-between-turns | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261007T150832Z-analysis-windows-overlapped-dropout-and-contaminated-profile | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261007T150800Z-host-facing-accessors-missing | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261007T150100Z-no-credentials-in-command-lines | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261007T150000Z-sandbox-no-pip-no-sudo | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T162222Z-multi-branch-edit-loop-ran-on-wrong-branch | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T162220Z-beat-phase-biased-harmonic-levels | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T162216Z-dynamics-compressor-assumed-ideal | Medium | N/A: lesson concerns domain:audio, tech:web-audio not used here |
| L-20261004T162215Z-waveshaper-curve-reassigned | Medium | N/A: lesson concerns domain:audio, tech:web-audio not used here |
| L-20261004T162210Z-user-premise-dismissed-instead-of-asked | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T161503Z-audacity-commands-coded-from-memory | Medium | N/A: lesson concerns domain:audio, tech:audacity not used here |
| L-20261004T161500Z-fade-in-onset-clipped-by-single-threshold | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T153000Z-index-regen-skipped-after-crash-fix | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T150900Z-local-head-diverged-from-api-pushed-remote | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T150800Z-bulk-delete-removed-tracked-file | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T150700Z-scripted-str-replace-silently-no-opped | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T150600Z-git-push-pack-transport-failed-reproducibly | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T102010Z-plan-controls-not-traced-to-delivery | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T102008Z-duplicate-pitch-modules-shipped | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T102007Z-sandbox-reset-lost-working-tree | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T102004Z-checkpoint-rotated-corrupt-file | Medium | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T234300Z-run-id-placeholder-doubled-the-gen-prefix | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T223000Z-text-edit-broke-a-frozen-substring-check | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T220100Z-branch-name-taken-from-habit | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T220200Z-step-helper-recorded-a-sub-step-as-complete | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261204T220300Z-new-test-written-with-an-unchecked-helper | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261203T101900Z-popen-breaks-the-windows-build | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261203T101700Z-ci-run-must-be-matched-to-the-head-sha | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261203T101600Z-worktree-removal-followed-a-symlink | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261130T203015Z-environment-doc-lagged-the-catalog-and-workflow | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261130T203014Z-source-register-counts-typed-not-computed | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261128T150200Z-records-not-updated-when-design-changed | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261111T151000Z-fresh-clone-has-no-commit-identity | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261107T201006Z-github-graphql-calls-failed-in-one-claude-code-remote-session-while-th | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261107T201005Z-output-restrictions-were-set-on-a-privacy-assumption-before-asking-wha | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261106T180500Z-owner-extension-needs-a-recorded-route | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261106T180400Z-scan-for-leaks-must-skip-audio-payload | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261106T063000Z-zstd-cli-shim | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T021500Z-credential-cache-shell-and-socket | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T012000Z-red-test-reached-fixture-before-stub | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T011700Z-generated-python-cache-staged | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T004000Z-configured-package-index-unreachable | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261104T000900Z-stale-git-index-lock-after-mount-error | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T042300Z-probe-knowledge-store-dont-adopt-defaults | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261101T042100Z-github-git-flaky-use-codeload-tarball | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261029T002439Z-artifact-id-boundaries | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261028T233130Z-private-knowledge-clone | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261028T222647Z-malformed-clone-url | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234122Z-checkpoint-state-stale-after-implementation-and-main-not-default | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234110Z-test-script-make-clean-deleted-the-log-directory | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T234106Z-dash-has-no-brace-expansion-pipestatus-or-time-keyword | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T232011Z-licence-text-not-obtainable-offline-pointer-left | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T232010Z-built-binaries-committed-no-gitignore | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T232009Z-checkpoint-state-stale-after-implementation | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T193605Z-premature-checkpoint-subphase | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192611Z-tracked-file-count-typed-in-a-prompt-was-wrong | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192610Z-gitignore-log-pattern-left-manifest-logs-untracked | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192607Z-patch-assumed-applied-mushy-width-default-was-0-02 | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192200Z-verified-label-on-a-claim-whose-cited-sources-covered-only-half | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T192100Z-tool-call-came-back-not-run-and-the-turn-ended-with-no-response-requested | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T191500Z-gitignore-model-pattern-excluded-the-tiny-test-fixtures | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T161500Z-work-and-build-directories-vanished-between-turns | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T161300Z-stale-compile-unverified-statements-and-frozen-headers-on-retired-tests | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T160800Z-naming-rule-first-draft-failed-14-of-217-oracle-cells | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T160300Z-single-core-sandbox-builds-exceeded-tool-limit-background-jobs-died | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T152201Z-the-checkpoint-state-was-never-updated-after-planning-and-th | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T151401Z-a-draft-pr-could-not-be-marked-ready-through-the-rest-api | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T150801Z-the-plan-s-ci-workflow-template-failed-to-parse-because-gha- | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T150701Z-actions-logs-and-artifacts-were-unreachable-from-the-sandbox | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T140014Z-the-addendum-s-gate-id-g-003-collided-with-the-plan-s-own-g- | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T140010Z-parsing-slips-found-only-by-the-implementation-compact-frame | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T140008Z-a-blanket-git-add-a-committed-emulator-log-files-again | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T140001Z-the-emulator-s-cli-batch-mode-does-not-print-the-pty-path-so | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123009Z-dash-brace-expansion-created-literal-directory | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T123008Z-oracle-spike-assumed-library-api | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120018Z-pat-in-chat-did-not-grant-repo-access-in-session | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120016Z-blanket-git-add-swept-in-foreign-file | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120013Z-background-builds-killed-when-shell-call-ended | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T120006Z-plate-table-too-short-for-mode-budget | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T092005Z-assumed-visual-studio-2022-log-said-18 | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261009T090806Z-built-new-app-without-checking-the-named-project-repo | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261008T223321Z-git-add-all-committed-build-directories | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261008T173533Z-readme-names-files-not-in-the-zip | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261007T151000Z-large-evidence-off-impl-branch | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261007T150900Z-windows-sha256sum-backslash | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261007T150200Z-restart-means-fresh-state | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T162223Z-bash-only-syntax-in-dash | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T162221Z-fit-range-chosen-before-reference-bandwidth | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T161505Z-guessed-raw-github-path-404 | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T161504Z-new-repo-pushed-without-license | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T161502Z-unauthenticated-github-api-call | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T161501Z-synthetic-ground-truth-misprinted | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T151000Z-parameter-range-set-without-attainable-range-check | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T102011Z-untested-causal-explanation-stated-as-fact | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T102006Z-placeholder-arithmetic-left-in-code | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |
| L-20261004T102005Z-calibration-targets-before-attainable-range | Low | Checklist item (cold read 3.6 and pre-mortem 4.2 work from it) |

## Knowledge items loaded (352 items)

Items counted as one source only when their version matches the pinned version or they are version-independent (R0.4). Items used to seed claims:

- `subject:juce` → C-001/C-002 (9.0.3 items superseded by the 9.0.6 lookup)
- `subject:juce-headless-testing` → C-031
- `subject:pluginval` → C-004
- `subject:cpp-dependencies` → C-003 (v3.16.0 superseded by v3.16.1)
- `subject:github-actions-pins` → C-006, C-007
- `subject:github-hosted-runner-labels` → C-005
- `subject:mull` → C-008, C-009
- `subject:mutation-testing-cpp` → C-008 (0.34.0 superseded by 0.39.1)
- `subject:electric-guitar-pickup` → D-016 pickup values (coil 2.2 H / 6 kohm / 110 pF single coil)
- `subject:sanitizers-ci` → D-005 sanitizer job, T-RT-001 allocation counter
- `subject:juce-licensing` → D-004
- `subject:vst3-sdk` → D-004
- `subject:sandbox-environment` → spike 05 (background jobs need setsid nohup)
- `subject:github-default-branch` → S-000, S-INTEGRATE
- `subject:juce-linux-dependencies` → plan/ENVIRONMENT.md apt list
- `subject:agent-sandbox-environment-class` → 0.1 classification
- `subject:agent-model-tiers` → PROFILE tier map
- `subject:steel-damping` → not used (plates)
- `subject:electric-guitar-structure` → D-015 (solid body: bridge conductance negligible)
- `subject:string-instrument-tunings` → D-011
- `subject:bass-guitar-tuning` → D-011

All other matched items were read for relevance and found not to bear on this plan (they concern other instruments, web apps or vehicles).
