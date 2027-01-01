# Code review (S-REVIEW, protocol 3.8.1)

Reviewer: independent T2 agent, wrote none of the code. Branch `impl-20261205T104110Z-magnetic-exciter-vst-plan` at
`96056b5`, diff `origin/main...HEAD` (210 files; reviewed in depth: `src/core`, `src/plugin`, `tools/render`, `tools/calibrate`,
`.github/workflows/ci.yml`, `CMakeLists.txt`; `tests/` read only; `tools/oracle`, `demos`, `research` skimmed). Review date 2026-12-10.
Nothing in the repository was changed except this file.

## 1. Scope and method

- Read `plan/PLAN.md` S-REVIEW and decisions D-010, D-012..D-022, D-045 (and D-014/D-019/D-020/D-042).
- Severity classes. The text of protocol 3.8.1 and Global Rule 4 is not in the repository (only cited). The classes used are the ones the
  repository itself defines: `premortem/RISK_REGISTER.md:5` and `plan/TEMPLATES.md:13`. Critical = deliverable unusable or harms the
  user or their data; High = a success criterion fails or major rework is needed; Medium = degraded quality or notable rework;
  Low = cosmetic or minor.
- Static read of every source file listed above, line by line, against the JUCE 9.0.6 sources in `build/_deps/juce-src`.
- Dynamic checks (scratch programs under `/tmp/rev`, none in the repo): a fuzzer over the core engine (5 host rates 22.05..192 kHz,
  block sizes 1, 7, 64, 128, 512, 4096, parameters at min/max/random, note storms, bends, wheel) built from a *copy* of `src/core`
  patched only to count non-finite values before the output guard; delta-debugging of the failures; an allocation counter
  (replaced `operator new`) over 72 configurations at the parameter extremes (0 allocations: no finding); ASan+UBSan(+float-cast-overflow)
  runs of the fuzzer (no report); timing runs; hostile event files for `mxg_render`; hostile-value probes of the public API.
- The existing suite was re-run locally: `mxg_core_tests "~[slow]"` (15 827 assertions, 27 cases) and `mxg_rt_tests` pass.
- Dependencies compared with upstream on 2026-12-10 (`git ls-remote --tags` against the upstream repositories, JUCE `CHANGE_LIST.md`
  and git log at tag 9.0.7, PyPI via `pip index`, GitHub runner-images README snapshot of 2026-11-18, web search).
- `Verified` below means reproduced here or read at the cited lines with a concrete failing input. `Unverified` is marked as such.

## 2. Findings

Counts: Critical 0, High 1, Medium 6, Low 8. Fix column: every row is open at the time of writing (no fix commit, no `R-###` yet).

| ID | Sev | Location | Description | Concrete failing scenario | Proposed fix |
|---|---|---|---|---|---|
| F-001 | High | `src/core/src/engine.cpp:666-669` (guard), `:621` (voice release test), `:454` (`if (!v.active) v.ms.reset()`), `:630-638` (network state), `modal.cpp:92-127` | One non-finite value kills the engine permanently. The only defence is at the very end of `processChunk`: it replaces a non-finite output by 0 and resets the soft clip. The poison stays in the string state (`level2` becomes NaN, so `level2 < kVoiceOffLevel2` is false and the voice is never freed; a re-struck voice that is still `active` skips `ms.reset()` and `configure` keeps the NaN amplitudes), in the pickup network's double state `netA/netB` (an IIR keeps NaN for ever) and in the decimator ring. `allNotesOff`, new notes, Instrument and Topology changes do not clear it; only `prepare()`/`reset()` do, and the plug-in calls them only from `prepareToPlay`. Verified. | Guitar6, defaults except `BendRange` = 12, EBow, `noteOnString(4, 12, 1)` (B3 fret 12), then `pitchBend` cycles +1, -1, 0 and `process(64)` is called after each: with a new value every block the first non-finite value appears after 0.66 s; every 5 blocks: 1.33 s (Polyphonic), 1.55 s (Sustainer), 1.99 s (Lorentz); every 10 blocks, EBow: 2.5 s; every 100 blocks with Drive 1 and Sustain 30: 11.3 s. Afterwards `pitchBend(0); allNotesOff()`, then six new notes: output peak 0 for ever; `reset()` restores sound (peak 0.14). Fuzz (random parameters at min/max + random bend steps, one held note): 38 of 120 runs reach a non-finite value; without bends 0 of 120. A bass-to-guitar `Instrument` switch while strings ring reaches the same state (minimised event list: bend range 11.27, bend -1 after bend +1, Instrument 1 -> 2 -> 0, then `noteOnString(3, 14)`). | (a) Recover: test `std::isfinite` on the decimator output `y` before the clip; on failure reset every voice, `netA/netB`, `dec`, `clip`, loops (a few instructions on the audio path). Also reset a voice at the control tick when `!isfinite(level2)` or the pickup displacement exceeds a hard bound (for example 5 gaps). (b) Remove the cause (F-002). (c) Add an amendment test (see F-003). |
| F-002 | Medium | `engine.cpp:357` and `:512-518` (tension step applied in one control tick); `modal.cpp:92-127` (`configure` keeps displacement and velocity across a frequency change, D-022) | Large steps of the bend tension pump energy into the string. Keeping q and q-dot while omega jumps by up to x4 (BendRange 12, bend -1 -> +1 is a x16 change in tension) is not energy neutral: alternating steps ratchet the amplitude until the Kirchhoff-Carrier update overflows (this is the cause of F-001). Verified. Smooth bends are harmless. | Drive 0, Pluck 1 (a 1 mm pluck), Guitar6 B3 fret 12, BendRange 12, `pitchBend` +1/-1/0 every 10 blocks (Sustain 8): peak pickup-point displacement 8.9 gaps (about 27 mm); every block with Sustain 30: 10.2 gaps. EBow with default Drive, BendRange 12, same pattern: 2.5 to 5.2 gaps (7 to 15 mm) before the overflow. Controls: a 5 Hz or 1 Hz sine bend of full depth at BendRange 12 stays at 0.09 gaps (harmless); the square bend with BendRange 6 (pluck only) stays at 0.16 gaps and with BendRange 2 (EBow) at 0.07 gaps, so the effect needs a large step. | Slew-limit `bend * BendRange` per control tick (for example at most 0.25 semitone per 32 host samples, as a pitch wheel is physically continuous); and/or clamp `|q|` of each mode. Do not change `configure` (frozen T-CORE-022 requires kept amplitudes). |
| F-003 | Medium (test gap) | `tests/core/test_engine.cpp:283-314` (T-CORE-034), `tests/plugin/test_plugin.cpp` | The frozen hostile-use test cannot see F-001. It asserts only that the *output* is finite and within 1.0, which the output guard guarantees even when the engine is dead; it never checks `view().level` for finiteness, never checks that sound resumes after the storm, and its bend values are static between blocks and applied with random ranges. T-CORE-034 passed on a build in which 38 of 120 fuzz runs are internally poisoned. Verified (the fuzzer sees the poison through a counter in a patched copy). | T-CORE-034 as frozen, on the current code: passes. | New frozen test through the amendment machinery: after the storm (including +1/-1 bend alternation at BendRange 12 and an Instrument switch while strings ring) assert every `view().strings[i].level` is finite and a fresh `noteOnString` after `allNotesOff` produces RMS above a floor. Also run the storm in `sanitizers`. |
| F-004 | Medium (unverified on hardware) | `src/plugin/PluginProcessor.cpp:94-99` (`publish`) | The seqlock writer is formally insufficient on weakly ordered CPUs. `seq.fetch_add(1, acq_rel)` followed by relaxed stores of the data words does not order those stores after the odd value becomes visible: an acquire on a read-modify-write orders later *loads*, and a release orders *earlier* accesses; the standard seqlock needs a release fence between the odd store and the data stores (Boehm, "Can seqlocks get along with programming language memory models?"). The reader (`:211-221`) is correct. Not reproduced: x86 is TSO, and the macOS/Linux arm64 CI jobs do not stress the race. | A reader on arm64 (Apple Silicon, the `macos-arm64` target) may read some words of a new publication together with an old, even sequence number and show a torn `EngineView` (editor strip only: a wrong fret or level for one frame; no crash, because every word is an atomic 32-bit load and `unpack` is total). | Writer: `seq.store(s + 1, relaxed); std::atomic_thread_fence(release); data stores (relaxed); seq.store(s + 2, release)` (the audio thread is the only writer, so a plain load of `s` suffices). |
| F-005 | Medium | `PluginProcessor.cpp:169` (`meta.getMessage()`), `:100` (`handle`) | The audio thread heap-allocates for long MIDI messages. `MidiMessage::allocateSpace` calls `malloc` when the message exceeds `sizeof(void*)` = 8 bytes (`juce_MidiMessage.cpp:349-355`); `getMessage()` copies every event, including SysEx, into a new `MidiMessage` (and `free`s it afterwards). Verified in the JUCE 9.0.6 source. T-RT-001 tests the core engine only, so it cannot see this. | A host or controller that sends any SysEx of 9 bytes or more (patch dump, MMC, MPE configuration) to the plug-in: `malloc`/`free` inside `processBlock`, an unbounded-latency call on the audio thread. The same copy of a 1-byte `0x90` fragment reads uninitialised bytes in `isNoteOn()` (`data[2]`). | Read `meta.data`/`meta.numBytes` directly: ignore anything with `numBytes` > 3 or not a channel message, and decode note, CC and pitch wheel from the raw bytes (or construct the `MidiMessage` only after the length test). |
| F-006 | Medium | `tools/render/main.cpp:82-83`, `:96-99`, `:137,143`, `:151` | `mxg_render` violates its documented exit codes and has unchecked conversions. (1) `total = llround(endTime * fs)` then `std::vector<float> out(total)` is unchecked: a three-line event file aborts with an uncaught `std::bad_alloc` (exit 134); (2) `dataBytes` is a `uint32_t` cast of `total * 4`, which wraps above 22 369 s (4 GiB), producing a corrupt WAV header; the WAV is built as a second byte-by-byte `std::vector<unsigned char>` (five times the sample memory); (3) `static_cast<int>(a)` of a double outside the int range (`on 1e30 1`, `string 1e300 1e300 1`) is undefined behaviour, and `llround` of a huge time is unspecified. Verified. | `printf '0 on 60 1\n1e12 end\n' > a.events; mxg_render a.events o.wav` aborts with `bad_alloc`; `1e300 end` aborts with `cannot create std::vector larger than max_size()`; `0 on 1e30 1` is accepted with exit 0 (UB). `end` at 20 000 s needs about 3.8 GB for samples plus 3.8 GB for the WAV copy. | Reject `endTime` above a limit (for example 3600 s) and any time/argument outside the integer range with exit 2; wrap `main` in `try/catch (std::exception&)` returning 1; stream the WAV through the `ofstream` in chunks. |
| F-007 | Medium (dependency) | `CMakeLists.txt:66` (JUCE `654bdbc7`, 9.0.6) | JUCE 9.0.7 was released 2026-12-07, three days before this review, and is a hardening release that touches code this plug-in ships: "VST3 Client: out-of-bounds read when the host's stream returns more bytes than requested" (the `setStateInformation` path), null dereferences when creating an instance, negative bus counts in `setBusArrangements`, host-name buffer overread, `MidiMessageCollector` integer overflow, `ArrayBase`/`MemoryBlock` overflow fixes, and the Standalone/GUI path (`lunasvg`, dashed lines, UNC URLs). `BREAKING_CHANGES.md` has no 9.0.7 entry. | A malicious or buggy VST3 host (the plug-in's state and bus negotiation are host-driven input) reaches the fixed code paths on 9.0.6. | Bump the pin to 9.0.7 (`ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a`, D-001 amendment), re-run CI and pluginval. |
| F-008 | Low | `PluginProcessor.cpp:107-121` | CC 120 (All Sound Off) is never handled. `isController()` is true for every `0xBn` message, so the branch `else if (m.isAllNotesOff() \|\| m.isAllSoundOff())` is unreachable; inside the controller branch only CC 1, 80 and 123 are handled. | A host that sends CC 120 on transport stop or panic: strings keep sounding (self-sustaining exciter loops) until a CC 123 or a note-off arrives. | Handle `cc == 120` (and 121) next to 123; delete the dead `else if`. No test covers it. |
| F-009 | Low | `engine.cpp:602-604` and `:621` | Drive 0 while a note is held leaves the voice `active` for ever. The loop envelope `l.env` is advanced only inside `else if (on)`, so with Drive = 0 it never falls to 0 and the free test `v.loop.env <= 0.0` is never true. Measured: after Drive -> 0 and release of five Bass5 strings, CPU stays 5.4x (EBow) to 21x (Polyphonic) above an idle engine (0.068 vs 0.0033 of one core) until Drive is raised again; `snapSmoothers()` never snaps either. | Automate Drive to 0 during a held note, release, leave Drive at 0 (a "plucked only" patch). | Advance `l.env` towards 0 for non-held voices whether or not `on`. |
| F-010 | Low | `engine.cpp:717-721`, `:726-743` | Non-finite velocity passes `std::clamp` (comparisons with NaN are false) and then `electronicsGain` poisons the voice (F-001). Verified: `noteOn(60, NaN)` then a valid note: output stays 0. The plug-in cannot reach it (`getFloatVelocity()` is finite), `mxg_render` rejects NaN, but the public header documents "velocity 0..1" only. | `Engine::noteOn(60, NAN)`. | `if (!(velocity > 0.f)) noteOff` and `std::min(velocity, 1.f)`; same for `noteOnString`. |
| F-011 | Low | `engine.cpp:223`, `PluginProcessor.cpp:138-141` | The engine clamps the host rate to 22.05..192 kHz silently; the processor passes the raw rate and reports latency 0 or 16 from the clamped value. At 384 kHz the engine runs at 192 kHz and every note sounds an octave low and at the wrong speed; at 8 kHz it runs at 22.05 kHz. | Host at 384 kHz or 8 kHz. | Refuse the rate in `isBusesLayoutSupported`/`prepareToPlay` (JUCE has no rate veto; the practical fix is to resample or to document the limit in the plug-in description). |
| F-012 | Low | `tests/perf/perf_main.cpp` (T-PERF-001), `engine.cpp:504-528` | CPU is gated only for six Guitar6 strings at 48 kHz (0.17 locally, 0.157 in CI). Measured here with the same harness: Guitar6 polyphonic at 192 kHz 0.34; Bass5 at 192 kHz 0.36; Bass5 at 192 kHz, scale 1.15, bend -12 st 0.41 of one core. At 192 kHz with 32-sample buffers and a bend event in every block the block time reaches p99 77 %, p99.9 105 % of the buffer budget (the coefficient recomputation of up to five 600-mode strings is not amortised across blocks). | A 192 kHz session with a bass and per-block pitch-bend streams. | Not a defect of the shipped gate; document the 192 kHz cost, or spread `configureVoice` over several control ticks (one voice per tick). |
| F-013 | Low | `src/core/src/params.cpp:140-158` | `parseState` is stricter than the written contract suggests: an unknown key with a non-numeric value, a CR (`\r\n` line endings after a hand edit), or an empty value rejects the whole state, silently (`setStateInformation` returns). Duplicate keys: the last wins; not documented. No finding on safety: size, NUL, NaN/inf, hex, locale, exponent overflow and 18-digit mantissas were all read as handled. | A state file saved by a future version with a string-valued extra key. | Accept and skip unknown keys regardless of value; document last-wins. |
| F-014 | Low | `.github/workflows/ci.yml:197-232` (and `:193`) | CI hygiene. The `listening-evidence` job has `contents: write` but uses the default `persist-credentials: true` checkout, so the write token sits in `.git/config` while the job runs `cmake`/the repository's build scripts (equal trust to the pusher, but needless); the `golden` job installs pinned versions without hashes; apt and brew packages are unpinned. Positives: every action is pinned by commit SHA, third-party downloads carry SHA-256, no `github.event.*` string reaches a `run:` script (the commit message appears only in an `if:`), top-level `permissions: contents: read`, token passed as a header and never in a URL. | n/a | `persist-credentials: false` on every checkout (the evidence step already authenticates with its own header); `--require-hashes` for pip. |
| F-015 | Low | `engine.cpp:75-85` | `ScopedFtz` has no branch for Windows-on-ARM (`_M_ARM64`, which does not define `__aarch64__` under MSVC): FTZ is off outside `processBlock`'s `juce::ScopedNoDenormals` (the render tool and unit tests; the plug-in itself is covered by JUCE). | Denormal slowdown of decaying modes in `mxg_render` on Windows ARM. | Add an `_M_ARM64` branch using `_ReadStatusReg`/`_WriteStatusReg`. |

Checked and found sound (no finding): zero allocations on the audio path in 72 configurations at the parameter extremes (all
instruments x topologies x rates 22.05..192 kHz, ScaleFactor 1.15, BendRange 12, Sustain/Brightness extremes, random parameter storms,
re-struck notes), so `maxModes` in `prepare()` is a valid bound; no exception can leave the audio path (`dampingFromT60` is fed
`min(Brightness, 0.95 Sustain)` and `h >= 2`); `process` splitting and 1..8192-sample blocks (including 10 000 note-ons and 10 000
interleaved events: 29 ms and 68 ms of work); MIDI note/velocity/CC/pitch-wheel ranges and sample positions (`std::clamp` bounds are ordered);
no ASan/UBSan report in the fuzzer; the CI pins, the Catch2 and JUCE commit hashes (matching tags 3.16.1/9.0.6), the workflow permissions.

## 3. Test-coverage map (frozen tests to code paths)

| Code path / behaviour | Frozen test(s) |
|---|---|
| Instrument and string tables, tension for tuning | T-CORE-001 |
| `dampingFromT60`, `modalCoeffs`, mode weights, pluck amplitudes | T-CORE-002, -003, -004 |
| Novak flux, ADAA1 tanh, `logCosh`, filters, RL coil, loop lag/centre/partial choice | T-CORE-005, -006, -007, -008, -011 |
| Pickup network + `bilinear3`; half-band decimator taps, latency | T-CORE-009, -010 |
| `ModalString::step/read`, float precision, Kirchhoff-Carrier, `configure` keeping amplitudes | T-CORE-020, -021, -022 |
| Exciter loop regimes for every topology/instrument/fret in the 376-case matrix; mono capture; EBow bloom; pitch error | T-CORE-030 (slow), -031, -032 (slow), -033 |
| Output finite and <= 1 | T-CORE-034 (slow, `[robustness]`; blind to internal NaN, see F-003) |
| Silence without notes; release after note-off | T-CORE-035 |
| Internal rate and latency per host rate (22.05, 44.1, 48, 96, 192 kHz) | T-CORE-036 |
| Pitch bend (+2 st), mod wheel -> EBow centre, velocity 0 = note-off, Drive 0 silent | T-CORE-037 |
| Chunking (block larger than prepared, length 1) | T-CORE-038, T-PLUG-005 |
| Calibrated default levels (make-up gains `kMakeup`) | T-CORE-039 (slow) |
| Pluck + angle (second polarisation) | T-CORE-040 |
| Parameter table, sanitising, drive/position maps, state round trip, hostile state text | T-CORE-050..054, T-PLUG-001, -002 |
| `allocateString` (pure function) | T-CORE-055 |
| No allocation after `prepare` (48 kHz, 512, four topologies x three instruments) | T-RT-000, T-RT-001 |
| Processor: parameter mirror, state, render + latency 16, editor controls, tiny/huge buffers, sample-accurate note, CC1 persistence, CC123, pitch wheel, CC80 | T-PLUG-001..006 |
| VST3 validity at strictness 8 | T-PLUG-010 (pluginval in CI) |
| Freeze, golden regeneration, headers, workflow idioms, demo rendering (determinism, range) | T-META-001..005 |
| Performance, 6 guitar strings, Polyphonic, 48 kHz | T-PERF-001 |

Paths with no frozen test (candidates for the amendment machinery; the ones tied to a finding are marked):

1. Engine-level voice stealing and the `busy` rank computation in `Engine::noteOn` (T-CORE-055 tests only the pure function); same-pitch
   notes twice with one note-off.
2. Legato re-fret of a sounding string (D-022) at engine level, and EBow monophony (previous string released): `grep -ci legato tests` = 0.
3. Instrument or Topology change while strings ring (D-021 "released at once"), including the carried-over string state (F-001).
4. Non-finite internal state and recovery (F-001, F-003); `noteOn` with NaN velocity (F-010).
5. Large or rapid bend steps, BendRange above 2 (F-002); only +2 st is checked (T-CORE-037).
6. Parameters with no behavioural test at all: ScaleFactor (pitch kept), PickupType (three shapes), PickupPosition and its smoothing,
   Aperture, Tone / CoilInductanceScale / CoilCapacitanceScale (network recompute and the 64-sample crossfade of D-021), DriverBandwidth,
   Sustain, Brightness, Volume, OutputGain smoothing, Mode switch on a sounding string (levels keep the note-on make-up, D-019), raw modes.
7. Voice freeing (a releasing string below -120 dB becomes inactive); the Drive = 0 stuck-voice case (F-009).
8. `view()` for the non-EBow topologies and after a steal.
9. Plug-in: SysEx and other long messages, CC 120/121, malformed 1-byte messages (F-005, F-008); 10 000 events in a block (the plan lists it for
   S-ADVERSARIAL); a concurrent reader against the seqlock (no TSan run, F-004); `setStateInformation` while playing; a host rate outside
   22.05..192 kHz (F-011).
10. `mxg_render` error paths and limits (exit codes 1 and 2, huge times, F-006); T-META-005 renders only the twelve valid demos.
11. Real-time safety beyond allocation (locks, exceptions) is argued by code reading only; T-RT-001 runs at 48 kHz/512 only and never
    calls the processor (F-005 is invisible to it).
12. Performance at host rates above 48 kHz, Bass5, extreme bend/scale (F-012).
13. The `listening-evidence` job and every non-`build-test` job's failure behaviour: T-META-004 checks idioms, not behaviour.

## 4. Dependencies (compared on 2026-12-10)

| Item | Pin (location) | Newest found | Matters? |
|---|---|---|---|
| JUCE | 9.0.6, `654bdbc7` (2026-11-19) (`CMakeLists.txt:66`) | 9.0.7, `ae9ad0d7` (2026-12-07): `git ls-remote`, tag log and `CHANGE_LIST.md` | Yes, Medium (F-007): host-input hardening in the VST3 client, state stream, MIDI collector |
| Catch2 | v3.16.1, `08092139` (annotated tag v3.16.1, `CMakeLists.txt:48`) | v3.16.1 | No (current) |
| pluginval | v1.0.4, SHA-256 pinned (`ci.yml:67-77`) | v1.0.4 is the newest stable tag; v2.0.0-beta1..3 exist (pre-release) | No; revisit when v2 is stable. Download hashes not re-verified here |
| Mull | 0.39.1 (plan only, S-MUTATE; not in CI yet) | 0.39.1 | No |
| actions/checkout | v7.0.1 `3d3c42e5` | v7.0.1 (tag `v7` points to the same commit) | No |
| actions/upload-artifact | v7.0.2 `cf430e03` | v7.0.2 | No |
| CMake (oldest-toolchain job) | 3.22.6, SHA-256 pinned | 4.5.1 (deliberate floor, equals JUCE's `cmake_minimum_required` 3.22) | No |
| Runner images | `ubuntu-24.04`, `ubuntu-24.04-arm`, `windows-2022`, `macos-15`, `macos-15-intel` | README snapshot 2026-11-18: `ubuntu-26.04` (GA 2026-09-17), `windows-2025`, `macos-26` exist; all five pinned labels are still listed and none is marked deprecated (macOS 14 was retired 2026-11-02) | No action; plan a move to ubuntu-26.04/macos-26 later (the plan forbids `-latest`) |
| Alpine container | `alpine:3.22` (`ci.yml:138`) | Alpine 3.24.x released June 2026; 3.22 still supported | Low |
| Python packages (golden job) | numpy 2.3.5, scipy 1.16.3, sympy 1.14.0, soundfile 0.13.1 | numpy 2.5.5, scipy 1.18.1, sympy 1.14.0, soundfile 0.14.0 | No (fixtures compared to 1e-12; versions deliberately frozen with the golden data, D-023) |
| Compilers | clang-18, g++-12 (apt on ubuntu-24.04) | newer packages exist | No (deliberate floor and sanitizer toolchain) |

## 5. Verdict

The core DSP is carefully built and well covered where the frozen tests reach: the modal recursion, filters, pickup network, allocation, state
parser and MIDI handling are accurate, real-time safe in the allocation sense (0 allocations at every extreme I tried) and free of
sanitizer reports. The significant defect is robustness of the engine under large stepwise pitch-bend changes and, more generally, the absence
of any recovery from a non-finite internal value: a rapid +1/-1 bend flip at a large BendRange pumps energy into a string until the
Kirchhoff-Carrier update overflows, after which the plug-in stays silent until the host re-prepares it (F-001, F-002), and the frozen
hostile-use test cannot notice because the output guard hides it (F-003). That is one High and, with the plug-in glue issues (a seqlock writer
ordering that is only correct on x86, heap allocation for SysEx in `processBlock`, CC 120 ignored), the render tool's abort on large times and
a JUCE 9.0.7 hardening release published three days ago, six Medium items; all are small, local fixes. S-REVIEW's done-when condition
("no open Critical/High") is not met until F-001 is fixed with an amendment test; no Critical finding was found.

## 6. Disposition (implementer, 2026-12-10)

Fixes are in the commit that follows `96056b5` on `impl-20261205T104110Z-magnetic-exciter-vst-plan` (the commit hash is in `EXECUTION_LOG.md`, S-REVIEW row). All suites pass on it (core 4 842 043 assertions, rt 13, plug-in 436 825; `mxg_perf` 0.174 of 0.25).

| ID | Sev | Status | Disposition |
|---|---|---|---|
| F-001 | High | Fixed | `killVoice` (non-finite or > 20 gaps) before the voice reaches the sum; `recover()` on any non-finite output sample. Reproduction (`bend_range 12`, bend +1/-1/0 every 128 samples, note on string 4 fret 12, new note at 3.1 s): before, silence from 0.5 s for ever; after, the storm voice is cut and the new note peaks at 0.07. Test proposal T-CORE-041 in `TEST_PROPOSALS.md`. |
| F-002 | Medium | Mitigated | The ratchet is bounded by the runaway guard (a hard cut of that string); the energy change at a tension step (D-022 keeps q and q-dot) is a design decision and stays. R-053. |
| F-003 | Medium | Proposed | T-CORE-041 (planner amendment). |
| F-004 | Medium | Fixed | Release fence between the odd store and the data stores. Not testable here (x86); recorded in lesson L-20261210T130100Z. |
| F-005 | Medium | Fixed | MIDI is decoded from `meta.data`/`numBytes`; messages longer than three bytes are ignored. Proposal T-PLUG-007. |
| F-006 | Medium | Fixed | Times 0..600 s, numbers within +-1e6, checked before allocation; the three hostile files exit 2. Proposal T-META-006. |
| F-007 | Medium | Fixed (2027-01-01, issue #3) | JUCE pin is decision D-001, amended to 9.0.7 (`ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a`); local build and the core, rt and plug-in suites pass; CI and pluginval results are on the pull request. R-054. |
| F-008 | Low | Fixed | CC 120 and 123 call `allNotesOff`; dead branch removed. |
| F-009 | Low | Fixed | A released voice's envelope falls when Drive is 0, so the voice is freed. |
| F-010 | Low | Fixed | `!(velocity > 0)` is a note-off; `std::min(velocity, 1)`. Proposal T-CORE-042. |
| F-011 | Low | Accepted | Host rates outside 22.05..192 kHz are clamped; JUCE offers no veto. R-055. |
| F-012 | Low | Accepted | CPU above 48 kHz is not gated; documented cost. R-056. |
| F-013 | Low | Accepted | `parseState` strictness is intended (D-020: malformed state changes nothing). R-057. |
| F-014 | Low | Deferred | `persist-credentials: false` and hashed pip installs: CI edit, planner to confirm against T-META-004 idioms. R-058. |
| F-015 | Low | Accepted | Windows on ARM is not a target platform. R-059. |

No open Critical or High finding. Residual risks R-053..R-059 are listed in `reviews/REVIEW_RISKS.md` for the planner.
