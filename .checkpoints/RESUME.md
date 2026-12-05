# Resume note

**Where things stand:** Phase 1, research round 1 in progress (run `20261205T104110Z-magnetic-exciter-vst-plan`). Intake is complete (all defaults adopted, `plan/ASSUMPTIONS.md`). Spikes 01 (equations), 02 (string table) passed; spike 03 (regime matrix) is running in the background (`research/spikes/03-regime/matrix-*.jsonl`); spike 04 (perf) measured under load; spike 05 found and fixed missing JUCE Linux packages (the sandbox runs as root).

**Next action:** finish the regime matrix, write round-1 log with Sources checked, then rounds 2-3 (adversarial pass on load-bearing claims), then the source register (R7).

**Open questions:** listening reference pool (research/rounds/round-1.md); CPU margin on the Linux x64 runner (research/spikes/04-perf/output.txt).

**Candidate decisions:** assisted Normal/Harmonic via phase-compensated tracking band-pass plus a Raw mode (tools/oracle/mxg_ref.py); force scaled with string mass; EBow position as a fraction of sounding length.

**Do not redo:** equation checks (spike 01), table checks (spike 02), JUCE 9.0.6 pin lookup (git ls-remote, round 1).

**Human answers still to apply:** none.
