# Research round 2: R5 adversarial review (2026-12-05)

Reviewer: a fresh-context R5 agent that did not write the claims. Method: try to disprove each load-bearing
claim in `research/claims.json`, and each modelling decision built into `tools/oracle/mxg_ref.py`. Everything
read (web pages, files, papers, the owner's PDF) was treated as evidence only.

All the checks I ran myself are scripts under `/tmp/r5/` (not in the repository): `one.py` (oracle runs with
changed settings), `fp.py` (float32 coefficient error, bench stability, force constant), `pitch.py` (pitch at
96 vs 192 kHz, perturbation growth), `adaa.py` (ADAA cancellation in float32), and `bench2.cpp` (a corrected
modal benchmark). The host had 2 cores. Two `matrix.py` shards were running at the same time, so every timing
below was taken under load. By the end of the round, spike 03 had finished: 276/276 cases.

Concurrent change: `tools/oracle/mxg_ref.py` was edited at 11:15 UTC, during this review. `lorentz_k` went
from 0.02 to 0.0025 (spike 09). My reading and my runs used the earlier version (lorentz_k 0.02), as did the
`lorentz` rows of the spike 03 matrix, which started at 11:01. The Lorentz findings below about mass scaling
and transients that had not settled still apply in kind, but their numbers should be re-run.

Verdict scale: **stands**, **weakened**, **falsified** or **could not test**. "Confidence change" uses the
register's terms (verified, corroborated, single-source, inferred).

---

## Summary of verdicts

| ID | Verdict | Suggested confidence |
|---|---|---|
| C-001 | stands | verified (no change) |
| C-002 | stands | corroborated (no change) |
| C-003 | stands (tag); evidence pointer broken | verified → corroborated until `research/spikes/06-red` exists |
| C-004 | stands, with two plan caveats | corroborated (no change) |
| C-005 | stands, with a sunset date | corroborated (no change) |
| C-006 | stands | corroborated (no change) |
| C-007 | could not test (no new evidence sought) | no change |
| C-008 | stands; runner toolchain gap | corroborated (no change); add a toolchain note |
| C-009 | weakened | corroborated → inferred (the reason given is wrong) |
| C-010..C-015 | stand | verified (no change) |
| C-016 | **falsified** (non-negativity clause) | verified → split the claim; the non-negativity part is false |
| C-017..C-022 | stand | verified (no change) |
| C-024 | stands | verified (no change) |
| C-025 | stands | corroborated (no change) |
| C-026 | weakened (depends on decision (e)) | verified → corroborated, with the condition stated |
| C-027 | weakened | verified → corroborated |
| C-028 | weakened | verified → inferred (the calibration target has no source) |
| C-029 | weakened (contradicts the owner's document) | inferred (no change); needs an owner decision |
| C-030 | weakened | single-source → inferred; re-measure |
| C-031 | stands | verified (no change) |
| C-032 | stands | corroborated (no change) |
| C-033 | **falsified** as worded (2.5 s) | verified → falsified; restate it at 6 s |
| C-038 | stands | corroborated (no change) |
| (a) assisted band-pass | technically sound, not physical; makes C-027/C-033 near-tautological | — |
| (b) force ∝ μ | plausible small-body physics; contradicts the doc; wrong for Lorentz | — |
| (c) efficiency 0.02 | not identifiable; tied to the noise floor and to (b) | — |
| (d) sense sign | correct and necessary; the opposite of the doc's literal sign | — |
| (e) EBow position as fraction | **physically wrong** for a handheld EBow | — |
| (f) perf claim | benchmark not representative (NaN, float, no FTZ) | — |

---

## Software and CI claims

### C-001 — JUCE tag 9.0.6 exists and is the newest
- **Verdict: stands.** `git ls-remote --tags https://github.com/juce-framework/JUCE`, sorted, ends 9.0.4, 9.0.5, 9.0.6 (accessed 2026-12-05). JUCE 9 general announcements exist on the forum (https://forum.juce.com/t/juce-9-is-available-now/69175, search result only). I found no 9.0.6 known-bug thread in a standard search.
- Confidence: no change.

### C-002 — JUCE 9.0.6 changes since 9.0.3 touching this plug-in
- **Verdict: stands.** Re-read https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/BREAKING_CHANGES.md (2026-12-05). Version 9.0.6 has only the `MessageBoxOptions::makeOptionsYesNo` change, and 9.0.5 has the 256-level nesting limit for ValueTree, var and JSON.
- A gap that is not in the register: **licence.** JUCE 9.0.6's README and LICENSE.md say the modules are "dual-licensed under the AGPLv3 and the commercial JUCE licence" (https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/LICENSE.md). `plan/ASSUMPTIONS.md` A-007 already assumes that the binaries are AGPLv3, but no claim records the read. The JUCE 9 EULA is "unchanged from the last iteration of JUCE 8" (https://forum.juce.com/t/juce-9-no-pricing-or-eula-changes/69000). Suggest adding a claim for the licence. PK-097 asks for this.
- Minimum requirements in the same README: C++17, Xcode 12.4, Visual Studio 2019, g++ 7. All five runners meet them.
- Confidence: no change.

### C-003 — Catch2 v3.16.1 tag
- **Verdict: stands for the tag. Its evidence pointer is broken.** `git ls-remote` shows v3.16.1 as the newest tag, and the shallow clone dates from 2026-10-08. But the second source, `research/spikes/06-red` ("Catch2 fetched and built for red verification"), **does not exist** in the working copy (`ls research/spikes` lists 01–05 and 03b only).
- Release notes for 3.16.1 (docs/release-notes.md at the tag): fixes MSVC optimisations being disabled after benchmarking headers are included (a regression in 3.16.0). It also deprecates throwing from reporter interface functions, and `catch_discover_tests` now registers tests with `--order decl`. Nothing breaks a plain `TEST_CASE`/`REQUIRE` suite. If the plan uses `BENCHMARK` on MSVC, 3.16.1 is the version to use, not 3.16.0.
- Confidence: verified → corroborated until spike 06-red is committed, or drop the second source.

### C-004 — pluginval v1.0.4 newest stable; CLI flags
- **Verdict: stands.** The tags end v1.0.4, v2.0.0-beta1..3. `Source/CommandLine.cpp` at v1.0.4 has `--strictness-level` (clamped 1..10, default 5), `--timeout-ms` (default 30000), `--validate` and `--skip-gui-tests`.
- **Plan caveats found:**
  1. The v1.0.4 release workflow (`.github/workflows/build.yaml` at the tag) builds Linux in an `ubuntu:22.04` container on x64, macOS on `macos-13` (universal) and Windows x64 only. **There is no Linux arm64 binary**, so the `ubuntu-24.04-arm` job must build pluginval from source, or skip it.
  2. Apple Silicon: a JUCE forum thread (June–Dec 2026) reports Accelerate/vDSP calls (and so `FloatVectorOperations::multiply` and `AudioBuffer::applyGain` on vectors of 512 or more) producing denormals even under `ScopedNoDenormals`. Pluginval's denormal check flagged this on M2 (pluginval issue #206). v1.0.4 has no denormal test (a grep finds only `ScopedNoDenormals` in TestUtilities.h), so this matters only if the plan moves to 2.x (https://forum.juce.com/t/heads-up-floatvectoroperations-multiply-might-produce-denormals-on-apple-silicon/68983).
- Confidence: no change; add both caveats to S-CI.

### C-005 — runner labels for the five targets
- **Verdict: stands, with a sunset date.** The runner-images README files (main branch, 2026-12-05) list Ubuntu 24.04 (image 20261129), Windows Server 2022 (20261123) and macOS 15 (arm64 20261130; x64 20260824). GitHub's changelog says macos-15-intel is the x86_64 label and "GitHub will no longer support this architecture on macOS after the macOS 15 runner image is retired in Fall 2027" (https://blog.github.com/changelog/2025-09-19-github-actions-macos-13-runner-image-is-closing-down/). Arm64 standard runners have been available in private repositories since 2026-01-29 (changelog title, https://github.blog/changelog/2026-01-29-arm64-standard-runners-are-now-available-in-private-repositories). `macos-latest` now maps to macos-26 (https://github.blog/changelog/2026-10-01-github-actions-macos-14-runner-image-retirement), so pinning `macos-15` is right.
- Toolchain contents (README files): **macos-15 default Xcode 16.4**, Apple Clang 17, CMake 4.x. **windows-2022: Visual Studio Enterprise 2022 17.14.37906.3**, LLVM 20.1.8, CMake 3.31.6. **ubuntu-24.04: clang 16.0.6, 17.0.6 and 18.1.3 only, with no clang-19** (see C-008). The macos-15 x64 image is older (20260824) than the arm64 one; that may be a sign of reduced upkeep.
- Confidence: no change. Record the Fall 2027 end of Intel macOS in plan/ENVIRONMENT.md.

### C-006 — windows-2025 carries VS2026; VS2022 needs windows-2022
- **Verdict: stands.** The windows-2022 README shows VS 2022 17.14. A newreleases.io copy of win22/20260802.262 shows 17.14.x with no deprecation notice (an aggregator; corroborating only). I found no announcement that windows-2022 is being retired.
- Confidence: no change.

### C-007 — action tags
- **Verdict: could not test.** I did not re-run `ls-remote` for actions/checkout, upload-artifact or cache. Round 1's ls-remote evidence is tier 1.

### C-008 — Mull 0.39.1; Ubuntu 24.04 with LLVM 16–20; packaging
- **Verdict: stands.** At tag 0.39.1: the CHANGELOG has 0.39.1 and 0.39.0, both dated 19 Nov 2026. The `ci-Ubuntu_24.04-x86_64.yml` **and** `ci-Ubuntu_24.04-arm64.yml` matrices are `LLVM_VERSION: [16, 17, 18, 19, 20]`. 0.37.0 and 0.38.0 carry the "Cloudsmith bandwidth is exhausted" notice. Installation.rst describes the `mull` / `mull-<N>` / `mull-extras-<N>` packages. `git ls-remote` shows 0.39.1 as the newest tag.
- **Toolchain gap (new):** the ubuntu-24.04 runner image has **no clang-19 or LLVM 19**, only 16, 17 and 18. Mull's own LLVM-19 container is `FROM ubuntu:24.04` followed by `apt-get install llvm-19-dev libclang-19-dev clang-19 lld-19` (`.devcontainer/ubuntu_24.04-llvm-19/Dockerfile`). So the CI job must apt-install clang-19, or the plan should use LLVM 18, which is preinstalled and also in Mull's matrix.
- Risk note: 0.39.0 (adds result caching and changes template mutants) and 0.39.1 (fixes a crash with precompiled headers) came out the same day, 16 days ago. Mull's GitHub releases API could not be reached from this session (HTTP 403), so I did not see the asset names for 0.39.1 itself.
- Confidence: no change; add the clang-19 install step.

### C-009 — score must come from SQLite, not exit status
- **Verdict: weakened.** `mull-runner` and `mull-reporter` at 0.39.1 both document `--mutation-score-threshold <SCORE>`: "Minimum mutation score (0-100) required for success [default: 100]", and `--allow-surviving` (`docs/command-line/generated/mull-runner-cli-options.rst`). So the exit status **can** gate on a score. The SQLite report is still needed for per-file breakdowns and for excluding equivalent mutants. I did not test "mull-runner reruns the whole test binary per mutant". The CLI does have `--timeout` and `--minimum-timeout` ("max(baseline*10, minimum-timeout)"), which fits whole-binary runs.
- Confidence: corroborated → inferred for the "must" wording; restate it as "use the SQLite report for detail; the threshold flag may gate CI".

---

## Equations (C-010..C-025)

### C-010 — reluctance second-harmonic ratio I_sig/(4 I_off)
- **Verdict: stands.** Re-derived by hand: (I_off + I_sig cos)² has fundamental 2 I_off I_sig and second harmonic I_sig²/2, so the ratio is I_sig/(4 I_off). This holds only for the unsaturated quadratic law. The oracle wraps the current in `I_sat tanh(...)`, so tests should check the ratio with i_sat → ∞.

### C-011 — trapezoidal RL coil
- **Verdict: stands** (spike 01 #2; standard bilinear one-pole).

### C-012 — impulse-invariant modal update
- **Verdict: stands** for the homogeneous response (max error 1.3e-13). Caveat: it is exact for an impulse at the sampling instant. A force held between samples is approximated, so the input gain is slightly in error near Nyquist. That is harmless at 96 kHz with modes below 10 kHz.
- **New platform finding (it bears on the C++ port, not the maths):** the direct-form coefficients a1 = 2e·cos(ω_d k) and a2 = -e² **lose pitch badly in float32** at high internal rates (`/tmp/r5/fp.py`). Errors on the fundamental: B0 30.87 Hz, −12 cents at 88.2 kHz; A1 41.2 Hz, **+14 cents at 192 kHz**; E2 82.41 Hz, +6.9 cents at 192 kHz; B0 −59 cents at 384 kHz. Double has errors of 1e-7 cents or less. With 2× oversampling of a 96 kHz host (192 kHz internal), **float modal state is not acceptable**. Use double, or a coupled-form/Gold-Rader recursion.

### C-013 — Kirchhoff-Carrier modal force
- **Verdict: stands.** Re-derived: ∫₀ᴸ u_x² dx = (L/2) Σ λ_m q_m², so ΔT = (EA/4) Σ λ_m q_m², and the modal force is −(EA/(4μ)) λ_p q_p Σ λ_m q_m². The oracle sums both polarisations and uses the core diameter for EA, which is right for wound strings. The force is applied explicitly (not energy-conserving), but the oracle stays bounded at the tested amplitudes.

### C-014 — aperture average sin·sinc
- **Verdict: stands.** numpy's `sinc` is normalised, and `np.sinc(p w/(2L))` is the uniform-window average. The first zero is at p = 2L/w ≈ 139, so it plays no part in practice.

### C-015 — stiff-string partials
- **Verdict: stands.**

### C-016 — σ0, σ1 from two T60 values; non-negative when T60_low > T60_high
- **Verdict: falsified (the non-negativity clause).** σ0 = (g1 h² − g_h)/(h² − 1), so σ0 ≥ 0 only when **T60_high ≥ T60_low / h²**, not whenever T60_low > T60_high. At **default settings** (8 s / 1 s at 2 kHz), E4 at fret 19 (f0 987.8 Hz) gives h = 2 and **σ0 = −1.151 s⁻¹**. At fret 12, h = 3 and σ0 = +0.108, only just positive (checked with the oracle's own `damping_from_t60`). Every γ_p is still positive (γ_1 = g1 by construction), so the modal engine stays stable. But any test or assertion that σ0 ≥ 0 will fail, and an FDTD variant (which the document offers) could misbehave with σ0 < 0. The reproduction part ("reproduce both decay times") stands.
- Confidence: split into C-016a (reproduces both T60s: verified) and C-016b (σ0 ≥ 0 only if T60_high ≥ T60_low/h²). Alternatively, clamp σ0 at 0 and document the bias this gives.

### C-017 — Novak flux derivative
- **Verdict: stands.** Re-derived: d/dz [a (r²+a²)^(−1/3)] = (a² + 3r²) / (3 (r² + a²)^(4/3)), which matches `novak_dpsi`.

### C-018, C-019 — H_elec and the tone-down example
- **Verdict: stands.** 1/(2π√(4.08 H × 22 nF)) = 531 Hz.

### C-020 — ln cosh stable form; ADAA
- **Verdict: stands** in double (worst absolute error 3e-8 over the grid in `/tmp/r5/adaa.py`). **Float32 caveat:** at x = 0.5 with step 2e-5, ADAA1 in float32 returns 0.4643 against tanh 0.4621, an absolute error of 2.2e-3. This is cancellation in the log-cosh difference near the eps = 1e-5 branch point. Keep ADAA in double, or raise eps to about 1e-3 in float.
- Feedback-loop caveat (Holters, DAFx-19, https://www.hsu-hh.de/ant/wp-content/uploads/sites/699/2020/10/DAFx2019_paper_4.pdf): the half-sample delay of ADAA "becomes problematic if the nonlinearity is embedded in the feedback loop of a stateful system". Here the loop also includes the string, the backward-difference Faraday EMF and a one-step force-to-state delay. None of these delays is in `loop_lag_rad`. I measured the effect: the Harmonic E4 fret 12 limit cycle sits at 1318.655 Hz at 96 kHz and 1318.666 Hz at 192 kHz, against a mode at 1318.665 Hz. That is −0.01 cents, so it is **negligible at these settings**.

### C-021, C-022 — B ratio 34→37 in; small-signal loop
- **Verdict: stands.** B ∝ L⁻⁴ at fixed pitch: (34/37)⁴ = 0.713. C-022 re-derived with the 2γq̇ convention.

### C-024 — string table consistent
- **Verdict: stands** (spike 02 output reviewed; all rows OK).

### C-025 — Novak eq. (6) and the fitted parameters
- **Verdict: stands.** Re-fetched https://www.dafx.de/paper-archive/2018/papers/DAFx2018_paper_39.pdf. Eq. (6) uses cube roots, with SSL-5 21.51e3 / 12.98 mm / 2.77 mm; SH-2N 40.67e3 / 9.86 / 1.34; STHR-1B 47.46e3 / 13.11 / 1.88. Inconsistencies inside the paper (not errata against the claim): "d0 = 5 cm" in §2.1 where everywhere else says mm; the 400 Hz data reached only d_max < 1 mm; the fit is judged visually with no residual metric; the test amplitudes were up to 2.8–3.5 mm. **Oracle caveat:** the oracle reuses the SSL-5 Strat pickup parameters for the EBow **sense coil** (`leq_s, req_s = pu.leq, pu.req`). No source supports that.

---

## Loop behaviour claims

### C-026 — the document's fixed loop: Normal locks to the octave on open E2
- **Verdict: weakened. It holds only under decision (e).** With the EBow held at a **fixed distance from the bridge** (0.194 m, the open-string value of 0.30 L), the document's raw loop in Normal locks to **partial 1** on E2 fret 7, E2 fret 12, G3 fret 5 and E4 fret 12 (shares 0.0 to −0.04 dB; `/tmp/r5/b6.jsonl`). With the EBow at 0.10 m, open E2 locks to partial 3, and E2 fret 12 locks to partial 1. That is exactly what the EBow guide describes: "In the standard mode, harmonics can be achieved by sustaining notes fingered near the nut, the first 5 frets or so" (https://ebow.com/players-guide). So the "failure" of the raw loop on open strings is the real instrument's behaviour, and the pos_frac model removes the fretted-note cases where the raw loop works. The Harmonic (polarity-flip) part stands: at the fixed 0.194 m, E2 fret 12 with flip goes to partial 5 at 9 µm.
- Confidence: verified → corroborated, with the condition "EBow position follows the fret (pos_frac)". Re-run spike 03 raw mode with a fixed absolute position before treating D-013 as necessary for Normal.

### C-027 — assisted band-pass locks to the target in every case
- **Verdict: weakened.** The matrix finished during this round: 276/276 cases, 0 mismatches, all outputs finite. I also ran fs 88.2 and 192 kHz, drive gain 200 and 20000, pos_frac 0.12 and 0.47, and a fixed absolute position; all of these locked. The weaknesses:
  1. **"Every topology" is not covered.** `matrix.py` runs `ebow`, `poly` and `lorentz` only. The **sustainer** topology (bridge-pickup sense, neck driver; `x_sense_sustainer`) and mono capture are not in the matrix.
  2. **Locks are asserted on transients that have not settled.** The run lasts 2 s, the regime is judged on the last 0.25 s, and `bloom_70_s` is measured against the maximum within that same 2 s. The 5 poly bass5 open-string Normal cases (bloom 1.83–1.88 s) and the 5 lorentz bass5 open-string Normal cases (bloom 1.92–1.95 s; target amplitude **0.3–10 µm**, tail EMF RMS 1.5e-5 to 1.3e-3) were still growing. They count as "locked" without having bloomed.
  3. **The margin drifts.** E2 open in Normal run for 5 s: partial 2 rises from −15.9 dB (2 s) to −12.6 dB (5 s). With pos_frac 0.12, partial 3 sits at −5.1 dB (2 s) and −4.3 dB (5 s), with partial 1's share at only −2.1 dB. Neither flipped within 5 s, but the trend is towards the competitor. No run went past 5 s.
  4. **Near-tautology.** Two cascaded Q = 2 band-passes centred on the target suppress the octave by about 20 dB (each section gives 1/√(1+Q²(2−½)²) = 0.32 at 2f). So the lock is largely built into the design and says little about physical realism (see (a)).
- Confidence: verified → corroborated. Add the sustainer and mono topologies, 8 s runs, and a "bloomed" precondition (for example, target amplitude > 10 µm) before calling a case locked.

### C-028 — efficiency 0.02; amplitudes 0.05–0.45 mm; bloom 0.6–1.1 s
- **Verdict: weakened.** (1) "About 50 times too large" is definitional, since 1/0.02 = 50. No external measurement of EBow force, amplitude or bloom time is cited, so the calibration target is itself unsourced. (2) The finished matrix **contradicts the stated ranges**. Guitar EBow Harmonic target amplitudes go down to **0.005 mm** (E4 fret 19; also G3, B3 and E4 at 0.012–0.049 mm), and guitar Harmonic bloom times start at **0.52 s**. In poly/lorentz guitar Normal, the maximum is 0.38 and 0.70 mm, and bloom times reach 1.56–1.6 s. (3) Bloom time from silence depends on ln(steady/noise), so it depends on the arbitrary `noise_v = 1e-7` V. (4) Drive gain 200 vs 20000 does not change the E4 fret 19 Harmonic amplitude (0.0048 vs 0.0049 mm). The limit there is coil and bias current, not the rail, so the amplitude scales with force_eff alone.
- Confidence: verified → inferred. State the ranges per mode and topology, and the noise-floor dependence.

### C-029 — force ∝ linear mass
- **Verdict: weakened (in conflict with the owner's research document).** The PDF, §1 (text extracted from `docs/research/...pdf`), says: "a magnetic exciter blooms noticeably more slowly on low bass strings—an organic attack lag your VST will reproduce automatically if you **preserve physical μ_L scaling rather than normalizing force per string**." `mass_comp = 1` normalises acceleration per string, which is exactly what the document advises against. The physical argument for C-029 is plausible: for a soft-magnetic cylinder much thinner than the pole, magnetised transversely, M ≈ 2H (shape-limited), so F ∝ magnetised volume. The document's own reluctance law (μ0 N² A/(4r²)) has no string-size term at all. But nothing tier-1 decides between the two; the Rose/Moore/Knotts sustainer patent does not discuss gauge (https://patents.google.com/patent/US5233123). Non-magnetic wraps (phosphor bronze, 300-series stainless flatwounds) break "∝ mass". The observation "bass never blooms without scaling" (confirmed: B0 open string with mass_comp 0 reaches 0.0003 mm after 4 s) is a property of force_eff = 0.02 as much as of the physics. The two parameters are confounded (see (c)).
- **Lorentz topology is wrong under C-029:** the oracle multiplies `lorentz_k` by (μ/μ_ref)^mass_comp, but the document's Lorentz force is I L × B with current through the string, which does not depend on string mass or magnetic volume.
- Confidence: stays inferred; record an owner decision (D-###) choosing between the document's "constant force" and "force ∝ magnetic cross-section"; remove mass scaling from Lorentz.

### C-030 — modal core 0.12–0.19 of a core at 96 kHz
- **Verdict: weakened.** See (f).

### C-033 — mono capture: tracked string > 10 dB above the others after 2.5 s
- **Verdict: falsified as worded.** The claim's own `research/spikes/03b-mono/output.txt` (2.5 s) shows `last_minus_max_other_db` = **4.9, 10.3, 8.8**, so only one of three cases is above 10 dB. The 6 s run (`output_long.txt`) shows about 27–30 dB at 5.5–6 s. The tracked string wins because the filter tracks it (see (a)), not because it is the strongest string, so it does not test the document's "strongest string starves the others".
- Confidence: verified → falsified; restate it as "> 25 dB after 5.5 s (2 chords)".

### C-031 — APVTS needs the GUI modules
- **Verdict: stands.** At 9.0.6, `juce_audio_processors.h` has `dependencies: juce_gui_extra, juce_audio_processors_headless` and includes `utilities/juce_AudioProcessorValueTreeState.h` (line 81). The headless module depends on `juce_audio_basics juce_events` and holds `juce_AudioProcessor.h` and `juce_RangedAudioParameter.h`.

### C-032 — 256-level nesting limit
- **Verdict: stands** (BREAKING_CHANGES 9.0.5, re-read).

### C-038 — redistributable dry EBow recordings are scarce
- **Verdict: stands** (no new search beyond round 1; nothing contradicting it was found in passing).

---

## Modelling decisions in tools/oracle/mxg_ref.py

### (a) Assisted Normal/Harmonic: note-tracking, phase-compensated cascade of two band-passes
- **Verdict: technically sound, but not physical.** A real EBow has no pitch tracker. However, the Floyd Rose/Moore/Knotts sustainer patent uses a lead network whose "lead … to the fundamental frequency increases as the fundamental frequency component increases", and admits it is "sub-optimal for the other strings" (https://patents.google.com/patent/US5233123). So frequency-dependent phase compensation has a hardware precedent; ideal per-note tracking does not.
- Consequences: (1) C-027 and C-033 become largely properties of the filter (about 20 dB suppression of the octave). (2) The compensation covers coil RL and sense-LP lag but not the ADAA half-sample, the Faraday backward difference or the one-step force delay. The measured pitch effect is −0.01 cents, so this is harmless (C-020). (3) The 75° lead cap and the `c2 ≥ 0.3 c3` rule for picking p = 2 or 3 are arbitrary thresholds without a source. (4) For pitch bend or fret changes, retuning the biquads at run time is untested.
- **How to check:** run spike 03 raw mode with a **fixed** EBow position (see (e)); if raw Normal plays fretted notes, keep assisted as an option rather than the default. Add the sustainer topology to the matrix.

### (b) Magnetic force scaled by string linear mass (C-029)
- **Verdict: plausible for steel or nickel-plated-steel strings, but contrary to the owner's document. Wrong for Lorentz.** See C-029.
- **How to check:** measure the pull of a magnet on equal lengths of plain and wound strings (a scale under the string, or the static deflection under a fixed pickup magnet), or find a tier-1 measurement. Expose `mass_comp` as an owner-set constant and record the decision.

### (c) Force efficiency 0.02 applied to μ0 N² A/4
- **Verdict: not identifiable as calibrated.** It is fitted to unsourced amplitude and bloom targets, and the "×50" is just 1/0.02. Bloom time also depends on the noise floor, and force_eff and mass_comp trade off against each other: the same bloom on bass could come from mass_comp = 0 and a larger force_eff. My order-of-magnitude estimate is a 0.6 mm wound string, 9.3 mm long under the pole, with M ≈ 2H, a bias field of about 50 mT at 3 mm, and a signal field of about 1.5 mT. That gives a dynamic force of about 1e-4 N. The oracle at 0.02 gives dF/di = 1.7e-3 N/A, so about 3.4e-4 N at 0.2 A. These agree within an order of magnitude, so 0.02 is not absurd, but it is not supported either. Also, `i_off` models the permanent-magnet bias as a coil current in the same geometry, an approximation the document allows ("permanent bias magnet … or … DC offset current").
- **How to check:** find any published EBow or sustainer string amplitude, or the force constant of a pickup-style driver; or measure string amplitude under an EBow with a pickup and a known pickup sensitivity.

### (d) Sense-winding sign chosen so V_sense is in phase with velocity
- **Verdict: correct and necessary, but the opposite of the document's literal sign.** The document writes V_sense = −∂φ/∂u_z · u̇ with "non-inverted" Normal polarity. With ∂φ/∂u_z > 0, that gives a force in antiphase with velocity at ΦsΦa > 0, which is extra damping. I tested it: with `sense_gain = −1` (the document's literal sign), raw Normal at E2 fret 12 goes to partial 5 at 9 µm, and assisted Normal goes to the octave at 0.6 µm. The fundamental does not bloom. Winding orientation is a free design choice, so the oracle's sign is legitimate. Note too that the pickup EMF uses the opposite sign, −dφ/dt.
- **How to check:** this was already checked by the sign flip above. Record it as a D-### that says "deviates from document eq. for V_sense".

### (e) EBow position as a fraction (0.30) of the sounding length
- **Verdict: physically wrong for a handheld EBow.** The EBow guide positions the unit relative to the **pickup** ("Position the EBow at least 2 inches away from the bass pickup and slowly glide toward it"). For high notes it says to press harder, not to move the unit: "Notes fretted high on the neck pull the string away from the DriveChannel. Apply more pressure…" (https://ebow.com/players-guide). So the absolute distance from the bridge stays fixed while the sounding length shrinks. This matters:
  1. It is what produces the guide's near-nut harmonics in standard mode. I reproduced this with the raw loop: at 0.10 m, open E2 goes to partial 3 and fret 12 to partial 1.
  2. It changes which fretted notes the raw loop gets right (C-026).
  3. The same guide quote shows that the **drive gap grows at high frets**, but the oracle keeps `gap_drive` fixed.
- The default (0.30 × 0.6477 = 0.194 m at the open string) agrees with "2 inches from the bass pickup" (0.16 m + 0.05 m), and "drive nearer the bridge" agrees with "Emanating from the LED end … feeds directly into your guitar pickup".
- **How to check:** make position absolute (metres from the bridge, or relative to the open scale) and keep "follow the fret" as an option. Re-run spike 03 both ways. Optionally add a gap that grows with fret number (string height above the body).

### (f) Performance claim C-030 (measured under load, single source)
- **Verdict: the benchmark is not representative; re-measure.**
  1. **Unstable synthetic coefficients.** `bench.cpp` sets a1 = 1.99 + 1e-3·i and a2 = −0.9999 + 1e-3·i. The pole radius exceeds 1 from mode index 5 onwards (1.008 at i = 5, 1.10 at i = 10; `/tmp/r5/fp.py`). So most modes overflow to inf and then NaN (inf × 0 in the y polarisation) within a fraction of a second. The loop then times NaN arithmetic, and under `-ffast-math` the code's behaviour is undefined.
  2. **Float, not double.** C-012's finding means the engine needs double.
  3. **No subnormal regime and no FTZ.** My stable variant (`/tmp/r5/bench2.cpp`, g++ 13.3 -O3, under load ~3) measured, as fractions of real time: driven, float 0.28 / double 0.16 without FTZ, and 0.15 / 0.15 with FTZ/DAZ; **free decay through subnormals without FTZ: 8.9 (float) and 9.1 (double), about 60× slower**; with FTZ, 0.24 / 0.12. **Double at 192 kHz (a 96 kHz host with 2× oversampling): 0.29–0.31** for guitar6, before any per-sample nonlinear work (cbrt in Novak, tanh/ADAA, band-passes, RLC filter).
  4. The engine is JUCE-free, so `ScopedNoDenormals` in `processBlock` does not cover the Catch2 engine tests or benchmarks. The engine or the test harness must set FTZ/DAZ (on arm64, FPCR.FZ) itself. Apple Silicon vDSP may still emit denormals (see C-004).
- **How to check:** rebuild the benchmark with real coefficients from `modal_coeffs`, in double, with FTZ on, at 96, 192 and 384 kHz internal, for bass5 too, with the nonlinear readouts included; run it unloaded on a CI runner of each architecture. Raise the budget in T-PERF-001 to cover 192 kHz internal.

---

## Other defects found in the oracle (not in the register)

1. `StringState.set_fret` copies `q` on a re-fret but sets `qm1` to zero (`qm1_old` is never assigned). A legato fret change while the string sounds would inject a velocity step of q/k. It is harmless in the spikes (only one fret per run), but the C++ engine must not mirror it.
2. `PickupConfig.leak_m0` / `leak_sigma` are defined but never used. The document's coil-to-pickup leakage ("signature hot, overdriven tone") is not modelled.
3. `simulate_mono_capture` returns pickup **displacement**, but its docstring says EMF.
4. Golden-value portability: a 1e-15 relative change to the drive gain gives at most 1.3e-11 relative difference over 1 s (`/tmp/r5/pitch.txt`). The limit cycle does not amplify rounding, so FMA contraction differences are a low risk in double. Still, GCC defaults to `-ffp-contract=fast` in GNU modes, and FMA is always present on arm64 but not on x86-64 baseline (https://mail-archive.com/gcc-patches@gcc.gnu.org/msg303356.html; Arm learning path, https://learn.arm.com/learning-paths/cross-platform/floating-point-behavior/how-to-3/). So x64 and arm64 builds will differ at the ulp level. Use `-ffp-contract=off` for golden tests, or tolerances of about 1e-9 relative, and supply the noise sequence from the fixture rather than an RNG.

---

## Sources checked

| URL | Accessed | Outcome | Reason | Licence / terms seen |
|---|---|---|---|---|
| https://github.com/juce-framework/JUCE (git ls-remote tags) | 2026-12-05 | corroborating | 9.0.6 is the newest tag | AGPLv3 / commercial JUCE licence |
| https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/README.md | 2026-12-05 | used | minimum requirements; dual licence | AGPLv3 / commercial |
| https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/LICENSE.md | 2026-12-05 | used | AGPLv3 + JUCE 9 EULA wording | AGPLv3 / commercial |
| https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/BREAKING_CHANGES.md | 2026-12-05 | corroborating | 9.0.6 and 9.0.5 sections (C-002, C-032) | AGPLv3 / commercial |
| https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/modules/juce_audio_processors/juce_audio_processors.h | 2026-12-05 | used | dependencies; APVTS include (C-031) | AGPLv3 / commercial |
| https://raw.githubusercontent.com/juce-framework/JUCE/9.0.6/modules/juce_audio_processors_headless/juce_audio_processors_headless.h | 2026-12-05 | used | headless dependencies and contents (C-031) | AGPLv3 / commercial |
| https://forum.juce.com/t/juce-9-no-pricing-or-eula-changes/69000 | 2026-12-05 | corroborating | JUCE 9 EULA unchanged from JUCE 8 | forum terms not read |
| https://forum.juce.com/t/juce-9-is-available-now/69175 | 2026-12-05 | not relevant | search result only; release announcement | not seen |
| https://forum.juce.com/t/heads-up-floatvectoroperations-multiply-might-produce-denormals-on-apple-silicon/68983 | 2026-12-05 | used | vDSP denormals despite ScopedNoDenormals (C-004, (f)) | forum terms not read |
| https://steinbergmedia.github.io/vst3_dev_portal/pages/VST+3+Licensing/VST3+License | 2026-12-05 | used | VST 3 SDK under MIT since 3.8; trademark rules for logos | page states MIT for the SDK |
| https://github.com/catchorg/Catch2 (tag v3.16.1, docs/release-notes.md) | 2026-12-05 | used | 3.16.1 fixes and deprecations (C-003) | BSL-1.0 |
| https://github.com/Tracktion/pluginval (tag v1.0.4: build.yaml, CommandLine.cpp, TestUtilities.h) | 2026-12-05 | used | CLI flags; no Linux arm64 binary (C-004) | GPLv3 |
| https://github.com/mull-project/mull (tag 0.39.1: CHANGELOG, Installation.rst, CLI docs, CI workflows, Dockerfile) | 2026-12-05 | used | versions, LLVM matrix, threshold flag, clang-19 install (C-008, C-009) | Apache-2.0 |
| https://api.github.com/repos/{mull,pluginval,Catch2}/releases (gh api) | 2026-12-05 | unreachable | HTTP 403: repository not enabled for this session | — |
| https://raw.githubusercontent.com/actions/runner-images/main/images/ubuntu/Ubuntu2404-Readme.md | 2026-12-05 | used | clang 16/17/18 only; CMake 3.31.6 (C-008) | MIT |
| https://raw.githubusercontent.com/actions/runner-images/main/images/windows/Windows2022-Readme.md | 2026-12-05 | used | VS 2022 17.14.37906.3; LLVM 20.1.8 (C-005, C-006) | MIT |
| https://raw.githubusercontent.com/actions/runner-images/main/images/macos/macos-15-arm64-Readme.md | 2026-12-05 | used | Xcode 16.4 default; image 20261130 (C-005) | MIT |
| https://raw.githubusercontent.com/actions/runner-images/main/images/macos/macos-15-Readme.md | 2026-12-05 | used | x64 image 20260824; Xcode 16.4 (C-005) | MIT |
| https://blog.github.com/changelog/2025-09-19-github-actions-macos-13-runner-image-is-closing-down/ (redirect from github.blog) | 2026-12-05 | used | macos-15-intel; Intel ends with macOS 15 image, Fall 2027 | GitHub terms (not read) |
| https://github.blog/changelog/2026-10-01-github-actions-macos-14-runner-image-retirement | 2026-12-05 | corroborating | macos-latest → macos-26; macOS 14 retired 2026-11-02 | GitHub terms (not read) |
| https://github.blog/changelog/2026-01-29-arm64-standard-runners-are-now-available-in-private-repositories | 2026-12-05 | corroborating | search-result title only; arm64 in private repositories | not seen |
| https://newreleases.io/project/github/actions/runner-images/release/win22%2F20260802.262 | 2026-12-05 | corroborating | aggregator copy: VS 17.14, no deprecation notice | aggregator; not seen |
| https://newreleases.io/project/github/actions/runner-images/release/macos-15-arm64%2F20260727.0256 | 2026-12-05 | not relevant | no Xcode details on the page | aggregator; not seen |
| https://github.com/actions/runner-images/issues/14344 | 2026-12-05 | not relevant | default Xcode change on macOS 26 only | GitHub terms |
| https://www.dafx.de/paper-archive/2018/papers/DAFx2018_paper_39.pdf | 2026-12-05 | used | eq. (6), parameter table, test amplitudes (C-025) | not seen in the extract |
| https://www.hsu-hh.de/ant/wp-content/uploads/sites/699/2020/10/DAFx2019_paper_4.pdf | 2026-12-05 | used | ADAA half-sample delay in feedback (C-020) | not seen in the extract |
| https://ebow.com/players-guide | 2026-12-05 | used | placement relative to the pickup; harmonics near the nut; LED = drive end ((e), C-026) | not seen |
| https://patents.google.com/patent/US5233123 | 2026-12-05 | used | frequency-dependent lead network; permanent-magnet driver flux ((a), C-029) | US patent text (expired) |
| https://learn.arm.com/learning-paths/cross-platform/floating-point-behavior/how-to-3/ | 2026-12-05 | used | Arm Clang FMA contraction vs x86; `-ffp-contract=off` | not seen |
| https://mail-archive.com/gcc-patches@gcc.gnu.org/msg303356.html | 2026-12-05 | corroborating | GCC default `-ffp-contract=fast`; arm64 differences | mailing-list archive |
| docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf (owner document, text via pdftotext) | 2026-12-05 | used | §1 μ_L scaling advice (C-029); §2 V_sense sign (d); Lorentz definition | owner-supplied |
| Search results: brevets-patents.ic.gc.ca 2081246; USPTO 4907483, 5123324, 5523526; physicsforums 828979 | 2026-12-05 | not relevant | not opened; no force-vs-gauge data in the snippets | not seen |
| Search results: kvraudio JUCE 9 news; Wikipedia JUCE; freshports | 2026-12-05 | not relevant | not opened | not seen |
