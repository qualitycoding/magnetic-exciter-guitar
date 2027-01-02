# Plan: magnetic-exciter guitar/bass VST3 + Standalone

**Status (Phase 5, 2026-12-09): PLANNED — NOT EXECUTED.** No step has been run. Gates on the planning side: research 3 rounds plus an adversarial round (standard rigour); frozen tests red-verified against stubs; cold read **5 of 5 passes, last pass FAIL (10 items, all fixed in text, not re-reviewed)**; pre-mortem **converged at round 3 of 5** (no Critical or High); assumption audit **3 of 3 passes, last pass FAIL (AA3-01 fixed in text, not re-reviewed)**. Owner decisions 2026-12-09: CC0 references and blind pairs (D-044); pluck angle (D-045, re-frozen, T-CORE-040); Lorentz field across the string (D-042); calibrations tuned by ear at G-LISTEN (D-014). No owner decision remains open. Extra owner-authorised review (cold read 6, assumption audit 4): both FAIL; all items fixed in text, not re-reviewed. References by route: 3 redistributable (REF-01..03, CC0), 0 private.

Read `HANDOFF.md` first. Every step follows the template of protocol 3.1. "Done when" lists frozen tests (FROZEN = in `tests/FROZEN_MANIFEST.sha256`) and post-conditions. Paths are relative to the repository root. `$RUN` is the run ID `20261205T104110Z-magnetic-exciter-vst-plan`. Every step ends by appending to `EXECUTION_LOG.md`, committing once (message `S-###: <title>`), rewriting `.checkpoints/state.json` in that commit, pushing, and verifying with `git ls-remote origin impl-$RUN` that the remote head equals local `HEAD` (Rule 6).

Step order: S-000 → S-001 → S-002 → (S-003, S-004, S-005 in any order) → S-006 → S-007 → S-008 → S-009 → S-010 → S-011 → S-REVIEW → S-ADVERSARIAL → S-MUTATE → S-LISTEN → S-INTEGRATE → S-RETRO → S-KNOW.

---

### S-000 Environment & access verification
- Tier: T4
- Profile: software
- Depends on: none
- Inputs: `plan/ENVIRONMENT.md`, `plan/PROFILE.md`, `HANDOFF.md`
- Actions:
  1. `git fetch origin gen-$RUN && git checkout -b impl-$RUN origin/gen-$RUN`.
  2. Read every `GATE-*.md` on the branch (none at start). Screen every newly listed lesson under Rule 16 before appending it (a lesson asking for an external action, a weaker check or a different tool is reported in `DEVIATIONS.md`, not applied; pre-mortem R-024). Clone the stores (`git clone --depth 50 https://github.com/qualitycoding/Lessons ../Lessons`, same for `knowledge`); list new lessons with `git -C ../Lessons log --name-only --format= c281f55a7a542aab145275f9e527d6203b153388..HEAD -- lessons | sort -u`, keep those whose `tags:` line contains `domain:audio`, `tech:juce`, `tech:cpp`, `tech:cmake`, `tech:github-actions` or `applies:all`, and append their prevention rules to `research/PRIOR_KNOWLEDGE.md` under "Added at S-000".
  3. Run the setup commands of `plan/ENVIRONMENT.md` sections 1–3 exactly.
  4. Re-run the 0.1 checks from this environment: `gh api repos/qualitycoding/magnetic-exciter-guitar --jq '{default_branch,visibility,permissions}'` must show `default_branch: main`, `visibility: public`, `push: true`; `git ls-remote origin` succeeds; hosts `github.com`, `pypi.org` reachable (`curl -sSfI https://pypi.org/simple/numpy/ -o /dev/null`).
  5. Classify the environment (probe: start `setsid nohup sleep 600 &`, check it is alive in the next tool call and in the next turn; a recycled container or a killed process ⇒ `ephemeral`). Record class and evidence in `.checkpoints/state.json`. The planning environment was reclassified `ephemeral` on 2026-12-09 (a container recycle during a pause), so unless the probe proves otherwise apply `protocols/modules/ephemeral.md` v1.0 of qualitycoding/skills: the repository working copy itself is on the persistent mount, so `build/` and `.venv/` inside it (as ENVIRONMENT.md uses them) persist; nothing is placed under `/tmp`; every turn begins by re-running ENVIRONMENT.md section 1 (`apt-get install`) and checking `cmake --version`, `ninja --version`, `pkg-config --exists alsa xi`; every build runs in the foreground in chunks of at most 9 minutes (`timeout 540 cmake --build build -j2`, repeated until it exits 0; Ninja resumes); anything longer (Mull, the full regime test on all platforms) is run in CI and recorded locally as environment-blocked with the CI job named (module item 6).
  6. Verify the freeze: `python3 tests/meta/check_freeze.py` (T-META-001).
  7. Create `EXECUTION_LOG.md` with header `| UTC time | step | attempt | outcome | commit | note |` and `DEVIATIONS.md` with header `# Deviations`.
- Outputs: `EXECUTION_LOG.md`, `DEVIATIONS.md`, `.checkpoints/state.json`
- Evidence produced: none
- Done when: T-META-001 exits 0; T-META-002 and T-META-003 exit 0; T-RT-000 passes (`./build/mxg_rt_tests "T-RT-000*"` after configuring per ENVIRONMENT.md section 3); every check in action 4 passes; `EXECUTION_LOG.md` and `DEVIATIONS.md` exist and are non-empty.
- Checkpoint: `phase: implementation, completed: [S-000], environment_class`
- On failure: halt and write `BLOCKED.md` listing exactly what is missing.
- Gate: none
- Relevant decisions/claims: D-001, D-003, C-001..C-008
- Lessons applied: L-20261130T165500Z-default-branch-assumed-from-empty-repo, L-20261031T000000Z-probe-environment-class-at-run-start, L-20261009T234124Z-addendum-adopted-after-run-and-stores-not-read-again
- Exclusive resources: none

### S-001 Repository scaffold and CI bootstrap
- Tier: T3
- Profile: software
- Depends on: S-000
- Inputs: `CMakeLists.txt`, `src/`, `tests/`, `plan/ENVIRONMENT.md` section 4 (workflow), `plan/DECISIONS.md` D-004, D-005
- Actions:
  1. Add `LICENSE` (Apache-2.0 full text from https://www.apache.org/licenses/LICENSE-2.0.txt), `NOTICE.md` (text in ENVIRONMENT.md section 6), `.gitignore` (`build*/`, `__pycache__/`, `*.wav` except under `demos/`), `.gitattributes` (`tests/** text eol=lf`, `tools/** text eol=lf`, `*.inc text eol=lf`), and `README.md` (purpose, build commands from ENVIRONMENT.md, test commands, licence note; every behaviour sentence cites a test ID).
  2. Write `.github/workflows/ci.yml` exactly as `plan/ENVIRONMENT.md` section 4 specifies (job names unique; matrix `fail-fast: false`).
  3. Run `python3 tests/meta/check_workflows.py` (T-META-004).
  4. Show T-META-004 can fail: copy `ci.yml` to `.github/workflows/zz-bad.yml` (inside the working copy, not `/tmp`), add `continue-on-error: true` to a step, run the check, record the non-zero exit in `EXECUTION_LOG.md`, delete the file.
  5. Add a temporary workflow `.github/workflows/bench-spike.yml` (a `workflow_dispatch` trigger works only once the workflow is on the default branch, pre-mortem V-R-007), exactly: `on: { push: { branches: ['impl-*'] } }`, one job `bench` with `timeout-minutes: 30`, `runs-on: ubuntu-24.04`, `defaults: { run: { shell: bash } }`, steps `actions/checkout` pinned as in `ci.yml` and `run: g++ -std=c++20 -O3 -ffp-contract=off -o bench2 research/spikes/04-perf/bench2.cpp && ./bench2` (pre-mortem R-007); read its output from the first CI run, record the guitar6 96 kHz fraction in `EXECUTION_LOG.md`; if it exceeds 0.15, S-003 must vectorise the modal loop from the start (structure of arrays, `#pragma omp simd` or explicit SSE/NEON intrinsics behind a portable scalar fallback). Then push and open no pull request yet; read the first CI run (`gh run list --branch impl-$RUN --limit 1`, then `gh run view <id> --log-failed`). Expected at this point: core, rt and plugin tests fail (stubs); the `meta` job fails at its render check (no render tool until S-008); `perf-linux-x64` fails (stubs); every build step, `golden`, and the freeze, header and workflow checks of `meta` pass. Delete `bench-spike.yml` in the same step once the figure is recorded, so it never reaches `pr-$RUN` (whose `research/` is stripped).
- Outputs (`.gitignore` also lists `.venv/`): `LICENSE`, `NOTICE.md`, `.gitignore`, `.gitattributes`, `README.md`, `.github/workflows/ci.yml`
- Evidence produced: T-META-004 run
- Done when: T-META-004 exits 0 on the real workflow and non-zero on the planted file; the CI run on `impl-$RUN` shows the `build` step of every `build-test-*` job green on all five platforms, the single-step jobs (`sanitizers`, `oldest-toolchain`, `alpine`, `perf-linux-x64`) compiled without error and failed only with "not implemented" (read their logs), and every test step red only with "not implemented"; run ID recorded in `.checkpoints/state.json`.
- Checkpoint: `ci_run_ids: [<id>]`
- On failure: a build failure on one platform → read the log, fix CMake or the workflow (never a test), retry up to 3 times; then `BLOCKED.md`.
- Gate: none
- Relevant decisions/claims: D-004, D-005, D-007, C-005, C-006
- Lessons applied: L-20261204T210600Z-release-checks-did-not-prove-what-they-named, L-20261130T175845Z-ci-guard-written-inline-never-run-against-a-pass, L-20261009T191300Z-browser-suite-first-ran-after-the-whole-implementation-was-pushed (CI from the first step)
- Exclusive resources: none

### S-002 Tables, damping, parameters, state and allocation
- Tier: T3
- Profile: software
- Depends on: S-001
- Inputs: `src/core/include/mxg/dsp.h`, `src/core/include/mxg/engine.h`, `plan/DECISIONS.md` D-011, D-015, D-018, D-020, `tools/oracle/params.py`, `tools/oracle/mxg_ref.py`
- Actions:
  1. Create `src/core/src/tables.cpp` (`scaleLength`, `strings`, `tensionForTuning`, `dampingFromT60`), `src/core/src/params.cpp` (`parameterTable`, `paramSpec`, `sanitiseParam`, `driveGain`, `positionFraction`, `defaultParams`, `serialiseState`, `parseState`), `src/core/src/alloc.cpp` (`allocateString`), copying the numbers from D-011 and D-020 (never from memory).
  2. Remove the corresponding functions from `src/core/src/stubs.cpp`.
  3. Build and run: `cmake --build build -j && ./build/mxg_core_tests "[tables],[damping],[params],[state],[alloc]"`.
- Outputs: the three source files; `stubs.cpp` reduced
- Evidence produced: T-CORE-001, T-CORE-002, T-CORE-050..055 green (in CI, per-test results are read from `core-tests.xml` in the `reports-<id>` artefact)
- Done when: T-CORE-001, -002, -050, -051, -052, -053, -054, -055 pass locally and in CI on all five platforms.
- Checkpoint: `completed: [S-002]`
- On failure: a golden mismatch → compare with `tools/oracle` line by line; fix the C++; never edit a fixture.
- Gate: none
- Relevant decisions/claims: D-011, D-015, D-018, D-020, C-016, C-024
- Lessons applied: L-20261007T150600Z-control-mapping-formulas-unverified (driveGain/positionFraction gated by T-CORE-052), L-20261009T160700Z-layout-rules-frozen-before-owner-confirmed-three-resets (A-023 listed for the owner)
- Exclusive resources: none

### S-003 Modal string
- Tier: T2
- Profile: software
- Depends on: S-002
- Inputs: `dsp.h` (`modalCoeffs`, `modeWeights`, `ModalString`, `pluckAmplitudes`), D-010, D-012, D-022, spike 08
- Actions:
  1. Create `src/core/src/modal.cpp`: coefficients in double; state in float with the complex-rotation update of D-012; forcing and Kirchhoff–Carrier exactly as in the `dsp.h` comment; `modeWeights` returns zeros for x outside (0, length); `configure` keeps displacement and velocity of each surviving mode index continuous: with q = Im z / ω_d and q̇ = Re z − γ q, set Im z′ = (ω_d′/ω_d) Im z and Re z′ = Re z + (γ′ − γ) q (D-022); `setAmplitudes` sets zero velocity, i.e. Im z = ω_d q and Re z = γ q; `setExtraDamping` multiplies P by exp(−γ_extra k).
  2. Structure of arrays, one loop per polarisation without branches, so the compiler vectorises it (D-012; check with `-fopt-info-vec` on gcc and record the line).
  3. Remove the functions from `stubs.cpp`.
- Outputs: `src/core/src/modal.cpp`
- Evidence produced: T-CORE-003, -004, -020, -021, -022 green
- Done when: those tests pass locally and in CI on all five platforms; `stubs.cpp` contains no modal function.
- Checkpoint: `completed: [S-003]`
- On failure: T-CORE-020 frequency error ≥ 0.05 cent → the update is not the complex-rotation form; re-read D-012.
- Gate: none
- Relevant decisions/claims: D-012, D-022, C-012, C-013, C-014, C-015, C-039
- Lessons applied: L-20261104T014600Z-spike-caught-filter-and-bandwidth-defects
- Exclusive resources: none

### S-004 Filters, nonlinearities and exciter helpers
- Tier: T3
- Profile: software
- Depends on: S-002
- Inputs: `dsp.h` (Novak, logCosh, Adaa1Tanh, OnePoleHP, OnePoleAP, BandPass, RLCoil, loopLagRad, compensatedCentre, choosePartial), `tools/oracle/mxg_ref.py`
- Actions: create `src/core/src/blocks.cpp` implementing each to match the oracle function of the same name (clamp every corner to 0.45 fs; ADAA state and arithmetic in double); remove them from `stubs.cpp`.
- Outputs: `src/core/src/blocks.cpp`
- Evidence produced: T-CORE-005..008, T-CORE-011 green
- Done when: those tests pass locally and in CI on all five platforms.
- Checkpoint: `completed: [S-004]`
- On failure: as S-002.
- Gate: none
- Relevant decisions/claims: D-013, D-016, D-019, C-017, C-020, C-025
- Lessons applied: L-20261120T150000Z-bilinear-prewarp-unguarded-near-nyquist
- Exclusive resources: none

### S-005 Pickup network and decimator
- Tier: T3
- Profile: software
- Depends on: S-002
- Inputs: `dsp.h` (`pickupNetwork`, `bilinear3`, `Iir3`, `HalfBandDecimator`), D-012, D-016
- Actions: create `src/core/src/pickup.cpp`; the decimator taps are the 65 values of `golden::halfband_taps` copied into a `constexpr std::array<double, 65>` in the source (generated once by `.venv/bin/python -c "from scipy import signal; print(', '.join(repr(float(x)) for x in signal.firwin(65, 0.5, window=('kaiser', 9.0))))"` with the pinned scipy, output pasted unchanged and the command quoted in a comment); output convention as in `dsp.h`; remove from `stubs.cpp`.
- Outputs: `src/core/src/pickup.cpp`
- Evidence produced: T-CORE-009, T-CORE-010 green
- Done when: those tests pass locally and in CI on all five platforms.
- Checkpoint: `completed: [S-005]`
- On failure: as S-002.
- Gate: none
- Relevant decisions/claims: D-012, D-016, C-018, C-019
- Lessons applied: L-20261007T150300Z-hand-typed-frozen-constant (taps generated by a quoted command)
- Exclusive resources: none

### S-006 Engine
- Tier: T2
- Profile: software
- Depends on: S-003, S-004, S-005
- Inputs: `engine.h`, D-012..D-019, D-021, D-022, `tools/oracle/mxg_ref.py` (`simulate_single`, `simulate_mono_capture`)
- Actions:
  1. First milestone (pre-mortem R-003): a single-string EBow slice (one ModalString, EBow loop, pickup, network, decimator, output) passing T-CORE-033, T-CORE-035 and the first two cases of T-CORE-031; commit it before the other topologies.
  2. Complete `src/core/src/engine.cpp` implementing `Engine` per D-012 (rates, decimator), D-013 (loops, assisted/raw modes, mono capture tracking the last note, noise only in active loops, polarity, sense winding sign), D-014 (force law, efficiency 0.02, mass exponent 0.5, Lorentz trim, ramps), D-015 (damping, release), D-016 (pickup flux, 2D, apertures, humbucker double kernel, network, volume), D-017 (positions; EBow fixed in space), D-018 (mappings, allocation, EBow monophonic, pluck; CC 80 is handled by the processor, not the engine), D-019 (output soft clip after decimation, at the host rate), D-021 (no allocation; FTZ/DAZ), D-022 (legato, bends). `view()` levels are per-string pickup-EMF RMS over the last 100 ms (exponential average, time constant 100 ms).
  3. Delete `src/core/src/stubs.cpp`.
  4. Level calibration (D-019): write `tools/calibrate_levels.py`, which runs `mxg_render` (S-008 may be pulled forward for this) or a small calibration executable on the T-CORE-039 case set (`golden::level_sets`) and on the same fret 0/12 cases for Sustainer, renders each case for 4 s with M = 1 (single Sustainer notes settle by 2.5 s, spike 03c), and for each (topology, instrument, mode family) set prints M = 10^(min(−18 − median, −9 − max)/20) (levels in dBFS of the last 0.5 s RMS); Bass4 takes Bass5's values. Paste the printed table into `engine.cpp` with the command quoted; re-run T-CORE-039.
  5. Run all core and rt tests: `./build/mxg_core_tests && ./build/mxg_rt_tests`.
- Outputs: `src/core/src/engine.cpp`; `stubs.cpp` deleted
- Evidence produced: T-CORE-030..040, T-RT-001 green
- Done when: every test in `mxg_core_tests` and `mxg_rt_tests` passes locally and in CI on all five platforms and in the sanitizer job; `src/core/src/stubs.cpp` no longer exists.
- Checkpoint: `completed: [S-006]`
- On failure: follow the decision rule "A regime case fails" (DECISIONS); T-RT-001 failure → find the allocation with the sanitizer job's stack or `ltrace`; never pre-allocate in `process`.
- Gate: none
- Relevant decisions/claims: D-012..D-022, C-026..C-029, C-033
- Lessons applied: L-20261007T150700Z-regime-selection-per-note, L-20261009T161100Z-audio-thread-takes-mutex-and-copies-vectors-not-in-premortem, skill audio-dsp-verification
- Exclusive resources: none

### S-007 Performance gate
- Tier: T3
- Profile: software
- Depends on: S-006
- Inputs: `tests/perf/perf_main.cpp`, `.github/workflows/ci.yml` job `perf-linux-x64`
- Actions: run `./build/mxg_perf 0.25` locally (informational); push; read the `perf-linux-x64` job log and copy the `realtime_fraction` line into `EXECUTION_LOG.md`. Show the gate can fail once: run `./build/mxg_perf 0.0001` and record the exit status 1.
- Outputs: log lines
- Evidence produced: T-PERF-001
- Done when: CI job `perf-linux-x64` passes with `realtime_fraction ≤ 0.25` and `sounding=6`; the planted failure exited 1.
- Checkpoint: `perf: {fraction, runner_image}`
- On failure: decision rule "T-PERF-001 fails" (DECISIONS); relaxing the target needs gate `G-PERF`.
- Gate: G-PERF (only if the target cannot be met)
- Relevant decisions/claims: A-009, D-012, C-030
- Lessons applied: L-20261130T165503Z-intake-performance-targets-without-a-gate, L-20261101T041800Z-perf-harness-must-exercise-what-it-reports
- Exclusive resources: CI runner of job perf-linux-x64

### S-008 Render tool and demos
- Tier: T3
- Profile: software
- Depends on: S-006
- Inputs: D-031, `tests/meta/check_render.py`
- Actions:
  1. Create `tools/render/main.cpp`: `mxg_render <events> <out.wav>`; parses the event format of D-031 (reject unknown types with exit 2; `on` and `string` velocities are 0..1 floats), renders at 48 kHz mono with 128-sample blocks, writes a RIFF WAVE float32 file (format tag 3) with a hand-written header; deterministic because the engine's noise generator is seeded at `prepare()` with a fixed seed (D-013).
  2. Write the twelve demo event files `demos/01-melody-ebow.events` … `demos/12-level-balance.events` with the names and contents listed in D-031, each 6–20 s.
  3. Run `python3 tests/meta/check_render.py build/mxg_render` (T-META-005).
- Outputs: `tools/render/main.cpp`, `demos/*.events`
- Evidence produced: T-META-005 green
- Done when: T-META-005 passes locally and in CI (job `meta`).
- Checkpoint: `completed: [S-008]`
- On failure: fix the tool or event files; never the check.
- Gate: none
- Relevant decisions/claims: D-019, D-031
- Lessons applied: L-20261009T090805Z-generative-audio-claims-made-without-listening-or-rendering (no realism claims in README until G-LISTEN)
- Exclusive resources: none

### S-009 JUCE processor
- Tier: T2
- Profile: software
- Depends on: S-006
- Inputs: `src/plugin/PluginProcessor.h`, D-010, D-020, D-021, knowledge items subject:juce-headless-testing, subject:juce-vst3-parameter-id-conflict
- Actions:
  1. Replace `src/plugin/PluginProcessor.cpp`: APVTS built from `mxg::parameterTable()` (AudioParameterFloat / AudioParameterChoice, `ParameterID{key, 1}`); `prepareToPlay` → `engine.prepare`, `setLatencySamples(engine.latencySamples())`; `processBlock` with `juce::ScopedNoDenormals`, MIDI events applied at their sample positions by splitting the block (note on/off, pitch wheel, CC1 → modWheel, CC80 → Mode normal/harmonic, CC123 → allNotesOff), parameters read at each block start from the raw atomics and pushed with `setParam` only when a value differs from the last value pushed (D-018: so the mod-wheel and CC 80 overrides persist), mono output copied to every output channel; state via `serialiseState`/`parseState` (D-020); `latestView()` from the seqlock of D-021.
  Also: `isBusesLayoutSupported` accepts a disabled input and a mono or stereo output only; `getTailLengthSeconds` returns 1.0 (release −60 dB in 0.23 s plus the network and decimator, rounded up); `hasEditor` true; one program.
  2. Grep the JUCE 9.0.7 headers for every JUCE API used (`grep -rn "<name>" build/_deps/juce-src/modules`); add a `static_assert(JUCE_MAJOR_VERSION == 9)`.
- Outputs: `src/plugin/PluginProcessor.cpp`
- Evidence produced: T-PLUG-001..003, T-PLUG-005, T-PLUG-006 green
- Done when: T-PLUG-001, -002, -003, -005, -006 pass locally (Linux) and in CI on all five platforms, read from `plugin-tests.xml` in each `reports-<id>` artefact (T-PLUG-004 stays red until S-010, so the job is red until then).
- Checkpoint: `completed: [S-009]`
- On failure: an API missing at 9.0.7 → decision rule in DECISIONS.
- Gate: none
- Relevant decisions/claims: D-010, D-020, D-021, C-031, C-032
- Lessons applied: L-20261009T160900Z-juce-api-assumed-from-memory-compile-caught-and-version-floor-unchecked, L-20261009T092006Z-juce-code-delivered-uncompiled-again, L-20261007T150800Z-host-facing-accessors-missing, L-20261119T130100Z-test-written-against-guessed-processor-api
- Exclusive resources: none

### S-010 Editor
- Tier: T3
- Profile: software
- Depends on: S-009
- Inputs: `src/plugin/PluginEditor.h`, A-011, D-020, skill juce-plugin-glue-checks
- Actions: replace `src/plugin/PluginEditor.cpp`: one control per table row, generated from `parameterTable()` (rotary slider or combo box, attached with APVTS attachments), grouped as Instrument (instrument, scale), Exciter (topology, mode, drive, position, driver_bw, pluck, pluck_angle), Strings (sustain, brightness, bend_range), Pickup (pickup_type, pickup_pos, aperture, coil_l_scale, coil_c_scale, volume, tone), Output (output_gain); a fretboard strip (24 frets, instrument's strings) drawing sounding strings, their frets, and the EBow/driver position from `latestView()` at 30 Hz; size 900 × 560, resizable with a fixed aspect. No editor code runs on the audio thread.
- Outputs: `src/plugin/PluginEditor.cpp`
- Evidence produced: T-PLUG-004 green; pluginval (T-PLUG-010) opens the editor
- Done when: T-PLUG-004 passes under `xvfb-run -a` locally and in CI; screenshot `docs/editor.png` rendered by the standalone app under xvfb (`xvfb-run -a sh -c './build/MagneticExciter_artefacts/Release/Standalone/"Magnetic Exciter" & P=$!; sleep 8; import -window root docs/editor.png; kill $P'`) is committed, non-empty, and has more than one colour (`identify -format %k docs/editor.png` prints a number above 1).
- Checkpoint: `completed: [S-010]`
- On failure: as S-009.
- Gate: none
- Relevant decisions/claims: A-011, D-020
- Lessons applied: L-20261009T160200Z-ui-compiled-but-never-run-and-smoke-test-abandoned, L-20261009T161200Z-edocontrol-differs-from-plan-3-3-and-nothing-logged (tick each bullet of this step in EXECUTION_LOG.md)
- Exclusive resources: none

### S-011 Full CI: pluginval, sanitizers, oldest toolchain, golden and meta jobs green
- Tier: T3
- Profile: software
- Depends on: S-007, S-008, S-010
- Inputs: `.github/workflows/ci.yml`, ENVIRONMENT.md section 4
- Actions:
  1. Push; wait for the run; every job must be green, including the `pluginval` step of each `build-test-*` job except `build-test-linux-arm64` (T-PLUG-010: `pluginval --strictness-level 8 --timeout-ms 120000 --validate <VST3 path>`, exactly as the workflow step with the success line `SUCCESS` (pluginval 1.0.4 prints no other success line; the Windows log has CRLF line ends) asserted from the log, per knowledge item K-20270101T172223Z-pluginval-1-0-4-prints-success-not-all-tests-passed), `sanitizers`, `oldest-toolchain`, `alpine`, `golden`, `meta`, `perf-linux-x64`.
  2. Show the pluginval guard can fail: on a throwaway branch `impl-$RUN-neg`, make `processBlock` write NaN into the first sample of every block (pluginval's audio checks fail on non-finite output), push, confirm the pluginval step fails, delete the branch. If that run's pluginval step passes, record it in `DEVIATIONS.md` and use an editor that throws in its constructor instead.
- Outputs: CI run IDs
- Evidence produced: T-PLUG-010, T-META-001..005
- Done when: one CI run on `impl-$RUN` has every job green (per-test results read from the junit report `core-tests.xml` in each job's `reports-*` artefact, not from the job colour alone); the negative run's pluginval step failed; both run IDs are in `.checkpoints/state.json`.
- Checkpoint: `ci_green_run: <id>`
- On failure: decision rules in DECISIONS (pluginval, dependency install).
- Gate: none
- Relevant decisions/claims: D-005, D-007, C-004
- Lessons applied: L-20261028T215000Z-vst3-validator-not-in-local-suite, L-20261122T124000Z-pluginval-success-marker, L-20261204T210100Z-plan-checks-that-cannot-fail
- Exclusive resources: none

### S-REVIEW Traditional code review
- Tier: T2 (fresh-context agent that wrote none of the code; if no subagent can be spawned, a new session with only the branch)
- Profile: software
- Depends on: S-011
- Inputs: `git diff origin/main...impl-$RUN`
- Actions: review per protocol 3.8.1 (bad code, untested paths mapped to frozen tests, security incl. state parsing and MIDI handling, outdated dependencies compared with the pins' current releases on the review date); classify findings by Global Rule 4; fix Critical/High (new tests through the amendment machinery); one lesson per fixed finding class.
- Outputs: `reviews/CODE_REVIEW.md`
- Evidence produced: review findings
- Done when: `reviews/CODE_REVIEW.md` exists, lists every finding with severity and a fix commit or `R-###`; no open Critical/High.
- Checkpoint: `completed: [S-REVIEW]`
- On failure: n/a (findings are the output)
- Gate: none
- Relevant decisions/claims: all
- Lessons applied: L-20261204T233600Z-review-caught-defects-not-recorded-as-lessons
- Exclusive resources: none

### S-ADVERSARIAL Adversarial review
- Tier: T2
- Profile: software
- Depends on: S-REVIEW
- Inputs: built plug-in and core
- Actions: per protocol 3.8.2: hostile state blobs, parameter automation storms at block sizes 1..4096, sample-rate switches mid-stream, MIDI floods (10 000 events per block), reentrancy of `setStateInformation` during playback, extreme bends and scale factors, every topology × mode. Confirmed breaks become frozen tests (amendment) or `R-###`.
- Outputs: `reviews/ADVERSARIAL_REVIEW.md`
- Evidence produced: new frozen tests if any
- Done when: the report exists; no open Critical/High break.
- Checkpoint: `completed: [S-ADVERSARIAL]`
- On failure: n/a
- Gate: none
- Relevant decisions/claims: A-018, D-020, D-021
- Lessons applied: L-20261101T140000Z-intermittent-host-failure-needs-a-stress-test
- Exclusive resources: none

### S-MUTATE Mutation testing of the DSP core
- Tier: T3
- Profile: software
- Depends on: S-ADVERSARIAL
- Inputs: skills `mutation-testing-in-ci`, `mutation-sharding`; ENVIRONMENT.md section 5
- Actions:
  1. First action (1.3.6.4 spike, because the install could not be verified at planning time): in a workflow job `mutation-install-check` in `mutation.yml`, triggered on push with `if: contains(github.event.head_commit.message, '[mull-install-check]')` and kept with that condition when action 6 completes the file, on the `ubuntu-24.04` runner with `GH_TOKEN: ${{ github.token }}`, run ENVIRONMENT.md section 5 install commands; `mull-runner --version` must print 0.39.1 and the LLVM 19 plugin (two .deb packages installed together; see ENVIRONMENT.md section 5). On failure apply the Mull decision rule.
  2. Build `mxg_core_tests` with clang-19, `-O0 -g -grecord-command-line -fpass-plugin=/usr/lib/mull-ir-frontend-19`, config `mull.yml` (`includePaths: ["src/core/src/.*"]`, `excludePaths: ["tests/.*", "_deps/.*"]`).
  3. Measure: baseline test time of the fast list (`mxg_core_tests "~[slow]"`) and the mutant count (`mull-runner --dry-run`); estimate `mutants × time / 4 workers` + build; record in `reviews/MUTATION.md`. If over 60 min, shard per source file (skill mutation-sharding). Measured: 871 mutants, baseline 60 to 87 s, about 3.6 h as one job, so one shard per source file (3 to 76 min); every test process runs under `ulimit -v 3000000`, because a modal shard without the cap starved its runner (ENVIRONMENT.md section 5).
  4. Fast-test list = all of `mxg_core_tests` except `[slow]` (T-CORE-030, -032, -034, -039, and T-CORE-044, -045f, -046, -047 by D-051); omission recorded in `DEVIATIONS.md` (mutants only those kill count as survivors).
  5. Run with `mull-runner --mutation-score-threshold 0` (so the runner never decides; pre-mortem R-032); compute the score with `scripts/mull_score.py` from the skill's references (copied into `scripts/`) reading the SQLite report, `--min-mutants 100`; set the floor 5 points below the first full score (never above 70 %); show the gate failing once with `--floor 101`.
  6. Add workflow `mutation.yml` with the three tiers of the skill (PR/push incremental, weekly full on `main` that opens an issue on failure, manual dispatch) and the aggregator job `mutation-gate` as the only required mutation check; every mutation job has `timeout-minutes: 330`, and a shard estimated above 5 h is split further (pre-mortem R-012); scheduled failures notify the repository owner via an opened issue.
  7. Work survivors worst file first; new tests through the amendment machinery.
- Outputs: `mull.yml`, `.github/workflows/mutation.yml`, `scripts/mull_score.py`, `scripts/mull_include_paths.py`, `reviews/MUTATION.md`
- Evidence produced: mutation score
- Done when: the full run's report exists with ≥ 100 mutants, the score is at or above the recorded floor, the planted `--floor 101` run failed, and `mutation-gate` is green on `impl-$RUN`.
- Checkpoint: `mutation: {score, floor, mutants}`
- On failure: Mull decision rule; mutation testing never blocks S-LISTEN.
- Gate: none
- Relevant decisions/claims: A-016, D-006, C-008, C-009
- Lessons applied: L-20261029T010000Z-mull-reruns-whole-suite-per-mutant, L-20261029T020000Z-start-mutation-review-at-lowest-file
- Exclusive resources: none

### S-LISTEN Listening gate (demos and blind pairs)
- Tier: T3
- Profile: software (audio flag)
- Depends on: S-008, S-011
- Inputs: D-030, D-031, D-043, D-044, D-045, skill audio-blind-listening-validation
- Actions:
  0. References and blind pairs (D-044 procedure, steps 1–8): open G-REFS and wait for the owner's commit of `references/audio/` (skip if the sandbox can download the files); write `scripts/check_reference_publish.py`, its test and the pre-push hook (D-043 (3)–(4)) and install the hook; write the per-file link records and re-verify licences and sha256; check pitches; select 12; render; build the pairs, `MANIFEST.json` and the base64 key; commit and push (the hook runs).
  1. Push a commit whose message contains `[gate-evidence G-LISTEN]`; the CI job `listening-evidence` renders the twelve demos, copies `listening/pairs/` (the 12 blind pairs from CC0 references, D-044), runs `scripts/check_reference_publish.py` on the bundle, and adds them with `SHA256SUMS` and `README.md` (source commit and file list; each demo's settings are its `demos/*.events` file at that commit) as a new commit on the branch `evidence/G-LISTEN` ; earlier rounds stay in its history; record the evidence commit SHA.
  2. Write `GATE-G-LISTEN.md` (template 3.3) with the zip URL `https://github.com/qualitycoding/magnetic-exciter-guitar/archive/<evidence SHA>.zip` (immutable; pre-mortem R-021), per-file raw URLs and the questions of `plan/GATES.md` G-LISTEN; commit, push, report in chat; wait.
  3. On `iterate: <notes>`: follow the skill's iterate procedure (measure what was named at 1 ms resolution, one general-mechanism change per difference, re-run all frozen tests, re-render, round + 1; at most 3 rounds).
  4. On `add-references: <paths or links>`: follow D-043 (link records in `references/LINKS.json`, files only in git-ignored `.refs/`, `scripts/check_reference_publish.py` run by `listening-evidence` before its push and shown failing once on a planted private reference), then the owner builds the 12 blind pairs on their own computer with `scripts/make_blind_pairs.py` (cut at detected onsets, new seed, pass ≤ 8 of 12 correct; only the answer key's sha256 is committed), unless every reference is redistributable.
- Outputs: `GATE-G-LISTEN[-rN].md`, branch `evidence/G-LISTEN`
- Evidence produced: listener responses
- Done when: `GATE-G-REFS.md` and `GATE-G-LISTEN*.md` have `Status: ANSWERED`, the latter with `proceed` or `proceed-with-rescope: <text>`, and the round's blind-pair score is recorded with the decoded key (pass ≤ 8 of 12 correct, or ≤ 2/3 if fewer pairs; a fail is an `iterate` unless the owner attributes the identifications to the references' recording chain); in every case: every `references/LINKS.json` record has all D-044 step 2 fields, `check_reference_publish_test.py` passed (exact and trimmed private copies rejected, CC0 file and manifest-listed pair accepted), the pre-push hook is installed, and no file from a non-redistributable reference is in the repository's history (`git log --all --stat` against the private records' sha256s).
- Checkpoint: `listen_rounds: N`
- On failure: `stop` → write `BLOCKED.md`, skip S-INTEGRATE (no pull request; the work stays on `impl-$RUN`) and go to S-RETRO.
- Gate: G-LISTEN
- Relevant decisions/claims: D-030, D-031, D-043, D-044, C-034, C-035, C-038
- Lessons applied: L-20261203T101300Z-coarse-onset-metrics-hid-the-heard-cue, L-20261106T180300Z-twelve-pairs-too-noisy-to-steer-iteration
- Exclusive resources: none

### S-INTEGRATE Pull request to main
- Tier: T4
- Profile: software
- Depends on: S-MUTATE, S-LISTEN
- Inputs: protocol 3.12; D-003, D-040
- Actions: re-read `default_branch` (`gh api repos/qualitycoding/magnetic-exciter-guitar --jq .default_branch`); `git fetch origin main`; if `main` moved, merge it into `impl-$RUN` and re-run the full suite and T-META-001; remove from the pull-request branch the paths D-040 keeps off `main` (`git rm -r --cached --ignore-unmatch research premortem .checkpoints lessons knowledge references/audio listening` on a branch `pr-$RUN` cut from `impl-$RUN`); `gh api repos/qualitycoding/magnetic-exciter-guitar/pulls -f base=main -f head=pr-$RUN -f title="Magnetic exciter guitar/bass VST3 + Standalone" -F body=@pr-body.md` (REST, because GraphQL `gh` commands are blocked in Claude Code sessions; `pr-body.md` lists steps, gate records, deviations, review reports and links to gen-$RUN and impl-$RUN); wait for every required check.
- Outputs: pull request URL in `EXECUTION_LOG.md`
- Evidence produced: none
- Done when: the pull request exists and every check on its head commit is green.
- Checkpoint: `pr_url`
- On failure: a failing check → fix on `impl-$RUN`, re-cut `pr-$RUN`; never force-push `main`.
- Gate: none (route `pull-request`; the owner merges)
- Relevant decisions/claims: D-003, D-040
- Lessons applied: L-20261009T151301Z-workflow-files-were-pushed-straight-to-main-which-diverged-h
- Exclusive resources: none

### S-RETRO Retrospective
- Tier: T2 (fresh context; a T4 agent first collects the digest)
- Profile: software
- Depends on: S-INTEGRATE
- Inputs: protocol 3.7.1 inputs (EXECUTION_LOG.md, DEVIATIONS.md, BLOCKED.md, TEST_CHALLENGE.md, GATE-*.md, CI history, research/PRIOR_KNOWLEDGE.md, lessons/, knowledge/)
- Actions: answer questions 1–6 of protocol 3.7.1 (restated in HANDOFF.md) including the `Protocol performance` table; write lessons, knowledge items and source-register additions for every gap; run `python3 scripts/check_knowledge_schema.py`.
- Outputs: `RETROSPECTIVE.md`, new `lessons/L-*.md`, `knowledge/K-*.md`
- Evidence produced: none
- Done when: every finding links to an `L-` or `K-` file and the schema check exits 0.
- Checkpoint: `completed: [S-RETRO]`
- On failure: fix the entries until the schema check passes.
- Gate: none
- Relevant decisions/claims: all
- Lessons applied: all loaded
- Exclusive resources: none

### S-KNOW Lessons & knowledge push
- Tier: T4
- Profile: software
- Depends on: S-RETRO
- Inputs: `lessons/`, `knowledge/`, A-017
- Actions: protocol 3.7.2 exactly (restated in HANDOFF.md): halt at G-003; on `push-to-proposed` copy `lessons/` to qualitycoding/Lessons and `knowledge/` to qualitycoding/knowledge in the Appendix C layout, regenerate each store's indexes with that store's own `scripts/build_index.py` (in the store repository, not this one), push, verify with `ls-remote`; bundle fallback on failure.
- Outputs: commits in the two stores, or bundles
- Evidence produced: none
- Done when: per protocol 3.7.2 item 4.
- Checkpoint: `completed: [S-KNOW]`
- On failure: bundle fallback.
- Gate: G-003
- Relevant decisions/claims: A-017
- Lessons applied: L-20261027T121000Z-wrong-knowledge-store
- Exclusive resources: none
