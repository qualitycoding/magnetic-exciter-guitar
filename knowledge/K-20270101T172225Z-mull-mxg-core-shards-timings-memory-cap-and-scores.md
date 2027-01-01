---
id: K-20270101T172225Z-mull-mxg-core-shards-timings-memory-cap-and-scores
statement: "For the seven source files of the mxg DSP core, Mull 0.39.1 (LLVM 19, ubuntu-24.04) made 871 mutants and the fast-list baseline took 60 to 87 s, so one job would need about 3.6 h; one shard per source file ran in 3 to 76 minutes, and a test-process memory cap (ulimit -v 3000000) was needed because the first modal shard starved its runner."
status: current
supersedes: []
tags: [subject:mutation-testing-cpp, subject:mull, tech:mull, tech:github-actions, phase:implementation]
applies_to_version: 0.39.1
source: { url: "reviews/MUTATION.md", doi: "", title: "Measurements and sharding; Result", locator: "sections Measurements and Result", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: [C-008, C-009]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:25Z
---
Shard times in run 48602592928: tables 4 min, alloc 3, pickup 4, params 5, blocks 7, modal 65, engine 76 (the whole run 76 minutes). Without the cap the hosted runner 'lost communication' (run 48568488112).

Scores, first full run (48602592928, 871 mutants, 546 killed, 325 survived, 62.69 percent): alloc 87.5, blocks 90.1, engine 37.1, modal 68.9, params 54.1, pickup 98.3, tables 96.3. After the velocity and Harmonic changes the whole-project run 52621353024 (commit ded2293) gave 877 mutants, 547 killed, 330 survived, 62.37 percent against a floor of 57; per-file scores of that run: not recorded. A timeout counts as killed. Mutants that only the [slow] tests (T-CORE-030, -032, -034, -039) kill are counted as survivors because the fast list is used.
