# Traceability

## Success criteria → tests → steps

| Success criterion (from intake) | Tests | Implemented in | Gate |
|---|---|---|---|
| SC-1 Plug-in builds as VST3 + Standalone on Windows x64, macOS arm64/x64, Linux x64/arm64 (A-007, A-008) | CI `build-test-*` build step; T-PLUG-001..004; T-PLUG-010 (pluginval, not on Linux arm64, D-007) | S-001, S-009, S-010, S-011 | — |
| SC-2 Physically based string: tables, inharmonic modes, damping, float accuracy, tension modulation, pluck angle (A-003, A-004, A-005, D-045) | T-CORE-001..004, T-CORE-020..022, T-CORE-040 | S-002, S-003, S-006 | — |
| SC-3 Exciter: four topologies, Normal/Harmonic lock for every simulated fingering (376 cases: EBow frets 0–24 sampled, mounted topologies frets 0, 7, 12, 24; Sustainer by mono-capture tests only; Bass4 strings equal Bass5's), mono capture, bloom, pitch (A-002) | T-CORE-005..008, T-CORE-030..033 | S-004, S-006 | G-LISTEN |
| SC-4 Pickup and passive network presets, adjustable coil values and aperture (A-006) | T-CORE-005, T-CORE-009, T-CORE-050 | S-004, S-005, S-006 | — |
| SC-5 Output never above 1.0 and always finite; silence without notes; release; latency (D-019, D-012) | T-CORE-010, T-CORE-011, T-CORE-034..036, T-CORE-038, T-CORE-039, T-PLUG-005, T-META-005 | S-005, S-006, S-008 | — |
| SC-6 MIDI control: allocation, velocity, bend, mod wheel, CC80 (A-010) | T-CORE-037, T-CORE-055, T-PLUG-006 | S-002, S-006, S-009 | — |
| SC-7 CPU ≤ 25 % of one core, 6 strings, 48 kHz host, 128-sample blocks, ubuntu-24.04 x64 (A-009) | T-PERF-001 (job `perf-linux-x64`) | S-007 | G-PERF if missed |
| SC-8 Real-time safety (D-021) | T-RT-000, T-RT-001; sanitizer job | S-006 | — |
| SC-9 Hostile state and parameter input handled (A-018) | T-CORE-051, T-CORE-053, T-CORE-054, T-PLUG-002 | S-002, S-009 | — |
| SC-10 Single parameter table shared by core, plug-in and editor (A-011, D-020) | T-CORE-050, T-PLUG-001, T-PLUG-004 | S-002, S-009, S-010 | — |
| SC-11 Realism judged by a listener (audio flag) | demos (T-META-005), G-LISTEN | S-008, S-LISTEN | G-LISTEN |
| SC-12 Honest gates and frozen tests (Rule 14) | T-META-001..004 | S-000, S-001, S-011 | — |
| SC-13 Mutation testing of the DSP core (A-016) | `mutation-gate` (S-MUTATE score ≥ floor) | S-MUTATE | — |

## Tests → requirement, executable, the step whose code they need

Every test listed is frozen. "Needs" names the step that implements every production symbol the test calls (lesson L-20261130T172523Z-done-when-tests-need-later-steps-stubs): the step itself or one of its dependencies.

| Test | Requirement | Executable | Needs |
|---|---|---|---|
| T-CORE-001 | D-011 | mxg_core_tests | S-002 |
| T-CORE-002 | D-015 | mxg_core_tests | S-002 |
| T-CORE-003 | D-012 | mxg_core_tests | S-003 |
| T-CORE-004 | D-012, D-016 | mxg_core_tests | S-003 |
| T-CORE-005 | D-016 | mxg_core_tests | S-004 |
| T-CORE-006 | D-019 | mxg_core_tests | S-004 |
| T-CORE-007 | D-013, D-014 | mxg_core_tests | S-004 |
| T-CORE-008 | D-013 | mxg_core_tests | S-004 |
| T-CORE-009 | D-016 | mxg_core_tests | S-005 |
| T-CORE-010 | D-012 | mxg_core_tests | S-005 |
| T-CORE-011 | D-012 | mxg_core_tests | S-004 |
| T-CORE-020 | D-012 | mxg_core_tests | S-003 |
| T-CORE-021 | D-010 | mxg_core_tests | S-002, S-003 |
| T-CORE-022 | D-022 | mxg_core_tests | S-002, S-003 |
| T-CORE-030 | D-013, D-017 | mxg_core_tests [slow] | S-006 |
| T-CORE-031 | D-013 | mxg_core_tests | S-006 |
| T-CORE-032 | D-013 | mxg_core_tests [slow] | S-006 |
| T-CORE-033 | D-013, D-014 | mxg_core_tests | S-006 |
| T-CORE-034 | D-019, A-018 | mxg_core_tests [slow] | S-006 |
| T-CORE-035 | D-013, D-015 | mxg_core_tests | S-006 |
| T-CORE-036 | D-012 | mxg_core_tests | S-006 |
| T-CORE-037 | D-018 | mxg_core_tests | S-006 |
| T-CORE-038 | D-021 | mxg_core_tests | S-006 |
| T-CORE-039 | D-019, D-014 | mxg_core_tests [slow] | S-006 |
| T-CORE-040 | D-045, D-042 | mxg_core_tests | S-006 |
| T-CORE-041 | D-019, D-050 | mxg_core_tests | S-REVIEW, D-050 |
| T-CORE-042 | D-019, D-050 | mxg_core_tests | S-REVIEW, D-050 |
| T-CORE-043 | D-020, A-018, D-050 | mxg_core_tests | S-ADVERSARIAL, D-050 |
| T-CORE-044 | D-017, D-048, D-050 | mxg_core_tests | S-ADVERSARIAL, D-050 |
| T-CORE-045 | D-020, D-021, D-022, D-050 | mxg_core_tests | S-MUTATE, D-050 |
| T-CORE-046 | D-047, D-050 | mxg_core_tests | S-LISTEN, D-050 |
| T-CORE-047 | D-047, D-050 | mxg_core_tests | S-LISTEN, D-050 |
| T-CORE-050 | D-020 | mxg_core_tests | S-002 |
| T-CORE-051 | D-020 | mxg_core_tests | S-002 |
| T-CORE-052 | D-018 | mxg_core_tests | S-002 |
| T-CORE-053 | D-020 | mxg_core_tests | S-002 |
| T-CORE-054 | D-020, A-018 | mxg_core_tests | S-002 |
| T-CORE-055 | D-018, A-023 | mxg_core_tests | S-002 |
| T-RT-000 | D-021 (self-test) | mxg_rt_tests | S-000 (passes against stubs by design) |
| T-RT-001 | D-021 | mxg_rt_tests | S-006 |
| T-PERF-001 | A-009 | mxg_perf | S-006, S-007 |
| T-PLUG-001 | D-020 | mxg_plugin_tests | S-009 |
| T-PLUG-002 | D-020, A-018 | mxg_plugin_tests | S-009 |
| T-PLUG-003 | D-010, D-012 | mxg_plugin_tests | S-009 |
| T-PLUG-004 | A-011 | mxg_plugin_tests | S-010 |
| T-PLUG-005 | D-021 | mxg_plugin_tests | S-009 |
| T-PLUG-006 | D-018 | mxg_plugin_tests | S-009 |
| T-PLUG-007 | D-021, D-050 | mxg_plugin_tests | S-REVIEW, D-050 |
| T-PLUG-008 | D-021, D-050 | mxg_plugin_tests | S-ADVERSARIAL, D-050 |
| T-PLUG-009 | D-021, D-050 | mxg_plugin_tests | S-ADVERSARIAL, D-050 |
| T-PLUG-011 | D-020, D-050 | mxg_plugin_tests | S-ADVERSARIAL, D-050 |
| T-PLUG-010 | D-005 | pluginval (CI-only check ID: the `pluginval` step of the `build-test-*` jobs; no test source) | S-011 |
| T-META-001 | 2E.2 | tests/meta/check_freeze.py | S-000 |
| T-META-002 | D-023 | tests/meta/check_golden.py | S-000 (passes from the freeze; re-checked in S-011) |
| T-META-003 | tests/README.md rule 1 | tests/meta/check_headers.py | S-000 (passes from the freeze; re-checked in S-011) |
| T-META-004 | Rule 14 | tests/meta/check_workflows.py | S-001 |
| T-META-005 | D-019, D-031 | tests/meta/check_render.py | S-008 |
| T-META-006 | D-019, D-050 | tests/meta/check_render_limits.py | S-REVIEW, D-050 |
| T-META-007 | D-043, D-050 | tests/meta/check_reference_publish_test.py | S-INTEGRATE, D-050 |

## Platform coverage (3.9)

| Platform / architecture (A-008) | CI job | Waiver |
|---|---|---|
| Linux x64 | build-test-linux-x64, sanitizers, oldest-toolchain, alpine, perf-linux-x64, meta, golden | — |
| Linux arm64 | build-test-linux-arm64 | pluginval only: no Linux arm64 binary of pluginval v1.0.4 (D-007) |
| Windows x64 | build-test-windows-x64 | — |
| macOS arm64 | build-test-macos-arm64 (commented out, D-052) | — |
| macOS x64 | build-test-macos-x64 (commented out, D-052) | — |
