# Assumption audit (step 4.7, pass 4, owner-authorised beyond the protocol bound, 2026-12-09)

- Reviewer: fresh-context T2 agent (Claude Opus 5.5). It wrote none of the plan, none of the earlier audit passes and none of their responses.
- Branch and commit audited: `gen-20261205T104110Z-magnetic-exciter-vst-plan` at `7fe3a23`; changes since pass 3: `git diff 3217ef3 7fe3a23` (pass-3 response `1ce8bdd`; owner decisions D-044 `636b701`, D-045 and D-042 `2367960`; source register `7fe3a23`).
- Inputs read: `premortem/ASSUMPTION_AUDIT{,-2,-3}.md`; `HANDOFF.md` item 15; `plan/DECISIONS.md` (D-002, D-014, D-016, D-018, D-020, D-030, D-031, D-042..D-045); `plan/ASSUMPTIONS.md` (A-004, A-012, A-022); `plan/GATES.md` G-LISTEN; `plan/PLAN.md` status header and S-LISTEN; `research/SOURCES.md`, `research/claims.json` (new entries); `tools/oracle/mxg_ref.py`, `params.py`; `research/spikes/14-pluck-angle/*`, `research/spikes/03b-mono/*`; `tests/core/test_engine.cpp` (T-CORE-032, T-CORE-040), `tests/perf/perf_main.cpp`; `.checkpoints/state.json`.

## Checks run for this pass (no repository file changed except this one)

1. **Spike 14 reproduced.** `python3 research/spikes/14-pluck-angle/angle.py` gives output identical to `output.txt`.
2. **What y adds at 30°.** Script outside the repository (`/tmp/aa4/ydiff.py`, the same oracle calls as spike 14): the 30° EMF minus cos 30° × the 0° EMF, over 0.25–0.75 s, is −24.5 dB (guitar E2), −25.0 dB (G3) and −24.2 dB (bass E1) relative to the 30° signal. cos 30° alone accounts for −1.25 dB of the −1.55 to −1.63 dB that D-045 quotes.
3. **Oracle dynamics.** `StringState.step` (lines 447–456) uses the same `a1`, `a2`, `b1` and the same Kirchhoff–Carrier factor `kc` for both polarisations, and `apply_pluck` gives both the same modal shape scaled by cos θ and sin θ, with zero velocity. So, with the exciter off, (q_z, q_y) = (cos θ, sin θ) · Q(t) at all times: the motion stays in one plane, and no energy passes between the polarisations. The y signal reaches the output only through the even pickup factor exp(−ū_y²/(2σ_y²)) of D-016. This is why spike 14 at 90° has partial 3 or 4 dominant, and why z stays exactly zero there.
4. **Spike 03b re-run with the new oracle default (30°).** `research/spikes/03b-mono/mono_long.py`: tracked guitar string 33.3 dB above free decay (file and T-CORE-032 comment: 32.1 dB), 21.9 dB above the others (unchanged); bass 27.8 dB (file: 26.6). T-CORE-032's bounds (25 dB and 15 dB) still hold. `simulate_mono_capture` now plucks at the 30° default, so the stored 03b and 03c pluck outputs date from before D-045.
5. **Freesound pages read (2026-12-09).** symfonysid sound 43466 (`EBow_Guitar_C4_RS.wav`): CC0, 14.2 s, 44.1 kHz, 16-bit, mono, "Sample of a PRS Tremonti guitar being played with an Ebow", no chain stated. The pack page shows no licence (licences are shown per sound) and lists 12 sounds: C4, C♯4, D4, D♯4, E4, F4, F♯4, G4, G♯4, B4, C5, B5. spurioustransients sound 545877 (G2 drone): CC0, 2:20, 44.1 kHz, 24-bit, **stereo**, "Performed with an EBow on a Gibson SG with P90 pickups". PappaBert 578864: CC0, 1:14.4, 44.1 kHz, 24-bit, stereo, no amplifier, ZOOM H1 (as D-044 says).
6. **Pluck in demos and questions.** `grep -i pluck` finds nothing in D-031 (demos) or `plan/GATES.md`.
7. **CPU benchmark.** `tests/perf/perf_main.cpp` sets `PluckAmount 1` at the default angle, so T-PERF-001 now runs both polarisations on all six strings. Spike 04 measured two polarisations (`bench.cpp`, `bench2.cpp` headers), so the budget evidence still applies (consistent, no finding).

## Status of the pass-3 findings

| Pass-3 finding | Response | Status |
|---|---|---|
| AA3-01 check blind to derived files; no pre-push guard; no private channel; item 15 (d), (e) missing | D-043 (2): on-demand download into `.refs/`, sha256 check, a mismatch stops the step, the owner downloads where the sandbox cannot. (3): allowlist check in `listening-evidence` and in a pre-push hook (`scripts/install_hooks.sh`). (4): committed test `tests/meta/check_reference_publish_test.py` that plants exact and trimmed copies. (5): the owner builds private pairs locally with `scripts/make_blind_pairs.py`; only the answer key's sha256 is committed; U-6 is recorded. | **Resolved for the private route.** But D-044 now commits CC0 audio and builds pairs in the public bundle, which the allowlist as written rejects (AA4-01). |
| AA3-02 S-LISTEN inputs; Done-when post-conditions | D-043 and D-044 are in Inputs and Relevant decisions; Done-when lists the `LINKS.json` fields, the test, the hook and `git log --all --stat`. | **Resolved** for `add-references`. The D-044 path has no matching post-condition (AA4-06). |
| AA3-03 D-002 and D-043 disagree on where link records live | D-002 now says `references/LINKS.json` on the working branch. | **Resolved.** |
| AA3-04 stray space in G-LISTEN question 1 | Question rewritten. | **Resolved.** |

## HANDOFF item 15 checklist (D-043 and D-044 together)

| Requirement | Where | Met? |
|---|---|---|
| Search order, shortfall `D-###`, round logs | D-030, D-043, D-044, C-038, `research/SOURCES.md` | Yes |
| (a) terms read, nothing circumvented | D-044 (1): licence badge re-read per sound page; Freesound login left to the owner | Yes |
| (b) link record per reference with url, author, licence/terms URL, version/date, date accessed, sha256 | D-043 (1); D-044 (1) | Partly: D-044 writes "three link records" (one per pack) but a sha256 per file. REF-01 has 12 files and REF-02 four, each with its own sound page and licence badge (AA4-06) |
| `redistributable` flag; missing = false | D-043 (1), D-044 (1) | Yes |
| (c) private files and derivatives never published | D-043 (2), (5) | Yes |
| (d) on demand; the human downloads at a gate when the sandbox cannot | D-043 (2); D-044 (1) "at the gate" | Private route yes. D-044 route: the pairs are part of G-LISTEN's evidence, so "at the gate" comes after the step that needs the files (AA4-03) |
| (e) a hash mismatch stops the step | D-043 (2) | Private route yes; D-044 records the hash "at first download" and does not restate the stop rule for later rounds (AA4-06) |
| Every publishing step checks the flag; a test shows that the check fails | D-043 (3), (4) | Yes, but the allowlist also blocks the redistributable material D-044 publishes (AA4-01) |
| Counts by route at the gate and in the Phase 5 report | G-LISTEN "3 redistributable, 0 private" | Gate yes. The Phase 5 report is not in the repository, and the PLAN status header that summarises it gives no counts (AA4-06) |

## Audit of the new assumptions (D-042 rewrite, D-044, D-045)

| ID | Assumption or claim | What depends on it | Evidence | If false | Class |
|---|---|---|---|---|---|
| N-1 | REF-01..03 are CC0, so they are redistributable | D-044, `references/audio/`, public pairs | Check 5: CC0 shown on sounds 43466, 545877 and 578864; D-044 (1) has the implementer re-read each sound page and stop if it is not CC0; C-0xx records "confirmed by the owner" | — | VERIFIED (sampled; re-verification is in the plan) |
| N-2 | REF-01 covers "C4..B5" | Pair pitches | Check 5: 12 non-chromatic pitches (no A4, A♯4, C♯5..A♯5); the labels come from file names only | The implementer plans pairs at pitches that do not exist, or trusts a mislabelled file (B5 next to C5 with nothing between them is suspicious) | REASONABLE-UNVERIFIED (wording; AA4-02) |
| N-3 | 12 pairs can be formed at matched pitch within the playable range | G-LISTEN question 0 | 12 REF-01 pitches plus G2, B♭2, G3 = 15 ≥ 12; all lie within guitar E2..E6 (24 frets) | — | VERIFIED |
| N-4 | The references' unknown amplifier chain still allows a meaningful blind test, with the cue question as a guard | Pass condition, Done-when | Reasonable: the owner is asked which cue gave each pair away. But the Done-when lets any fail be attributed to the chain, so the test can no longer fail on string behaviour alone if the owner names the chain | — | REASONABLE-UNVERIFIED |
| N-5 (unrecorded) | Plug-in renders at default settings (25.5 in scale, default pickup type and position, 48 kHz float mono) are comparable with the references | Pair validity | Check 5: REF-01 is a PRS Tremonti (humbuckers, 25 in scale), REF-02 a Gibson SG with P90s (24.75 in, stereo, 24-bit); REF-01 is 16-bit mono; all are 44.1 kHz. D-044 fixes topology, mode, instrument and string, but not pickup type, scale, sample rate, channel count or bit depth | Pairs differ in file properties (shown by any player) or in an obvious pickup or noise colour, and the score measures the chain or the file format, not the string model | **UNSUPPORTED** (AA4-02) |
| N-6 (unrecorded) | The sandbox can obtain the Freesound originals before G-LISTEN | S-LISTEN action 0, the pair-building order | D-044 itself says that Freesound downloads need a login; the sandbox has no Freesound credential; the only fallback named is "at the gate", which is G-LISTEN, whose evidence must already contain the pairs | S-LISTEN stalls, or the implementer uses lossy previews (a cue in itself) | **UNSUPPORTED** (AA4-03) |
| N-7 | References are EBow Normal mode | Pairs rendered in Normal | Not stated on the pages read; the "drone, multisample" tags suggest plain sustained notes | Harmonic-mode references paired with Normal renders | REASONABLE-UNVERIFIED (folded into the AA4-02 pitch check: the dominant partial must be the fundamental) |
| N-8 | D-043's allowlist is compatible with D-044's publication of CC0 audio and pairs | Pre-push hook, `listening-evidence` | D-043 (3): "a publication may contain only the twelve demo WAVs …; **any other audio file … fails**". D-044 (1) commits `references/audio/*.wav`; S-LISTEN action 0 adds pairs to the evidence bundle | The hook blocks S-LISTEN's own pushes. The implementer must then weaken a fail-closed safety check (a `BLOCKED.md` condition under the default rule) or bypass the hook | **CONTRADICTED** (AA4-01) |
| N-9 | Default PluckAngle 30° "because a pick stroke is mostly parallel to the top while the magnetic pickup mostly senses z" | D-020 default, T-CORE-032, T-PERF-001, G-LISTEN tuning | θ is measured from z towards y (`engine.h`, `mxg_ref.py`). A stroke mostly parallel to the top means θ > 45°, so the stated physical reason points the other way. The real reason a low angle is needed is check 3: this model has no first-order lateral pickup sensitivity and no polarisation coupling, so a realistic (large) angle gives a quieter, octave-up note (spike 14: −18 dB at 90°, partial 3 or 4) | The owner tunes towards a realistic angle at G-LISTEN, hears a thin, octave-up pluck, and reads it as a tuning problem rather than missing physics | **CONTRADICTED** (AA4-04) |
| N-10 | "The two polarisations exchange energy through tension, so y is audible" | D-045 rationale | Check 3: with identical linear dynamics and a common tension term, the motion stays planar and no energy is exchanged; y is heard only through the pickup's even term | Misleads a later amendment (for example one adding beating), which would assume a coupling that does not exist | **CONTRADICTED** (AA4-04) |
| N-11 | y is audible | D-045, T-CORE-040 | At 90°: VERIFIED (spike 14 reproduced). At 30°: the y-specific part is about −24.5 dB below the signal (check 2), a small even-harmonic colouring; the quoted 1.55 dB difference is mostly the cos 30° scaling of z (1.25 dB). T-CORE-040's 30° band (0.5–3 dB) passes even if y were ignored; its 90° case is the real guard | — | REASONABLE-UNVERIFIED (at the default) |
| N-12 | The model has no polarisation-dependent frequency or damping | No beating, D-045 | Check 3: identical coefficients | — | VERIFIED (recorded as a limitation) |
| N-13 (unrecorded) | The owner can tune PluckAngle at G-LISTEN | D-045 "the owner tunes it at G-LISTEN" | Check 6: no demo plucks a string, and no question asks about the pluck | The calibration never happens; the 30° default stands untested by ear | **UNSUPPORTED** (AA4-04) |
| N-14 | The Lorentz field runs across the string (owner-confirmed) | D-014, D-042 | D-042 says owner-confirmed; A-022 and D-014 still say "owner to confirm, Phase 5 report" | — | VERIFIED (owner decision); stale text (AA4-05) |
| N-15 | Pluck-dependent evidence still holds after the oracle default changed to 30° | T-CORE-032, spikes 03b/03c | Check 4: bounds hold (33.3 and 21.9 dB against 25 and 15); the stored outputs and the T-CORE-032 comment predate D-045 | — | REASONABLE-UNVERIFIED (stale evidence, AA4-05) |

## Findings

### AA4-01 (needs action): D-043's allowlist rejects the CC0 audio and pairs that D-044 publishes (N-8)
- **Evidence.** D-043 (3) allows only the twelve D-031 demo WAVs, `SHA256SUMS`, `README.md` and tracked source files, and fails on "any other audio file". It runs as a pre-push hook on every push and in `listening-evidence`. D-044 (1) commits `references/audio/` (REF-01..03, at least 17 WAVs). S-LISTEN action 0 builds 12 blind pairs (24 WAVs) and "add[s] them to the evidence bundle". D-043 (5) says "the implementer may build the pairs itself in the evidence branch" when every reference is redistributable, but does not change the check.
- **Consequence.** S-LISTEN action 0's commit cannot be pushed with the hook installed, and the evidence job fails. Fixing that during execution means editing a fail-closed safety check in the middle of a step. That falls under the default rule's halt condition (security or data integrity), or invites a quiet weakening of the check.
- **Fix (text, D-043 (3)–(4) and S-LISTEN action 0).** Extend the allowlist: (i) a file under `references/audio/` passes only if its sha256 equals the sha256 of a `LINKS.json` record with `redistributable: true`; (ii) a pair file passes only if it is listed in a committed pair manifest (for example `pairs/MANIFEST.json`: file, sha256, source record IDs) whose every source record is redistributable. Everything else fails as before. Add a positive case to the committed test (a redistributable reference and a manifest-listed pair pass) beside the two negative cases. Then a test that passes cannot simply reject all audio. Also say where the pairs are built (sandbox renders or CI renders) and how they reach `evidence/G-LISTEN`.

### AA4-02 (needs action): blind-pair fidelity rests on unrecorded matching choices (N-2, N-5, N-7)
- **Evidence.** Check 5. The references are 44.1 kHz (REF-01 16-bit mono; REF-02 24-bit stereo); the renders are 48 kHz float mono. REF-01 is a humbucker guitar at 25 in scale, REF-02 an SG with P90s at 24.75 in; D-044 names neither the pickup type, position nor scale for the matching render. REF-01 is not the chromatic "C4..B5" that the text implies (12 pitches, named by file name only), and pitch and tuning (a 2007 recording, A = 440 Hz not stated) are not measured.
- **Consequence.** File properties and gross tone differences give pairs away. The cue question then attributes a fail to the chain, so the blind test cannot tell whether the string model is right.
- **Fix (text, D-044 (2)).** List the 15 usable pitches. Measure each reference's f0 and dominant partial before pairing; drop a file whose label or mode disagrees, and match the render's pitch with `BendRange`/pitch bend to within 5 cents. Render with Pickup humbucker at the bridge-to-neck position the owner chooses (default neck) and `ScaleFactor` 25/25.5 for REF-01, and single coil with 24.75/25.5 for REF-02 (P90 approximated; record it). Convert both members of every pair to one format (mono downmix, 48 kHz, 24-bit), strip metadata, and give the files neutral names. Record these choices in the evidence README.

### AA4-03 (needs action): no point at which the owner can supply the Freesound files before G-LISTEN's evidence is built (N-6)
- **Evidence.** D-044 (1): "Freesound downloads need a login, so the owner downloads them at the gate if the sandbox cannot". S-LISTEN action 0 builds the pairs before action 1 pushes the evidence, and G-LISTEN is triggered in action 2. Item 15 (d) needs a gate before the files are used. Freesound originals need an authenticated account; the sandbox has none, so this branch is the expected one, not the exception.
- **Fix (text).** Add an S-LISTEN action 0a: if the download fails, write a short gate record (`GATE-G-REFS.md`: list of sound URLs and expected file names) asking the owner to commit the CC0 files to `references/audio/` on `impl-<run_id>` (allowed: they are redistributable), or to attach them in chat; wait; then record each sha256 and continue. State that lossy Freesound previews are never used for pairs.

### AA4-04 (needs action): D-045's physical rationale is contradicted by the oracle, and the promised tuning has no material (N-9, N-10, N-13)
- **Evidence.** Checks 2, 3 and 6. A stroke "mostly parallel to the top" means θ > 45°, not 30°. The polarisations do not exchange energy in this model; y is heard only through the even pickup term, so large angles give a quiet octave-up note. No demo or G-LISTEN question involves the pluck.
- **Fix (text, D-045, D-031, G-LISTEN).** Restate the rationale: in this model the pickup has no first-order lateral sensitivity and the polarisations are uncoupled (no bridge admittance coupling, no frequency split), so a real horizontal pick stroke (about 60–90° from z) would sound thin and an octave up. 30° is a pragmatic choice that keeps z dominant, not a physical estimate. Replace "exchange energy through tension" with "the motion stays in the plane of the pluck; y reaches the output through the pickup's even lateral term (−18 dB and octave-up at 90°; about −24 dB of colouring at 30°)". Add one demo phrase (or extend demo 04) with Pluck 1 at 0°, 30°, 60° and 90°, and a G-LISTEN question that asks for the preferred angle and warns that large angles expose this limitation. Optional: list the missing coupling (bridge admittance, polarisation-dependent T60/frequency) as future work in A-022.

### AA4-05 (minor): stale and misplaced text
- In `plan/DECISIONS.md`, the D-045 paragraph sits between D-044's opening paragraph and D-044's REF-01..03 bullets and "Consequences", so the reference list reads as part of D-045. Move D-045 below D-044's consequences.
- D-030 was edited into an ungrammatical sentence: "D-044 … restores blind pairs alongside it with fixed questions about realism …". Its "Upgrade path" and G-LISTEN's evidence-bundle line ("`add-references` … switches S-LISTEN to blind pairs") still describe blind pairs as not yet present.
- A-022 and D-014 still say the Lorentz field direction is "owner to confirm, Phase 5 report"; D-042 and the checkpoint say it is confirmed.
- The T-CORE-032 comment and `research/spikes/03b-mono/output_long.txt` (and the 03c pluck files) predate the 30° oracle default. The re-run gives 33.3 dB and 21.9 dB (check 4). Re-run and note this, or pin `pluck_angle_deg=0` in those spikes.

### AA4-06 (minor): D-044-path post-conditions and records
- One link record per file (sound page URL, licence badge read, sha256), not per pack. Restate item 15 (e) for the D-044 path: a later download whose sha256 differs stops the step.
- S-LISTEN Done-when requires the check's test, the hook and `LINKS.json` fields only "after any `add-references`". Since D-044 makes them part of action 0, require them on every run.
- The pair answer key is "kept out of the evidence branch until the owner answers, then committed". Commit its sha256 in the gate record when the pairs are published (as D-043 (5) does), so that the scoring is tamper-evident and a lost sandbox is detectable.
- The Phase 5 summary (PLAN status header) does not state the counts by route (3 redistributable, 0 private) that item 15's "Visibility" requires; add them there.

## Counts (this pass: N-1..N-15)

| Class | Count | Items |
|---|---|---|
| VERIFIED | 4 | N-1, N-3, N-12, N-14 (N-11 is verified at 90° but counted under its default-angle class) |
| REASONABLE-UNVERIFIED | 5 | N-2, N-4, N-7, N-11, N-15 |
| UNSUPPORTED/CONTRADICTED | 6 | N-5, N-6, N-13 (unsupported); N-8, N-9, N-10 (contradicted) |

All rows from pass 3 not touched by these commits keep their pass-3 classes. The pass-3 unrecorded items U-5 and U-6 are now recorded and resolved for the private route (D-043). New unrecorded assumptions that matter: N-5, N-6, N-13.

Items needing action: AA4-01, AA4-02, AA4-03, AA4-04. AA4-05 and AA4-06 are minor text fixes.

Verdict: FAIL
