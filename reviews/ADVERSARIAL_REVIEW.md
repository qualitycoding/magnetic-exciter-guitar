# Adversarial review (S-ADVERSARIAL, protocol 3.8.2)

Reviewer: independent T2 agent, wrote none of the code. Branch `impl-20261205T104110Z-magnetic-exciter-vst-plan` at `aeba64a`
(the build in `build/` is newer than the sources: engine.cpp 12:05:39, libmxg_core.a 12:05:44, mxg_plugin_tests 12:10:09).
Review date 2026-12-10. Nothing in the repository was changed except this file. `tests/` was not touched.
Severity classes are those of `premortem/RISK_REGISTER.md:5`: Critical = deliverable unusable or harms the user or their data;
High = a success criterion fails or major rework; Medium = degraded quality or notable rework; Low = cosmetic or minor.

## 1. Scope and method

What I read first: `plan/PLAN.md` S-ADVERSARIAL, D-017, D-018, D-020, D-021, D-022, A-018, `reviews/CODE_REVIEW.md` (F-001..F-015 and its
disposition), `TEST_PROPOSALS.md`, the whole of `src/core`, `src/plugin`, `tools/render/main.cpp`, and the JUCE 9.0.6 sources for
`reset()`, `processBlockBypassed` and the VST3 wrapper.

Every program is a scratch program under `/tmp/adv` (nothing in the repository, nothing built in `build/`):

| Scratch artefact | What it is |
|---|---|
| `/tmp/adv/core/` | copy of `src/core` patched only to count events: voices cut by the runaway guard (finite and non-finite), `recover()` calls, non-finite decimator output, peak pickup displacement, first-kill time. Used by the fuzzers and matrix. The repository sources, not the copy, were used for every timing, API-probe, verification and repro run. |
| `/tmp/adv/h/fuzz.cpp` | randomised schedule fuzzer over the core: 7 host rates (22.05..192 kHz), the 21 block sizes of the task, prepare block half the later block size in a quarter of the runs, random notes/legato/note-off/CC1/CC123/bend (four bend styles), every parameter at min, max, default or uniform, parameter storms (all 20 every block), rate switches with notes ringing, replaced `operator new` (thread-local counter), every run executed twice and hashed (determinism), a liveness probe at the end (defaults restored, flush, a plain note must sound), and ASan+UBSan+`float-cast-overflow`+`float-divide-by-zero` variant. |
| `/tmp/adv/h/matrix.cpp` | rate x ScaleFactor x instrument x topology x mode x fret matrix with BendRange 12 and a +1/-1/0 bend step sequence per note, release, stuck-note test, allocation counter, view finiteness, determinism by re-run and hash. |
| `/tmp/adv/h/exp1..5.cpp`, `cpu*.cpp`, `leak*.cpp`, `scan_silent.cpp`, `maxdn.cpp`, `denorm.cpp`, `api_probe.cpp`, `verify.cpp`, `rt_float.cpp`, `storm_cost.cpp` | targeted experiments (bend patterns, per-parameter sweeps, legato trills, keyboard-like play, CPU, leaks, silence scan, peak displacement, denormals, API misuse, fix verification, 6.4 M state round trips, burst cost). |
| `/tmp/adv/pj/` | scratch CMake project that compiles the real `PluginProcessor.cpp`/`PluginEditor.cpp` against the JUCE 9.0.6 sources in `build/_deps/juce-src` (read only) with `-fsanitize=address,undefined` (`pj/asan`) and `-fsanitize=thread` (`pj/tsan`). Harnesses: `h/proc_hostile.cpp` (sections state, midi, auto, rates, misc, cc, nanstate) and `h/proc_tsan.cpp` (five threads). |
| `/tmp/adv/repro/` | the minimal reproductions quoted in section 2. |

Volume (this machine: 2 cores, x86-64 Linux, g++ 13.3 and clang-18 present, g++ used; about 1 h 40 min wall clock, about 4 CPU-hours):
690 fuzz runs (each executed twice, 1.5 to 2 s of audio, plus a 3 s liveness probe), 25 more under ASan/UBSan, 768 matrix configurations
(7 104 notes, 240 determinism re-runs), 480 static-extreme configurations, 240 single-parameter sweep cells, 84 223 processor block cases at
every one of the 21 block sizes, 4 480 rate-switch cases, 3 081 hostile state blobs through the real processor, 840 000+ MIDI events in
10 000-event blocks, 60 s + 20 s + 6 s of ThreadSanitizer with five threads.

Limits of the review (stated so the verdict is not over-read): x86-64 only, so the weak-memory ordering of the seqlock (F-004) could be
read but not exercised; the VST3 binary was not loaded in a third-party host (no host available here; JUCE source read instead for the
wrapper behaviour); the Standalone and the editor were not driven; JUCE 9.0.7 (F-007) was not examined.

## 2. Confirmed breaks

Counts: Critical 0, High 0, Medium 4, Low 5. Every row below was reproduced here; the reproduction is quoted after the table.

| ID | Sev | Break | Repro | Observed | Expected | Proposed fix |
|---|---|---|---|---|---|---|
| A-001 | Medium | `AudioProcessor::reset()` is not overridden, so a host reset does not stop ringing strings. JUCE's VST3 wrapper calls `reset()` from `setProcessing(false)` (`juce_audio_plugin_client_VST3.cpp:3593-3598`); the EBow/Sustainer loops sustain indefinitely, so the note keeps sounding when the host resumes. | `repro/jr_reset_bypass.inc` (a001); `/tmp/adv/pj/asan/proc_hostile misc` | RMS 0.034 before `reset()`, 0.035 after; `latestView()` still shows the string sounding. | JUCE doc of `reset()`: "a host may call this to tell the plugin that it should stop any tails or sounds that have been left running." RMS below 1e-4 after the call. | Override `reset()`: `impl_->engine.reset(); impl_->publish();` (the engine already has `reset()`; re-push parameters is not needed). |
| A-002 | Medium | `processBlockBypassed` is not overridden. JUCE's default clears the output and drops the MIDI buffer, so a note-off sent while the host has the plug-in bypassed is lost; after un-bypass the held string rings on (EBow and Sustainer sustain for ever) until the same pitch is struck and released or CC 123 arrives. | `repro/jr_reset_bypass.inc` (a002); `proc_hostile misc` | RMS 0.041 four seconds after un-bypass. | A released key must end its note (D-021 "released by note-off"). RMS below 1e-4. | Override `processBlockBypassed`: apply the MIDI to the engine (or call `engine.allNotesOff()` / `engine.reset()` on entry to bypass) and write silence. |
| A-003 | Medium (borderline High: loses the saved preset) | A non-finite parameter value is written into the saved state as `nan`/`inf`, and `parseState` rejects the whole state, so every other parameter of the preset is lost on reload. NaN reaches the APVTS because `AudioParameter*::setValueNotifyingHost(NaN)` does not clamp it (`jlimit` of NaN is NaN). The engine sanitises NaN (NaN -> default), the state path does not. | `repro/r_state_nan.cpp` (core); `repro/jr_nan_state.inc` via `proc_hostile nanstate` (real processor) | Saved text contains `drive=nan`; a fresh processor loaded with it shows sustain 8.00 (saved 20) and tone 1.00 (saved 0.30). The same appears in `proc_hostile auto`: after the NaN storm six parameters read `nan`. | A-018 / D-020: hostile parameter input is handled; the state must stay loadable. | In `getStateInformation` (and `serialiseState`) pass every value through `sanitiseParam`; optionally clamp NaN in the processor before it reaches the APVTS. |
| A-004 | Medium | The pickup centre is not clamped to the sounding string, although D-017 clamps both exciter coil positions for exactly this reason ("at fret 24 the unclamped driver sits on the fret and the note was exactly silent"). With the default `PickupPosition` 0.16 m and `ScaleFactor` 0.85, every guitar note at fret 22 and above is exactly silent in every topology; at `PickupPosition` 0.25 m (inside the parameter range) guitar frets 17 (scale 1.0) / 15 (scale 0.85) / 19 (scale 1.15) and above are silent, bass frets 19..22 and above. Scale 1.0 at defaults: fret 24 is 20 dB down (peak 0.014 against 0.47 at fret 12). | `repro/r_pickup_silent.cpp`; full scan `/tmp/adv/out/scan_silent.txt` (`h/scan_silent.cpp`, 1 215 notes, EBow and Polyphonic) | See the repro output below. Exact zero (`peak == 0.0`), so not slow bloom. | A MIDI note inside the instrument's range (E2..E6 on the guitar, up to MIDI 88) should not vanish at default settings; D-017 already treats an exactly silent note as a defect. | Clamp the pickup centre like the exciter: `x_p = min(posSm, 0.9 L - aperture/2)`; or document and show the dead zone in the editor. Needs a decision, because a real pickup does sit past the fret. |
| A-005 | Low | Residual of F-002/R-053. When the runaway guard (or a non-finite value) cuts a voice, `killVoice` clears `held`, `active` and `midi`: the key is still held but the string never sounds again, and the engine's own view says `sounding=false`. Reachable only with hostile bend/legato rates (see thresholds below); never with 100 events/s. | `repro/r_kill_held.cpp` | String cut at t=1.63 s; after bending back to 0 and holding the key for 3 s, RMS 0.000000. | A held key keeps its note (D-021), or the string re-blooms. | In `killVoice` keep `held`/`midi`, clear only the string and loop state (the loop re-blooms from the noise floor); slew-limit `bend * BendRange` per control tick as F-002 proposed. |
| A-006 | Low | Instrument switch leaves the old string state in the voice. D-021 releases the strings but keeps their modal state; re-striking the same string index within about 2.5 s continues from the old string's q and qdot mapped onto the new instrument's modes. | `repro/r_instrument_leak.cpp` | Peak of the first 0.3 s: 0.391 after a Guitar6 -> Bass4 switch, 0.0028 for a fresh engine (648 cases, 479 beyond a factor of 3; worst factor 1 855). The same-instrument control (allNotesOff then re-strike) also carries the tail (by design), so the new part is the cross-instrument mapping. No leak after a flush: 70 random instrument/topology switches then a note compare to a fresh engine within 4.2 % in the steady state. | New instrument starts clean, or the plan states that the tail is intended. | On an `Instrument` change reset the voices (`ms.reset()`, `active=false`) instead of only releasing them; planner decision first (it changes D-021). |
| A-007 | Low | The cost of a MIDI burst on the audio thread is unbounded in the number of events: every note-on runs `configureVoice` (15 to 27 microseconds). | `repro/r_noteon_burst.cpp` | 100 note-ons 1.55 ms, 1 000: 15.4 ms, 10 000: 149 ms (Bass5, scale 1.15, pluck, 48 kHz; budget of a 128-sample block 2.67 ms). A host that dumps 170 note-ons into one block (chase on locate) overruns it. | Bounded work per block. | Defer `configureVoice` to the next control tick like bends (one per voice per 32 samples), or drop superseded note-ons at the same sample position. |
| A-008 | Low | `mxg_render` reports success when a small output file cannot be written (the final flush fails after the exit status was computed) and accepts a directory as event file (renders 2 s of silence). Documented exit code 1 is for I/O errors. | `repro/r_render_small_diskfull.sh` | exit 0 for `/dev/full` (a 44-byte WAV) and exit 0 for `mxg_render /tmp o.wav`. | Exit 1 in both cases. | `f.close(); return f ? 0 : 1;`; open the event file with a regular-file check. |
| A-009 | Low | The public engine API accepts out-of-contract values without validation: `setParam(static_cast<ParamId>(20), v)` reads and writes `p[20]` (out of bounds, ASan/UBSan report); `Engine::noteOn(INT_MIN, v)` overflows a signed int in `allocateString` (UBSan); `prepare(NaN, n)` leaves `internalRate()` NaN and the engine silent until the next valid `prepare` (the plug-in is protected only because hosts do not pass NaN). The plug-in itself cannot reach the first two. | `repro/r_setparam_oob.cpp`, `repro/r_noteon_intmin.cpp`, `repro/r_prepare_nan.cpp` | See below. | A-018: extreme values are clamped. | Range-check the id in `setParam`/`sanitiseParam`, clamp `midiNote` to 0..127, treat a non-finite `hostRate` as 48 kHz. |

### Reproductions (text copied from `/tmp/adv/repro/`)

Core programs are built against the repository sources with
`g++ -std=c++20 -O1 -g -fsanitize=address,undefined -I/home/claude/magnetic-exciter-guitar/src/core/include repro/<file>.cpp /home/claude/magnetic-exciter-guitar/src/core/src/*.cpp -o out/<file>`
and run as `./out/<file>`.

**A-001 and A-002** (`repro/jr_reset_bypass.inc`; run `/tmp/adv/pj/asan/proc_hostile misc`, which compiles the real processor with ASan/UBSan):

```cpp
static void a001_reset() {
    Host h; juce::MidiBuffer m; addRaw(m, {0x90, 45, 110}, 0); h.run(512, m);
    for (int i = 0; i < 200; ++i) h.run(512);                 // note held, ringing
    double before = h.rmsOf(20, 512);
    h.p.reset();                                               // what JUCE's VST3 wrapper calls from setProcessing(false)
    double after = h.rmsOf(20, 512);                           // observed 0.034 -> 0.035: nothing was reset
}
static void a002_bypass() {
    Host h; juce::MidiBuffer m; addRaw(m, {0x90, 45, 110}, 0); h.run(512, m);
    for (int i = 0; i < 100; ++i) h.run(512);
    juce::MidiBuffer off; addRaw(off, {0x80, 45, 0}, 0);       // key released while the host has the plug-in bypassed
    juce::AudioBuffer<float> sub(h.big.getArrayOfWritePointers(), 2, 0, 512);
    h.p.processBlockBypassed(sub, off);                        // JUCE default: clears channels, ignores MIDI
    for (int i = 0; i < 400; ++i) h.run(512);                  // un-bypassed again, 4 s later
    double r = h.rmsOf(20, 512);                               // observed 0.041: the note rings on, nobody will ever release it
}
```
Output: `reset(): rms before 0.03396 after 0.03516` / `after note-off during bypass, 4 s later rms 0.04095`.

**A-003, core half** (`repro/r_state_nan.cpp`):

```cpp
mxg::ParamValues v = mxg::defaultParams();
v[(size_t)mxg::ParamId::Sustain] = 20.f; v[(size_t)mxg::ParamId::Tone] = 0.3f;
v[(size_t)mxg::ParamId::Drive] = std::nanf("");
std::string s = mxg::serialiseState(v);          // contains "drive=nan"
auto p = mxg::parseState(s);                      // std::nullopt: the whole state is rejected
v[(size_t)mxg::ParamId::Drive] = 0.4f; v[(size_t)mxg::ParamId::Volume] = INFINITY;
p = mxg::parseState(mxg::serialiseState(v));      // std::nullopt again ("volume=inf")
```
Output: `parseState accepted: 0` and `with +inf Volume: accepted 0`.

**A-003, processor half** (`repro/jr_nan_state.inc`, run `proc_hostile nanstate`):

```cpp
MagneticExciterProcessor a, b;
set(a,"sustain",20.f); set(a,"tone",0.3f);                                   // the user's real preset
a.parameters().getParameter("drive")->setValueNotifyingHost(std::nanf(""));   // one NaN from the host
juce::MemoryBlock blob; a.getStateInformation(blob);                          // text contains "drive=nan"
b.setStateInformation(blob.getData(), (int)blob.getSize());                   // silently rejected
// after reload: sustain=8.00 (saved 20), tone=1.00 (saved 0.30)
```

**A-004** (`repro/r_pickup_silent.cpp`):

```cpp
for (float scale : {1.0f, 0.85f}) for (int fret : {12, 21, 22, 24}) {
    mxg::Engine e; e.prepare(48000, 128);
    e.setParam(mxg::ParamId::Topology, 2.f);            // Polyphonic: no bloom wait
    e.setParam(mxg::ParamId::ScaleFactor, scale);
    e.noteOnString(5, fret, 1.f);                       // high E string
    // peak over the last 0.5 s of 2 s
}
```
Output: scale 1.00: fret 12 0.474, 21 0.202, 22 0.124, 24 0.014; scale 0.85: fret 12 0.534, 21 0.034, 22 **0.000000**, 24 **0.000000**.
Scan summary (`out/scan_silent.txt`): guitar, default PickupPosition 0.16 m, ScaleFactor 0.85, frets 22..24 on all six strings (18 notes) silent in EBow and Polyphonic; PickupPosition 0.25 m: 36 to 48 silent notes per guitar configuration, 4 to 24 per bass configuration.

**A-005** (`repro/r_kill_held.cpp`): `BendRange` 12, `noteOnString(4,12,1)`, then `pitchBend(sin(2 pi 50 t))` every 128 samples for 8 s, then `pitchBend(0)` and 3 more seconds with the key still held. Output: `string cut at t=1.63 s (key still held, view().strings[4].sounding=0)` and `rms = 0.000000`.
Thresholds measured with `h/exp1.cpp` (EBow default, one held note, BendRange 12): full-range square bend with half-period 0.5 s: no cut (level pumped from 0.09 to 4.6 gaps, output at full scale); 0.1 s: cut after 4 s; 0.0125 s: cut after 0.36 s; 5 Hz and 1 Hz sines and spring-return flicks of 10 and 30 ms: no cut; 50 Hz sine: cut after 1.4 s (EBow) and 3.8 s (Polyphonic). Legato between fret 0 and fret 24 at 20 changes per second cuts the string in all 12 instrument x topology combinations; at 10 per second, and for 5/7, 0/2, 0/5, 7/19 at 33 per second, no cut. Keyboard-like play (5, 10 and 20 notes per second, overlapping, more than six sounding so strings are stolen): 0 cuts in 36 runs of 20 s. Fuzz with random parameters at min/max: 100 events/s + 100 parameter updates/s: 0 cuts in 60 runs; 400 + 400: 1 run in 160 (seed 20104, rate 22.05 kHz, random +-1 bend flips, one non-finite voice); 1 000 + 1 000: 1 in 30. At unlimited event rates (blocks of 1 to 5 samples, an event every block) about 40 % of the runs cut voices. `/tmp/adv/out/fuzz6 20104 1 2.0 0 8 400 400` reproduces the 400/s case.

**A-006** (`repro/r_instrument_leak.cpp`): Guitar6 string 0 fret 7 rung for 2 s, `setParam(Instrument, 1)`, `noteOnString(0, 7, 1)`, peak of the next 0.3 s: 0.3912; fresh Bass4 engine: 0.0028.

**A-007** (`repro/r_noteon_burst.cpp`): output `100 note-ons in one block: 1.55 ms`, `1000: 15.36 ms`, `10000: 148.78 ms`.

**A-008** (`repro/r_render_small_diskfull.sh`): `mxg_render e0.txt /dev/full` (`0 end`): exit 0; `mxg_render /tmp o.wav`: exit 0.

**A-009**: `mxg::Engine e; e.prepare(48000,128); e.setParam(static_cast<mxg::ParamId>(20), 1.f);` gives `runtime error: load of address ... with insufficient space for an object of type 'const float'`; `e.noteOn(INT_MIN, 0.5f)` gives `alloc.cpp:17:51: runtime error: signed integer overflow: -2147483648 - 40 cannot be represented in type 'int'`; `e.prepare(std::nan(""),128); e.noteOnString(3,5,1.f);` gives `internalRate=nan energy=0`.

### Frozen-test drafts for the Medium breaks (planner to adopt through the amendment machinery)

Existing ids: T-CORE-001..055, T-PLUG-001..006 and 010, proposals T-CORE-041/042 and T-PLUG-007 in `TEST_PROPOSALS.md`; the ids below avoid them.

**T-PLUG-008 `reset()` silences ringing strings (A-001).** Input: processor prepared at 48 kHz / 512, Topology Polyphonic (sounds at once), `noteOn(1, 45, 1.0)`, 100 blocks, `reset()`, one block. Expected (source: JUCE `AudioProcessor::reset()` documentation, quoted above, and the VST3 wrapper's `setProcessing(false)` call): magnitude of the block after `reset()` below 1e-4 (-80 dB; D-021 frees voices at -120 dB, so any real reset passes), and no string `sounding` in `latestView()`. Red today: 0.035.
```cpp
TEST_CASE("T-PLUG-008 reset() stops ringing strings", "[plugin][audio][robustness]") {
    JuceScope js;
    MagneticExciterProcessor p;
    p.setPlayConfigDetails(0, 2, 48000.0, 512);
    p.prepareToPlay(48000.0, 512);
    p.parameters().getParameter("topology")->setValueNotifyingHost(2.0f / 3.0f);  // Polyphonic
    juce::AudioBuffer<float> buf(2, 512);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 45, 1.0f), 0);
    for (int b = 0; b < 100; ++b) { buf.clear(); p.processBlock(buf, midi); midi.clear(); }
    REQUIRE(buf.getMagnitude(0, 0, 512) > 1e-3f);          // precondition: it is ringing
    p.reset();
    buf.clear(); p.processBlock(buf, midi);
    CHECK(buf.getMagnitude(0, 0, 512) < 1e-4f);
    for (const auto& s : p.latestView().strings) CHECK_FALSE(s.sounding);
}
```

**T-PLUG-009 a note-off sent while bypassed is not lost (A-002).** Input: as above, then `processBlockBypassed(buf, midiWithNoteOff(1, 45))` for one block, then 400 ordinary blocks with no MIDI. Expected (source: D-021 "a string is released by note-off"; JUCE calls `processBlockBypassed` from the VST3 wrapper when the host bypass parameter is on, `juce_audio_plugin_client_VST3.cpp:3847-3850`): magnitude of the last block below 1e-4. Red today: 0.04.
```cpp
TEST_CASE("T-PLUG-009 note-off during bypass is not lost", "[plugin][audio][robustness]") {
    JuceScope js;
    MagneticExciterProcessor p;
    p.setPlayConfigDetails(0, 2, 48000.0, 512);
    p.prepareToPlay(48000.0, 512);
    p.parameters().getParameter("topology")->setValueNotifyingHost(2.0f / 3.0f);
    juce::AudioBuffer<float> buf(2, 512);
    juce::MidiBuffer on, off, none;
    on.addEvent(juce::MidiMessage::noteOn(1, 45, 1.0f), 0);
    off.addEvent(juce::MidiMessage::noteOff(1, 45), 0);
    for (int b = 0; b < 100; ++b) { buf.clear(); p.processBlock(buf, b == 0 ? on : none); }
    p.processBlockBypassed(buf, off);
    for (int b = 0; b < 400; ++b) { buf.clear(); p.processBlock(buf, none); }
    CHECK(buf.getMagnitude(0, 0, 512) < 1e-4f);
}
```

**T-CORE-043 and T-PLUG-011 a non-finite parameter never reaches the saved state (A-003).**
T-CORE-043: `ParamValues v = defaultParams(); v[Sustain] = 20; v[Drive] = NaN; v[Volume] = +inf;` then `text = serialiseState(v)`. Expected (source: D-020 "parseState rejects a non-finite value" together with A-018 "hostile parameter values are handled"): `text` contains neither `nan` nor `inf`, `parseState(text)` has a value, `Sustain` is 20 and Drive and Volume are finite and inside their ranges. T-PLUG-011: the processor version of `repro/jr_nan_state.inc`: set sustain 20 and tone 0.3, `setValueNotifyingHost(NaN)` on `drive`, `getStateInformation`, load into a second processor; expected sustain 20 and tone 0.3 within 1e-4 and the saved text free of `nan`/`inf`. Red today: sustain 8.00, tone 1.00.
```cpp
TEST_CASE("T-CORE-043 serialiseState never writes a non-finite value", "[core][state][robustness]") {
    ParamValues v = defaultParams();
    v[(size_t)ParamId::Sustain] = 20.f;
    v[(size_t)ParamId::Drive] = std::numeric_limits<float>::quiet_NaN();
    v[(size_t)ParamId::Volume] = std::numeric_limits<float>::infinity();
    const std::string text = serialiseState(v);
    CHECK(text.find("nan") == std::string::npos);
    CHECK(text.find("inf") == std::string::npos);
    const auto p = parseState(text);
    REQUIRE(p.has_value());
    CHECK((*p)[(size_t)ParamId::Sustain] == 20.f);
    for (const auto& s : parameterTable()) {
        const float x = (*p)[(size_t)s.id];
        CHECK(std::isfinite(x)); CHECK(x >= s.min); CHECK(x <= s.max);
    }
}
```

**T-CORE-044 no instrument note is exactly silent at default settings (A-004).** Input: Guitar6, Polyphonic, `ScaleFactor` 0.85, default `PickupPosition`, `noteOnString(5, 24, 1)` (MIDI 88) and `noteOnString(5, 22, 1)`; 2 s. Expected (source: D-017's own rule that an exactly silent note on a short string is a defect, pre-mortem R-004; the planner may instead amend D-017 to state that the pickup dead zone is intended and change this test to the documented behaviour): peak over the last 0.5 s above 1e-4. Red today: exactly 0.
```cpp
TEST_CASE("T-CORE-044 the top frets are not exactly silent at default settings", "[core][robustness]") {
    for (int fret : {22, 24}) {
        Engine e; e.prepare(48000.0, 128);
        e.setParam(ParamId::Topology, 2.f);
        e.setParam(ParamId::ScaleFactor, 0.85f);
        e.noteOnString(5, fret, 1.f);
        std::vector<float> b(128); float peak = 0.f;
        for (int k = 0; k < 750; ++k) { e.process(b.data(), 128); if (k >= 562) for (float x : b) peak = std::max(peak, std::fabs(x)); }
        INFO("fret " << fret); CHECK(peak > 1e-4f);
    }
}
```

Low breaks: proposed residual risks R-060 (A-005), R-061 (A-006), R-062 (A-007), R-063 (A-008), R-064 (A-009). A-005 and A-006 each need a planner decision before a frozen test exists (A-005: re-bloom or accept the cut; A-006: reset or keep tails on an Instrument change). A-008 fits T-META-006 (`mxg_render` limits): add the two exit-code cases. A-009 fits a T-CORE-0xx with `setParam(static_cast<ParamId>(Count), 1.f)`, `noteOn(INT_MIN, .5f)` and `prepare(NaN, 128)` under the `sanitizers` job.

## 3. Attack classes tried with no break found

| Attack class | What was run | Cases | Result |
|---|---|---|---|
| 1. Hostile state blobs, `parseState` and the real `setStateInformation` (ASan+UBSan) | empty, header only, CRLF, no final newline, duplicate keys, NUL mid/end, nan/NaN/inf/infinity, hex, exponents (also 5 and 6 digit, 1e99999, 1e-99999), float max and max+, denormals, comma/thousands separators, spaces, tabs, plus/minus/dot variants, 60 000-digit mantissa/integer/zeros, 60 000-byte key and line, exactly 64 KiB and 64 KiB + 1, BOM, UTF-16, JSON, XML, choice values fractional/negative/1e30, every key at -1e30/+1e30, min/max; 3 000 random mutations of a valid state (byte replace, insert, delete, truncate); 100 MB of `drive=0.5`; INT_MIN/-1/0 sizes and null data. Each blob checked: no crash, accepted state finite and in range, rejected state changes nothing, next block finite. Also 6.4 million float values serialised and parsed back bit-exactly. | 3 081 blobs + 6.4 M round trips + 200 x 70 KB timing runs | no break found on the load path (the save path is A-003). 100 MB blob rejected in under 1 ms; worst 64 KiB valid parse 0.35 ms. |
| 2. Automation storms, block sizes 1..4096 | processor: block sizes 1,2,3,5,31,32,33,63,64,65,127,128,129,255,256,511,512,1000,1024,2048,4096 at 22.05, 48, 96 and 192 kHz, every parameter randomised every block (min, max, default, uniform; NaN 1 in 500) with notes and bends, prepared at the same size; all-min and all-max with six notes at every size; core: single-parameter min/max, 5 Hz sine and random sweeps of all 20 parameters x 4 topologies; fuzz storms of all 20 parameters per block. | 84 223 block cases + 42 extreme runs + 240 sweep cells + about 250 storm fuzz runs | no non-finite output, no sample above 1.0, no allocation, no sanitizer report; only break: NaN parameters (A-003). Single-parameter sweeps never cut a voice. |
| 3. Sample-rate switches | processor: 40 instances x 14 switches among 22.05, 44.1, 48, 88.2, 96, 176.4, 192 kHz with notes ringing, prepare block 1..128 then process blocks of 1..8192 samples, a fresh-instance comparison after each series; hostile rates 0, -48000, NaN, inf, 1e9, 8000, 384000, 1. Core: `prepare` inside the fuzz every ~2 000 blocks. | 4 480 cases + 8 hostile rates + about 350 fuzz switches | no break found in the processor (sound as a fresh instance after every series). Rates above 192 kHz and below 22.05 kHz are clamped (F-011, accepted); NaN rate is A-009. |
| 4. MIDI floods through the real `processBlock` | 10 000 events per block, 7 block sizes x 6 rounds x 2 variants (with and without panic messages): note on/off with all velocities, pitch wheel, CC 1, 80, 120, 123, random CCs, 1-byte, 2-byte, 4-byte, data bytes with high bit, no status, 40-byte and 200-byte SysEx, 0xF8/0xFE realtime, random 1..200-byte blobs; positions 0, numSamples-1, numSamples, numSamples+100, -50, INT_MAX; 10 000 note-ons in one block at 44.1, 96 and 192 kHz; SysEx 300 bytes with a thread-local allocation counter; CC 120/121/123/124. | 840 000+ events | no break found: output finite and at most 1.0, 0 allocations (also with a backtrace hook), engine alive after the flood. Cost: A-007. |
| 5. Reentrancy and concurrency, ThreadSanitizer | five threads for 60 s (plus 20 s and 6 s): audio (`processBlock`, random block sizes 1..4096, notes, bends, CC), `setStateInformation` with random valid states and `drive=nan` junk, APVTS parameter sweeps from a second thread, `getStateInformation` + parse, `latestView()` in a tight loop. A deliberate-race control confirmed TSan was working (`setarch -R`, vm.mmap_rnd_bits 28). | 869 audio blocks, 115 467 `setStateInformation`, 137 099 parameter sweeps, 144 963 `getStateInformation`, 32.7 M `latestView()` reads | no data race report, no torn or out-of-range view (fret 0..24, level finite, excited string -1..5), no non-finite output. TSan does not model `atomic_thread_fence`, so this does not test the ordering part of F-004 (see section 4). |
| 6a. Extreme bends and scale factors, every topology x mode x instrument x fret | matrix at BendRange 12 with +1 / -1 / 0 step bends per note: 48 kHz, ScaleFactor 0.85/1.0/1.15, frets 0..24 on rotating strings (144 configs, 3 600 notes); 22.05, 44.1, 88.2, 96, 176.4, 192 kHz at 0.85/1.15, frets 0,3,12,24 (576 configs, 2 304 notes); 48 kHz no bend (48 configs, 1 200 notes). Checks: NaN/inf, > 1.0, allocation, view finite, stuck note 1.6 s after release (peak > 1e-6), guard cuts, silence. | 768 configs, 7 104 notes | no non-finite, no sample above 1.0, no allocation, no stuck note, no guard cut for single steps. Silence only for A-004 and for EBow Raw Harmonic, which D-013 documents as "no regime guarantee, tested for boundedness only" (RMS below 1e-4 on some strings; zero at string 3 fret 0 even after 12 s). |
| 6b. Determinism | each of 240 matrix cells re-run and hashed; every fuzz run executed twice and hashed | 240 + 690 | no break found: bit-identical. |
| 6c. Allocation after `prepare` | replaced `operator new` (thread-local) around every `process`/`setParam`/`noteOn`/`pitchBend`/`modWheel`/`allNotesOff`/`view` call; hostile prepare arguments (rate and block 11 x 5 values) | 690 fuzz runs, 7 104 matrix notes, 55 prepare combinations | no break found: 0 allocations. (A first processor run showed one allocation per rate switch; the backtrace shows it came from a JUCE background thread started by the message-manager initialiser, not from `processBlock`; the counter was made thread-local and the section re-run clean.) |
| 6d. CPU, denormals | `cpu*.cpp` quiet-machine runs: 192 kHz Bass5 Polyphonic scale 1.15 bent -12 st, bend event every block, blocks 128 down to 1; denormal check of 14 s release tails (4 configurations) | 25 configs | mean realtime fraction at most 0.80 (192 kHz, 1-sample blocks); never above 1.0 for a sustained load. p99 block time exceeds the budget at 32 samples and below at 192 kHz (1.4 x at 32, 9 x at 1) and at 1-sample blocks at 48 kHz (1.4 x): this is F-012, already accepted (R-056). No denormal slowdown (release tail cost falls from 160 ms/s to 3 ms/s smoothly). |
| 6e. Static parameter extremes | Sustain 30, Brightness 10, Drive 0.6 and 1, velocity 1, pluck 1, all strings held 8 s, 3 instruments x 4 topologies x 4 modes x 5 frets | 480 configs | maximum pickup displacement 1.32 gaps against the guard at 20 gaps: no spurious cut. |
| 6f. State leaks between instrument/topology/mode switches | engine played in configuration A (with bends), switched, flushed 8 s, then compared with a fresh engine in configuration B (steady-state windows) | 70 random pairs (instrument or topology always different) | no break found, worst deviation 4.2 %. (Differences in the first second come from the noise generator position, not state.) The immediate re-strike case is A-006. |
| 7a. Public API misuse (ASan+UBSan+float-cast-overflow) | NaN, inf, -inf, 1e30, -1, 0, 1e-40 for every float argument of every entry point; INT_MIN..INT_MAX for notes, strings, frets; `process` with null, 0, -5, 1M samples; `view()` before `prepare`; hostile `prepare` arguments | about 400 calls | only A-009. |
| 7b. `mxg_render` | hostile files: 1e12 and 1e300 end times, `on 1e30`, `param drive 1e300`, 601 s, 600 s (115 MB), string 1e6 1e6, `on -1e6`, NaN, hex, extra argument, `end` before events | 13 files | no break found beyond A-008; exit codes 2 as documented. |
| 7c. Output range | peak over all fuzz, matrix and processor runs | millions of samples | maximum 1.000, never above. |

## 4. Verification of the earlier fixes (from `reviews/CODE_REVIEW.md`)

| Fix | Result | Evidence |
|---|---|---|
| F-001 recovery (`killVoice`, `recover()`) | Holds. I could not defeat it. | The review's reproduction (BendRange 12, +1/-1/0 per block, string 4 fret 12, new note afterwards) for the four topologies at blocks 32, 64, 128, 256: output and `view().level` finite, the new note sounds (RMS 0.054 to 0.060, 16/16). Instrument switch plus bend step variant: the engine plays again. 240 hostile fuzz runs (about 70 of them with voices cut, 29 with non-finite voices): the output guard never fired (`recover` 0), no non-finite output sample, every liveness probe sounded (minimum RMS 0.06). Under ASan+UBSan+float-cast-overflow 25 hostile runs: no report. Residual weakness is A-005 (the cut voice stays silent while the key is held) and that a Sustainer loop shares one NaN across held strings (not reproduced as a total loss: the loop is cleared). |
| F-004 seqlock writer | Holds by reading; not exercisable on x86. | Writer: relaxed odd increment, release fence, relaxed data stores, release even increment, which is the Boehm form; reader: acquire load, relaxed data loads, acquire fence, relaxed re-load. 32.7 M concurrent reads under TSan with no torn or out-of-range view. TSan does not model fences, so the ordering itself would need an arm64 run. |
| F-005 long MIDI messages | Holds. | 0 allocations in `processBlock` for 300-byte and 40-byte SysEx, 200-byte random blobs, 4-byte and 1-byte messages, and in the 10 000-event floods (ASan build, thread-local counter and a backtrace hook on the global one); no read of undefined bytes (1-byte `0x90` ignored, nothing past `numBytes`). |
| F-006 `mxg_render` limits | Holds for the three files and 10 more (exit 2, no output written); two new Low items in A-008. | section 3, class 7b. |
| F-008 CC 120 | Holds. | CC 120 and CC 123 release the held string; CC 121 and 124 do nothing (`proc_hostile cc`). |
| F-009 Drive 0 stuck voice | Holds. | Drive -> 0 during held Bass5 notes, release, 6 s: CPU 0.89 to 1.31 x idle in all four topologies; notes started at Drive 0 with pluck then released: back to idle. Sound resumes when Drive is raised again. Note the voice needs about 3 s after release to be freed (level smoother 0.1 s, -120 dB threshold). |
| F-010 non-finite velocity | Holds. | NaN, +inf, -1 and 1e30 velocities through `noteOn` and `noteOnString`: engine plays a later valid note normally. |

## 5. Verdict

No Critical and no High break is open. The step's Done-when condition ("the report exists; no open Critical/High break") is met.
There are four Medium breaks (A-001 reset, A-002 bypass, A-003 NaN in saved state, A-004 pickup beyond the sounding string) and five Low
ones; every Medium has a frozen-test draft above. A-003 is the one I would not let ship: it needs a non-finite value from the host, which is
rare, but its effect is the silent loss of a user's whole saved preset, so I rate it borderline High; the planner may reclassify it.
The engine itself behaves well under hostile input: finite and bounded output, no allocation, deterministic, no sanitizer or
ThreadSanitizer report, and every fix of the previous review held. The weak points are the plug-in glue around the engine (host
callbacks that JUCE leaves to the plug-in), one input path to the saved state, and one physical edge (the pickup dead zone).

Counts: Critical 0, High 0, Medium 4, Low 5.

## Disposition (implementer, 2026-12-10)

Fixes are in the commit that follows `aeba64a` on `impl-20261205T104110Z-magnetic-exciter-vst-plan`. After them: core 4 842 043 assertions, rt 13, plug-in 436 825 all pass; the reviewer's own ASan/UBSan processor harness (`proc_hostile misc`, `proc_hostile nanstate`), rebuilt against the fixed sources, gives `reset(): rms before 0.03396 after 0.00000`, `rms 0.00000` four seconds after a note-off sent during bypass, `TOTAL BREAKS 0`, and a saved state without `nan` that reloads with sustain 20 and tone 0.30.

| ID | Sev | Status | Disposition |
|---|---|---|---|
| A-001 | Medium | Fixed | `MagneticExciterProcessor::reset()` calls `engine.reset()` and publishes. Test T-PLUG-008 proposed above (planner amendment). |
| A-002 | Medium | Fixed | `processBlockBypassed` runs `processBlock` (the engine follows the MIDI) and clears the output. T-PLUG-009 proposed. |
| A-003 | Medium | Fixed | `getStateInformation` passes every value through `sanitiseParam`. T-CORE-043 and T-PLUG-011 proposed. |
| A-004 | Medium | Open, planner decision | Whether a pickup beyond the sounding string is a dead zone by design or must be clamped like the exciter (D-017) is a design decision with calibration impact (the make-up gains are measured at the unclamped positions). R-065. The default `PickupPosition` 0.16 m silences guitar frets 22..24 at `ScaleFactor` 0.85. |
| A-005 | Low | Accepted | R-060. |
| A-006 | Low | Accepted | R-061. |
| A-007 | Low | Accepted | R-062. |
| A-008 | Low | Accepted | R-063. |
| A-009 | Low | Part fixed | `Engine::setParam` ignores an id at or above `Count`; `noteOn(INT_MIN)` and `prepare(NaN)` remain (the plug-in cannot produce them). R-064. |

No open Critical or High break. A-004 stays open as a Medium until the planner decides.
