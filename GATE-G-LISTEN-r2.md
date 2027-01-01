# GATE G-LISTEN (round 2 of 3)
- Status: ANSWERED (proceed)
- Opened: 2026-12-29T21:50Z, commit recorded in the next commit of this branch, step S-LISTEN (iterate), implementation branch `impl-20261205T104110Z-magnetic-exciter-vst-plan`
- Blocks: S-INTEGRATE
- Continues meanwhile: none (S-RETRO and S-KNOW come after this gate)
## Evidence
- Bundle (round 2): evidence commit `5b0a2ee27d354b8a017f04e728743c18b13f8efc` on branch `evidence/G-LISTEN` (round 1 stays in its history)
  - zip of everything: https://github.com/qualitycoding/magnetic-exciter-guitar/archive/5b0a2ee27d354b8a017f04e728743c18b13f8efc.zip
  - raw files (the repository is public): `https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/5b0a2ee27d354b8a017f04e728743c18b13f8efc/<name>.wav` for the 12 demos, for example https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/5b0a2ee27d354b8a017f04e728743c18b13f8efc/04-dynamics.wav and https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/5b0a2ee27d354b8a017f04e728743c18b13f8efc/05-harmonic.wav; pairs https://raw.githubusercontent.com/qualitycoding/magnetic-exciter-guitar/5b0a2ee27d354b8a017f04e728743c18b13f8efc/pairs/pair-01/A.wav, `.../pair-01/B.wav`, and the same for `pair-02` and `pair-03`
- Source commit of the bundle: cceaef4. Frozen-test results: CI run 52614750229, every job green (the macOS arm64 job was cancelled for lack of a runner and re-run green). Local: core 4 842 043 assertions, rt 13, plugin 436 825 assertions, all passing.
- Mutation workflow (run 52614750237) failed on this commit: it scored only `engine.cpp`, the one changed file (37.66 % of 308 mutants), against the whole-project floor of 57 %. The last whole-project score was 62.69 %. I am pushing a `[mull-full]` commit to get the whole-project score; the result is added to this file. It does not block listening.
- Answer key: `listening/key-r2.b64`, sha256 `2410453179dd5f87c552fb004464b13e5b7689da3acf457bd79a123066f19a6a`, seed 1798578667. Please do not open it before answering. Round 1's key is `listening/key-r1.b64`.

## What changed since round 1 (your answers of 2026-12-29)
- **Normal-mode timbre: unchanged, as you chose ("keep it soft").** The three renders are byte-identical to round 1; the pairs are the same audio with new sides, so question 0 is optional this round. If you repeat it, the answer to "string or recording chain" still helps.
- **Velocity (question 7, "louder with velocity"):** velocity now sets the exciter amplifier's supply, so the settled level follows velocity, about 6 dB for every halving, on top of the swell speed. Demo 04 steps (velocity 0.1, 0.2, 0.35, 0.5, 0.65, 0.8, 0.9, 1.0) now settle at about -43.5, -35, -30, -27, -25, -23.5, -22.5 and -22 dBFS RMS. Notes played below full velocity in the other demos are quieter than in round 1 (their peaks fall, for example demo 01 from 0.167 to 0.138); demos 06 and 07 still peak at 0.966 and 0.997 because they play at full velocity.
- **Harmonic mode (question 2, "closer to a sine"):** a band-pass on the exciter's output suppresses the partials the exciter itself adds. In demo 05 the strongest partial other than the target went from 24 dB below the target (note 64, the 6th partial) to 31 dB below. This is a modest change: the 4th partial (about 33 to 48 dB down) comes from the force law itself and a filter cannot remove it. A stronger filter made the frozen test T-CORE-030 fail (string 5 fret 24), so I did not use it.

## Questions
0. (optional) Blind pairs, as in round 1: for each of the 3 pairs, which file is the real recording (A or B)? What gave it away: the string (swell, sustain, overtones, beating) or the recording chain (amp colour, room, noise)?
1. Demo 04 (velocity): is the loudness range now enough, too small or too large? Do the quietest notes (0.1 and 0.2) still start and swell acceptably (the 0.1 note takes about 2 s to become audible)?
2. Demo 05 (Harmonic mode): is it purer than before? If not, what do you still hear (a buzz, a second tone, beating, noise)?
3. Pluck angle (the end of demo **06**, from about 12.5 s: three plucks at 0°, 30° and 90°; this is not demo 12): is the default of 30° right, and does the 90° pluck (mostly an octave, quieter) sound plausible? (D-045)
4. Anything in demos 01 to 03 and 06 to 12 that sounds different from round 1 in a way you dislike (they are quieter where notes are below full velocity)?
## Allowed responses
- `proceed`
- `iterate: <notes>` (round 3 of 3 would follow)
- `proceed-with-rescope: <text>`
- `add-references: <paths or links>`
- `stop`
## Response
- Response: `proceed`
- Given by: the repository owner, 2027-01-01 15:38 (Europe/London), via chat. Verbatim: "proceed"
- Recorded by: Claude (implementer), 2027-01-01T15:39Z
- Blind-pair result of the round: 0 of 3 correct (decoded with `listening/key-r2.b64`), within the scaled threshold of at most 2 of 3; round 1 was also 0 of 3. The owner's answers in both rounds were read as taking the softer clip for the real string; the owner chose to keep the Normal-mode timbre soft.
## Partial answer (recorded 2027-01-01T15:37Z, round 2)
- Given by: the repository owner, 2027-01-01 15:37 (Europe/London), via chat
- Verbatim: "for the pairs test, I choose AAB as the real clips" / "All the demos sound good"
- Scoring (implementer, `scripts/score_blind.py`, key `listening/key-r2.b64`, sha256 2410453179dd5f87c552fb004464b13e5b7689da3acf457bd79a123066f19a6a checked before decoding): the picks A, A, B name the plug-in each time (real was B, B, A). **0 of 3 correct**, the same result as round 1: the threshold (at most 2 of 3 correct) is met again, and the owner again takes the softer clip for the real string. The Normal-mode render was deliberately unchanged, so this is the expected result.
- "All the demos sound good": recorded as your reading of questions 1 to 4. It does not name which allowed response you want, and a remark is not a response, so I have not treated it as `proceed`.
- Mutation workflow, whole-project run (run 52621353024, commit ded2293, `[mull-full]`): 877 mutants, 547 killed, 330 survived, **62.37 %** against the floor of 57 %, gate green. The earlier red run (52614750237) scored `engine.cpp` alone.
- To finish: reply `proceed` (or `iterate: <notes>`, `proceed-with-rescope: <text>`, `add-references: <paths or links>`, `stop`). After `proceed`, I raise the pull request to `main` without the CC0 audio, the pairs and the keys (D-040), then write the retrospective and the knowledge items (gate G-003).
