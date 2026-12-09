---
id: K-20261205T114000Z-source-register-magnetic-exciter-vst
statement: "Source register for the magnetic-exciter VST plan (run gen-20261205T104110Z-magnetic-exciter-vst-plan): 64 external sources checked, 33 used, 3 unreachable, 5 rejected, 12 corroborating, 11 not relevant; 14 have an unknown, unseen or no stated licence."
status: current
supersedes: []
tags: [subject:magnetic-string-exciter, domain:audio, phase:research, kind:source-register]
applies_to_version: version-independent
source: { url: "", doi: "", title: "Source register, run gen-20261205T104110Z-magnetic-exciter-vst-plan", locator: "table below", accessed: 2026-12-05, tier: n/a }
confidence: verified
derived_from: [C-001, C-002, C-003, C-004, C-005, C-006, C-007, C-008, C-009, C-025, C-034, C-035, C-036, C-038, C-040]
discovered_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:40:00Z
---
R7 review: research/rounds/r7-review.md (11 rows checked against live sources; 4 licence cells and 1 summary corrected).

Summaries are the planner's own words. Licences marked 'as seen by R5' were read by the adversarial agent on the source.

| # | Source | Accessed | Tier | Outcome | Content (own words) | Licence or terms (read where) | Permitted use | Round |
|---|---|---|---|---|---|---|---|---|
| 1 | https://github.com/juce-framework/JUCE (git ls-remote tags; clone of 9.0.6) | 2026-12-05 | 1 | used | tag list and commit for 9.0.6 | AGPL-3.0-only OR JUCE 9 EULA (LICENSE.md at 9.0.6) | read only | round 1 |
| 2 | https://github.com/juce-framework/JUCE/blob/9.0.6/BREAKING_CHANGES.md (read from the clone) | 2026-12-05 | 1 | used | changes 9.0.4–9.0.6 | AGPL-3.0-only OR JUCE 9 EULA (LICENSE.md at 9.0.6) | read only | round 1 |
| 3 | https://github.com/juce-framework/JUCE/releases | 2026-12-05 | 1 | unreachable | WebFetch permission request pending; superseded by the clone | AGPL-3.0-only OR JUCE 9 EULA (LICENSE.md at 9.0.6) | read only | round 1 |
| 4 | https://github.com/catchorg/Catch2 (git ls-remote) | 2026-12-05 | 1 | used | v3.16.1 tag | BSL-1.0 (LICENSE.txt) | read only | round 1 |
| 5 | https://github.com/Tracktion/pluginval (git ls-remote) | 2026-12-05 | 1 | used | v1.0.4 tag | GPL-3.0 (LICENSE) | read only; binary used as a CI tool | round 1 |
| 6 | https://github.com/actions/checkout, upload-artifact, cache (git ls-remote) | 2026-12-05 | 1 | used | action tags | MIT (LICENSE) | read only | round 1 |
| 7 | https://github.com/mull-project/mull (git ls-remote; fetch of tag 0.39.1) | 2026-12-05 | 1 | used | tag, CHANGELOG.md, docs/Installation.rst, CI workflows at the tag | Apache-2.0 (LICENSE) | read only; tool used in CI | round 1 |
| 8 | https://github.com/mull-project/mull/releases | 2026-12-05 | 1 | rejected | WebFetch summary listed 0.34.1 as newest, contradicted by the tag and CHANGELOG | Apache-2.0 (LICENSE) | read only; tool used in CI | round 1 |
| 9 | https://github.com/mull-project/mull/releases/expanded_assets/0.39.1 | 2026-12-05 | 1 | unreachable | proxy 403 | Apache-2.0 (LICENSE) | read only; tool used in CI | round 1 |
| 10 | https://docs.github.com/en/actions/reference/runners/github-hosted-runners | 2026-12-05 | 1 | used | runner labels | MIT (LICENSE) | read only | round 1 |
| 11 | https://raw.githubusercontent.com/actions/runner-images/main/README.md | 2026-12-05 | 1 | used | runner labels (search snippet of the README) | MIT (LICENSE) | read only | round 1 |
| 12 | https://github.blog/changelog/2026-05-14-github-actions-upcoming-image-migrations | 2026-12-05 | 2 | used | windows-latest and windows-2025 move to Visual Studio 2026 by default from 8-15 June 2026 (redirects to blog.github.com) | GitHub terms (site footer; not read in full) | read only | round 1 |
| 13 | https://www.dafx.de/paper-archive/2018/papers/DAFx2018_paper_39.pdf | 2026-12-05 | 1 | used | Novak et al. eq. (6), (9), parameters | none stated | read only | round 1 |
| 14 | https://dafx.de/paper-archive/details/JCqRtbANQpElhfD0MhcwmA | 2026-12-05 | 1 | corroborating | authors and abstract of the DAFx-18 paper | none stated | read only | round 1 |
| 15 | https://re.public.polimi.it/bitstream/11311/1236166/1/Virtualization_of_Guitar_Pickups_through_Circuit_Inversion.pdf | 2026-12-05 | 2 | corroborating | same equivalent-magnet model, independent group (snippet) | none stated | read only | round 1 |
| 16 | https://hal.archives-ouvertes.fr/hal-02512148 | 2026-12-05 | 4 | not relevant | 2D measurement paper; no closed form needed beyond D-016 | unknown: not opened | read only | round 1 |
| 17 | https://mdpi.com/2076-3417/7/1/50 | 2026-12-05 | 4 | not relevant | low-frequency Hammerstein model | CC-BY-4.0 (journal policy, not read on the page) | read only | round 1 |
| 18 | https://www.ebow.com/EBowPlayersGuide.pdf | 2026-12-05 | 1 | used | modes; harmonics near the nut | (c) 2026 Heet Sound Products (page footer) | read only | round 1 |
| 19 | https://ebow.com/players-guide | 2026-12-05 | 1 | corroborating | same guide (web page) | (c) 2026 Heet Sound Products (page footer) | read only | round 1 |
| 20 | https://en.wikipedia.org/wiki/EBow | 2026-12-05 | 3 | corroborating | harmonic mode an octave higher; feedback loop description | CC-BY-SA-4.0 (footer) | quote briefly with attribution | round 1 |
| 21 | https://www.thomann.de/be/ebow_ebow.htm | 2026-12-05 | 3 | corroborating | harmonic mode emphasises the first octave overtone | none stated | read only | round 1 |
| 22 | https://www.thefretboard.co.uk/discussion/114717/ebow/p2 | 2026-12-05 | 4 | not relevant | forum claim that harmonic mode reverses phase; Tier 4, not relied on | none stated | read only | round 1 |
| 23 | https://en.wikibooks.org/wiki/Guitar/E-bow | 2026-12-05 | 3 | not relevant | general description | CC-BY-SA-4.0 | read only | round 1 |
| 24 | https://freesound.org/people/smallclone/sounds/655519/ | 2026-12-05 | 2 | rejected | CC0 but delay and reverb added; not a dry reference | CC0-1.0 (sound page) | redistribute (not used: processed) | round 1 |
| 25 | https://freesound.org/people/ERH/packs/2113/ | 2026-12-05 | 2 | rejected | tagged 'processed', licence not shown on the pack page | unknown: not shown on the pack page | prohibited until read | round 1 |
| 26 | https://freesound.org/people/leonseptavaux/sounds/346484 | 2026-12-05 | 2 | not relevant | acoustic guitar played with a violin bow, not an EBow | CC-BY-4.0 (sound page) | read only | round 1 |
| 27 | https://pixabay.com/sound-effects/search/ebow/ | 2026-12-05 | 4 | rejected | re-hosts naming 'freesound_community', no creator (Rule 15) | Pixabay Content License; re-host naming no creator | prohibited (Rule 15: no named creator) | round 1 |
| 28 | https://pixabay.com/sound-effects/guitar-ebow-reverb-18910/ | 2026-12-05 | 4 | rejected | re-host with reverb | Pixabay Content License; re-host naming no creator | prohibited (Rule 15: no named creator) | round 1 |
| 29 | https://www.lam.jussieu.fr/Membres/LeCarrou/Articles/A8_Pate_PredictingDecayTime.pdf | 2026-12-05 | 1 | used | decay time depends on intrinsic damping and neck conductance (C-036) | (c) 2014 Acoustical Society of America (page 1) | read only | round 1 |
| 30 | https://www.ableton.com/en/packs/ebow-guitar/ | 2026-12-05 | 4 | not relevant | commercial sample pack | none stated | read only | round 1 |
| 31 | Knowledge store items (R0) | 2026-12-05 | 4 | used | loaded in R0; not counted as external | owner's own store | read only | round 1 |
| 32 | https://github.com/juce-framework/JUCE (git ls-remote tags) | 2026-12-05 | 1 | corroborating | 9.0.6 is the newest tag | AGPLv3 / commercial JUCE licence (as seen by R5) | read only | round 2 (R5) |
| 33 | https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/README.md | 2026-12-05 | 1 | used | minimum requirements; dual licence | AGPLv3 / commercial (as seen by R5) | read only | round 2 (R5) |
| 34 | https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/LICENSE.md | 2026-12-05 | 1 | used | AGPLv3 + JUCE 9 EULA wording | AGPLv3 / commercial (as seen by R5) | read only | round 2 (R5) |
| 35 | https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/BREAKING_CHANGES.md | 2026-12-05 | 1 | corroborating | 9.0.6 and 9.0.5 sections (C-002, C-032) | AGPLv3 / commercial (as seen by R5) | read only | round 2 (R5) |
| 36 | https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/modules/juce_audio_processors/juce_audio_processors.h | 2026-12-05 | 1 | used | dependencies; APVTS include (C-031) | AGPLv3 / commercial (as seen by R5) | read only | round 2 (R5) |
| 37 | https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/modules/juce_audio_processors_headless/juce_audio_processors_headless.h | 2026-12-05 | 1 | used | headless dependencies and contents (C-031) | AGPLv3 / commercial (as seen by R5) | read only | round 2 (R5) |
| 38 | https://forum.juce.com/t/juce-9-no-pricing-or-eula-changes/69000 | 2026-12-05 | 2 | corroborating | JUCE 9 EULA unchanged from JUCE 8 | forum terms not read (as seen by R5) | read only | round 2 (R5) |
| 39 | https://forum.juce.com/t/juce-9-is-available-now/69175 | 2026-12-05 | 2 | not relevant | search result only; release announcement | none stated (forum terms not read) | read only | round 2 (R5) |
| 40 | https://forum.juce.com/t/heads-up-floatvectoroperations-multiply-might-produce-denormals-on-apple-silicon/68983 | 2026-12-05 | 2 | used | vDSP denormals despite ScopedNoDenormals (C-004, (f)) | forum terms not read (as seen by R5) | read only | round 2 (R5) |
| 41 | https://steinbergmedia.github.io/vst3_dev_portal/pages/VST+3+Licensing/VST3+License | 2026-12-05 | 1 | used | VST 3 SDK under MIT since 3.8; trademark rules for logos | page states MIT for the SDK (as seen by R5) | read only | round 2 (R5) |
| 42 | https://github.com/catchorg/Catch2 (tag v3.16.1, docs/release-notes.md) | 2026-12-05 | 1 | used | 3.16.1 fixes and deprecations (C-003) | BSL-1.0 (as seen by R5) | read only | round 2 (R5) |
| 43 | https://github.com/Tracktion/pluginval (tag v1.0.4: build.yaml, CommandLine.cpp, TestUtilities.h) | 2026-12-05 | 1 | used | CLI flags; no Linux arm64 binary (C-004) | GPLv3 (as seen by R5) | read only; binary used as a CI tool | round 2 (R5) |
| 44 | https://github.com/mull-project/mull (tag 0.39.1: CHANGELOG, Installation.rst, CLI docs, CI workflows, Dockerfile) | 2026-12-05 | 1 | used | versions, LLVM matrix, threshold flag, clang-19 install (C-008, C-009) | Apache-2.0 (as seen by R5) | read only; tool used in CI | round 2 (R5) |
| 45 | https://api.github.com/repos/{mull,pluginval,Catch2}/releases (gh api) | 2026-12-05 | 1 | unreachable | HTTP 403: repository not enabled for this session | GPL-3.0 (LICENSE) | read only; binary used as a CI tool | round 2 (R5) |
| 46 | https://raw.githubusercontent.com/actions/runner-images/main/images/ubuntu/Ubuntu2404-Readme.md | 2026-12-05 | 1 | used | clang 16/17/18 only; CMake 3.31.6 (C-008) | MIT (as seen by R5) | read only | round 2 (R5) |
| 47 | https://raw.githubusercontent.com/actions/runner-images/main/images/windows/Windows2022-Readme.md | 2026-12-05 | 1 | used | VS 2022 17.14.37906.3; LLVM 20.1.8 (C-005, C-006) | MIT (as seen by R5) | read only | round 2 (R5) |
| 48 | https://raw.githubusercontent.com/actions/runner-images/main/images/macos/macos-15-arm64-Readme.md | 2026-12-05 | 1 | used | Xcode 16.4 default; image 20261130 (C-005) | MIT (as seen by R5) | read only | round 2 (R5) |
| 49 | https://raw.githubusercontent.com/actions/runner-images/main/images/macos/macos-15-Readme.md | 2026-12-05 | 1 | used | x64 image 20260824; Xcode 16.4 (C-005) | MIT (as seen by R5) | read only | round 2 (R5) |
| 50 | https://blog.github.com/changelog/2025-09-19-github-actions-macos-13-runner-image-is-closing-down/ (redirect from github.blog) | 2026-12-05 | 1 | used | macos-15-intel; Intel ends with macOS 15 image, Fall 2027 | GitHub terms (not read) (as seen by R5) | read only | round 2 (R5) |
| 51 | https://github.blog/changelog/2026-10-01-github-actions-macos-14-runner-image-retirement | 2026-12-05 | 2 | corroborating | macos-latest → macos-26; macOS 14 retired 2026-11-02 | GitHub terms (not read) (as seen by R5) | read only | round 2 (R5) |
| 52 | https://github.blog/changelog/2026-01-29-arm64-standard-runners-are-now-available-in-private-repositories | 2026-12-05 | 2 | corroborating | search-result title only; arm64 in private repositories | GitHub terms (site footer; not read in full) | read only | round 2 (R5) |
| 53 | https://newreleases.io/project/github/actions/runner-images/release/win22%2F20260802.262 | 2026-12-05 | 4 | corroborating | aggregator copy: VS 17.14, no deprecation notice | aggregator; not seen (as seen by R5) | read only | round 2 (R5) |
| 54 | https://newreleases.io/project/github/actions/runner-images/release/macos-15-arm64%2F20260727.0256 | 2026-12-05 | 4 | not relevant | no Xcode details on the page | aggregator; not seen (as seen by R5) | read only | round 2 (R5) |
| 55 | https://github.com/actions/runner-images/issues/14344 | 2026-12-05 | 1 | not relevant | default Xcode change on macOS 26 only | GitHub terms (as seen by R5) | read only | round 2 (R5) |
| 56 | https://www.dafx.de/paper-archive/2018/papers/DAFx2018_paper_39.pdf | 2026-12-05 | 1 | used | eq. (6), parameter table, test amplitudes (C-025) | not seen in the extract (as seen by R5) | read only | round 2 (R5) |
| 57 | https://www.hsu-hh.de/ant/wp-content/uploads/sites/699/2020/10/DAFx2019_paper_4.pdf | 2026-12-05 | 1 | used | ADAA half-sample delay in feedback (C-020) | not seen in the extract (as seen by R5) | read only | round 2 (R5) |
| 58 | https://ebow.com/players-guide | 2026-12-05 | 1 | used | placement relative to the pickup; harmonics near the nut; LED = drive end ((e), C-026) | (c) 2026 Heet Sound Products (page footer) | read only | round 2 (R5) |
| 59 | https://patents.google.com/patent/US5233123 | 2026-12-05 | 1 | used | frequency-dependent lead network; permanent-magnet driver flux ((a), C-029) | US patent text (expired) (as seen by R5) | read only | round 2 (R5) |
| 60 | https://learn.arm.com/learning-paths/cross-platform/floating-point-behavior/how-to-3/ | 2026-12-05 | 3 | used | Arm Clang FMA contraction vs x86; `-ffp-contract=off` | none stated | read only | round 2 (R5) |
| 61 | https://mail-archive.com/gcc-patches@gcc.gnu.org/msg303356.html | 2026-12-05 | 2 | corroborating | GCC default `-ffp-contract=fast`; arm64 differences | mailing-list archive (as seen by R5) | read only | round 2 (R5) |
| 62 | docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf (owner document, text via pdftotext) | 2026-12-05 | 4 | used | §1 μ_L scaling advice (C-029); §2 V_sense sign (d); Lorentz definition | owner-supplied (as seen by R5) | owner's material | round 2 (R5) |
| 63 | Search results: brevets-patents.ic.gc.ca 2081246; USPTO 4907483, 5123324, 5523526; physicsforums 828979 | 2026-12-05 | 1 | not relevant | not opened; no force-vs-gauge data in the snippets | not seen | read only | round 2 (R5) |
| 64 | Search results: kvraudio JUCE 9 news; Wikipedia JUCE; freshports | 2026-12-05 | 4 | not relevant | not opened | not seen | read only | round 2 (R5) |
