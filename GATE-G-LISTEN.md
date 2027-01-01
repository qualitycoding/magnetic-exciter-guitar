# GATE G-LISTEN (round 1 of 3)
- Status: ANSWERED (iterate; round 2 is `GATE-G-LISTEN-r2.md`)
- Opened: 2026-12-29T01:45Z, commit recorded in the next commit of this branch, step S-LISTEN action 2, implementation branch `impl-20261205T104110Z-magnetic-exciter-vst-plan`
- Blocks: S-INTEGRATE
- Continues meanwhile: none (S-RETRO and S-KNOW come after this gate)
## Evidence
- Bundle (round 1): evidence commit `00fa2124737b670e2c7bee21dc9b53a6f7fb1807` on branch `evidence/G-LISTEN`
  - zip of everything: https://github.com/qualitycoding/magnetic-exciter-guitar/archive/00fa2124737b670e2c7bee21dc9b53a6f7fb1807.zip
  - the repository is public, so the raw links need no login. Demos: `https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/00fa2124737b670e2c7bee21dc9b53a6f7fb1807/<name>.wav`, for example https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/00fa2124737b670e2c7bee21dc9b53a6f7fb1807/01-melody-ebow.wav
  - pairs: https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/00fa2124737b670e2c7bee21dc9b53a6f7fb1807/pairs/pair-01/A.wav, https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/00fa2124737b670e2c7bee21dc9b53a6f7fb1807/pairs/pair-01/B.wav, and the same for `pair-02` and `pair-03`
  - `SHA256SUMS` and `README.md` are in the bundle. The CC0 references and the pairs are removed again from the pull request to `main` (D-040).
- Frozen-test results of the commit that produced the bundle (d39c4a4): CI run 52422752262, every job green: build-test on Linux x64 and arm64, macOS x64 and arm64, Windows x64, sanitizers, golden, meta, perf, alpine, oldest-toolchain, listening-evidence. (The first arm64 macOS attempt was cancelled because GitHub had no runner for it; the re-run is green. An earlier run failed on Windows because the runner image lost `unzip`; fixed in d39c4a4, `DEVIATIONS.md`.)
- Editor screenshot: `docs/editor.png` in the repository.
- Answer key: `listening/key-r1.b64` on the implementation branch, sha256 `76558887f6ca7f6d76100a6d148ea89525dc3e18a23d87ebfedb86a6c0edeed2`. Please do not open it before answering. Seed 1798505369 (recorded in `listening/pairs/MANIFEST.json`).

## What to know before listening
- **Only 3 blind pairs, not 12.** The plan's pitch check (D-043 step 3) excluded 16 of the 19 reference files, mostly because they are recordings in the EBow's harmonic mode (the fundamental is 66 to 95 dB below the strongest partial) or have the 3rd partial strongest. No REF-02 drone passes. The three that pass are REF-01 A5, A#5 and B5. Per D-043 step 4 the pairs are built from those, and the pass threshold scales to **at most 2 of 3 correct** (a listener who guesses gets 3 of 3 one time in eight, so this is weak evidence either way). The table is in `listening/README.md`. I did not relax the rule; if you want a stronger test, for example the harmonic-mode references against Harmonic-mode renders, say so in your answer (`add-references` or `iterate`).
- The licence page of REF-01 sound 43471 returned HTTP 403 to every permitted request, so its CC0 status rests on the pack readme and your statement; it is not one of the three pairs. Page-level evidence for the other 19 pages is in `references/LINKS.json`.
- Demo peaks (full scale = 1.0): demo 07 reaches 0.997 and demo 06 reaches 0.966, so they are close to clipping; the others are between 0.06 and 0.51. Listen for distortion in those two.
- Each pair is 6.0 s, A then B, both at the same loudness (-23 dBFS RMS). One of the two is the real recording, the other is the plugin (Guitar 6 strings, EBow, Normal mode, drive 0.6, humbucker). Both start from the detected onset, so the swell is part of what you hear.

## Questions
0. Blind pairs (D-044): for each of the 3 pairs, which file is the real recording (A or B)? For each pair you identified, what gave it away: the string's behaviour (swell, sustain, overtones, beating) or the recording chain (amp colour, room, noise)?
1. Answer question 0 first; only then listen to REF-01..03 in `references/audio/`. Do demos 01 to 04 (handheld magnetic exciter on guitar) sound like a handheld exciter such as an EBow: slow swell, sustained bowed tone, string character? Which, if any, sound off, and how (too bright, too clean, synthetic, wrong attack, wrong pitch)?
2. Does Harmonic mode (demo 05) give the overtone you expect from an EBow's harmonic mode? Is the octave the right choice as the default (the plan picks the 2nd partial, or the 3rd where the 2nd barely couples)?
3. Does the sustainer chord (demo 07) behave like a mono-capture sustainer (one note takes over), and the polyphonic chord (demo 08) like a per-string sustainer?
4. Bass (demo 09): is the slower bloom on low strings right? (The plan scales magnetic force by the square root of string mass, a calibration between the research document's "unnormalised force" and strings that never sustain; D-014.)
5. Raw modes (demo 10): keep them as an option for the research document's fixed loop?
6. Level balance and dead notes (demos 11, 12, 09): does any note, string, topology or mode sound much quieter or louder than the rest, distorted, or silent? Which? (Known: EBow Harmonic at fret 12 sits on the neck pickup's octave node and is quieter by design, D-019; top-fret notes on the mounted topologies, R-035.)
7. Velocity (demo 04): is the loudness range enough? (Velocity scales the drive, which mainly changes how fast a note swells, not its final level; pre-mortem R-028.)
8. Pluck angle (end of demo 06: plucks at 0°, 30° and 90°): is the default of 30° right, and does the 90° pluck (mostly an octave, quieter) sound plausible? (D-045)

## Allowed responses
- `proceed`
- `iterate: <notes>`
- `proceed-with-rescope: <text>`
- `add-references: <paths or links>`
- `stop`
## Response
- Response: `iterate` (the notes are the answers below)
- Given by: the repository owner, 2026-12-29 20:38 (Europe/London), via chat
- Verbatim (after the answer to question 0 recorded below):
  - "Iterate:"
  - "1 - yes"
  - "2 - it seems ok although it's not as pure a sound as i expected"
  - "3 - yes"
  - "4 - yes"
  - "5 - yes"
  - "6 - no"
  - "7 - there doesn't seem to be much variation in max volume"
  - "8 - is that the 12- level- balance? If so, it seems ok"
- Recorded by: Claude (implementer), commit recorded in the next commit of this branch
- Reading (implementer, to be confirmed in round 2): 1 demos 01 to 04 sound like a handheld exciter; 2 Harmonic mode is acceptable but less pure than expected; 3 sustainer chord and polyphonic chord behave as expected; 4 bass bloom is right; 5 keep the raw modes; 6 no note, string, topology or mode is much quieter, louder, distorted or silent; 7 the loudness range is too small, because the final level hardly changes with velocity (this is the known behaviour, pre-mortem R-028); 8 the pluck-angle question is about the end of demo **06** (plucks at 0°, 30° and 90°), not demo 12, so it is not answered yet and is asked again in round 2.
- Carried into round 2: the softer timbre of the render (question 0; in round 2 the owner chose to keep it soft, so it was not changed), the purity of Harmonic mode (2), the small velocity range (7), and the unanswered pluck angle (8).
## Partial answer to question 0 (recorded 2026-12-29T20:35Z, round 1)
- Given by: the repository owner, 2026-12-29 20:31 (Europe/London), via chat
- Verbatim: "Pair 1 b is real. The timber is softer" / "Pair 2 a is real, same reason" / "Pair 3 a is real, same reason"
- Scoring (implementer, `scripts/score_blind.py`, key `listening/key-r1.b64`, sha256 76558887f6ca7f6d76100a6d148ea89525dc3e18a23d87ebfedb86a6c0edeed2 checked before decoding): the picks B, A, A name the plug-in each time. **0 of 3 correct** (pair 1: real was A; pair 2: real was B; pair 3: real was B).
- How to read it: the scale's threshold (at most 2 of 3 correct) is met, but the result is not "indistinguishable". You told the two apart in all three pairs, with the same cue (timbre), and the cue you took for the real string, the softer sound, is the render. So the render is softer than the real recordings, and the recordings are brighter. Measured on the prepared 6 s inputs (not from the key): the render's energy above 2 kHz is 20 to 21 dB lower than the reference's in all three pairs (reference -12.4, -13.7 and -10.8 dB of total energy; render -33.8, -34.6 and -31.4 dB), and its spectral centroid is 11 to 19 % lower (936 against 1102 Hz, 883 against 1004 Hz, 993 against 1222 Hz). Part of the brightness of the recordings may be the recording chain (microphone or amplifier), which the single timbre cue cannot separate from the string; question 0 asked which of the two it was.
- Still needed: your answers to questions 1 to 8, whether the "softer" cue in question 0 was the string (overtones, bowing noise) or the recording chain, and one allowed response (`proceed`, `iterate: <notes>`, `proceed-with-rescope: <text>`, `add-references: <paths or links>`, `stop`). `iterate` would let me raise the high-frequency content of the modelled string and pickup, then run round 2 with new pairs. Nothing is decided on your behalf.
