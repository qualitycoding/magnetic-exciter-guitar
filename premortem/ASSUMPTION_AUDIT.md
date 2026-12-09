# Assumption audit (step 4.7, pass 1)

- Reviewer: fresh-context T2 agent (Claude Opus 5.5), which wrote none of the plan.
- Branch and commit audited: `gen-20261205T104110Z-magnetic-exciter-vst-plan` at `203ad98`.
- Date: 2026-12-09.
- Inputs read: `plan/ASSUMPTIONS.md` (A-001..A-023), `plan/DECISIONS.md`, `plan/PLAN.md`, `plan/GATES.md`, `plan/TRACEABILITY.md`, `plan/ENVIRONMENT.md` (sections 0–3), `research/claims.json` (C-001..C-040), `research/rounds/round-1.md` (reference search log), `research/rounds/round-2-adversarial.md`, `premortem/RISK_REGISTER.md`, `premortem/round-2.md`, the spike outputs under `research/spikes/`, `tools/oracle/mxg_ref.py`, `tools/oracle/data/regime_matrix*.jsonl`, and the frozen tests that the assumptions feed (`tests/core/test_engine.cpp`, `tests/perf/perf_main.cpp`).

## Method

Every assumption is audited. So is every claim whose confidence is below `verified` (`corroborated`, `inferred`, `single-source`) where a decision, test or step relies on it. C-026, C-027 and C-033 are also audited: they are marked `verified`, but earlier reviews downgraded or rewrote them, and D-013 and the regime fixtures depend on them. The other `verified` claims (C-001, C-003, C-007, C-010..C-024, C-031, C-039) cite a spike whose output is committed. I spot-checked them (spike 08 output matches C-039; spike 05 matches C-001 and C-031) and do not list them again.

Classes:
- **VERIFIED**: evidence in the repository supports the assumption or claim (a spike output, committed data, an owner record, or a frozen test that enforces it).
- **REASONABLE-UNVERIFIED**: accepted without repository evidence; the table names the test, gate or CI step that would expose a failure.
- **UNSUPPORTED/CONTRADICTED**: repository evidence contradicts it, or nothing would detect a failure that matters. Needs action.

Checks I ran for this audit (scripts kept outside the repository, oracle unchanged):
1. `sha256sum docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf` = `ca3a39c3bc6e…ab256f2`. This matches A-021.
2. Recount of `tools/oracle/data/regime_matrix.jsonl`: 376 rows (EBow 200, Polyphonic 88, Lorentz 88; mounted topologies at frets 0/7/12/24 only). `dominant != target` in exactly 2 rows (cases 247 and 335: guitar E4 fret 24 Harmonic, Polyphonic and Lorentz, partial 3 instead of 2). Every short-run row has growth ≥ 20 dB or tail EMF ≥ 1 mV. Two rows bloom after 2.0 s (cases 89 and 132), and both are in `regime_matrix_long.jsonl` with bloom ≤ 2.95 s. `matrix-long10-0.jsonl` is empty, so no case currently needs the 10 s tier. This agrees with C-027.
3. Oracle `simulate_mono_capture`, single note, no pluck, 10 s, 0.5 s windows, pickup displacement in dB. With the oracle's default gain (×1): guitar C3 levels off at −78.6 dB by about 4 s; bass A1 is still rising at 10 s (−127 dB until 2.5 s, −88.3 dB at 10 s). With D-014's ×10 mounted gain (drive_gain 20 000): guitar E2 reaches −82.0 at 2.0–2.5 s and −80.4 at the end; bass A1 reaches −88.3 at 2.0–2.5 s and −86.4 at the end; bass B0 reaches −89.2 at 2.0–2.5 s and −87.1 at the end. So a single Sustainer note does reach a steady sustained level within about 2.5 s (see U-2). The ×1 run also shows why R-041 matters: without the ×10, bass takes more than 7 s.
4. `tools/oracle/mxg_ref.py` `StringState.step`: f_y defaults to 0 and is never passed. The pluck writes `q[0]` only, and the Kirchhoff–Carrier force on the y modes is `−kc · q[1]`. The y polarisation therefore stays exactly 0 for all time (see AA-02).

## Table

| ID | What depends on it | Repository evidence | If false | Class |
|---|---|---|---|---|
| A-001 MIDI-only instrument | D-010; `isBusesLayoutSupported` (S-009); T-PLUG-003 | Owner record ("Defaults", 10:40 UTC). Scope choice, not a fact. | n/a (scope) | VERIFIED |
| A-002 Four topologies on one exciter core | D-013, D-014, D-017; T-CORE-030, -032, -039; demos 07–09, 12 | EBow, Polyphonic and Lorentz are covered by the 376-case matrix (check 2). Sustainer is covered only by spike 03b (a guitar chord) and by this audit's single-note oracle check (check 3). | A topology does not sustain or locks to the wrong partial. T-CORE-030/032 catch this on the sampled cases only (R-016); G-LISTEN Q3 catches the rest. | REASONABLE-UNVERIFIED |
| A-003 Modal (FTM) engine with Kirchhoff–Carrier; no FDTD or fret buzz | D-012, D-022; T-CORE-003, -020, -021 | C-012, C-013 (spike 01); C-039 (spike 08) | — | VERIFIED |
| A-004 Two transverse polarisations coupled through Kirchhoff–Carrier | dsp.h `ModalString`; D-016 pickup term exp(−ū_y²/2σ_y²); CPU budget (bench2 times two polarisations) | Contradicted by check 4: nothing ever excites y (no f_y, pluck in z only). Kirchhoff–Carrier cannot transfer energy into a polarisation that is exactly zero. | The owner-adopted feature exists only on paper. Half the modal CPU is spent on zeros while A-009 is at risk. No test notices. | **UNSUPPORTED** (AA-02) |
| A-005 Instruments, scales, tunings | D-011; T-CORE-001 | Spike 02, C-024 | — | VERIFIED |
| A-006 Pickup presets and RLC network | D-016; T-CORE-005, -009 | Network form: C-018, C-019 (spike 01). Novak shapes: C-025. Preset L/R/C values come from a knowledge-store item that is not in this repository. | Wrong tone colour. Only G-LISTEN Q1 hears it. | REASONABLE-UNVERIFIED |
| A-007 C++20, JUCE 9.0.x, CMake, VST3+Standalone; licences | D-001, D-004; S-001 `NOTICE.md` | C-001 and C-003 (spike 05/06 builds); C-040 (corroborated) | Licence text wrong. Low stakes: nothing is distributed (A-014). | VERIFIED |
| A-008 Five platform/architecture pairs | D-005, D-007; SC-1 | C-005, C-006 (corroborated, docs). pluginval arm64 waiver D-007. macOS x64 sunset in 2027 (R-011). | A label is missing or the toolchain differs. The S-001 first CI run detects it (Done-when: build green on all five). | REASONABLE-UNVERIFIED |
| A-009 ≤ 25 % of one core, 6 strings, ubuntu-24.04 x64 | T-PERF-001; S-007; G-PERF | C-030 (single-source): string core alone 0.17–0.27 at 96 kHz (spike 04 output2.txt) | Target missed. Detected by the S-001 `bench-spike` job (threshold 0.15 forces vectorisation), then T-PERF-001, then the decision rule and G-PERF. | REASONABLE-UNVERIFIED |
| A-010 MIDI mapping | D-018; T-CORE-037, -055; T-PLUG-006 | Frozen tests; CC 80 chosen in D-018 | — | VERIFIED |
| A-011 Grouped controls plus fretboard strip | S-010; T-PLUG-004 | Requirement enforced by T-PLUG-004 and the S-010 screenshot check | — | VERIFIED |
| A-012 Listening references: free clips first, then private references under a D-###; blind-pair gate | D-030; S-LISTEN; G-LISTEN; R-009 | C-038: free clips fall short. But the private-reference route that A-012 commits to was not carried out: the one commercial candidate found (Ableton "EBow Guitar" pack, round-1 log) was marked "not relevant" without a reason. D-030 drops the blind-pair gate. Its upgrade path needs "the owner's own recordings", which A-012 says do not exist. R-009 calls this an "owner decision", but D-030 is a planner decision. | The adopted validation (blind pairs) is replaced by an unblinded demo gate, without the owner's agreement and with no working route back. | **CONTRADICTED** (AA-01) |
| A-013 Profiles software + audio, rigour standard | PROFILE.md | Owner record | — | VERIFIED |
| A-014 No release | D-002; no G-002 | Owner record; D-002 limits CI uploads to reports and renders | — | VERIFIED |
| A-015 Pull-request route | D-003; S-INTEGRATE | Owner record; default branch re-read in S-000 and S-INTEGRATE | — | VERIFIED |
| A-016 Mutation testing of the core | D-006; S-MUTATE | C-008, C-009 (corroborated; install not verified at planning) | Mull cannot be installed or has a different CLI. S-MUTATE action 1 (install check in CI) plus the Mull decision rule; S-MUTATE never blocks S-LISTEN. | REASONABLE-UNVERIFIED |
| A-017 Lesson and knowledge stores | S-KNOW; G-003 | Read access probed (commits c281f55, 0c243bd). Push access not probed. | The push fails. Bundle fallback (protocol 3.7.2 item 3). | REASONABLE-UNVERIFIED |
| A-018 Threat model | D-020; T-CORE-051, -053, -054; T-PLUG-002; S-ADVERSARIAL | Frozen tests; adversarial step | — | VERIFIED |
| A-019 Hobby maintenance | — | Owner record | — | VERIFIED |
| A-020 SemVer 0.1.0 in CMake | CMakeLists.txt | `project(... VERSION 0.1.0 ...)` present | — | VERIFIED |
| A-021 Research document is the design source, checked by spikes | Spikes 01/02; D-011..D-016 | sha256 matches (check 1); 13 equations checked (spike 01 output) | — | VERIFIED |
| A-022 No leakage term; mounted driver 0.25 / sense 0.0618 × scale; EBow sense uses pickup flux shape | D-016, D-017; regime matrix | Planner modelling choices. The matrix shows locks with these positions (check 2); there is no external source for the positions. | Different tone or bloom. G-LISTEN Q1/Q3/Q6. Leakage is recorded as future work. | REASONABLE-UNVERIFIED |
| A-023 "Lowest free string" = lowest fret | D-018; T-CORE-055 | Frozen test; listed for the owner | — | VERIFIED |
| C-002 JUCE 9.0.3→9.0.6 needs no API change (corroborated) | D-001 | BREAKING_CHANGES.md read | An API differs. The S-009 header grep and compile, plus the decision rule "JUCE API … does not exist". | REASONABLE-UNVERIFIED |
| C-004 pluginval v1.0.4 CLI and success marker (corroborated) | T-PLUG-010; S-011 | Knowledge items; tag ls-remote | A flag or marker differs. The S-011 negative run (NaN plug-in must fail). | REASONABLE-UNVERIFIED |
| C-005 Runner labels (corroborated) | D-005 | GitHub docs and runner-images README | S-001 first CI run | REASONABLE-UNVERIFIED |
| C-006 windows-2022 = VS 2022 (corroborated) | D-005 | GitHub changelog | S-001 build; the toolchain-versions log step | REASONABLE-UNVERIFIED |
| C-008 Mull 0.39.1 packages, LLVM 19 (corroborated; a contradicting WebFetch summary was rejected) | D-006; S-MUTATE | Tag CHANGELOG, Installation.rst | S-MUTATE action 1; the Mull decision rule (0.39.0, then 0.38.0) | REASONABLE-UNVERIFIED |
| C-009 `--mutation-score-threshold`; report-based score (tier-2 sources only) | S-MUTATE action 5 | Skill and knowledge items | The flag is missing, so the run errors at action 5, which is visible. The planted `--floor 101` run checks the gate. | REASONABLE-UNVERIFIED |
| C-025 Novak shape and fitted (L_eq, r_eq) (corroborated) | D-016; T-CORE-005 | Two external sources; knowledge item K-…novak-pickup-model. The oracle and the test fixture take the numbers from the same transcription, so T-CORE-005 cannot catch a transcription error. | Slightly wrong pickup nonlinearity. Low audible impact; G-LISTEN Q1. | REASONABLE-UNVERIFIED |
| C-026 The raw loop does not lock predictably (corroborated) | D-013 (motivates the assisted modes; raw modes tested for boundedness only) | Spike 03 quick runs (round-1), R5 reproduction | — | VERIFIED |
| C-027 Assisted lock in 374/376 cases; bloom tiers | D-013, D-023; T-CORE-030 | Check 2 reproduces every count. Its locator "summary in output.txt" points to a file that does not exist (AA-03). | — | VERIFIED |
| C-028 Efficiency η = 0.02 (inferred, no published source) | D-014; every regime and level fixture | Spikes 03/09/10. Figures drift between C-028 (1.2–1.7 s), K-…ebow-force-calibration (1.06–1.15 s), D-014 (1.06 s), the T-CORE-033 header (1.18–1.73 s) and the matrix (EBow guitar Normal 1.18–1.43 s) (AA-05). | Unrealistic pull or bloom. G-LISTEN Q1/Q4; the decision rule "G-LISTEN iterate asks to change a calibration constant" (re-run the oracle, re-freeze). | REASONABLE-UNVERIFIED |
| C-029 Mass exponent 0.5 (inferred; departs from the owner document's "unnormalised force") | D-014; fixtures | Spike 10 output reproduces the bloom figures. The conflict is listed for the owner (D-014, lesson L-…design-choice-contradicted-owner-document). | Bass bloom wrong. G-LISTEN Q4; same decision rule. | REASONABLE-UNVERIFIED |
| C-030 CPU of the string core (single-source) | A-009; T-PERF-001; D-012 | Spike 04 output2.txt | See A-009 | REASONABLE-UNVERIFIED |
| C-032 ValueTree nesting limit (corroborated) | Listed as informing T-CORE-054, but D-020 state is the core's own text format and does not use ValueTree (AA-03) | BREAKING_CHANGES.md | Nothing depends on it | REASONABLE-UNVERIFIED |
| C-033 Mono capture margins (verified) | D-013; T-CORE-032 | spike 03b output_long.txt: 32.1 dB and 21.9 dB as stated. The ×10 re-check is described in premortem/round-2.md but its output is not committed. | — | VERIFIED |
| C-034 EBow two modes (corroborated) | D-013; G-LISTEN | EBow Player's Guide (tier 1) | — | REASONABLE-UNVERIFIED |
| C-035 Harmonic mode ≈ octave (tier-3 sources only) | D-013 default target partial 2. Marked `load_bearing: false`, but D-013 relies on it (AA-04). | Wikipedia, Thomann | Wrong default partial. G-LISTEN Q2 asks exactly this. | REASONABLE-UNVERIFIED |
| C-036 T60 defaults 8 s / 1 s (inferred) | D-015 | One general source | Wrong free decay. Exposed as parameters; G-LISTEN; R-030 | REASONABLE-UNVERIFIED |
| C-037 EBow coil values (single-source) | D-014 drive coil; 2 kHz sense low-pass. That corner causes the R-046 Harmonic exception (frets 20–24, mounted). | Owner document citing a teardown | Different attack and brightness. The R-046 boundary moves. `driver_bw` is exposed; the sense corner is not (R-031). | REASONABLE-UNVERIFIED |
| C-038 No redistributable dry EBow reference (corroborated) | D-030 | Round-1 search log | The fact is reasonable; the decision built on it is AA-01. | REASONABLE-UNVERIFIED |
| C-040 JUCE 9 AGPLv3 / EULA; VST3 SDK MIT (corroborated) | D-004 `NOTICE.md` | JUCE LICENSE.md; Steinberg page | Wrong notice text. Nothing is distributed. | REASONABLE-UNVERIFIED |
| U-1 (unrecorded) The y polarisation is excited by something (pluck angle, lateral force or asymmetry) | A-004; D-016 ū_y term | None: check 4 shows y ≡ 0 | See A-004 | **UNSUPPORTED** (AA-02) |
| U-2 (unrecorded) A single Sustainer note blooms to a steady level within the 4 s render that S-006 action 4 and T-CORE-039 use | D-019 Sustainer make-up gain (S-006 action 4); demo 07 | Not in the repository. This audit's check 3 supports it (with ×10: within about 2 dB of final by 2.5 s for guitar E2, bass A1 and bass B0). | M would be calibrated on a pre-bloom level, so Sustainer would be too loud or clip. Nothing frozen detects this (Sustainer is not in `level_sets`). | REASONABLE-UNVERIFIED (AA-06) |
| U-3 (unrecorded) Apple libc++ provides `std::to_chars(float)`, which needs a macOS deployment target ≥ 13.3 | D-020 state serialisation | D-020 asserts availability on "every pinned toolchain". No deployment target is set in CMakeLists.txt, and Xcode's default (the SDK version) satisfies the requirement. | A later `CMAKE_OSX_DEPLOYMENT_TARGET` below 13.3 breaks the macOS build. The S-002 macOS CI build detects it. | REASONABLE-UNVERIFIED (AA-07) |

## Findings

### AA-01 (needs action) — A-012's adopted listening route was replaced without the owner, and the replacement's fallback cannot work
- **Evidence.** A-012, adopted by the owner, says: free clips first; *private references (linked, not stored) if those fall short, under a D-###*; consequence "S-LISTEN with a blind-pair gate". C-038 shows the free clips fall short. Neither D-030 nor the round-1 log records a search for private references. The only commercial candidate found (`https://www.ableton.com/en/packs/ebow-guitar/`) is marked "not relevant" with no reason. D-030 then drops the blind-pair gate: "No private reference is proposed: the owner did not ask for one". A-012 had in fact asked for that route. D-030's upgrade path is "if the owner supplies own recordings", but A-012 records that the owner has none. R-009's status calls D-030 an "owner decision"; it is a planner decision.
- **Consequence.** SC-11 (realism judged by a listener) rests on an unblinded gate whose evidence the implementer chooses (R-009, High). The owner has not been asked to accept the loss of the blind test, and `add-references` cannot be used as written.
- **Fix (any one is enough; the first is preferred):**
  1. Carry out A-012's private-reference step. Search for linked-not-stored references: commercial EBow sample packs with dry single notes (the Ableton pack and similar), Heet Sound/EBow demonstration audio, and published papers with audio examples. Record each with `redistributable: false` per HANDOFF's private-reference rules. Record the outcome as a D-### that either restores the 12-pair blind gate with private pairs delivered privately (PLAN S-LISTEN action 4 already allows this) or records that none meets the need, with the search log.
  2. Otherwise, change D-030 and GATES so the departure is explicit. List "blind-pair gate replaced by demo gate (departs from A-012)" in the Phase 5 report as an owner decision still to be made. Add to G-LISTEN the allowed response `add-references: <paths or links>`, accepting linked private references and not only the owner's recordings. Change R-009's status from "owner decision D-030" to "planner decision D-030, pending owner confirmation in the Phase 5 report".

### AA-02 (needs action) — A-004's second polarisation is never excited (unrecorded premise U-1)
- **Evidence.** `tools/oracle/mxg_ref.py` lines 446–454: `fy = fscale·f_y·w − kc·q[1]` with `f_y = 0.0` at every call site. The only pluck in the oracle (`simulate_mono_capture`, lines 568–569) sets `st.q[0]` only; `simulate_single` has no pluck. So q[1] stays 0 exactly: Kirchhoff–Carrier is parametric and cannot move a polarisation that starts at exactly zero. No decision or test mentions how y is excited. `tests/core/test_engine.cpp` uses `setAmplitudes(0, …)` only. Spike 04's bench2 times two polarisations, so the CPU estimate behind A-009 (at risk, C-030) includes a polarisation that does nothing.
- **Consequence.** The owner-adopted feature (A-004, SC-2) is delivered in name only: no horizontal motion, no whirling or beating, and the D-016 ū_y Gaussian term has no effect. This costs about half of the modal CPU budget. No frozen test would show it.
- **Fix (choose one, record it as a D-###, and list it for the owner):**
  1. Seed y physically. Add a pluck angle (for example a `PluckAngle` default of 20–30° from z, splitting the triangular displacement between q[0] and q[1]) and a small lateral magnetic force component (f_y = κ·f_z with κ from a pole/string lateral offset, for example 0.1). Add these to the oracle and the C++ contract. Re-run the regime matrix and the fixtures (an amendment). Add a frozen test: after a pluck at the default angle, the y amplitude is non-zero and the Kirchhoff–Carrier coupling changes the y decay or pitch measurably relative to a linear run. Add a G-LISTEN question.
  2. Or record that y is inert in this model. Reduce A-004 to one polarisation (state per string halves, which helps A-009 and S-001's bench threshold). Drop the ū_y term from D-016, and tell the owner in the Phase 5 report that A-004 was narrowed.

### AA-03 (minor) — Claim citation hygiene
- C-027's source locator says "summary in output.txt", but `research/spikes/03-regime/` has no `output.txt`. Point it to `tools/oracle/data/regime_matrix*.jsonl` (the recount in check 2 reproduces every figure) or commit the summary.
- C-032 says it informs T-CORE-054, but D-020's state format is the core's own text, parsed without JUCE. Change `informs` to "none (background: JUCE ValueTree is not used for state)" or to T-PLUG-002 if the processor path touches ValueTree.

### AA-04 (minor) — C-035 is relied on but flagged non-load-bearing
- D-013's default Harmonic target (partial 2, "octave") rests on C-035. C-035's only sources are tier 3 (Wikipedia, Thomann). Set `load_bearing: true`. G-LISTEN Q2 already asks the owner, so detection is in place.

### AA-05 (minor) — Calibration figures differ between texts
- Guitar EBow Normal 70 % bloom is given as 1.2–1.7 s (C-028), 1.06–1.15 s (K-20261205T113150Z), 1.06 s (D-014, spike 10 config), 1.18–1.73 s (T-CORE-033 header), and 1.18–1.43 s in the committed matrix. C-029's "about 1.1 s on guitar" comes from spike 10. No gate depends on these figures (T-CORE-033 allows 0.6–2.3 s), but the Phase 5 report will quote them. Restate C-028 and the knowledge item from the committed matrix, per set: EBow guitar Normal 1.18–1.43 s; EBow bass5 Normal 1.25–2.09 s (2.87 s at fret 20 in the 6 s run). Note in D-023 that the T-CORE-033 header figure is stale; the test is frozen, so the header is not edited.

### AA-06 (minor) — Sustainer single-note behaviour is unrecorded (U-2)
- The plan's Sustainer make-up gain (D-019, S-006 action 4) assumes a single Sustainer note reaches steady state within the calibration render. The matrix has no Sustainer cases (R-016). This audit's oracle check (check 3, with ×10) supports the assumption. Commit it as spike `03c-sustainer-single` (guitar E2, bass A1 and B0, 10 s, ×1 and ×10). State in S-006 action 4 that Sustainer calibration renders last 4 s, as T-CORE-039's do.

### AA-07 (minor) — macOS deployment-target premise for `std::to_chars(float)` (U-3)
- Add one sentence to D-020 or ENVIRONMENT section 3: "`CMAKE_OSX_DEPLOYMENT_TARGET` is left unset or set ≥ 13.3 (Apple libc++ floating-point `to_chars`)". CI detects a violation, so this is not a blocker.

## Counts

| Class | Assumptions (A-001..A-023) | Claims audited (20) | Unrecorded (U-1..U-3) | Total |
|---|---|---|---|---|
| VERIFIED | 14 | 3 | 0 | 17 |
| REASONABLE-UNVERIFIED | 7 | 17 | 2 | 26 |
| UNSUPPORTED/CONTRADICTED | 2 (A-004, A-012) | 0 | 1 (U-1, the premise behind A-004) | 3 |

Unrecorded assumptions that matter: 1 (U-1, AA-02). U-2 and U-3 are unrecorded, but a check already covers each of them.

Items needing action: AA-01 (A-012 / D-030 / R-009) and AA-02 (A-004 / U-1). AA-03..AA-07 are minor text or record fixes.

Verdict: FAIL
