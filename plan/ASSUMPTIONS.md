# Assumptions

Intake batch sent 2026-12-05 10:38 UTC; the owner replied "Defaults" at 10:40 UTC, so every item below is the proposed default, adopted.

| ID | Item | Adopted value | Consequence |
|---|---|---|---|
| A-001 | Goal and form | One instrument plug-in, played from MIDI, with a guitar/bass switch. It does not process recorded audio (a recording cannot be magnetically excited). | No audio input bus; MIDI-only instrument. |
| A-002 | Exciter topologies | Handheld EBow-style exciter (Normal/Harmonic), onboard sustainer with mono capture (bridge sense, neck drive), per-string polyphonic sustainer, and a clean Lorentz-force mode. | Four topologies share one exciter core; topology is a parameter. |
| A-003 | String engine | Modal synthesis (FTM / impulse invariance) first, with Kirchhoff–Carrier tension modulation. Finite-difference (FDTD + SAV) engine and fret buzz are out of scope for this plan. | No fret/fretboard collisions; noted as future work. |
| A-004 | Polarisations | Two transverse polarisations (vertical z, horizontal y), coupled through Kirchhoff–Carrier tension. | Double modal state per string. |
| A-005 | Instruments | 6-string guitar at 25.5 in (0.6477 m); 4- and 5-string bass at 34 in (0.8636 m). Scale length user-adjustable. Tunings standard: guitar E2 A2 D3 G3 B3 E4; bass E1 A1 D2 G2 (+ B0 on 5-string). | Three instrument presets. |
| A-006 | Pickups | Single-coil, humbucker and rail presets with volume and tone pots; bass coil L, C and aperture adjustable. | Passive RLC 3rd-order filter. |
| A-007 | Tool chain | C++20, JUCE 9.0.x (exact tag pinned in research), CMake, VST3 + Standalone. Own sources Apache-2.0; built binaries AGPLv3 through JUCE's open licence. | Repository gains `LICENSE` (Apache-2.0) and a binary-licence notice. |
| A-008 | Platforms | Windows x64, macOS arm64 and x64, Linux x64 and Linux arm64. No AU, no CLAP. | CI matrix covers five platform/architecture pairs. |
| A-009 | CPU target | 6 strings sustaining at 48 kHz, internal 2× oversampling, at most 25 % of one core with a 128-sample buffer, measured on the Linux x64 CI runner. | A gating benchmark on that runner class; other platforms report only. |
| A-010 | MIDI mapping | Notes go to the lowest free string that can play them; velocity sets exciter drive; mod wheel (CC1) sets exciter position; pitch bend bends the string; a CC switches Normal/Harmonic. | Frozen string-allocation tests. |
| A-011 | Interface | Grouped controls plus a fretboard strip showing exciter position and sounding strings. | One editor; editor logic kept out of the audio thread. |
| A-012 | Listening references | The owner has no recordings of their own. Freely licensed EBow/sustainer clips are searched first; private references (linked, not stored) only if those fall short, under a `D-###`. The owner listens. | `S-LISTEN` with a blind-pair gate. |
| A-013 | Profiles and rigour | Profiles `software` + flag `audio`; not `computational` (numbers are checked by tests; the plug-in is not a numerical result). Rigour `standard`. Project nature `hobby`. | Modules software-ci and audio read. |
| A-014 | Release | CI builds only; no GitHub Release or other public binary distribution. | No `G-002`. CI artefacts are retained privately per run only for the listening gate (see D-002). |
| A-015 | Integration route | `pull-request`: the implementer opens a pull request from `impl-<run_id>` to `main`; the owner merges. | `S-INTEGRATE` stops at an open, green pull request. |
| A-016 | Mutation testing | Included, scoped to the DSP core library only; tool pinned in research. | `S-MUTATE` with sharding where needed. |
| A-017 | Lesson and knowledge stores | Lessons → `qualitycoding/Lessons`; knowledge → `qualitycoding/knowledge`. Both probed readable on 2026-12-05 (commits c281f55 and 0c243bd). | Closing push at `G-003`. |
| A-018 | Threat model and data | The plug-in handles no personal data, credentials or payments; inputs are MIDI events, host parameter values and saved plug-in state. Hostile input is malformed state blobs and extreme parameter or MIDI values. | Security tests cover state parsing and parameter clamping. |
| A-019 | Maintenance | Hobby project maintained by the owner; no support commitments. | — |
| A-020 | Versioning | Semantic versioning starting at 0.1.0; no release channel (A-014). | Version string in CMake only. |
| A-021 | Research document | `docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf` (sha256 `ca3a39c3…56f2`) is the design source, but each equation the code relies on is checked by a spike before it becomes a test oracle; where the document is wrong, the corrected form is used and recorded as a knowledge item. | Errata are decisions, not deviations. |
| A-022 | Model simplifications (planner, from the research document and R5) | No coil-to-pickup magnetic leakage term; sustainer/poly/Lorentz driver at 0.25 and sense at 0.0618 of the scale length from the bridge (guitar 0.162 m / 0.040 m); the EBow sense coil uses the selected pickup type's flux shape (no published EBow sense-coil fit). | Leakage "hot" tone over the pickup is absent; recorded as future work. |
| A-023 | Reading of A-010 "lowest free string" | The free string giving the lowest fret (first-position fingering), not the lowest-pitched string. | Natural fingering; T-CORE-055 freezes it. Listed in the Phase 5 report. |
