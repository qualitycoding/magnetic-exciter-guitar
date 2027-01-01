# Sources

Working list from which R7 compiled the source register `knowledge/K-20261205T114000Z-source-register-magnetic-exciter-vst.md`. Documentation locators for commands (1.3.6): JUCE CMake API `docs/CMake API.md` at 9.0.6 (juce_add_plugin arguments FORMATS, IS_SYNTH, NEEDS_MIDI_INPUT, PLUGIN_CODE); pluginval CLI `Source/CommandLine.cpp` at v1.0.4 (--strictness-level, --timeout-ms, --validate); Mull `docs/Installation.rst` at 0.39.1; actions pins by `git ls-remote`.

- https://github.com/juce-framework/JUCE (git ls-remote tags; clone of 9.0.6) — used (round 1)
- https://github.com/juce-framework/JUCE/blob/9.0.6/BREAKING_CHANGES.md (read from the clone) — used (round 1)
- https://github.com/juce-framework/JUCE/releases — unreachable (round 1)
- https://github.com/catchorg/Catch2 (git ls-remote) — used (round 1)
- https://github.com/Tracktion/pluginval (git ls-remote) — used (round 1)
- https://github.com/actions/checkout, upload-artifact, cache (git ls-remote) — used (round 1)
- https://github.com/mull-project/mull (git ls-remote; fetch of tag 0.39.1) — used (round 1)
- https://github.com/mull-project/mull/releases — rejected (round 1)
- https://github.com/mull-project/mull/releases/expanded_assets/0.39.1 — unreachable (round 1)
- https://docs.github.com/en/actions/reference/runners/github-hosted-runners — used (round 1)
- https://raw.githubusercontent.com/actions/runner-images/main/README.md — used (round 1)
- https://github.blog/changelog/2026-05-14-github-actions-upcoming-image-migrations — used (round 1)
- https://www.dafx.de/paper-archive/2018/papers/DAFx2018_paper_39.pdf — used (round 1)
- https://dafx.de/paper-archive/details/JCqRtbANQpElhfD0MhcwmA — corroborating (round 1)
- https://re.public.polimi.it/bitstream/11311/1236166/1/Virtualization_of_Guitar_Pickups_through_Circuit_Inversion.pdf — corroborating (round 1)
- https://hal.archives-ouvertes.fr/hal-02512148 — not relevant (round 1)
- https://mdpi.com/2076-3417/7/1/50 — not relevant (round 1)
- https://www.ebow.com/EBowPlayersGuide.pdf — used (round 1)
- https://ebow.com/players-guide — corroborating (round 1)
- https://en.wikipedia.org/wiki/EBow — corroborating (round 1)
- https://www.thomann.de/be/ebow_ebow.htm — corroborating (round 1)
- https://www.thefretboard.co.uk/discussion/114717/ebow/p2 — not relevant (round 1)
- https://en.wikibooks.org/wiki/Guitar/E-bow — not relevant (round 1)
- https://freesound.org/people/smallclone/sounds/655519/ — rejected (round 1)
- https://freesound.org/people/ERH/packs/2113/ — rejected (round 1)
- https://freesound.org/people/leonseptavaux/sounds/346484 — not relevant (round 1)
- https://pixabay.com/sound-effects/search/ebow/ — rejected (round 1)
- https://pixabay.com/sound-effects/guitar-ebow-reverb-18910/ — rejected (round 1)
- https://www.lam.jussieu.fr/Membres/LeCarrou/Articles/A8_Pate_PredictingDecayTime.pdf — used (round 1)
- https://www.ableton.com/en/packs/ebow-guitar/ — not relevant (round 1)
- Knowledge store items (R0) — used (round 1)
- https://github.com/juce-framework/JUCE (git ls-remote tags) — corroborating (round 2 (R5))
- https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/README.md — used (round 2 (R5))
- https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/LICENSE.md — used (round 2 (R5))
- https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/BREAKING_CHANGES.md — corroborating (round 2 (R5))
- https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/modules/juce_audio_processors/juce_audio_processors.h — used (round 2 (R5))
- https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/modules/juce_audio_processors_headless/juce_audio_processors_headless.h — used (round 2 (R5))
- https://forum.juce.com/t/juce-9-no-pricing-or-eula-changes/69000 — corroborating (round 2 (R5))
- https://forum.juce.com/t/juce-9-is-available-now/69175 — not relevant (round 2 (R5))
- https://forum.juce.com/t/heads-up-floatvectoroperations-multiply-might-produce-denormals-on-apple-silicon/68983 — used (round 2 (R5))
- https://steinbergmedia.github.io/vst3_dev_portal/pages/VST+3+Licensing/VST3+License — used (round 2 (R5))
- https://github.com/catchorg/Catch2 (tag v3.16.1, docs/release-notes.md) — used (round 2 (R5))
- https://github.com/Tracktion/pluginval (tag v1.0.4: build.yaml, CommandLine.cpp, TestUtilities.h) — used (round 2 (R5))
- https://github.com/mull-project/mull (tag 0.39.1: CHANGELOG, Installation.rst, CLI docs, CI workflows, Dockerfile) — used (round 2 (R5))
- https://api.github.com/repos/{mull,pluginval,Catch2}/releases (gh api) — unreachable (round 2 (R5))
- https://raw.githubusercontent.com/actions/runner-images/main/images/ubuntu/Ubuntu2404-Readme.md — used (round 2 (R5))
- https://raw.githubusercontent.com/actions/runner-images/main/images/windows/Windows2022-Readme.md — used (round 2 (R5))
- https://raw.githubusercontent.com/actions/runner-images/main/images/macos/macos-15-arm64-Readme.md — used (round 2 (R5))
- https://raw.githubusercontent.com/actions/runner-images/main/images/macos/macos-15-Readme.md — used (round 2 (R5))
- https://blog.github.com/changelog/2025-09-19-github-actions-macos-13-runner-image-is-closing-down/ (redirect from github.blog) — used (round 2 (R5))
- https://github.blog/changelog/2026-10-01-github-actions-macos-14-runner-image-retirement — corroborating (round 2 (R5))
- https://github.blog/changelog/2026-01-29-arm64-standard-runners-are-now-available-in-private-repositories — corroborating (round 2 (R5))
- https://newreleases.io/project/github/actions/runner-images/release/win22%2F20260802.262 — corroborating (round 2 (R5))
- https://newreleases.io/project/github/actions/runner-images/release/macos-15-arm64%2F20260727.0256 — not relevant (round 2 (R5))
- https://github.com/actions/runner-images/issues/14344 — not relevant (round 2 (R5))
- https://www.dafx.de/paper-archive/2018/papers/DAFx2018_paper_39.pdf — used (round 2 (R5))
- https://www.hsu-hh.de/ant/wp-content/uploads/sites/699/2020/10/DAFx2019_paper_4.pdf — used (round 2 (R5))
- https://ebow.com/players-guide — used (round 2 (R5))
- https://patents.google.com/patent/US5233123 — used (round 2 (R5))
- https://learn.arm.com/learning-paths/cross-platform/floating-point-behavior/how-to-3/ — used (round 2 (R5))
- https://mail-archive.com/gcc-patches@gcc.gnu.org/msg303356.html — corroborating (round 2 (R5))
- docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf (owner document, text via pdftotext) — used (round 2 (R5))
- Search results: brevets-patents.ic.gc.ca 2081246; USPTO 4907483, 5123324, 5523526; physicsforums 828979 — not relevant (round 2 (R5))
- Search results: kvraudio JUCE 9 news; Wikipedia JUCE; freshports — not relevant (round 2 (R5))
- https://ebow.com/sound-clips — found, never used (no licence stated; D-043, assumption audit 2026-12-09)
- Soniccouture eBow Guitar (kvraudio.com news 7261; ableton.com/packs/ebow-guitar) — private-reference candidate, not obtained (commercial; D-043)
- https://www.pianobook.co.uk/?p=30411 — not relevant (TC Electronic Aeon, not an EBow; D-043)
- Splice EBow ambient loops — not relevant (processed; D-043)
- Gemini deep-research report "Free EBow Reference Audio Clips" (owner-supplied, 2026-12-09) — used as a lead list; every item re-checked
- https://freesound.org/people/symfonysid/packs/2744/ — used (REF-01, CC0 owner-confirmed; D-044)
- https://freesound.org/people/spurioustransients/packs/30744/ — used (REF-02, CC0 owner-confirmed; D-044)
- https://freesound.org/people/PappaBert/sounds/578864/ — used (REF-03, CC0 on page; D-044)
- https://github.com/Intelligent-Instruments-Lab/IILGuitarTimbre — not used (CC-BY-NC-SA; unlabelled continuous recordings; private-reference route only)
- ERH pack 2113, groovelator 413522, alomsound 617631, StudioOneThirtyOne 571417 — not used (no licence shown, or processed)
- Pianobook EBow libraries — not used (no-redistribution terms; most processed)
- Internet Archive albums and bootlegs; BandLab Jagged Tones pack — not used (full mixes or no licence shown)

### Owner-supplied search: references for the sustainer, polyphonic and Lorentz topologies (Gemini report, 2026-12-09)
Lead list only; none used as a reference (D-044 keeps REF-01..03). Kept here so the items can be found later; the owner may listen to any of them outside the plan.
- https://www.pianobook.co.uk/packs/aeon-guitar/ (Richard McCormick) — not used: TC Aeon handheld device, recorded DI then through a virtual amp; no specific licence on the page, Pianobook general terms (no redistribution), free account needed. Possible private reference via `add-references`, listening only (page read 2026-12-09)
- http://www.vibesware.com/downloads.html (GR-Junior, GR-1 demos, some DI) — not used: copyright notice only, terms not read (page unreachable 2026-12-09)
- https://www.sustainiac.com/sounds.htm — not used: manufacturer demo page, no licence; background only
- https://github.com/brianthornock/StealthSustainer — background (open-source sustainer schematics); not audio
- https://www.premierguitar.com/moog-guitar-demo; https://www.youtube.com/watch?v=G1-zAYRVLLI — not used: Moog Guitar video demo (polyphonic sustain and damping)
- https://www.youtube.com/watch?v=rDaKfG3-dtA; https://www.youtube.com/watch?v=crn-m6J7qcc; https://cdm.link/how-an-acoustic-synth-wants-to-change-the-way-you-think-about-guitars-videos/ — not used: Vo-96 video demos (polyphonic, piezo-recorded acoustic)
- https://www.youtube.com/watch?v=ed6pSAxVEts; https://rorymurphy.net/aspects; https://www.thesenewpuritans.com/m-r-p/ — not used: Magnetic Resonator Piano (piano strings and soundboard; behaviour only)
- https://github.com/Intelligent-Instruments-Lab/iimrp; https://huggingface.co/anira-project/rave-magnetic-resonator-piano — not used: MRP control software and a neural model, not recordings
- https://nime.org/proceedings/2026/nime2026_71.pdf; https://github.com/aschmidt99/LTDM_NIME2026 — background for the Lorentz topology (LTDM, collocated sensing and actuation); videos only; repository unreachable 2026-12-09
- https://eprints.whiterose.ac.uk/id/eprint/245192/1/ECHO-8-Fusi-and-McLaughlin-Defamiliarisation-of-a-string-instrument-through-Lorentz-force-actuation.pdf (with YouTube clips l38YdzsatXA, DBriPlO0Vc, _-tOy_n_bBI, 5fPAYXxf2q0) — background for the Lorentz topology; videos only
- https://spiral.imperial.ac.uk/server/api/core/bitstreams/49160574-e67f-4e94-8a90-7f6859af3a24/content (Sparksichord); https://artsengine.engin.umich.edu/science_as_art/lorentz-lap-brass/ — background: open-loop Lorentz actuation on brass strings (non-ferrous, unlike the plan's steel strings)
- https://www.youtube.com/watch?v=wpsXy8z0RGA; https://www.youtube.com/watch?v=5mOhg0gz9DI — not used: electro-acoustic string exciter videos

### Added at S-RETRO (2027-01-01T17:23Z): sources checked after R7 that the register lacks, and licences never read from the source
Sources checked during implementation (2026-12-09 to 2027-01-01). Licence cells say where the licence was read.
- https://freesound.org/people/symfonysid/sounds/43460/ to .../43474/ (15 sound pages, REF-01) — used (S-LISTEN action 0, 2026-12-29). CC0 1.0 link read on 14 pages with `curl -L`; **43471 not read**: HTTP 403 to every permitted request, so its CC0 status rests on the pack readme and the owner's statement of 2026-12-28 (`references/LINKS.json`, `licence_page_read: false`).
- https://freesound.org/people/spurioustransients/sounds/545876/ to .../545879/ (4 sound pages, REF-02) — used (2026-12-29). CC0 1.0 read on 545876, 545877 and 545879 with `curl -L` and on 545878 with WebFetch (the curl copy was empty).
- https://freesound.org/people/pappabert/sounds/578864/ (REF-03) — used (2026-12-29). CC0 1.0 read with `curl -L`.
- `references/audio/REF-01/_readme_and_license.txt` and `references/audio/REF-02/_readme_and_license.txt` (pack readmes from the owner's download) — used (2026-12-29). Creative Commons 0 for every listed sound; this is the only licence evidence for 43471 besides the owner's statement.
- https://freesound.org/people/symfonysid/packs/2744/ — checked again (2026-12-10, `GATE-G-REFS.md`): HTTP 200, original files need a login, public previews are lossy MP3. The line above in this file says 'CC0 owner-confirmed'; the licence was read on the sound pages above, not on the pack page.
- https://freesound.org/people/spurioustransients/packs/30744/ — the line above in this file says 'CC0 owner-confirmed'; the licence was read on the four sound pages above, not on the pack page.
- JUCE tag 9.0.7 (commit ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a, 2026-12-07): `git ls-remote`, tag log and `CHANGE_LIST.md` read by the S-REVIEW agent on 2026-12-10 — used (F-007; `reviews/CODE_REVIEW.md` section 4). Licence: not re-read (the dual licence was read at 9.0.6, register rows 33 and 34).
- PyPI via `pip index` for numpy, scipy, sympy and soundfile (2026-12-10) — used (S-REVIEW dependency table); no licence read; packages are installed, not redistributed.
- https://raw.githubusercontent.com/actions/runner-images/main/README.md, snapshot of 2026-11-18 — used (S-REVIEW: ubuntu-26.04, windows-2025 and macos-26 exist, the five pinned labels are still listed). Licence MIT as in register row 11 (not re-read).
- Alpine 3.24.x release (June 2026) and CMake 4.5.1 as the newest CMake — used in the S-REVIEW dependency table; **source not named in the report** ('web search'); licences not read.
- https://github.com/mull-project/mull/releases/tag/0.39.1 asset list, read in CI with `gh release view 0.39.1 --repo mull-project/mull --json assets` (run 48565115183, 2026-12-10) — used (S-MUTATE action 1); replaces register row 9 ('unreachable'). Apache-2.0 (LICENSE, register row 44); the two asset names and SHA-256 values are in `reviews/MUTATION.md`.
- https://github.com/actions/download-artifact, tag v8.0.2 at 9000827ccba6bdab643e8b6fd33ac0654aef8333 — used in `.github/workflows/mutation.yml` (S-MUTATE action 6). **Existence check and licence: not recorded.** Not in `plan/ENVIRONMENT.md` section 0 (see lesson on unlogged workflow additions).
- Debian's copy of the Apache-2.0 text (`/usr/share/common-licenses/Apache-2.0` in the sandbox) — used for `LICENSE` (S-001), because apache.org is not on the session's allowlist. Not compared with the text at apache.org.
- https://github.com/qualitycoding/skills at commit 3f33f54fa962ea91910d57d92a2365a7ae9a591f (`make_blind_pairs.py`, `score_blind.py`, copied unmodified; sha256 prefixes 3c4f75854e2a692d and f2d9ea5c76a731fd) — used (S-LISTEN). Apache-2.0 (the repository's LICENSE file, read in the local clone).
- Owner statement (chat, 2026-12-28): the symfonysid pack is CC0 — used as evidence for 43471 only.

Register rows (`knowledge/K-20261205T114000Z-source-register-magnetic-exciter-vst.md`) whose licence cell says the licence was not read from the source, or is unknown, or is taken from a label: rows 12, 16, 17, 25, 38, 39, 40, 50, 51, 52, 53, 54, 55, 56, 57, 62, 63, 64 (18 of the register's rows; the register item's own count is 14 rows with an unknown, unseen or no stated licence). Of these, rows 12, 40, 50, 56 and 57 are sources that were **used**; none is redistributed by the repository. Rows 25 (ERH pack) and 16 were rejected or not relevant. The register item itself is not edited here (a superseding item belongs to the planner).
