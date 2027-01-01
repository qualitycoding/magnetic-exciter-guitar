# GATE G-REFS (round 1 of no limit)
- Status: ANSWERED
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
- Response: done
- Given by: the repository owner (Dr Boots, account qualitycoding), 2026-12-29T00:30Z, via chat
- Verbatim: "Done"
- Recorded by: Claude (implementer), commit recorded in the next commit of this branch

## Check of the committed references (implementer, 2026-12-29, branch at f27223f)
- REF-01: 15 files `43460..43474__symfonysid__ebow_guitar_*_rs.wav` and `_readme_and_license.txt` (licence line: Creative Commons 0 for every sound).
- REF-03: `578864__pappabert__ebow.wav` (19 689 594 bytes).
- REF-02: only `_readme_and_license.txt` (it lists `545876`, `545877`, `545878` and `545879`, the four "ebow-guitar-drone" files, as CC0) and a stray one-byte `.0` placeholder left by the web uploader. **The four drone WAV files are not in the branch.** The last commit (f27223f) added the readme only.
- The response `done` is recorded as given. S-LISTEN continues with REF-01 and REF-03; REF-02 is not used until its four files are in the branch (no new gate is needed for that).
- Update, 2026-12-29: the four REF-02 drone files were pushed afterwards (merge 67adb51); sha256 values are in `references/LINKS.json`. All 20 records are CC0; see `DEVIATIONS.md` for the one page that could not be read (43471).
