# Cold read 3 (T2): magnetic-exciter-guitar @ gen-20261205T104110Z-magnetic-exciter-vst-plan (a2aa049)

Read: HANDOFF, plan/{DECISIONS,PLAN,ENVIRONMENT,TRACEABILITY}, every frozen test, dsp.h, engine.h, src/plugin/*.h,
CMakeLists.txt, tools/oracle/{mxg_ref,make_golden}.py, spike 11. Ran check_freeze, check_headers and check_workflows
(all exit 0). Ran one throwaway oracle run in /tmp/cr3 (Drive 0, see N3). Nothing in the repository was modified.

## 1. Previous findings (coldread-2-T2.md)

| ID | Status | Evidence |
|---|---|---|
| C1 | RESOLVED | test_tables_blocks.cpp:66-71 checks s1 ≥ 0, s0 ≥ 0 only when T60h ≥ T60l/h², and γ₁ = 3 ln10/T60l; DECISIONS.md:37 agrees. |
| C2 | PARTLY | DECISIONS.md:45 now clips after decimation (correct). PLAN.md:131 (S-006 action 1) still says "D-019 (output soft clip **before** decimation)". See N2. |
| C3 | RESOLVED | ENVIRONMENT.md:189 sets `shell: sh` on the apk step. Residual (unverified, Low): no evidence that checkout v7's node runtime runs inside alpine:3.22. |
| C4 | RESOLVED | make_golden.py:183-186 reads tools/oracle/data/regime_matrix*.jsonl; DECISIONS.md:75 (D-023); no meta script references research/. |
| C5 | PARTLY | Spike 11 runs 20/28 core cases green (11-sketch/output.txt). Engine (T-CORE-030..037), T-RT-001, T-PLUG-001..004 and T-PERF-001 have never run against any implementation. N1 and N3 are exactly that kind of defect. The risk is "recorded as R-003", but no risk register exists (see N5). |
| H1 | RESOLVED | DECISIONS.md:35 gives the Lorentz trim exponent 1 = mxg_ref.py:356; the reluctance mass exponent of 0.5 = mxg_ref.py:337. |
| H2 | PARTLY | DECISIONS.md:71 now says setParam values are stored immediately, so noteOn uses them. The new sentence on Instrument/Topology release, however, makes the frozen tests fail (N1). engine.h:102 still says "applied at the next block boundary". |
| H3 | PARTLY | DECISIONS.md:43 adds push-only-changed values and the CC80 override rule. PLAN.md:185 (S-009) still says "parameters pushed with setParam at each block start". No T-PLUG test covers the mod-wheel or CC80 override. See N2. |
| H4 | RESOLVED | DECISIONS.md:37 sets t60High = min(Brightness, 0.95·Sustain), so it never throws. |
| H5 | RESOLVED | dsp.h:47-54 and dsp.h:94 add the `…Into` forms; dsp.h:83 and HANDOFF.md:52 say private members may change; DECISIONS.md:71 requires them. |
| H6 | RESOLVED | PLAN.md:205 runs the app, waits, takes the screenshot and kills the app inside one xvfb-run `sh -c`. (The check is "non-empty" only; a black frame would still pass.) |
| H7 | PARTLY | test_engine.cpp:252-253 adds floors (off > 0; untracked within 6 dB of free decay), so the trivial pass is closed. The bounds still come from oracle displacement with bias off, while the test measures EMF level (PK-029). |

Mediums:
- M1 resolved: PLAN.md:220 plants NaN output, with a fallback to a throwing editor.
- M2 still open: the command now matches ENVIRONMENT.md:144, but PLAN.md:219 still names `pluginval-*` jobs and DECISIONS.md:15 still names the job `perf` (it is `perf-linux-x64`).
- M3 mostly resolved: PLAN.md:44 lists the outcome per job. The Done-when at PLAN.md:47 still asks for "every job's build step green", but sanitizers, oldest-toolchain, alpine and perf build and test in one step.
- M4 resolved: CMakeLists.txt:23-25.
- M5 open: nothing says per-test CI outcomes are read from `reports-<id>/core-tests.xml`.
- M6 resolved: the bound is 3e-4 with a derivation (test_engine.cpp:120-122).
- M7 open: PLAN.md:80 still says "displacement and previous-sample displacement" for the complex-rotation state, and dsp.h:65 says "amplitudes".
- M8 open and **upgraded to High (N3)**.
- M9 partly: DECISIONS.md:71 specifies a seqlock, but PLAN.md:185 still says "two-slot buffer with an atomic index" (N2).
- M10 partly: D-023 (DECISIONS.md:75) acknowledges the chain difference and gives a decision rule. No measurement.
- M11 mostly resolved: HANDOFF.md:46-51 pins the external skill paths at commit 3f33f54. The lesson listing in S-000 action 2 still has no command.
- M12 open: `<asset URL>` placeholder and no .deb hash (ENVIRONMENT.md:265).
- M13 resolved: DECISIONS.md:43 defines legato.

Lows:
- L1 open: HANDOFF.md:8 item 11 `premortem/RISK_REGISTER.md` is still missing (now also N5).
- L2 resolved.
- L3 open: `tools/oracle/__pycache__/*.pyc` is still tracked.
- L4 open: CMakeLists.txt:41,59 pin by tag.
- L5 open: PLAN.md:21 puts build trees in "the working copy's parent", but HANDOFF and ENVIRONMENT use ./build.
- L6 open: these comments sit in frozen or header files.
- L7 open: ENVIRONMENT.md:64-65 sets `contents: write` for the whole workflow.
- L8 open: velocity scale of demo `on`, getTailLengthSeconds, and noise seed API.
- L9-L11 not re-checked.

## 2. New findings (implementer reading order)

### High

**N1. D-021's Instrument/Topology release rule makes T-CORE-030/031/032 and T-PERF-001 fail for a faithful engine.**
DECISIONS.md:71 says:
- "Parameter values are stored immediately by setParam, so a following noteOn/noteOnString uses them".
- "A change of Instrument or Topology releases every sounding string (as allNotesOff) at that boundary".

Every one of these tests does setParam(Instrument/Topology) → noteOnString → process():
- test_engine.cpp:184-187 (T-CORE-030; 276 cases, the first is Bass5/EBow);
- test_engine.cpp:217-220 (T-CORE-031);
- test_engine.cpp:237-243 (T-CORE-032, Topology=Sustainer);
- perf_main.cpp:22-24 (T-PERF-001, Topology=Poly).

At the first block boundary the engine sees a pending change (for example 0→2) and releases the note that was just started. The release damping is 30 s⁻¹, so the string dies:
- the regime cases with a non-default instrument or topology fail;
- T-CORE-032 fails;
- perf reports `sounding=0` and exits 1.

An implementer who follows D-021 literally cannot go green. One who deviates has to guess, and the default rule says to halt (BLOCKED.md) because the change touches frozen tests.
*Fix (DECISIONS only, no re-freeze):* "An Instrument or Topology change is applied inside setParam: if the value differs, every sounding string is released immediately (as allNotesOff) and the new value takes effect, so a note started after the call is unaffected." Also correct engine.h:102 ("stored immediately; coefficients of sounding strings recomputed at the next block boundary"). Since engine.h is a header, re-run T-META-003 or the header manifest if it hashes comments.

**N2. PLAN.md contradicts the fixed decisions in three places the implementer executes literally.**
- (a) PLAN.md:131 says "D-019 (output soft clip before decimation)". That is the defect C2 removed, and it overshoots 1.0, failing T-CORE-034, T-PLUG-003 and T-META-005.
- (b) PLAN.md:185 says "parameters pushed with setParam at each block start". That contradicts D-018 (DECISIONS.md:43), cancels the mod-wheel and CC80 overrides every block, and the H3 bug ships again.
- (c) PLAN.md:185 says "two-slot buffer with an atomic index", which contradicts the seqlock in D-021 (the M9 race).

PLAN.md is the step text the implementer follows, so a T2/T3 agent will implement the wrong thing.
*Fix:* edit PLAN.md:131 to "soft clip after decimation, at the host rate". Edit PLAN.md:185 to "push a parameter only when it differs from the last pushed value (D-018); latestView() via the D-021 seqlock". Add a T-PLUG case through the amendment machinery: CC1 then processBlock ×3 leaves `view().exciterFraction` at the wheel value.

**N3 (was M8). T-CORE-037's "Drive 0 → RMS < 1e-6" sits on a knife edge for a D-014-faithful engine.**
D-014 (DECISIONS.md:35) ramps in the bias I_off at every note-on whatever the Drive; the oracle does the same (mxg_ref.py:507, `env*i_off`). I ran the oracle with `drive_gain=0`, guitar string 3 fret 0, EBow, 2 s at 96 kHz (/tmp/cr3/drive0.py). The pickup EMF RMS over the last 100 ms is **9.91e-7**. The network passes about 0.95 of that at 196 Hz (load ∥ tone branch), so the expected output is about 9.4e-7 against the frozen bound of 1e-6 (test_engine.cpp:372). That is a margin of about 6 %, and float, decimator and ramp-shape differences can flip it. The bound has no derivation (README rule 3).
*Fix (decision only):* add to D-014: "Drive = 0 (driveGain 0) disables the bias I_off and the exciter loop entirely". The output is then exactly 0 and the test is robust. Then regenerate nothing.

### Medium

**N4. Spike 11's state code would not compile on the macOS jobs.** The sketch uses `std::from_chars` for float (sketch.cpp:263). Apple libc++ in Xcode 16.4 (macos-15, ENVIRONMENT.md:14) does not provide floating-point `from_chars`; libc++ only gained it in LLVM 20. Spike 11 ran only with g++/libstdc++, so it does not prove T-CORE-053/054 are implementable on all five platforms as sketched. D-020 also says "max_digits10 digits", while the sketch prints the shortest form. Both round-trip, but they differ.
*Fix:* in D-020 or S-002, name the parse method: `std::strtof` under the "C" locale with an end-pointer check, or `from_chars` behind `__cpp_lib_to_chars` with a strtof fallback. Note that the sketch is Linux-only.

**N5. R-003 and the risk register do not exist.** DECISIONS.md:75 and PRIOR_KNOWLEDGE.md:308 cite R-003, and HANDOFF.md:8 tells the implementer to read `premortem/RISK_REGISTER.md`, but there is no `premortem/` directory. The only statement that the engine is unsketched (the largest residual risk) therefore has no mitigation record. This breaks PK-022.
*Fix:* commit premortem/RISK_REGISTER.md with R-003 (engine unsketched; mitigation: S-006 runs T-CORE-030..037 early, plus the decision rule), or drop the references.

**N6. The spike 11 filter is wrong.** run.sh:10 uses `"~[regime],~[robustness],~[engine]"`. In Catch2 a comma means OR, so nothing is excluded, and output.txt shows the engine tests running and throwing. The summary is still honest (20 pass, 8 throw), but the script does not do what its header says.
*Fix:* `"~[regime]~[robustness]~[engine]"`, or filter by test-name pattern. Low impact.

**N7. T-CORE-033 bloom and T-CORE-030 run through the soft clip at 0 dB OutputGain.** The tail EMF is about 1.26 V RMS (M10), so tanh compresses the envelope. The 70 % point of the clipped output is then reached at about 45 % of modal amplitude, which shortens the measured bloom relative to the oracle's 1.18-1.73 s. The lower bound of 0.6 s probably still holds, but that has not been measured. This is folded under R-003 and needs a first S-006 run to settle.

### Low
- N8. HANDOFF.md:20 says only T-RT-000 and T-META-001..003 pass at hand-over. T-META-004 also passes, vacuously, because no workflow exists yet (check_workflows prints "workflows OK").
- N9. The S-010 screenshot check is "non-empty" only. Add "not a single colour" (`identify -format %k` > 1).

## Summary
- **Resolved:** C1, C3, C4, H1, H4, H5 and H6.
- **Partly resolved:** C2, C5, H2, H3 and H7. In each case the decision text is fixed, but PLAN.md or the engine header still says the old thing, or no engine sketch exists to prove it.
- **New High:** three findings.
  - N1: the D-021 release rule breaks T-CORE-030/031/032 and T-PERF-001.
  - N2: PLAN.md S-006 and S-009 contradict D-019, D-018 and D-021.
  - N3: T-CORE-037's Drive-0 bound has a 6 % margin against the oracle.
- **Fixes:** all three are text-only fixes to DECISIONS, PLAN and engine.h. None needs a test change.
