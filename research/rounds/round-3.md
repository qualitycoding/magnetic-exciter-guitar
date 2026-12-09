# Research round 3 (2026-12-05 to 2026-12-09)

Steps: R3 (gap analysis of round 2), R4 (depth on positions, force scaling, Lorentz, bloom, performance), R6 (spikes 03 re-runs, 03b, 04b, 09, 10, 11), R7 (source register and its review). Saturation: this round's searches and spikes produced corrections to the plan's own model, but no new external source or claim that changes a pin or a load-bearing external fact; the remaining open items are calibrations judged by listening (D-014, C-028, C-029) and the CPU margin (C-030), both carried as risks. Research stops at round 3 (minimum 3, maximum 6 for `standard`).

## R3 gaps from round 2 and what closed them

| Gap | Work | Outcome |
|---|---|---|
| EBow position model (R5 (e)) | oracle changed to a fixed position (0.30 of the open scale); matrix re-run | all guitar and bass EBow cases lock (spike 03) |
| Not-established oscillations counted as locked | growth and bloom recorded; 6 s and 10 s passes for slow cases; generator rejects unestablished cases | 276/276 cases established and locked (tools/oracle/data/regime_matrix*.jsonl) |
| Mass scaling against the research document | spike 10 sweep of the exponent | 0.5 for the reluctance force (slower bass bloom kept, D-014) |
| Bass sustainer at guitar distances | positions scaled with scale length | bass Polyphonic open strings sustain (superseded runs kept) |
| Lorentz bass bloom > 5.5 s at exponent 0.5 | per-string current trim exponent 1 | Lorentz bass cases established |
| Benchmark with unstable coefficients | spike 04b with real coefficients, complex-float state, FTZ | 0.17-0.27 of a core for the guitar string core at 96 kHz (C-030) |
| Pitch and mono-capture bounds after the model changes | spikes 09 and 03b re-run | T-CORE-031 bound 12 cents; T-CORE-032 bounds 25 dB and 15 dB |
| Frozen tests never run green | spike 11 sketch of every non-engine function | 20/28 core test cases green; engine untested in C++ (risk) |
| Source register licence cells | R7 review by a fresh agent (research/rounds/r7-review.md) | 4 licence cells and 1 summary corrected |

## Sources checked
No new external source was opened by the planner in this round; the R7 reviewer's re-reads of 11 register rows are listed in `research/rounds/r7-review.md`.

| Source | Accessed | Outcome | Reason |
|---|---|---|---|
| research/spikes/03-regime, 03b-mono, 04-perf, 09-pitch, 10-mass, 11-sketch (own spikes) | 2026-12-05 to 2026-12-09 | used | not external |
