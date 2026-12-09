# Decisions

Each decision cites the claims (`research/claims.json`) and spike outputs it rests on. Frozen tests quote the sentence they enforce. Numbers marked *expectation* are not gates.

## Tool chain, repository and process

**D-001 Pins.** C++20; CMake ≥ 3.22 (JUCE 9.0.6's minimum; the sandbox has 3.28.3); JUCE **9.0.6** (commit 654bdbc7a9db0dae90849b44abe91f339e9f0768); Catch2 **v3.16.1** (commit 08092139210881f01a34e60c5f2fd6afa0ea4024); pluginval **v1.0.4** (commit ed19c2c16b57a6d94db391bea3ef4a80b769d5bf); Python 3.12 with numpy 2.3.5, scipy 1.16.3, sympy 1.14.0, soundfile 0.13.1 for the oracle and meta tests. Exact setup commands: `plan/ENVIRONMENT.md`. (C-001..C-004)

**D-002 No external or irreversible actions.** The repository is public (probed 2026-12-05), so a CI upload of plug-in binaries is publication (lesson L-20261015T090000Z). CI uploads only test reports, logs and rendered demo WAVs of the plug-in's own output; no GitHub Release, no package. Gate `G-002` is therefore not required. The listening evidence branch (S-LISTEN) holds only the plug-in's own renders and link records (D-030).

**D-003 Integration route.** `pull-request` (A-015): `S-INTEGRATE` opens a pull request from `impl-<run_id>` to `main`; the owner merges. Default branch `main` exists (first push 2026-12-05; re-read from the API in S-000 and S-INTEGRATE, lesson L-20261130T165500Z).

**D-004 Licences.** Own sources Apache-2.0 (`LICENSE`). Binaries that link JUCE 9 under its open licence are AGPLv3 as a whole; `NOTICE.md` says so and names the VST3 SDK (MIT, bundled in JUCE 9). The research document under `docs/research/` is the owner's. No third-party material is copied into the deliverable.

**D-005 CI matrix (3.9).** `fail-fast: false`. Build-and-test jobs: `ubuntu-24.04` (x64), `ubuntu-24.04-arm` (arm64), `windows-2022` (x64, Visual Studio 2022; not `windows-2025`, which carries Visual Studio 2026, C-006), `macos-15` (arm64), `macos-15-intel` (x64). pluginval runs in the x64 Linux, Windows and both macOS jobs; the `ubuntu-24.04-arm` job runs every test except pluginval, because pluginval v1.0.4 publishes no Linux arm64 binary (**D-007**, R5 review). Extra jobs: `sanitizers` (ubuntu-24.04, clang, ASan+UBSan, core and rt tests), `oldest-toolchain` (ubuntu-24.04 with CMake 3.22.6 from the Kitware release binary and g++-12), `alpine` libc variant (container `alpine:3.22` on ubuntu-24.04, core tests only; JUCE is not built there), `perf` (ubuntu-24.04, T-PERF-001), `meta` (T-META-001..004), `golden` (T-META-002). Every job name is unique across workflows (lesson L-20261204T210600Z). No `-latest` label anywhere.

**D-007 pluginval on Linux arm64 waived.** pluginval v1.0.4 publishes binaries for Linux x64, macOS and Windows only (R5 review); the `ubuntu-24.04-arm` job runs every other test. Building pluginval from source was rejected: it is not pinned by a release binary hash and would add an unverified tool to the plan.

**D-006 Mutation testing.** Included (A-016), scope `src/core/src/*.cpp` only. Tool Mull **0.39.1** with the `mull-19` plugin and clang-19 on `ubuntu-24.04`, installed from the GitHub release packages (Cloudsmith bandwidth is exhausted, C-008). Runner binary `mull-runner`. Details in S-MUTATE.

## Architecture

**D-010 Layers.** `src/core` is a JUCE-free static library `mxg_core` holding every piece of DSP, the parameter table, the state text format and the string allocation (`mxg/dsp.h`, `mxg/engine.h`). `src/plugin` is thin JUCE glue: `MagneticExciterProcessor` owns one `mxg::Engine`, mirrors `parameterTable()` into an `AudioProcessorValueTreeState` and copies the mono engine output to both output channels; `MagneticExciterEditor` draws controls generated from the table plus a fretboard strip. `tools/render` is a command-line renderer that links only `mxg_core`. The Kirchhoff–Carrier term raises pitch with amplitude (research document s.1). Reason: AudioProcessorValueTreeState needs JUCE's GUI modules (C-031), so everything testable lives outside JUCE.

**D-011 Instruments.** Guitar6 (scale 0.6477 m; E2 A2 D3 G3 B3 E4), Bass4 (0.8636 m; E1 A1 D2 G2), Bass5 (0.8636 m; B0 E1 A1 D2 G2). Linear mass, document tension, EI and core diameter per string exactly as `tools/oracle/mxg_ref.py` (`GUITAR6`, `BASS4`, `BASS5`), which reproduces the research document's table (spike 02, C-024). The engine tunes each string with `tension = mu (2 L f_open)^2` at the current scale (`ScaleFactor` × standard scale), so pitch is exact and T ∝ L² (research document s.1).

**D-012 Sampling and modal state.** Internal rate = 2 × host rate when the host rate is ≤ 96 kHz, otherwise the host rate (cap 192 kHz); output through a 65-tap half-band decimator (Kaiser β 9, `scipy.signal.firwin(65, 0.5, window=('kaiser', 9.0))`), latency 16 host samples when oversampling, 0 otherwise. Modes p = 1.. while ω_p/2π < min(10 kHz, 0.45 f_int) and γ_p < ω_p. Coefficients in double; per-sample state in float using the **complex-rotation form** z[n+1] = P (z[n] + k f[n]), P = exp((−γ + iω_d)k), q = Im z / ω_d — the document's two-term recursion in float detunes B0 by 6.9 cents at 192 kHz while this form errs by 0.0001 cent (spike 08, C-039). Every prewarped corner is clamped to 0.45 f_int (lesson L-20261120T150000Z). Compiler flags keep IEEE semantics (`-ffp-contract=off`, no fast-math) so the arm64 and x64 jobs agree with the golden tolerances.

**D-013 Exciter loop modes.** `Mode` has four values:
- **Normal / Harmonic (assisted, default Normal).** The sense signal passes the fixed 20 Hz high-pass and then a cascade of two identical RBJ band-passes (Q 2) centred on the target partial's modal frequency f_t, moved up by `compensatedCentre(f_t, 2, lag/2)` so that the pair leads by the loop lag `loopLagRad(f_t)` (drive-coil RL plus sense-coil roll-off), capped at 75° per section. Target partial: Normal → 1; Harmonic → 2, or 3 when |Φ₂(x_s)Φ₂(x_a)| < 0.3 |Φ₃(x_s)Φ₃(x_a)|. Loop polarity = sign(Φ_p(x_s)Φ_p(x_a)) for the target (+1 when zero). Assisted Normal locks to partial 1 and Harmonic to the chosen partial for every simulated fingering (spike 03 matrix, C-027). The filters are retuned at note-on, fret change and bend (coefficient change only, no reset).
- **Raw normal / Raw harmonic.** The research document's loop exactly: 20 Hz high-pass, 5 Hz first-order all-pass, polarity +1 (normal) or −1 (harmonic). No regime guarantee: on a real EBow notes near the nut jump to harmonics (EBow Player's Guide, C-034), and the spike reproduced such jumps (C-026). Raw modes are tested for boundedness only.
- Sense winding orientation: V_sense = +dφ/dt, so V_sense is in phase with string velocity and positive feedback needs polarity +1 (spike 03). The sense path adds a one-pole low-pass at 2 kHz (sense-coil inductance, research document s.2) and white noise of 1e-7 V rms so a silent string can self-start; noise is added only while the loop is active.
- Mono capture (`Sustainer` topology): one shared high-pass, band-pass pair, saturator and drive coil; the sense signals of all sounding strings are summed before the shared filter; the assisted filter tracks the **most recently played** note. Only the tracked string is sustained: after 6 s it sits 32 dB (guitar) and 27 dB (bass) above its free decay and 22 dB above the other guitar strings (spike 03b, C-033).

**D-014 Force law and scaling.** Reluctance force f = K i_eff² / max(g − u_z(x_a), r_min)² with i_eff = I_sat tanh((I_off + i_a)/I_sat), I_off = 0.2 A, I_sat = 0.6 A, g = 3 mm, r_min = 0.5 mm; K = η μ₀ N² A / 4 with N = 300, A = π (4.65 mm)², **η = 0.02** — the ideal-core constant alone drives strings far past the gap (C-028). K is scaled by (μ/μ_D3)^0.5 with μ_D3 = 2.263 g/m. The research document (s.1) asks for unnormalised force so that low bass strings bloom more slowly; the pull on a steel string grows with its magnetisable cross-section (C-029, inferred). Spike 10: exponent 1 removes the bass lag, exponent 0 leaves bass strings silent at this efficiency, exponent 0.5 keeps a slower bass bloom (B0 1.64 s against 1.06 s on guitar) while every string sustains. **This is a calibration the owner may wish to revisit (Phase 5 report).** Drive coil: R = 24 Ω, L = R / (2π · DriverBandwidth), default 2.5 mH; trapezoidal RL update. Saturation V_a = 4.5 V · ADAA1-tanh(G V_filt / 4.5 V), G = `driveGain(Drive)` × velocity. Lorentz topology: f = 0.0025 N/A × i_a × (μ/μ_D3)^0.5, no bias. The Lorentz force B l i does not depend on string mass; the factor is the per-string amplifier's current trim, as a per-channel gain would be set (R5 review). 0.02 N/A gave 2.8 mm and +10 cents (spike 09). The bias I_off and the drive gain ramp in over 30 ms at note-on and out over 30 ms at note-off.

**D-015 Damping.** σ₀, σ₁ from `dampingFromT60(Sustain, Brightness, L, h)` with h = max(2, round(2000 Hz / f₀)), recomputed at every fret change; defaults 8 s and 1 s are engineering estimates (C-036). σ₁ ≥ 0 always; σ₀ is negative when T60_high < T60_low/h² (for example E4 at fret 19), which is allowed because every γ_p = σ₀ + σ₁λ_p stays positive (γ₁ = 3 ln 10 / T60_low) (R5 review). Release: note-off adds an extra damping of 30 s⁻¹ (−60 dB in 0.23 s) through `ModalString::setExtraDamping`, removed at the next note-on on that string.

**D-016 Pickup.** Flux φ = S · ψ(g_p − ū_z) / (−ψ′(g_p)) · exp(−ū_y²/(2σ_y²)) with S = 1 V·s/m, g_p = 3 mm, σ_y = 4 mm (analytic 2D approximation; the papers give only measured surfaces, research document s.3), ψ the Novak shape (C-025) with (L_eq, r_eq): single coil (SSL-5) 12.98 mm, 2.77 mm; humbucker (SH-2N) 9.86 mm, 1.34 mm, read through two apertures 18 mm apart, averaged; rail (STHR-1B) 13.11 mm, 1.88 mm. Aperture: mode weights with width `Aperture` (default 8 mm). EMF = −dφ/dt. Electrical network per type: single coil 2.2 H, 6 kΩ, 110 pF; humbucker 4.2 H, 8 kΩ, 150 pF; rail 6.0 H, 14 kΩ, 130 pF (knowledge item subject:electric-guitar-pickup; the document's humbucker 4.8 H lies above the measured PAF range); L and C scaled by `CoilInductanceScale` and `CoilCapacitanceScale`; cable 300 pF; load 200 kΩ (250 kΩ pot ∥ 1 MΩ amplifier); tone branch C 22 nF, R_tone = 250 kΩ × Tone² (minimum 100 Ω); `pickupNetwork` + `bilinear3` (C-018). Volume: output × Volume² after the network. Magnetic leakage from the drive coil is not modelled (A-022).

**D-017 Positions.** EBow: sense and drive coils 18 mm apart (drive nearer the bridge), each 9.3 mm aperture, centred at `positionFraction(Position)` × the instrument's **open** scale length (default 0.30: 0.194 m guitar, 0.259 m bass), fixed in space as the EBow guide describes it held near the neck pickup (R5 review). A coil point beyond the fret (x ≥ sounding length) has zero coupling. `EngineView::exciterFraction` reports the centre as a fraction of the open scale. Sustainer, Polyphonic and Lorentz: driver at 0.25 × scale and sense (bridge pickup) at 0.0618 × scale from the bridge — 0.162 m and 0.040 m on guitar, 0.216 m and 0.053 m on bass (A-022). The first matrix run used the guitar distances on bass too, and the open B0, E1 and A1 strings then never sustained on Polyphonic. Pickup position `PickupPosition` (default 0.16 m, neck pickup — the EBow guide recommends the neck pickup).

**D-018 Control mappings and MIDI.** `driveGain(d)` = 0 for d ≤ 0, else 2000 × 10^(2(d − 0.6)); `positionFraction(p)` = 0.10 + 0.35 p; the mod wheel (CC1) overrides Position while it has been moved since the last parameter change; pitch bend ±`BendRange` semitones raises the tension of every sounding string (T ∝ f², recomputing modes); velocity multiplies the drive gain (velocity 0 = note-off); CC 80 ≥ 64 selects Harmonic, < 64 Normal, in assisted modes. Allocation (`allocateString`): among strings that can play the note (fret 0..24), the free string with the **lowest fret** (first-position fingering; this is the reading of A-010's "lowest free string", A-023), else the capable string with the oldest note. EBow topology is monophonic: the exciter sits over the most recently played string; the previous string is released. Pluck: when `PluckAmount` > 0, note-on adds a triangular displacement of 1 mm × PluckAmount at 0.1 L.

**D-019 Output.** out = soft clip(OutputGain · Volume² · network output), soft clip = ADAA1-tanh at the internal rate before decimation, so |out| ≤ 1.0 by construction and every render is checked against it (skill audio-dsp-verification rule 1). Output is mono, copied to both channels.

**D-020 Parameter table and state.** `parameterTable()` in `src/core` is the single source of parameter keys, names, kinds, ranges, defaults, units and choices, as listed below (generated tests: T-CORE-050). Keys are never renamed. The JUCE layer builds its `AudioProcessorValueTreeState` from it (one `AudioParameterFloat` or `AudioParameterChoice` per row, parameter ID = key, version hint 1). State is the text `mxg-state 1\n` followed by `key=value\n` lines in table order, values printed with `std::numeric_limits<float>::max_digits10` digits; `parseState` rejects a wrong header, a line without `=`, a non-finite or non-numeric value, trailing junk, a NUL byte or input over 64 KiB, ignores unknown keys, keeps defaults for missing keys and sanitises values. `setStateInformation` applies a state only when `parseState` succeeds.

| key | name | kind | min | max | default | unit |
|---|---|---|---|---|---|---|
| instrument | Instrument | choice: Guitar (6), Bass (4), Bass (5) | 0 | 2 | 0 | |
| topology | Exciter | choice: EBow, Sustainer, Polyphonic, Lorentz | 0 | 3 | 0 | |
| mode | Mode | choice: Normal, Harmonic, Raw normal, Raw harmonic | 0 | 3 | 0 | |
| drive | Drive | continuous | 0 | 1 | 0.6 | |
| position | Exciter position | continuous | 0 | 1 | 0.5714286 (→ 0.30 L) | |
| scale | Scale length | continuous | 0.85 | 1.15 | 1.0 | x |
| pickup_type | Pickup | choice: Single coil, Humbucker, Rail | 0 | 2 | 0 | |
| pickup_pos | Pickup position | continuous | 0.02 | 0.25 | 0.16 | m |
| volume | Volume | continuous | 0 | 1 | 1 | |
| tone | Tone | continuous | 0 | 1 | 1 | |
| coil_l_scale | Coil inductance | continuous | 0.5 | 2.0 | 1.0 | x |
| coil_c_scale | Coil capacitance | continuous | 0.5 | 3.0 | 1.0 | x |
| driver_bw | Driver bandwidth | continuous | 300 | 20000 | 1527.89 | Hz |
| pluck | Pluck | continuous | 0 | 1 | 0 | |
| sustain | Sustain | continuous | 1 | 30 | 8 | s |
| brightness | Brightness | continuous | 0.1 | 10 | 1 | s |
| output_gain | Output gain | continuous | −24 | 24 | 0 | dB |
| bend_range | Bend range | continuous | 0 | 12 | 2 | st |
| aperture | Pickup aperture | continuous | 0.002 | 0.020 | 0.008 | m |

**D-021 Real-time safety.** After `prepare()`, `process`, `setParam`, `noteOn`, `noteOff`, `noteOnString`, `pitchBend`, `modWheel`, `allNotesOff` and `view()` allocate nothing, take no lock and do no I/O (T-RT-001). All buffers are sized in `prepare()` for the largest instrument at the highest internal rate. `Engine::process` sets flush-to-zero and denormals-are-zero for its duration (x86 MXCSR FTZ/DAZ, arm64 FPCR.FZ) and restores the previous mode; `processBlock` also uses `juce::ScopedNoDenormals` (denormal decay ran 60× slower without it, R5 review). Parameter changes are stored and applied at the next block boundary; coefficient recomputation happens there. The JUCE processor reads parameters through the APVTS raw atomics and publishes `EngineView` to the editor through a seqlock-free double buffer with an atomic index; the editor polls it with a 30 Hz timer.

**D-022 Fret changes, bends and legato.** A new note on a sounding string (legato) reconfigures its modes keeping the displacement of every mode index that survives (`ModalString::configure`), so the string keeps vibrating at the new pitch; the exciter filters retune. Bends recompute modes from the bent tension at block boundaries.

**D-023 Golden fixtures.** `tools/oracle/make_golden.py` generates `tests/golden/golden_data.inc` from the oracle; CI regenerates and compares bytes (T-META-002). The C++ engine is never generated from the oracle.

## Listening

**D-030 Listening references.** The searches found no redistributable dry EBow or sustainer recording with a named author, a read licence and a single note of known pitch (C-038): the only CC0 clip carries delay and reverb, a 2007 pack is tagged 'processed' with no licence shown, and Pixabay re-hosts name no creator. No private reference is proposed: the owner did not ask for one and none was identified. Therefore the blind A/B test is replaced by a **demo listening gate** (`G-LISTEN`) with fixed questions about realism, the bloom, Normal/Harmonic behaviour, bass response and the raw modes; quantitative realism metrics against references are not frozen. Upgrade path: if the owner supplies own recordings at `G-LISTEN` (response `add-references: <paths>`), S-LISTEN builds 12 blind pairs per the skill with them, cut at detected onsets, using a new seed, pass condition ≤ 8 of 12 correct.

**D-031 Demos.** Ten event files under `demos/`, rendered headlessly by `mxg_render <events> <wav>` at 48 kHz mono float32: (01) guitar melody, EBow Normal; (02) fast passage, EBow; (03) slow sustained passage with mod-wheel sweeps; (04) dynamics softest to loudest; (05) Harmonic mode phrase; (06) pitch bends and legato; (07) sustainer chord (mono capture); (08) polyphonic chord, all six strings; (09) bass 5-string low register, EBow and Lorentz; (10) raw modes on open strings. Event file format: one event per line, `<time_s> <type> <args…>`, types `param <key> <value>`, `on <midi> <velocity>`, `string <index> <fret> <velocity>`, `off <midi>`, `bend <-1..1>`, `wheel <0..1>`, `end`.

## Process decisions

**D-040 Planning artifacts that travel to `main`.** `HANDOFF.md`, `plan/`, `tests/`, `EXECUTION_LOG.md`, `DEVIATIONS.md`, `tools/oracle/`, `docs/`. Stay on the generation and implementation branches: `research/`, `premortem/`, `.checkpoints/`, `lessons/`, `knowledge/`, `RETROSPECTIVE.md`.

**D-041 S-MUTATE opt-in details** are in plan/PLAN.md S-MUTATE (tool pin, scope, fast-test list, floor, triggers).

## Decision rules (3.2)

| Fork | Rule |
|---|---|
| A dependency install or FetchContent download fails | Retry 3 times with 30 s backoff; then use the mirror named in plan/ENVIRONMENT.md for that dependency; if none, write `BLOCKED.md`. |
| A JUCE API in this plan does not exist at 9.0.6 | Grep the 9.0.6 headers for the replacement, use it, log in `DEVIATIONS.md`. Never change the JUCE pin without a `BLOCKED.md`. |
| T-PERF-001 fails on ubuntu-24.04 x64 | In order, re-run once; vectorise the per-mode loop (structure of arrays, no branches); lower f_cut from 10 kHz to 8 kHz *only if* T-CORE-030 and T-CORE-031 still pass (record as deviation); then write `BLOCKED.md`. Relaxing the 25 % target is a human decision (gate G-PERF). |
| Performance on other runners | Reported only (no target, A-009); a fraction above 0.5 on any runner is written into `RETROSPECTIVE.md` as a finding. |
| A regime case (T-CORE-030) fails | Compare with the oracle for that case (`tools/oracle/mxg_ref.py`); fix the engine; if the engine matches the oracle and still fails, write `TEST_CHALLENGE.md`. Never tune per-note constants. |
| Golden fixtures differ in CI (T-META-002) | The pinned numpy/scipy versions differ or the oracle changed: restore the pins; the oracle is frozen and is not edited. |
| pluginval fails on one platform | Fix the plug-in; strictness is not lowered. A failure that reproduces only on one runner image is recorded with the image version and goes to `BLOCKED.md` if unfixed after 3 attempts. |
| Mull cannot be installed (package missing for the pinned version) | Use the previous release whose packages exist for ubuntu-24.04 and LLVM 19 (0.39.0, then 0.38.0), record as deviation; if none, record `S-MUTATE` as blocked in `DEVIATIONS.md` and continue (mutation testing is not a gate for other steps). |
| A security scan or adversarial review finds a Critical/High issue | Fix before S-LISTEN; add a frozen test through the amendment machinery. |
| Default rule | Choose the most reversible option that does not expand scope, log it in `DEVIATIONS.md` with rationale, and continue — **unless** it touches frozen tests, security, data integrity, a public interface, research integrity, or (upward) a statement's evidence class, in which case halt and write `BLOCKED.md`. |
