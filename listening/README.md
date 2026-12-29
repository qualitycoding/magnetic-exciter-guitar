# Listening references: pitch check and pairs

Round 1 of at most 3 (plan D-043, D-044). Everything here comes from CC0 recordings (`references/LINKS.json`).

## Pitch check (`scripts/check_reference_pitch.py`, result in `pitch_check.json`)

Rule (D-043 step 3): YIN on the middle 50 % of the file; a file more than 50 cents from the pitch named on its Freesound page,
or whose strongest spectral partial is not partial 1 of that pitch (a Harmonic-mode recording), is excluded.

**3 of 19 files pass.** All the others are excluded:

| Reference | Named pitch | YIN pitch (cents from name) | Strongest partial | Result |
|---|---|---|---|---|
| REF-01/43460 | MIDI 82 (932.3 Hz) | 938.7 Hz (+12) | 1 | pass |
| REF-01/43461 | MIDI 69 (440.0 Hz) | 437.7 Hz (-9) | 3 | excluded: dominant partial 3 of the named pitch (Harmonic mode) |
| REF-01/43462 | MIDI 81 (880.0 Hz) | 885.2 Hz (+10) | 1 | pass |
| REF-01/43463 | MIDI 71 (493.9 Hz) | 491.6 Hz (-8) | 3 | excluded: dominant partial 3 of the named pitch (Harmonic mode) |
| REF-01/43464 | MIDI 83 (987.8 Hz) | 993.4 Hz (+10) | 1 | pass |
| REF-01/43465 | MIDI 61 (277.2 Hz) | 553.3 Hz (+1197) | 2 | excluded: pitch +1197 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-01/43466 | MIDI 60 (261.6 Hz) | 524.1 Hz (+1203) | 6 | excluded: pitch +1203 cents from the name; dominant partial 6 of the named pitch (Harmonic mode) |
| REF-01/43467 | MIDI 72 (523.3 Hz) | 1052.2 Hz (+1209) | 2 | excluded: pitch +1209 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-01/43468 | MIDI 63 (311.1 Hz) | 620.1 Hz (+1194) | 2 | excluded: pitch +1194 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-01/43469 | MIDI 62 (293.7 Hz) | 586.0 Hz (+1196) | 2 | excluded: pitch +1196 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-01/43470 | MIDI 64 (329.6 Hz) | 657.6 Hz (+1196) | 2 | excluded: pitch +1196 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-01/43471 | none (page unread) | - | - | excluded: no pitch name from a page that was read |
| REF-01/43472 | MIDI 65 (349.2 Hz) | 696.6 Hz (+1195) | 2 | excluded: pitch +1195 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-01/43473 | MIDI 68 (415.3 Hz) | 828.2 Hz (+1195) | 2 | excluded: pitch +1195 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-01/43474 | MIDI 67 (392.0 Hz) | 780.0 Hz (+1191) | 2 | excluded: pitch +1191 cents from the name; dominant partial 2 of the named pitch (Harmonic mode) |
| REF-02/545876 | MIDI 55 (196.0 Hz) | 396.5 Hz (+1220) | 6 | excluded: pitch +1220 cents from the name; dominant partial 6 of the named pitch (Harmonic mode) |
| REF-02/545877 | MIDI 43 (98.0 Hz) | 98.4 Hz (+7) | 5 | excluded: dominant partial 5 of the named pitch (Harmonic mode) |
| REF-02/545878 | MIDI 38 (73.4 Hz) | 587.6 Hz (+3601) | 8 | excluded: pitch +3601 cents from the name; dominant partial 8 of the named pitch (Harmonic mode) |
| REF-02/545879 | MIDI 46 (116.5 Hz) | 470.9 Hz (+2417) | 12 | excluded: pitch +2417 cents from the name; dominant partial 12 of the named pitch (Harmonic mode) |

Reading of the numbers: REF-01/43465 to 43474 (except 43471, whose page was not read) look like harmonic-mode recordings: the named
fundamental is 66 to 95 dB below the strongest partial, which is partial 2 (partial 6 for 43466), and YIN finds the octave above the name.
REF-02/545876, 545878 and 545879 are the same kind (strongest partial 6, 8 and 12 of the named pitch; their fundamental is 66 to 92 dB down);
REF-02/545877 has the right pitch but its 5th partial is 6 dB above the fundamental. REF-01/43461 and 43463 have the 3rd partial strongest,
with the fundamental 1 to 6 dB below it. A Normal-mode render cannot be compared with these by the plan's rule. REF-03 (`pappabert`) is not covered
by the check (D-043 names REF-01 and REF-02) and has no named pitch, so it makes no pair.

## Selection

D-043 step 4 asks for 12 pitches, REF-02 G2, Bb2 and G3 first. None of REF-02 passes, so the pairs are built from the three REF-01 files that do
(A5, A#5, B5; MIDI 81 to 83), and the pass threshold scales to the same proportion (at most 2 of 3 correct). Three pairs cover one octave-wide
stretch near the top of the guitar's range and give little statistical power (a listener who guesses gets all three right one time in eight).
`pairs/SELECTION.json` lists them.

## Pairs

Reference and render are 6.0 s from the detected onset, 44.1 kHz, matched in RMS by `scripts/prepare_pair_inputs.py`, and then
cut again and scaled to -23 dBFS by `scripts/make_blind_pairs.py` (copied unmodified from qualitycoding/skills at commit
3f33f54fa962ea91910d57d92a2365a7ae9a591f), window `start`, 24-bit WAV. `pairs/MANIFEST.json` has the seed and the sha256 of every file.
The renders are Guitar (6), EBow, Normal, drive 0.6, humbucker, scale 0.9803, MIDI note at velocity 1.0 (`render/*.events`).
The answer key is `key-r1.b64` (base64, outside `pairs/`); do not decode it before answering.

## Round 2

Round 2 uses the same three references and the same Normal-mode renders (the owner chose to keep the Normal-mode timbre soft, so the audio is byte-identical to round 1), with a new seed (1798578667) and a new side assignment: `pairs/MANIFEST.json` has `"round": 2`, the key is `key-r2.b64`. Round 1's `key-r1.b64` stays in the branch. Demo 04 (velocity) and demo 05 (Harmonic mode) are rendered by the changed engine.
