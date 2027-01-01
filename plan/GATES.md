# Human gates

At a gate the implementer halts, writes `GATE-<id>.md` from the template in `HANDOFF.md` (protocol 3.3), commits, pushes, reports the path and the questions in chat, and waits. Only the allowed responses below count; silence is never consent. Steps listed under "Continues meanwhile" may proceed; no external or irreversible action may.

`G-001` (math/computational) is N/A. `G-002` is not required: the plan contains no deployment, release, package publication, archive deposit or submission (D-002). `G-INT` is not required: the integration route is `pull-request` (D-003).

## G-REFS — reference files (S-LISTEN action 0), no round limit
- **Trigger:** S-LISTEN action 0, when the sandbox cannot download the Freesound files (they need a login).
- **Request:** download from Freesound, with your account, the REF-01 pack files, the four REF-02 "EBow guitar drone" files and REF-03 (D-044 lists the pages), and commit them unchanged under `references/audio/REF-01/`, `REF-02/`, `REF-03/` on `impl-<run_id>`; check that each sound page still shows CC0.
- **Allowed responses:** `done`; `stop` (S-LISTEN continues with the demo questions only, and the blind-pair score is recorded as not run).
- **Blocks:** S-LISTEN action 0 onwards. **Continues meanwhile:** S-MUTATE.

## G-LISTEN — demo listening and blind pairs (S-LISTEN), round limit 3
- **Trigger:** S-LISTEN action 2.
- **Evidence bundle:** branch `evidence/G-LISTEN` (twelve demo WAVs, 12 blind pairs from the CC0 references of D-044, `SHA256SUMS`, `README.md`; the answer key stays in `listening/key-r<N>.b64` on `impl-<run_id>`, sha256 in the gate file — please do not open it before answering), zip URL `https://github.com/qualitycoding/magnetic-exciter-guitar/archive/<evidence SHA>.zip` for the round's evidence commit; the frozen-test results of the commit; `docs/editor.png`. A response `add-references: <paths or links>` (D-043) adds further references and pairs.
- **Questions:**
  0. Blind pairs (D-044): for each of the 12 pairs, which file is the real recording? For each pair you identified, what gave it away: the string's behaviour (swell, sustain, overtones, beating) or the recording chain (amp colour, room, noise)?
  1. Answer question 0 first; only then listen to REF-01..03 in `references/audio/`. Do demos 01–04 (handheld magnetic exciter on guitar) sound like a handheld exciter such as an EBow: slow swell, sustained bowed tone, string character? Which, if any, sound off, and how (too bright, too clean, synthetic, wrong attack, wrong pitch)?
  2. Does Harmonic mode (demo 05) give the overtone you expect from an EBow's harmonic mode? Is the octave the right choice as the default (the plan picks the 2nd partial, or the 3rd where the 2nd barely couples)?
  3. Does the sustainer chord (demo 07) behave like a mono-capture sustainer (one note takes over), and the polyphonic chord (demo 08) like a per-string sustainer?
  4. Bass (demo 09): is the slower bloom on low strings right? (The plan scales magnetic force by the square root of string mass, a calibration between the research document's "unnormalised force" and strings that never sustain; D-014.)
  5. Raw modes (demo 10): keep them as an option for the research document's fixed loop?
  6. Level balance and dead notes (demos 11, 12, 09): does any note, string, topology or mode sound much quieter or louder than the rest, distorted, or silent? Which? (Known: EBow Harmonic at fret 12 sits on the neck pickup's octave node and is quieter by design, D-019; top-fret notes on the mounted topologies, R-035.)
  7. Velocity (demo 04): is the loudness range enough? (Velocity scales the exciter amplifier's rail, so the settled level follows it, about 6 dB per halving down to 1/127 (D-047); in round 1 it only changed how fast a note swells, pre-mortem R-028.)
  8. Pluck angle (end of demo 06: plucks at 0°, 30° and 90°): is the default of 30° right, and does the 90° pluck (mostly an octave, quieter) sound plausible? (D-045)
- **Allowed responses:** `proceed`; `iterate: <notes>`; `proceed-with-rescope: <text>`; `add-references: <paths or links>`; `stop`; after round 3 also `override-round-limit: <reason>`.
- **Branches:** `proceed` → S-INTEGRATE. `iterate` → skill iterate procedure, new round. `proceed-with-rescope` → record the rescope as a `D-###` in DECISIONS (implementer appendix), then S-INTEGRATE. `add-references` → link records, fail-closed publication check and blind-pair round per D-043. References used: 3 redistributable (REF-01..03, CC0, D-044), 0 private. `stop` → `BLOCKED.md`; S-INTEGRATE is skipped (no pull request; the work stays on `impl-<run_id>`); S-RETRO and S-KNOW still run.
- **Blocks:** S-INTEGRATE. **Continues meanwhile:** S-MUTATE.

## G-PERF — performance target cannot be met (S-007), only if triggered
- **Trigger:** T-PERF-001 still fails after the DECISIONS decision rule's optimisation steps.
- **Evidence bundle:** the `realtime_fraction` lines and median from the logs of the last three `perf-linux-x64` runs (the job uploads no artefact; copy them into `reviews/perf.txt`), a local profile saved as `reviews/perf-profile.txt` (`apt-get install -y linux-tools-generic`, then `perf record -g ./build/mxg_perf 100` and `perf report --stdio | head -40`; if `perf` cannot run in the sandbox, say so in the file), the f_cut experiment results with T-CORE-030/031 outcomes.
- **Questions:** 1. Accept a relaxed target (state the fraction)? 2. Or reduce the modelled bandwidth (state f_cut)? 3. Or stop?
- **Allowed responses:** `relax-to: <fraction>`; `fcut-to: <Hz>`; `stop` (then `BLOCKED.md`; S-RETRO and S-KNOW still run, pre-mortem R-027).
- **Branches:** `relax-to` → amend T-PERF-001's threshold through the amendment machinery (2E.4) and continue; `fcut-to` → decision recorded, T-CORE-030/031 must still pass; `stop` → `BLOCKED.md`.
- **Blocks:** S-011. **Continues meanwhile:** S-008, S-009, S-010.

## G-003 — lessons and knowledge push (S-KNOW)
- **Trigger:** S-KNOW action 1.
- **Evidence bundle:** list of lessons and knowledge items to push (IDs, titles, tags); the source register on its own line with its source count and the number of rows with `unknown` or `none stated` licence.
- **Questions:** Push lessons to `qualitycoding/Lessons` and knowledge to `qualitycoding/knowledge`?
- **Allowed responses:** `push-to-proposed`; `push-to: <lesson-target> [knowledge-target]`; `do-not-push`.
- **Branches:** per protocol 3.7.2 (restated in HANDOFF.md).
- **Blocks:** end of run. **Continues meanwhile:** none.
