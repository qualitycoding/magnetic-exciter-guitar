# Magnetic Exciter

A physically modelled electric guitar and bass played with a magnetic exciter, as a JUCE 9 VST3 and
Standalone instrument. It is played from MIDI; it does not process recorded audio, because a recording cannot be
magnetically excited. The design source is `docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf`, checked and
corrected by the decisions in `plan/DECISIONS.md`. The plan is `plan/PLAN.md`; start at `HANDOFF.md`.

Status: work in progress on the implementation branch. No claim about how realistic the sound is has been made
yet: that is judged by the owner at the listening gate (`plan/GATES.md`, G-LISTEN).

## What it does

Every behaviour below names the frozen test that checks it (`tests/README.md`).

- Four exciter topologies share one core: a handheld EBow-style exciter, a mono-capture sustainer, a per-string
  polyphonic sustainer and a Lorentz-force driver (T-CORE-030, T-CORE-032).
- In the assisted Normal and Harmonic modes the loop locks to the intended partial for every simulated fingering
  (T-CORE-030) and the sustained pitch stays within 12 cents of the modal frequency (T-CORE-031).
- A note on an EBow-driven string blooms over about a second rather than starting at once (T-CORE-033).
- Output is mono, finite and never exceeds 1.0 under random parameters, rates and block sizes (T-CORE-034).
- There is no output without notes, and a note released with note-off decays by 60 dB within about a quarter of a
  second (T-CORE-035).
- The plug-in reports 16 samples of latency when it oversamples (T-CORE-036, T-PLUG-003).
- Pitch bend, the mod wheel (exciter position) and velocity are applied as described in `plan/DECISIONS.md` D-018
  (T-CORE-037, T-PLUG-006).
- Blocks of any length are accepted and produce the same output as small blocks (T-CORE-038, T-PLUG-005).
- The audio path allocates nothing after `prepare` (T-RT-001).
- Parameters, state text and malformed state handling follow D-020 (T-CORE-050..054, T-PLUG-001, T-PLUG-002).

## Build and test

Linux packages, Python environment and the full command list are in `plan/ENVIRONMENT.md` sections 1 to 3.

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/mxg_core_tests && ./build/mxg_rt_tests
xvfb-run -a ./build/mxg_plugin_tests     # Linux; plain ./build/mxg_plugin_tests elsewhere
./build/mxg_perf 0.25
python3 tests/meta/check_freeze.py && python3 tests/meta/check_headers.py && python3 tests/meta/check_workflows.py
.venv/bin/python tests/meta/check_golden.py
```

`-DMXG_BUILD_PLUGIN=OFF` builds only the JUCE-free core and its tests. `tools/render` (`mxg_render`) renders an
event file to a WAV file; the demos are in `demos/`.

## Licence

The source code is Apache License 2.0 (`LICENSE`). Built plug-in binaries link JUCE under its AGPLv3 open licence
and are therefore AGPLv3 as a whole; see `NOTICE.md`.
