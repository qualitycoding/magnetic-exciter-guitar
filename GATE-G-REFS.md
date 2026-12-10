# GATE G-REFS (round 1 of no limit)
- Status: OPEN
- Opened: 2026-12-10T18:40Z, commit a0996de (base of this record), step S-LISTEN action 0
- Blocks: S-LISTEN action 0 onwards (reference check, blind pairs, `GATE-G-LISTEN`), and so S-INTEGRATE
- Continues meanwhile: none of the remaining steps (S-MUTATE is done); S-RETRO and S-KNOW come after the listening gate
## Evidence
- Sandbox check, 2026-12-10: `https://freesound.org/people/symfonysid/packs/2744/` answers HTTP 200, but the original sound files need a Freesound login, and the site's public previews are lossy MP3 files, which are not the files D-044 names. The sandbox therefore cannot obtain the references itself.
- State of the branch `impl-20261205T104110Z-magnetic-exciter-vst-plan` at the commit named above: S-001 to S-011 green in CI (run 48543424386 on aeba64a), S-REVIEW, S-ADVERSARIAL and S-MUTATE done (`reviews/CODE_REVIEW.md`, `reviews/ADVERSARIAL_REVIEW.md`, `reviews/MUTATION.md`; mutation score 62.69 %, floor 57).
- The twelve demo event files are `demos/01..12-*.events`; the renders are made by the `listening-evidence` job after this gate.
## Questions
Download from Freesound, with your account, the REF-01 pack files, the four REF-02 "EBow guitar drone" files and REF-03, and commit them unchanged under `references/audio/REF-01/`, `references/audio/REF-02/` and `references/audio/REF-03/` on `impl-20261205T104110Z-magnetic-exciter-vst-plan`. Check that each sound page still shows CC0. The pages (D-044):
- REF-01 symfonysid, pack "EBowGuitar": https://freesound.org/people/symfonysid/packs/2744/ (the single notes `EBow_Guitar_<pitch>_RS.wav`)
- REF-02 spurioustransients, pack "Drones in the Key of Gm": https://freesound.org/people/spurioustransients/packs/30744/ (the four "EBow guitar drone" sounds only, not the mandocello sounds)
- REF-03 PappaBert, "Ebow.wav": https://freesound.org/people/PappaBert/sounds/578864/
## Allowed responses
- `done`
- `stop` (S-LISTEN continues with the demo questions only, and the blind-pair score is recorded as not run)
## Response
- Response:
- Given by:
- Verbatim:
- Recorded by:
