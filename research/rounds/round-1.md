# Research round 1 (2026-12-05)

Steps run: R0 (prior knowledge), R1 (question tree, `research/QUESTIONS.md`), R2 (breadth), R3 (gap analysis), R4 (depth on the pins and the pickup model), R6 (spikes 01–05, 03b). R5 runs in round 2 with a fresh-context agent.

## R0
270 active lessons and 352 current knowledge items matched the task tags (`domain:audio`, `tech:juce`, `tech:cpp`, `tech:cmake`, `tech:github-actions`, `tech:pluginval`, `tech:git`, `tech:github`, `tech:python`, `tech:bash`, `tech:shell`, `domain:music-perception`, `applies:all`). Lesson store commit c281f55, knowledge store commit 0c243bd. See `research/PRIOR_KNOWLEDGE.md`.

## R2/R4 findings
- **Pins.** JUCE 9.0.6 is newer than the 9.0.3 recorded in the knowledge store; its BREAKING_CHANGES since 9.0.3 touch nothing this plug-in uses except the 256-level nesting limit in state readers (C-001, C-002, C-032). Catch2 v3.16.1 supersedes the stored v3.16.0 (C-003). pluginval v1.0.4 remains the newest stable (C-004). Mull: the releases page summary said 0.34.1, but the tag list and the CHANGELOG at tag 0.39.1 show 0.39.1 of 2026-11-19 (C-008); the summary is rejected.
- **Runners.** Labels for all five targets exist; `windows-2025` now carries Visual Studio 2026, so `windows-2022` is used for Visual Studio 2022 (C-005, C-006).
- **Equations.** All 14 closed forms of the research document that the engine uses pass symbolic or numerical checks (spike 01; C-010..C-022). The string table is consistent (spike 02; C-024). The Novak flux shape is a quotient by a cube root, confirmed against the paper's eq. (6) and (9) (C-025).
- **Loop behaviour.** The document's fixed loop (high-pass, all-pass, polarity flip) does not give a playable Normal/Harmonic split: open low E in Normal locks to the octave, and polarity reversal leaves G3 fret 5 and E4 fret 19 silent (C-026). The EBow manual itself warns that notes near the nut give harmonics, so this is plausibly physical; it is kept as a `raw` mode. A note-tracking, phase-compensated band-pass (D-013) locks correctly (C-027). The ideal-core force constant is far too large for a 3 mm gap; an efficiency factor of 0.02 gives realistic amplitudes and bloom times (C-028). Without scaling force with string mass, bass strings never bloom (C-029).
- **Performance.** The modal core for six guitar strings costs 0.12–0.19 of a core at 96 kHz under contention (C-030); measured again unloaded in round 2.
- **Glue testing.** AudioProcessorValueTreeState needs the GUI modules (C-031), so engine logic and the parameter table stay JUCE-free and the glue is tested by a JUCE test executable and pluginval. The sandbox runs as root, and JUCE's Linux packages installed (spike 05).
- **Listening references.** Only processed clips and re-hosts were found (C-038).

## R3 gaps carried to round 2
1. C-029 is `inferred`; C-030 is `single-source` and measured under load.
2. C-027 rests on the default settings only; adversarial pass to try sample-rate, position and drive extremes.
3. Mono capture spike first ran without plucked strings (a trivially true result, corrected in 03b).
4. The listening reference set needs a decision (D-030).

## Sources checked
| Source | Accessed | Outcome | Reason |
|---|---|---|---|
| https://github.com/juce-framework/JUCE (git ls-remote tags; clone of 9.0.6) | 2026-12-05 | used | tag list and commit for 9.0.6 |
| https://github.com/juce-framework/JUCE/blob/9.0.6/BREAKING_CHANGES.md (read from the clone) | 2026-12-05 | used | changes 9.0.4–9.0.6 |
| https://github.com/juce-framework/JUCE/releases | 2026-12-05 | unreachable | WebFetch permission request pending; superseded by the clone |
| https://github.com/catchorg/Catch2 (git ls-remote) | 2026-12-05 | used | v3.16.1 tag |
| https://github.com/Tracktion/pluginval (git ls-remote) | 2026-12-05 | used | v1.0.4 tag |
| https://github.com/actions/checkout, upload-artifact, cache (git ls-remote) | 2026-12-05 | used | action tags |
| https://github.com/mull-project/mull (git ls-remote; fetch of tag 0.39.1) | 2026-12-05 | used | tag, CHANGELOG.md, docs/Installation.rst, CI workflows at the tag |
| https://github.com/mull-project/mull/releases | 2026-12-05 | rejected | WebFetch summary listed 0.34.1 as newest, contradicted by the tag and CHANGELOG |
| https://github.com/mull-project/mull/releases/expanded_assets/0.39.1 | 2026-12-05 | unreachable | proxy 403 |
| https://docs.github.com/en/actions/reference/runners/github-hosted-runners | 2026-12-05 | used | runner labels |
| https://raw.githubusercontent.com/actions/runner-images/main/README.md | 2026-12-05 | used | runner labels (search snippet of the README) |
| https://github.blog/changelog/2026-05-14-github-actions-upcoming-image-migrations | 2026-12-05 | used | windows-2025 carries VS2026 |
| https://www.dafx.de/paper-archive/2018/papers/DAFx2018_paper_39.pdf | 2026-12-05 | used | Novak et al. eq. (6), (9), parameters |
| https://dafx.de/paper-archive/details/JCqRtbANQpElhfD0MhcwmA | 2026-12-05 | corroborating | authors and abstract of the DAFx-18 paper |
| https://re.public.polimi.it/bitstream/11311/1236166/1/Virtualization_of_Guitar_Pickups_through_Circuit_Inversion.pdf | 2026-12-05 | corroborating | same equivalent-magnet model, independent group (snippet) |
| https://hal.archives-ouvertes.fr/hal-02512148 | 2026-12-05 | not relevant | 2D measurement paper; no closed form needed beyond D-016 |
| https://mdpi.com/2076-3417/7/1/50 | 2026-12-05 | not relevant | low-frequency Hammerstein model |
| https://www.ebow.com/EBowPlayersGuide.pdf | 2026-12-05 | used | modes; harmonics near the nut |
| https://ebow.com/players-guide | 2026-12-05 | corroborating | same guide (web page) |
| https://en.wikipedia.org/wiki/EBow | 2026-12-05 | corroborating | harmonic mode an octave higher; feedback loop description |
| https://www.thomann.de/be/ebow_ebow.htm | 2026-12-05 | corroborating | harmonic mode emphasises the first octave overtone |
| https://www.thefretboard.co.uk/discussion/114717/ebow/p2 | 2026-12-05 | not relevant | forum claim that harmonic mode reverses phase; Tier 4, not relied on |
| https://en.wikibooks.org/wiki/Guitar/E-bow | 2026-12-05 | not relevant | general description |
| https://freesound.org/people/smallclone/sounds/655519/ | 2026-12-05 | rejected | CC0 but delay and reverb added; not a dry reference |
| https://freesound.org/people/ERH/packs/2113/ | 2026-12-05 | rejected | tagged 'processed', licence not shown on the pack page |
| https://freesound.org/people/leonseptavaux/sounds/346484 | 2026-12-05 | not relevant | acoustic guitar played with a violin bow, not an EBow |
| https://pixabay.com/sound-effects/search/ebow/ | 2026-12-05 | rejected | re-hosts naming 'freesound_community', no creator (Rule 15) |
| https://pixabay.com/sound-effects/guitar-ebow-reverb-18910/ | 2026-12-05 | rejected | re-host with reverb |
| https://www.lam.jussieu.fr/Membres/LeCarrou/Articles/A8_Pate_PredictingDecayTime.pdf | 2026-12-05 | used | decay time depends on intrinsic damping and neck conductance (C-036) |
| https://www.ableton.com/en/packs/ebow-guitar/ | 2026-12-05 | not relevant | commercial sample pack |
| Knowledge store items (R0) | 2026-12-05 | used | loaded in R0; not counted as external |
