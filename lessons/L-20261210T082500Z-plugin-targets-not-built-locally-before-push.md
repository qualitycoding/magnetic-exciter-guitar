---
id: L-20261210T082500Z-plugin-targets-not-built-locally-before-push
title: A static library linked into the VST3 shared module must be position independent; only test targets were built locally
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:cmake, tech:juce, phase:implementation, kind:process]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-10T08:25:00Z
---
## Trigger
S-009 and S-010 were checked locally by building `mxg_plugin_tests` and the Standalone target only. CI also builds the VST3 target, a shared module.
## What went wrong
`mxg_core` is a static library without `-fPIC`; linking it into `Magnetic Exciter.so` failed on linux-x64 (`R_X86_64_PC32 ... recompile with -fPIC`), turning a job red that local checks had called green.
## Correction
`set_target_properties(mxg_core PROPERTIES POSITION_INDEPENDENT_CODE ON)`; the VST3 target then built locally.
## Prevention rule
Before pushing a plug-in step, build every target the CI builds (`cmake --build build --target all`, or at least VST3, Standalone and the tests), not only the test executables.
## Detection check
`cmake --build build -j2 --target MagneticExciter_VST3` exits 0 on a clean Linux build.
## Evidence
CI run 48501960711, job build-test-linux-x64, link of the VST3 module.
