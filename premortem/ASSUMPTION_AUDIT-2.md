# Assumption audit (step 4.7, pass 2)

- Reviewer: fresh-context T2 agent (Claude Opus 5.5). It wrote none of the plan and none of the pass-1 response.
- Branch and commit audited: `gen-20261205T104110Z-magnetic-exciter-vst-plan` at `23cfa42` (response to pass 1: `git diff 4691b61 23cfa42`).
- Date: 2026-12-09.
- Inputs read: `premortem/ASSUMPTION_AUDIT.md` (pass 1); the diff of `23cfa42`; `plan/ASSUMPTIONS.md`, `plan/DECISIONS.md` (D-012..D-023, D-030, D-031, D-042, D-043), `plan/GATES.md` (G-LISTEN), `plan/PLAN.md` (S-003, S-006, S-LISTEN), `plan/ENVIRONMENT.md` section 4, `plan/TRACEABILITY.md`, `HANDOFF.md` item 15; `premortem/RISK_REGISTER.md` (R-007, R-009, R-023); `research/claims.json` (C-027..C-038); `research/SOURCES.md`; `research/rounds/round-1.md`; `knowledge/K-20261205T113150Z-ebow-force-calibration.md`, `knowledge/K-20261205T113220Z-ebow-reference-recordings-scarce.md`; `src/core/include/mxg/dsp.h` (`ModalString`); `tests/core/test_engine.cpp`; `tools/oracle/mxg_ref.py`; `tools/oracle/data/regime_matrix*.jsonl`; `research/spikes/03c-sustainer-single/*`; the research document (`docs/research/Magnetic_Guitar_Exciter_VST_Mathematics.pdf`, Lorentz section).

## Checks run for this pass (no repository file changed except this one)

1. **Spike 03c reproduction.** `mono_env10.py guitar6 '[[0,0]]' 3 0` and `mono_env10.py bass5 '[[1,0]]' 3 0` reproduce the first six windows of `g0_10.txt` and `b10.txt` exactly (−98.2 … −81.4 dB; −115.3 … −87.6 dB). In `INSTRUMENTS["bass5"]`, index 1 is **E1**, not A1 (B0, E1, A1, D2, G2). See AA2-06.
2. **C-028 recount.** From `regime_matrix.jsonl`, EBow Normal 70 % bloom is 1.18–1.43 s on guitar6 (60 cases) and 1.25–2.09 s on bass5 (40 cases). `regime_matrix_long.jsonl` case 132 (bass5 fret 20 Normal) gives 2.87 s. The restated C-028 is correct.
3. **y polarisation in the frozen tests.** `tests/core/test_engine.cpp` calls `setAmplitudes(0, …)` and `amplitudes(0)` only (lines 148, 170, 172). No frozen test sets, reads or checks polarisation 1. The oracle's string class is `StringState` (`mxg_ref.py` line 401). `ModalString` exists only in the C++ contract. `StringState.step` (lines 446–455) leaves `q[1]` at exactly 0 when `f_y = 0` and `q[1] = 0`. This confirms D-042's mechanism, but D-042 names the wrong class (AA2-05).
4. **Lorentz force direction.** The research document (Lorentz paragraph, p. 4 of the text extraction) defines **F** = I(t) **L**_field × **B**, with the current flowing along the string through a static field. If **B** points along z, towards the pole pieces under the string, the cross product with a string along x gives a force along y, parallel to the fretboard, and not along z. The cited Lorentz instrument (Fusi and McLaughlin, the document's reference 20) mounts its magnets on the fingerboard and under the bridge. The oracle (`simulate_single`, lorentz branch) applies the Lorentz force along z, which needs a field across the string (along y). No decision or assumption records this. See AA2-03.
5. **Web checks of D-043's sources** (fetched 2026-12-09):
   - `https://ebow.com/sound-clips`: 37 clips (EBow samples such as Sustain, Violin and Harmonica, multitrack pieces, excerpts from commercial recordings, and demo cassettes). The page states no licence; its footer reads "Copyright © 2026 Heet Sound Products". D-043's description holds.
   - Soniccouture *eBow Guitar* (`https://www.soniccouture.com/en/products/p71-ebow-guitar-live-pack`, `https://www.ableton.com/en/packs/ebow-guitar/`): an acoustic and an electric guitar, high and low EBow power, with and without vibrato, several note-off samples per note; the electric is mono DI. It is an **Ableton Live pack** that needs Live 8.13+/9.0.1+, priced at USD 47–59 on Ableton's page. It is the same pack that round 1 marked "not relevant" (`research/SOURCES.md` line 34). D-043's description of the content is broadly right, but it omits the host requirement and does not mention the round-1 dismissal.
   - Pianobook *eBow Guitar* (`https://www.pianobook.co.uk/?p=30411`): free with a login, needs the full version of Kontakt, and was recorded with a TC Electronic **Aeon**, not an EBow. Its reverb and "Freak" processing are **adjustable front-panel controls**. D-043's reason for rejecting it ("built on processed EBow recordings") is not supported. It is unsuitable for other reasons: it uses a different device, and it needs Kontakt and a login. See AA2-04.
6. **Consistency grep** of `add-references`, `D-030`, `D-043`, "owner decision" and "no reference audio" across `plan/`, `premortem/RISK_REGISTER.md` and `HANDOFF.md`. See AA2-01.
7. **Private-reference safeguards.** I grepped `tests/`, `tools/`, `scripts/`, `src/` and `.github/` for `redistributable`: there are no matches. `D-002` records that the repository is **public**, and the evidence branch is pushed to it. See AA2-02.

## Status of the pass-1 findings

| Pass-1 finding | Response in `23cfa42` | Status |
|---|---|---|
| AA-01 A-012 / D-030 / R-009 | The A-012 row records the departure. D-030 states that the replacement is a planner decision. D-043 records a private-reference search. G-LISTEN's evidence bundle and Q1 mention links. | **Partly resolved.** R-009 still reads "accepted (owner decision D-030)". PLAN S-LISTEN actions 1 and 4 and the G-LISTEN allowed-responses list were not updated. The HANDOFF item-15 private-reference machinery is not planned. D-043 misdescribes one source. See AA2-01, AA2-02 and AA2-04. |
| AA-02 A-004 / U-1 | D-042 and the amended A-004 row: y is idle, the engine may skip it, and the owner is asked in the Phase 5 report. | **Resolved in substance** (fix option 2, softened: the API is kept and the skip is optional). One premise in D-042 is physically wrong (Lorentz along z). It also names a non-existent oracle class and cites frozen tests that do not exist. See AA2-03 and AA2-05. |
| AA-03 C-027 locator, C-032 informs | C-027 now points to `tools/oracle/data/regime_matrix*.jsonl`. C-032 `informs` is empty, with a note. | Resolved. |
| AA-04 C-035 load-bearing | `load_bearing: true`. | Resolved. |
| AA-05 calibration figures | C-028 is restated from the matrix, and the restatement is correct (check 2). | **Partly resolved.** `knowledge/K-20261205T113150Z-ebow-force-calibration.md` still gives 1.06–1.15 s, and S-KNOW pushes this item to the shared store. C-029 still says "about 1.1 s on guitar". See AA2-07. |
| AA-06 spike 03c, 4 s renders | Spike committed. PLAN S-006 action 4 says 4 s. | Resolved, with a label error (bass "A1" is E1; AA2-06). |
| AA-07 macOS deployment target | ENVIRONMENT section 4 sentence. | Resolved. |

## Re-audit table (changes from pass 1 only; every other row keeps its pass-1 class, which I re-read and agree with)

| ID | What depends on it | Evidence now | If false | Class |
|---|---|---|---|---|
| A-004 (amended) Two polarisations in state and API; y idle (D-042) | dsp.h `ModalString`; D-016 ū_y term; A-009/R-007 CPU | The y-idle behaviour is confirmed by check 3, given the model's forces. The model puts every force along z, and for the Lorentz topology that rests on an unrecorded field orientation (check 4). | If a future change gives the Lorentz force its physical y direction, y is no longer idle, and the D-042 skip becomes wrong without any test noticing. | VERIFIED for the oracle model. D-042's stated premise is **CONTRADICTED** for Lorentz (AA2-03). |
| A-012 (amended) Departure recorded; demo gate; blind pairs via `add-references` | D-030, D-043, S-LISTEN, G-LISTEN, R-009 | The departure is recorded in A-012 and D-030. R-009, PLAN S-LISTEN and the GATES allowed-response list contradict it (AA2-01). Private-reference handling under HANDOFF item 15 is not planned (AA-02). | The implementer follows PLAN S-LISTEN action 4 (`<paths>`, "owner's recordings") and has no route for the links D-043 invites. A private reference could end up on the public evidence branch. | **UNSUPPORTED/CONTRADICTED** (AA2-01, AA2-02) |
| A-022 Model simplifications | D-014, D-016, D-017; regime matrix | Does not list the Lorentz field orientation or the neglect of lateral reluctance force. | See AA2-03 | REASONABLE-UNVERIFIED (incomplete; AA2-03) |
| D-043 source descriptions (new, policy) | A-012, G-LISTEN Q1, `add-references` | Check 5: (a) holds; (b) broadly holds but leaves out the Ableton Live requirement and the round-1 dismissal; (c) is wrong for Pianobook. There is no search log, no `SOURCES.md` entry and no link records. | Weak. The conclusion ("none usable without the owner obtaining it") still holds. | REASONABLE-UNVERIFIED (AA2-04) |
| C-028 (restated) | D-014; fixtures | Check 2 reproduces it. | — | REASONABLE-UNVERIFIED (the calibration itself still has no source; the figures are now correct) |
| U-2 (now spike 03c) Single Sustainer notes settle within 4 s | D-019, S-006 action 4 | Spike 03c, reproduced (check 1). | — | VERIFIED (label error, AA2-06) |
| U-3 (now ENVIRONMENT) macOS ≥ 13.3 | D-020 | Recorded; macOS CI detects a violation. | — | REASONABLE-UNVERIFIED |
| U-4 (new, unrecorded) The Lorentz driver's static field lies across the string (along y), so its force acts along z where the pickups and sense coil see it | D-014 Lorentz topology, D-042, demo 09/10/12, T-CORE-030/039 Lorentz cases | None. The research document's formula with a field towards the pole pieces gives a force along y (check 4). | The Lorentz topology models an arrangement that the plan never describes. D-042's justification is wrong as written. | **UNSUPPORTED** (AA2-03) |
| U-5 (new, unrecorded) Blind pairs built from non-redistributable references "reach the owner privately" | S-LISTEN action 4; D-002 (evidence branch holds only own renders and link records); HANDOFF item 15 (c), (d) and fail-closed | No `redistributable` flag, no link record format, no check in the `listening-evidence` job, and no test that the check fails (check 7). The repository is public (D-002). | Paid third-party audio (D-043 (b)) or excerpts from it are pushed to a public branch. | **UNSUPPORTED** (AA2-02) |

Claims re-checked briefly: C-026, C-027, C-029, C-030, C-033..C-038 and C-040 keep their pass-1 classes. Pass 1 missed nothing further that a decision relies on.

## Findings

### AA2-01 (needs action): the A-012 / D-030 departure is not carried through to R-009, PLAN S-LISTEN or the G-LISTEN responses
- **Evidence.** `premortem/RISK_REGISTER.md` R-009 status: "accepted (owner decision D-030)". Pass-1 AA-01 fix 2 asked for this to change, and D-030 now says the opposite ("a planner decision, not the owner's"). `plan/PLAN.md` S-LISTEN action 1 still says "(no reference audio exists, D-030)". Action 4 reads "On `add-references: <paths>`: build 12 blind pairs … with the owner's recordings", and "Relevant decisions" does not list D-043. `plan/GATES.md` G-LISTEN "Allowed responses" still lists `add-references: <paths>`, while the evidence-bundle line of the same section and D-030 say `<paths or links>`.
- **Consequence.** The implementer works from PLAN S-LISTEN and the allowed-response list. A link response from the owner, which D-043 invites, has no defined action. The risk register misstates who accepted the loss of the blind test.
- **Fix.** R-009 status: "accepted by planner decision D-030 (A-012 departure, assumption audit AA-01), pending owner confirmation in the Phase 5 report". PLAN S-LISTEN: action 4 becomes `add-references: <paths or links>` (the owner's recordings or private references per D-043; links are obtained on demand per HANDOFF item 15 (d)). Action 1 drops "no reference audio exists" or qualifies it ("none committed"). Add D-043 to "Relevant decisions". GATES allowed responses: `add-references: <paths or links>`.

### AA2-02 (needs action): private-reference safeguards required by HANDOFF item 15 are not planned (unrecorded U-5)
- **Evidence.** D-043 explicitly opens `add-references` to third-party material, including notes from a paid library (b). HANDOFF item 15 requires: (b) a link record per reference with a `redistributable` flag, licence or terms URL and sha256; (c) no derived trims or pairs on any branch or evidence; and fail-closed behaviour, meaning every publishing step checks the flag and "a test shows that the check fails when a private reference would be published". Nothing in `tests/`, `tools/`, `scripts/` or `.github/` mentions `redistributable` (check 7). S-LISTEN's only safeguard is the sentence "pairs reach the owner privately if the recordings are not redistributable". The repository is public (D-002), and the `listening-evidence` job commits to `evidence/G-LISTEN` there. D-043 also records its links (ebow.com, Soniccouture) without link records or `SOURCES.md` entries.
- **Consequence.** In the upgrade path, paid or unlicensed reference audio, or pairs derived from it, can be pushed to a public branch. Nothing would stop it.
- **Fix (either one).**
  1. Add to S-LISTEN action 4: write a link record per reference (HANDOFF item 15 (b) fields, `redistributable` defaulting to false); store files and pairs outside the working tree; make the `listening-evidence` job (or a small script it calls) refuse to commit any file listed in a link record with `redistributable` not true, and show that refusal with a planted record once (Rule 14). Record this in D-043 and add link records for D-043 (a) and (b).
  2. Or narrow `add-references` to the owner's own redistributable recordings, keep private references for listening by link only (G-LISTEN Q1), and say in D-043 and A-012 that private-reference blind pairs are out of scope for this plan (listed in the Phase 5 report).

### AA2-03 (needs action): D-042's premise that the Lorentz force acts along z contradicts the research document's force law (unrecorded U-4)
- **Evidence.** D-042: "the reluctance and Lorentz forces act along z (the axis towards the pole pieces)". The research document gives **F** = I **L** × **B** (check 4). With the current along the string (x) and a field towards the pole pieces (z), the force lies along y. The Lorentz instrument the document cites mounts its magnets on the fingerboard and under the bridge. A z-directed Lorentz force needs a static field across the string (along y), for example from magnets beside it. The oracle and D-014 assume this without saying so. A-022 lists the model's simplifications but not this one.
- **Consequence.** The plan's decision text is wrong as physics. It rests the y-idle argument on it, and a later correction ("make Lorentz physical") would push the whole Lorentz drive into y. The pickup barely sees y (exp(−ū_y²/2σ_y²)), so the topology would go silent, and D-042's skip would then be wrong. No test ties these together.
- **Fix (text only).** In D-014 (Lorentz) and A-022, state: "The Lorentz driver's static field is taken across the string, parallel to the fretboard (y), so the force I l × B acts along z, towards the pickups; a field from magnets under the string would drive y instead, which the pickups barely sense. Modelling choice, no source." In D-042, replace "the reluctance and Lorentz forces act along z (the axis towards the pole pieces)" with "the reluctance force acts along z (towards the pole pieces) and the Lorentz force acts along z by the field orientation chosen in D-014/A-022; lateral reluctance components are neglected". List this in the Phase 5 report together with the A-004 question.

### AA2-04 (minor): D-043's account of the sources needs correction and a search record
- (c) Pianobook *eBow Guitar* is not "built on processed EBow recordings". Its reverb and "Freak" effects are adjustable front-panel controls. It was recorded with a TC Electronic Aeon, not an EBow, and it needs a login and the full Kontakt. Those are the real reasons it is unsuitable. Splice was not checked here; give its specific item or drop it.
- (b) Say that Soniccouture *eBow Guitar* is an Ableton Live pack (Live 8.13+/9.0.1+, Ableton account), that its electric guitar is mono DI (good for a dry reference), and that round 1 had marked this same pack "not relevant" without a reason.
- Add the queries tried and the four URLs to `research/SOURCES.md` or a round log (HANDOFF item 15: "the round logs record what was searched").

### AA2-05 (minor): D-042 citation and test claims
- "oracle `mxg_ref.py` `ModalString.step`": the oracle class is `StringState.step` (line 446). `ModalString` is the C++ contract.
- "T-CORE tests that set y directly still apply": no frozen test sets or reads polarisation 1 (check 3). Reword to "the y path of `ModalString::step` stays in the contract; no frozen test exercises it". Optionally note this in S-003 as an untested contract path.
- "the pluck sets z only (D-018)": D-018 does not name a polarisation. Add "along z" to D-018's pluck sentence, or cite the oracle (`simulate_mono_capture` sets `q[0]` only).

### AA2-06 (minor): spike 03c labels
- `research/spikes/03c-sustainer-single/README.md` says "bass A1", but the runs use bass5 string index 1, which is **E1** (`b10.txt`, `b_nopluck.txt`). The same error was in pass 1's check 3. The output lines do not record the gain. Say which script (`mono_env.py` ×1 or `mono_env10.py` ×10) and which arguments produced each `.txt` file. The conclusion stands: I reproduced it (check 1).

### AA2-07 (minor): stale calibration figures outside C-028
- `knowledge/K-20261205T113150Z-ebow-force-calibration.md` still states 1.06–1.15 s, and S-KNOW pushes it to `qualitycoding/knowledge`. C-029 says "about 1.1 s on guitar". Restate both from the matrix (guitar EBow Normal 1.18–1.43 s, bass5 1.25–2.09 s), or mark them as spike-10 configuration figures that the matrix supersedes, as C-028 now does.

## Counts (this pass)

| Class | Assumptions (A-001..A-023) | Claims and decision premises audited | Unrecorded (U-1..U-5) | Total |
|---|---|---|---|---|
| VERIFIED | 15 (A-004 for the oracle model) | 3 | 1 (U-2) | 19 |
| REASONABLE-UNVERIFIED | 7 | 18 (including the D-043 sources) | 1 (U-3) | 26 |
| UNSUPPORTED/CONTRADICTED | 1 (A-012 consequences, AA2-01/02) | 1 (D-042 Lorentz premise, AA2-03) | 2 (U-4, U-5) | 4 |

U-1 is closed by D-042. Unrecorded assumptions that matter: U-4 (AA2-03) and U-5 (AA2-02).

Items needing action: AA2-01, AA2-02, AA2-03. AA2-04..AA2-07 are minor text or record fixes.

Verdict: FAIL
