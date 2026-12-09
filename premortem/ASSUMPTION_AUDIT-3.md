# Assumption audit (step 4.7, pass 3, the last permitted)

- Reviewer: fresh-context T2 agent (Claude Opus 5.5). It wrote none of the plan and none of the pass-1 or pass-2 responses.
- Branch and commit audited: `gen-20261205T104110Z-magnetic-exciter-vst-plan` at `3217ef3` (response to pass 2: `git diff 23cfa42 3217ef3`).
- Date: 2026-12-09.
- Inputs read: `premortem/ASSUMPTION_AUDIT.md`, `premortem/ASSUMPTION_AUDIT-2.md`; the diff of `3217ef3`; `HANDOFF.md` items 14 and 15; `plan/ASSUMPTIONS.md` (A-001..A-023); `plan/DECISIONS.md` (D-002, D-014, D-018, D-030, D-042, D-043); `plan/GATES.md` (G-LISTEN); `plan/PLAN.md` (S-LISTEN); `premortem/RISK_REGISTER.md` (R-009); `research/claims.json` (C-028, C-029); `research/SOURCES.md`; `knowledge/K-20261205T113150Z-ebow-force-calibration.md`; `research/spikes/03c-sustainer-single/*`; `tools/oracle/data/regime_matrix*.jsonl`.

## Checks run for this pass (no repository file changed except this one)

1. **Consistency grep** of `add-references`, `ebow.com`, `LINKS.json`, `check_reference_publish`, `redistributable`, `.refs`, "Phase 5 report" and "owner decision" across `plan/`, `premortem/RISK_REGISTER.md`, `research/`, `knowledge/` and `HANDOFF.md`. The `<paths or links>` form is now used in D-030, D-043, GATES (evidence bundle, allowed responses, branches) and PLAN S-LISTEN action 4. R-009 no longer says "owner decision". The ebow.com clip link was removed from G-LISTEN question 1, consistent with D-043 classing it "never used" (HANDOFF item 15, "none stated" licence).
2. **Spike 03c relabelling.** `python3 research/spikes/03c-sustainer-single/mono_env.py guitar6 '[[1,3]]' 10 0` reproduces `g_nopluck.txt` exactly (−126.0, −95.2, −86.2 … −78.6 dB), so the README's new row (guitar6 string 1 fret 3, C3, gain ×1) is right. Pass 2 already reproduced `g0_10.txt` and `b10.txt`.
3. **Matrix count.** `regime_matrix.jsonl` has 376 cases, as the corrected knowledge item states; its guitar and bass ranges match C-028 (pass 2, check 2).
4. **HANDOFF item 15 requirements against D-043 as written** (link records; `redistributable` flag, fail-closed; a check with a failing test; reference files never committed; counts by route). See the table below and AA3-01.

## Status of the pass-2 findings

| Pass-2 finding | Response in `3217ef3` | Status |
|---|---|---|
| AA2-01 departure not carried through | R-009 status now "planner decision D-030, a departure from A-012 listed for the owner; D-043 references route". S-LISTEN action 1 says "no reference audio has been obtained"; action 4 takes `<paths or links>` and follows D-043. GATES allowed responses and branches updated. A-012 and D-030 agree. | **Resolved**, except that S-LISTEN "Inputs" and "Relevant decisions/claims" still omit D-043 (AA3-02, minor). |
| AA2-02 fail-closed safeguards | D-043 now defines link records (`references/LINKS.json`, all item 15 (b) fields, missing flag = false), git-ignored `.refs/`, `scripts/check_reference_publish.py` run by `listening-evidence` before its push, a planted-reference failing demonstration (Rule 14), and counts by route at G-LISTEN and in the Phase 5 report. G-LISTEN states "0 redistributable, 0 private". | **Partly resolved.** The check matches only the sha256 of the original reference files, so it cannot catch derived material (trims, blind pairs), which item 15 (c) also forbids publishing; it runs only in `listening-evidence`, not before the implementer's own pushes, although D-043 says "any commit"; and step (5) passes pairs to the owner "privately" with no defined channel, so the only channels the implementer has are public ones. See AA3-01. |
| AA2-03 Lorentz field direction | D-014 states the force acts along z assuming a field across the string (y), owner to confirm; A-022 records it; D-042 now says the Lorentz force is *modelled* along z and explains why a field towards the pole pieces would push along y. | **Resolved.** |
| AA2-04 D-043 source descriptions | Pianobook corrected (TC Electronic Aeon, adjustable effects); Soniccouture noted as an Ableton Live pack and the round-1 "not relevant" explained; four entries added to `research/SOURCES.md`. | **Resolved.** (The Ableton Live 8.13+/9.0.1+ host requirement is implied by "Ableton Live pack" rather than stated; acceptable.) |
| AA2-05 D-042 citations | `StringState.step` cited; "no frozen test uses polarisation 1"; D-018 pluck now "triangular z displacement". | **Resolved.** |
| AA2-06 spike 03c labels | Per-file table with script, gain, instrument, note and pluck; bass index 1 = E1. | **Resolved** (check 2). |
| AA2-07 stale calibration figures | Knowledge item and C-029 restated from the matrix; spike-10 figures labelled as such. | **Resolved** (check 3). |

## HANDOFF item 15 checklist (D-043 as written)

| Requirement | Where | Met? |
|---|---|---|
| Search order and shortfall recorded in a `D-###`; round logs record what was searched | D-030, D-043, C-038, `research/SOURCES.md` lines 69–72 | Yes |
| (a) terms read; no paywall circumvented | D-043 (b): the owner buys it | Yes |
| (b) link record per reference with url, author, licence/terms URL, version/date, date accessed, sha256 | D-043 (1), `references/LINKS.json` | Yes |
| (c) files **and anything derived** never committed, pushed or attached | D-043 (2): `.refs/` git-ignored | Instruction yes; enforcement no for derived files (AA3-01) |
| (d) obtained on demand; human downloads at a gate if egress fails | Not stated; implied by `add-references: <paths or links>` | Partly (AA3-01 fix covers it) |
| (e) hash mismatch stops the step | Not stated in D-043 | No (folded into AA3-01) |
| Fail closed: flag checked by every publishing step; missing flag = false | D-043 (1), (3) | Partly: only the `listening-evidence` push is checked, and only for byte-identical originals (AA3-01) |
| A test shows the check fails on a private reference | D-043 (4): one planted copy, logged in `EXECUTION_LOG.md` | Yes for exact copies; no derived case; not a persistent test (AA3-01) |
| Counts by route at the gate and in the Phase 5 report | GATES G-LISTEN; D-043 | Yes |

## Re-audit table (changes from pass 2 only; every other row keeps its pass-2 class, which I re-read and agree with)

| ID | What depends on it | Evidence now | If false | Class |
|---|---|---|---|---|
| A-004 (amended) | D-042, CPU budget | Unchanged; D-042's premise now correct as a stated modelling choice. | — | VERIFIED (for the oracle model) |
| A-012 (amended) | D-030, D-043, S-LISTEN, G-LISTEN, R-009 | The departure is recorded consistently in A-012, D-030, R-009, S-LISTEN and GATES. | — | REASONABLE-UNVERIFIED (was UNSUPPORTED/CONTRADICTED) |
| A-022 (amended) | D-014, D-042 | Lists the Lorentz field orientation; owner to confirm. | — | REASONABLE-UNVERIFIED (now complete) |
| D-042 premise | y-idle skip | Recorded as a modelling choice tied to D-014/A-022. | — | REASONABLE-UNVERIFIED (was CONTRADICTED) |
| U-4 Lorentz field across the string | D-014, D-042 | Now recorded (A-022, D-014). | — | REASONABLE-UNVERIFIED (closed as unrecorded) |
| U-5 Non-redistributable references and pairs derived from them cannot reach a public branch | D-043, S-LISTEN action 4, D-002 | Hash-of-original check in one CI job only. | A trimmed clip or a blind-pair WAV built from a bought library is pushed to `impl-<run_id>` or `evidence/G-LISTEN` (public, D-002) and the check passes, because its hash is not a reference hash. | **UNSUPPORTED** (partly resolved; AA3-01) |
| U-6 (new, unrecorded) Blind pairs built from private references have a private channel to the owner | D-043 (5), S-LISTEN action 4 | None named. The implementer's channels are the public repository, its CI artefacts (for a public repository, downloadable by any signed-in GitHub user) and chat. | The implementer delivers pairs through a public channel, or cannot run the blind test at all. | **UNSUPPORTED** (AA3-01) |

Claims re-checked briefly: C-026..C-040 keep their pass-2 classes; C-028 and C-029 now agree with the matrix. No other load-bearing claim is unsupported or contradicted.

## Findings

### AA3-01 (needs action): the fail-closed reference check cannot see derived material, does not guard the implementer's own pushes, and pairs have no private delivery channel (U-5, U-6)
- **Evidence.** D-043 (3): `check_reference_publish.py` "fails when any file staged for publication (the `listening-evidence` job's `ev/` directory, any commit) has the sha256 of a non-redistributable reference". A trim, a resampled copy or a blind-pair WAV that contains reference audio has a different hash, so the check passes it. HANDOFF item 15 (c) forbids publishing "anything derived from it (trims, clips, spectra, pairs)", and the fail-closed rule covers "every step that could publish reference-derived material". D-043 places the check only in the `listening-evidence` job; "any commit" has no mechanism, and the implementer pushes `impl-<run_id>` to a public repository (D-002) at every step. D-043 (5) "passes them to the owner privately (outside the repository)" names no channel; the blind pairs are the derived files most likely to be published, because the implementer must get them to the owner. D-043 also omits item 15 (d) (human downloads at the gate when egress fails) and (e) (hash mismatch stops the step).
- **Consequence.** In the `add-references` path with a bought library (D-043 (b)), the one route the plan foresees, the safeguard fails open for exactly the material it exists to protect.
- **Fix (text only, in D-043 and S-LISTEN action 4).**
  1. Make the check an **allowlist**: it fails if any audio file (`.wav`, `.flac`, `.aif*`, `.mp3`, `.ogg`) is staged, tracked or placed in `ev/` other than the twelve demo renders named by `demos/*.events` (and any committed test fixtures listed by path), and it still fails on a reference sha256 match or a link record with a missing flag. Run it in `listening-evidence` before its push **and** as a git pre-push hook installed by S-LISTEN action 4 before any reference is obtained.
  2. Replace the single logged demonstration with a committed test (for example `tests/scripts/test_check_reference_publish.py`, run in CI) that plants both an exact copy and a trimmed copy of a fake private reference and asserts the check fails on each (Rule 14).
  3. Name the delivery route: pairs from non-redistributable references are **built by the owner**, with a committed script (for example `scripts/make_blind_pairs.py`) that reads the owner's local copies and the evidence-branch renders and writes the pairs and the answer key locally; the implementer commits only the seed and a sha256 commitment of the key, and scores the owner's answers against it. Or state that the implementer never transmits pairs built from private references and that this case is out of scope.
  4. Add item 15 (d) and (e) to D-043: the human downloads at the gate when the sandbox cannot; a sha256 mismatch stops the step and is recorded.

### AA3-02 (minor): S-LISTEN does not list D-043 as an input, and its Done-when has no post-condition for the references path
- S-LISTEN "Inputs" and "Relevant decisions/claims" list D-030 and D-031 but not D-043, although action 4 now follows D-043 (AA2-01 fix asked for this). Add D-043 to both.
- Rule 14 (artefact post-conditions): for the `add-references` branch, add to Done-when that `references/LINKS.json` parses and every record has all item 15 (b) fields, and that the check's test passed in the run.

### AA3-03 (minor): D-002 and D-043 disagree on where link records live
- D-002: "The listening evidence branch (S-LISTEN) holds only the plug-in's own renders and link records (D-030)." D-043 puts link records in `references/LINKS.json` on the working branch, and S-LISTEN action 1's evidence README lists no link records. Align D-002 with D-043 (cite D-043; say where link records live).

### AA3-04 (trivial): typo
- `plan/GATES.md` G-LISTEN question 1: "sound like an EBow :" has a stray space before the colon, left by the removal of the ebow.com link.

## Counts (this pass)

| Class | Assumptions (A-001..A-023) | Claims and decision premises audited | Unrecorded (U-2..U-6) | Total |
|---|---|---|---|---|
| VERIFIED | 15 | 3 | 1 (U-2) | 19 |
| REASONABLE-UNVERIFIED | 8 | 19 | 2 (U-3, U-4) | 29 |
| UNSUPPORTED/CONTRADICTED | 0 | 0 | 2 (U-5, U-6) | 2 |

U-1 was closed in pass 2 (D-042); U-4 is now recorded (A-022, D-014). Unrecorded assumptions that still matter: U-5 and U-6 (AA3-01).

Items needing action: AA3-01. AA3-02..AA3-04 are minor text fixes.

Verdict: FAIL
