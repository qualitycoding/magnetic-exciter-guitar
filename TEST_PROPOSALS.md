# Test proposals (HANDOFF amendment machinery, item 1)

**Adopted 2027-01-01 by amendment D-050 (pull request #11 on `main`):** T-CORE-041..047, T-PLUG-007..009, T-PLUG-011, T-META-006 and T-META-007 now exist as frozen tests (`tests/core/test_amendments.cpp`, `tests/plugin/test_plugin_amendments.cpp`, `tests/meta/`). The numbers and method differ from the drafts below where the measurements said so; the tests state their own derivations. T-PLUG-010 remains the pluginval step.

Raised by S-REVIEW (`reviews/CODE_REVIEW.md`). The implementer does not edit `tests/`; the planner writes the tests, appends
their manifest lines, records a D-### and shows each red against the commit named below.
Red baseline: `96056b5` (before the S-REVIEW fixes). Green: the commit that follows it on this branch.

## (S-ADVERSARIAL adds T-PLUG-008, T-PLUG-009, T-CORE-043, T-PLUG-011 and T-CORE-044 with drafts in `reviews/ADVERSARIAL_REVIEW.md`.)

## T-CORE-041 Engine recovers after a bend storm and never keeps non-finite state (enforces F-001, F-002, F-003)

- Input: `Engine e; e.prepare(48000, 128)`; `BendRange` 12, `Drive` 0.6 (default), `noteOnString(4, 12, 1.f)`.
  For 1200 blocks of 128 samples: `pitchBend` cycling +1, -1, 0 once per block, then `process`.
  Afterwards `pitchBend(0)`, `BendRange` 2, `allNotesOff()`, process 0.5 s, then `noteOnString(3, 0, 0.8f)` and process 1.0 s.
- Expected (source: D-019 "never let a numerical failure reach the host"; the review's reproduction):
  1. after every block `e.view()` has finite `level` for every string and `std::isfinite` of every output sample;
  2. the RMS of the last 0.5 s of the final second is above 1e-3 (the engine plays again). On `96056b5` it is exactly 0.
- Draft:
  ```cpp
  TEST_CASE("T-CORE-041 engine recovers after a bend storm", "[core][robustness]") {
      mxg::Engine e; e.prepare(48000.0, 128);
      e.setParam(ParamId::BendRange, 12.f);
      e.noteOnString(4, 12, 1.f);
      std::vector<float> buf(128);
      const float seq[3] = {1.f, -1.f, 0.f};
      for (int b = 0; b < 1200; ++b) {
          e.pitchBend(seq[b % 3]);
          e.process(buf.data(), 128);
          for (float x : buf) REQUIRE(std::isfinite(x));
          for (const auto& s : e.view().strings) REQUIRE(std::isfinite(s.level));
      }
      e.pitchBend(0.f); e.setParam(ParamId::BendRange, 2.f); e.allNotesOff();
      for (int b = 0; b < 188; ++b) e.process(buf.data(), 128);
      e.noteOnString(3, 0, 0.8f);
      double acc = 0; int n = 0;
      for (int b = 0; b < 375; ++b) { e.process(buf.data(), 128); if (b >= 187) for (float x : buf) { acc += x * x; ++n; } }
      REQUIRE(std::sqrt(acc / n) > 1e-3);
  }
  ```
  (`view().strings` is the field named in `mxg/engine.h`; adapt to its exact shape.)

## T-CORE-042 A NaN or negative velocity never reaches the voice (F-010)

- Input: `e.noteOn(60, NAN)` then `e.noteOnString(2, 5, NAN)`, then a valid `noteOn(64, 0.8f)`, process 0.5 s.
- Expected: finite output and an RMS above 1e-3 after the valid note (the NaN notes are treated as note-off).

## T-PLUG-007 MIDI robustness of the processor (F-005, F-008)

- Input: a `juce::MidiBuffer` with (a) a 40-byte SysEx, (b) a 1-byte `0x90`, (c) CC 120 after a held note, (d) CC 123.
- Expected: no allocation inside `processBlock` for (a) and (b) (count with a replaced `operator new`, as T-RT-001 does);
  after (c) the held string is released (`view()` shows no held string); (b) and (a) change nothing.

## T-META-006 `mxg_render` limits (F-006)

- Input: three event files, `1e12 end`, `0 on 1e30 1`, `0 param drive 1e300`.
- Expected: exit code 2 and no output file written, for each.

## T-CORE-045 Engine behaviours that no frozen test observes (S-MUTATE, `reviews/mutation-survivors.txt`, engine.cpp 37 % killed)

- Basis: 190 of the 302 `engine.cpp` mutants survive. They sit in the paths named in `reviews/CODE_REVIEW.md` section 3 (items 1 to 9).
- Proposed cases, one TEST_CASE each, every expectation taken from D-019 to D-022 and the parameter table:
  1. Voice stealing and legato: seven `noteOn` calls on Guitar6 steal the oldest string; a re-fret of a sounding string keeps its amplitude (D-022).
  2. Instrument or Topology change while strings ring releases them at once (D-021), and the next note carries no old modal state (A-006).
  3. Each continuous parameter without a behavioural test changes the output in the documented direction: `ScaleFactor` keeps pitch, `PickupType` changes the spectrum, `PickupPosition` moves the level, `Tone`, `Sustain`, `Brightness`, `Volume`, `OutputGain` (dB), `DriverBandwidth`.
  4. `view()` for Sustainer, Polyphonic and Lorentz after a steal and after note-off.
- The planner decides the numbers; the survivor list gives the lines each case must kill.

## T-META-007: publication check for listening references (plan D-043 (4))

Move `scripts/check_reference_publish_test.py` (written by the implementer, 11 checks, standard library only) into `tests/meta/check_reference_publish_test.py` and add it to the freeze manifest. It builds a scratch repository with one private and one CC0 reference and requires `scripts/check_reference_publish.py` to refuse an exact, a trimmed and a one-sample-shifted copy of the private file, a pair absent from the manifest, a pair derived from a private reference, a stray untracked file and a link record without the flag, and to accept the demos, a CC0 file and a manifest-listed pair, in bundle mode and in `--tree` mode. Wire it into the `meta` job in `ci.yml` when it moves.

## T-CORE-046: velocity sets the settled level (G-LISTEN round 1 `iterate`, owner: "louder with velocity")

Engine: the exciter amplifier's rail is `4.5 V x velocity` (velocity clamped to 1/127..1, smoothed with the same 20 ms one-pole as the loop gain); the loop gain is unchanged. Proposed test (default parameters, EBow, Guitar6, string 2 fret 0, tail RMS of the last 0.5 s after 6 s, relative to velocity 1): velocity 0.5 gives -6 dB +/- 1.5 dB, 0.25 gives -12 dB +/- 2 dB, 0.1 gives -20 dB +/- 3 dB (measured on the implementation: -5.4, -9.7 and -15.7 dB at 0.5, 0.3 and 0.15 for MIDI note 59), and each is higher than the next lower velocity. T-CORE-039 is unchanged because it plays at velocity 1. The oracle has no velocity input, so no oracle change is needed for this test; the design note R-028 and the question 7 text in `plan/GATES.md` ("velocity ... mainly changes how fast a note swells, not its final level") are now out of date.

## T-CORE-047: Harmonic mode output filter (G-LISTEN round 1, "not as pure a sound as I expected", answer "closer to a sine")

Engine: in Harmonic mode only, a second-order band-pass (Q = 1, 0 dB at its centre) centred on the target partial filters the saturator output before the drive coil. Measured on demo 05 notes 52, 57, 59 and 64 (tail of each note, relative to the target partial): the strongest other partial rose from -24 dB (note 64, 6th partial) to -31 dB; note 52's 4th partial went from -36 to -33 dB (the force's square law makes the 4th partial; a filter on the current cannot remove it). Proposed test: for those four notes at velocity 0.8 every other partial up to the 8th is at least 28 dB below the target partial. A Q of 2 gave more (-33 dB for the 6th partial) but made T-CORE-030 fail for string 5 fret 24 on Polyphonic and Lorentz (expected partial 3, got 2), so it was not used. The oracle (`tools/oracle/mxg_ref.py`) has no output filter; the planner should decide whether to add it to the oracle so that the golden regime matrix covers the filter (all current golden and regime tests pass without it).
