# Cold read 6 (T2, extra pass approved by the owner on 2026-12-09): magnetic-exciter-guitar @ gen-20261205T104110Z-magnetic-exciter-vst-plan (7fe3a23)

Scope: the changes since 4691b61 (`git diff 4691b61 7fe3a23`): D-042, D-043, D-044, D-045, the edits to D-002, D-014, D-018, D-020 and D-030, PLAN S-LISTEN and the status header, GATES G-LISTEN, ASSUMPTIONS A-004, A-012 and A-022, TRACEABILITY, tests/ (T-CORE-040, golden `param_rows`), tests/README.md, claims.json, SOURCES.md and RISK_REGISTER. I also re-checked the cold-read-5 fixes CR5-01..10. Pair construction was compared with the pinned skill `audio-blind-listening-validation` at 3f33f54 (SKILL.md and `scripts/make_blind_pairs.py`).

**Checks run** (outside the tree; nothing was changed apart from this file):
- `check_freeze` passes ("freeze manifest OK"). `check_golden` passes: "golden fixtures reproduce (to 1e-12 relative)", with 376 regime cases.
- PluckAngle is consistent in all of these places:
  - `engine.h:37`: last before `Count`;
  - `params.py:33`;
  - `golden_data.inc:117`;
  - D-020 table, DECISIONS.md:70;
  - spike 11 `sketch.cpp:232`, re-run with all tests passing.
- T-CORE-050, -051, -053 and -054 enumerate the table generically, so they cover the new row. T-PLUG-001/004 also use the table, which is generic.
- T-CORE-040 is feasible. I re-ran the oracle for its three cases:
  - Level differences from spike 14: 30° gives 1.55/1.58/1.63 dB; 90° gives 17.92/18.42/17.85 dB. Both fall inside the 0.5..3 dB and 12..24 dB bounds.
  - Pickup EMF peaks over 0–0.75 s: guitar E2 +3.1 dBV, G3 +10.5 dBV, bass E1 −2.2 dBV.
  - With OutputGain −24 dB and the M implied by make_golden section 14, the output peak is about −19 dBFS (0.11) and −16.5 dBFS (0.15). M is about −5.4 dB for EBow Guitar6 Normal and about +9.7 dB for EBow Bass5 Normal.
  - So the peak bound 0.5 has about 10 dB of margin, and the soft clip stays linear.
  - The ratios do not depend on M and only weakly on the network: the dominant partials are 2–4, far below the pickup resonance.
  - The case is consistent with D-014 (Drive 0 turns everything off), D-016 (the y window is even, so sensing is second order) and D-019.
- The oracle's mono-capture pluck now defaults to 30°. I re-ran spike 03b long (guitar) with it: tracked string +33.3 dB over free decay (was 32.1), +21.9 dB over the others (unchanged). The T-CORE-032 bounds of 25/15 dB still hold, so this is not an item.
- Every AA-, AA2-, AA3-, U- and C- ID referenced in the changed text exists.
- CR5-01..10 are applied:
  - CR5-01: bench-spike.yml is deleted in S-001.
  - CR5-02: HANDOFF.md:47 replaces the line in place.
  - CR5-03: D-019 formula and "action 4".
  - CR5-04: zz-bad.yml.
  - CR5-05: GATES G-PERF bundle.
  - CR5-06: README wording.
  - CR5-07: D-031 slugs.
  - CR5-08: tests/README.md:17,20.
  - CR5-09: D-023 "floored at 0 dB".
  - CR5-10: `[mull-install-check]` trigger.
  - Exception: CR5-06's YAML README (ENVIRONMENT.md:282) now contradicts D-044; see CR6-08.

## Items

**CR6-01 — contradiction (the allowlist check rejects the CC0 audio and the pairs that the plan requires).**
- D-043 (3), DECISIONS.md:92, sets up `check_reference_publish.py` as an allowlist. A publication "may contain only the twelve demo WAVs named in D-031, `SHA256SUMS`, `README.md` and the repository's own tracked source files; any other audio file … fails". It runs in `listening-evidence` before the push and as a pre-push hook "on every push to the public repository".
- S-LISTEN action 0 (PLAN.md:295) and D-044 consequence (1) (DECISIONS.md:100) commit REF-01..03 under `references/audio/` and put 12 blind pairs into `evidence/G-LISTEN` (PLAN.md:296, GATES.md:9).
- Both are "other audio files". So the hook blocks the push of `impl-$RUN`, and the evidence job fails its own check.

*Fix:* in D-043 (3), widen the allowlist:
- files whose sha256 matches a `references/LINKS.json` record with `redistributable: true`;
- pair files `pair-NN-{A,B}.wav` whose sources (the pair manifest) are all redistributable references.

Everything else stays fail-closed.

**CR6-02 — blocking (the evidence job that S-001 writes "exactly" cannot produce the bundle S-LISTEN needs).**
- ENVIRONMENT.md:56 says `ci.yml` is written "exactly as follows". Its `listening-evidence` job:
  - renders only `demos/*.events` (ENVIRONMENT.md:269);
  - empties the branch tree with `git rm -r .` (:277);
  - copies only `../out/*.wav` (:281);
  - writes "No reference recordings (plan D-030)" (:282);
  - runs no reference check before `git push` (:284).
- S-LISTEN action 0/1 (PLAN.md:295-296) requires the 12 blind pairs in the bundle, and D-043 (3) requires `check_reference_publish.py` to run in that job before its push (DECISIONS.md:92).
- No step tells the implementer to change `ci.yml` or gives the YAML, so they must invent it or log a deviation.

*Fix:* give the amended job text in ENVIRONMENT section 4 and name the S-LISTEN action that installs it. The job must:
- copy the committed pair directory (`listening/round-N/pairs/`);
- write a README crediting REF-01/REF-02 under CC0 (skill section 4, "attribution for the reference material");
- run `python3 scripts/check_reference_publish.py ev/` before the push.

**CR6-03 — blocking (the Freesound download happens "at the gate", but the gate opens after the files are needed).**
- Action 0 (PLAN.md:295) and D-044 (1) (DECISIONS.md:100) say: if Freesound's login blocks the sandbox, "the owner downloads them at the gate".
- G-LISTEN opens only at action 2 (PLAN.md:297; GATES.md:8). That is after action 0 has already needed the files to build the pairs, and after action 1 has published them.
- No pre-gate request and no channel are defined for getting the owner's files into the sandbox. HANDOFF names chat, file edit or PR comment for responses only.

*Fix:* in action 0, if the download fails, write a `BLOCKED.md`-style request (or a `GATE-G-LISTEN-REFS.md`) naming the exact files and pages. Ask the owner to commit them to `references/audio/` on `impl-$RUN`; they are CC0, so committing is allowed. Then stop. On resume, record the sha256 of the committed files in `LINKS.json`.

**CR6-04 — guess (how the blind pairs are built is not defined).**

The plan leaves these open:
- which stems are used: REF-01 is "pack page lists C4..B5" with no verified file list;
- how the 12 pairs split between REF-01 and REF-02. D-044 names REF-02 G2/B♭2/G3 (DECISIONS.md:100), but the skill's `make_blind_pairs.py` draws `rng.sample(stems, 12)` from all matching stems, so REF-02 may be dropped;
- the candidate renders: event files, where they live, length, velocity, Drive, Position, Pluck, pickup;
- the file naming that makes candidate stems match `EBow_Guitar_<pitch>_RS` and the REF-02 drone names, as the script requires;
- the window: D-044 says "cut at detected onsets to the same length", while the skill offers `--window start|middle`, 1.0 s and −23 dBFS;
- where `scripts/make_blind_pairs.py` comes from: action 0 uses it, but only D-043 (5), the `add-references` path, says it is committed. The plan does not say to copy it from the skill at 3f33f54.

*Fix:* in D-044, list:
- the 12 stems: for example REF-02 G2, B♭2, G3 plus 9 named REF-01 pitches;
- one events template: `demos/pairs/<stem>.events` with `on <midi> 1.0`, defaults otherwise, 4 s;
- the script source (the skill's script at 3f33f54, copied verbatim to `scripts/`);
- the command line: `--pairs 12 --window start --seconds 1.0 --rms-db -23 --seed <N>`;
- the selection rule: pass exactly those 12 stems.

**CR6-05 — guess (where the answer key lives before the owner answers).**
- Action 0 (PLAN.md:295) says the key is "kept out of the evidence branch until the owner answers, then committed".
- The skill's script writes `key.json.b64` and `sources.json.b64` into the pair output directory (make_blind_pairs.py:97-99), so they would be copied with the pairs.
- The sandbox is ephemeral (HANDOFF.md:11), and Rule 6 requires everything to be committed. Every branch of this public repository is visible (D-002, DECISIONS.md:9; U-6 at DECISIONS.md:92).
- So the implementer cannot tell whether to commit the key now (where?), keep it only in the sandbox (and risk losing it), or follow the skill and ship it base64-encoded.

*Fix:* state one place. For example:
- commit `listening/round-N/key.json.b64` and `sources.json.b64` on `impl-$RUN` (base64, as the skill does), and write their sha256 into `GATE-G-LISTEN.md`;
- the evidence job copies only `pair-*.wav`;
- score with the skill's `score_blind.py` after the response.

**CR6-06 — contradiction (D-002 forbids reference audio on the evidence branch).**
- D-002 (DECISIONS.md:9): "The listening evidence branch (S-LISTEN) holds only the plug-in's own renders."
- PLAN.md:296 and GATES.md:9 put 12 pairs cut from the CC0 references on `evidence/G-LISTEN`.

*Fix:* change D-002 to "holds the plug-in's renders and blind pairs from redistributable references only (D-044); never private-reference material (D-043)".

**CR6-07 — guess (whether references/ and the new scripts go to `main`).**
- D-040 (DECISIONS.md:86) lists what travels to `main` and what stays behind. It names neither `references/` (`LINKS.json`, CC0 WAVs, README), nor `scripts/check_reference_publish.py`, `install_hooks.sh` and `make_blind_pairs.py`, nor the pair/key files.
- S-INTEGRATE (PLAN.md:314) strips only `research premortem .checkpoints lessons knowledge`. So about 30 CC0 WAVs and the round files would enter the pull request by default.

*Fix:* add these paths to one of D-040's two lists, and if they stay off `main`, add them to the S-INTEGRATE `git rm` list.

**CR6-08 — contradiction (stale "no references / demo-only" text next to D-044).**
- D-030 (DECISIONS.md:80) still says "The searches found no redistributable dry EBow or sustainer recording … (C-038)". C-038 (claims.json:1149) now states that CC0 recordings exist.
- D-043 (DECISIONS.md:92): "No reference is therefore obtained by the plan, and the gate is the demo gate".
- GATES.md:9: "A response `add-references` … switches S-LISTEN to blind pairs". Blind pairs are already in round 1.
- HANDOFF.md:29: "`G-LISTEN` (demo listening, up to 3 rounds)".
- The YAML README (ENVIRONMENT.md:282): "No reference recordings (plan D-030)".

*Fix:* reword each to match D-044. Blind pairs come from CC0 REF-01/02 from round 1; `add-references` adds further references.

**CR6-09 — contradiction (an S-LISTEN Done-when condition that cannot be met, and missing post-conditions).**
- PLAN.md:302: after any `add-references`, "no reference-derived file is in the repository (`git log --all --stat` shows none)". This always fails, because action 0 commits REF-01..03 and the evidence branch holds pairs cut from them (PLAN.md:295-296; DECISIONS.md:100).
- On the D-044 path (no `add-references`), Done-when checks none of action 0's artefacts: the `LINKS.json` fields, `check_reference_publish_test.py` passing, the hook installed. That breaks Rule 14 (artefact post-conditions).

*Fix:*
- Change the condition to "no file derived from a reference whose `redistributable` flag is not true".
- Make the `LINKS.json`, test and hook conditions unconditional.

**CR6-10 — contradiction (the D-044 reference list sits under D-045).**
- D-044 (DECISIONS.md:94) ends after "…demo questions only".
- The REF-01..03 list and "Not used … Consequences (1)(2)" (DECISIONS.md:97-100) come after D-045 (pluck angle, DECISIONS.md:96), so they read as part of D-045.
- PLAN.md:295 and GATES.md:9-10 cite "D-044" for the REF list, the link-record fields and the pair recipe.

*Fix:* move DECISIONS.md:97-100 so they directly follow line 94, before D-045.

**CR6-11 — guess (the editor layout omits the new parameter).**
- S-010 (PLAN.md:205) assigns every table key to a group: Instrument, Exciter (… `pluck`), Strings, Pickup, Output. It leaves out `pluck_angle`.
- T-PLUG-004 (test_plugin.cpp:92) requires one control per table row, so the implementer must choose a group.

*Fix:* add `pluck_angle` to the Exciter group after `pluck`.

**CR6-12 — contradiction (TRACEABILITY implementing step for T-CORE-040).**
- TRACEABILITY.md:8 (SC-2) now lists T-CORE-040 with "Implemented in S-002, S-003".
- The test's own row (TRACEABILITY.md:51) and PLAN S-006 evidence (PLAN.md:137) name S-006: the pluck split is engine code, D-018 via S-006 action 2.

*Fix:* add S-006 to SC-2's "Implemented in" column.

## Note (not an item)
G-LISTEN question 1 (GATES.md:12) asks the owner to listen to REF-01..03 in `references/audio/`. Under CR6-03 the owner may also have downloaded those files. Knowing the exact source clips can let the owner recognise the reference side of a pair, which weakens the blind test. Consider asking question 0 first and pointing to `references/audio/` only after the pair answers are recorded.

## Summary
- Blocking: 2 (CR6-02, CR6-03)
- Guess: 4 (CR6-04, CR6-05, CR6-07, CR6-11)
- Contradiction: 6 (CR6-01, CR6-06, CR6-08, CR6-09, CR6-10, CR6-12)

The PluckAngle change (D-045, T-CORE-040, oracle, golden, D-020, engine.h, sketch) is consistent and feasible. Every item lies in the listening-reference changes (D-043/D-044/S-LISTEN), apart from CR6-11 and CR6-12. All fixes are text changes to DECISIONS, PLAN, GATES, ENVIRONMENT, HANDOFF or TRACEABILITY; none touches a frozen test or the manifest.

Items: 12

FAIL
