# Mutation testing of the DSP core (S-MUTATE)

Tool: Mull 0.39.1 with the LLVM 19 plug-in, clang-19 19.1.1 on `ubuntu-24.04`, run only in CI (`.github/workflows/mutation.yml`).
Mutated code: `src/core/src/*.cpp` (config `mull.yml`; tests and `_deps` are excluded). Mutators: Mull's default set (the report
shows `cxx_add_to_sub`, `cxx_mul_to_div`, the comparison mutators, increment and sign mutators).

## Install (action 1)

The install check passed in run 48565115183 (commit bfebb39). Two packages are needed, because `mull-19` depends on `mull (= 0.39.1)`
(see `DEVIATIONS.md` for the two corrections to ENVIRONMENT.md section 5):

| File | SHA-256 (pinned in `mutation.yml`) |
|---|---|
| `Mull-0.39.1-ubuntu-amd64-24.04.deb` | `5a39de65f8e78b93cc9f15fce7b24583af1dd14d84f5b41baf742cc556149617` |
| `Mull-19-0.39.1-LLVM-19.1.1-ubuntu-amd64-24.04.deb` | `a7bfe52757147e96058c02a4a52685142b16d8478600f92649be5d9fdb03af14` |

`mull-runner --version` printed `mull-runner 0.39.1` and `/usr/lib/mull-ir-frontend-19 (mull 0.39.1, LLVM 19.1.1)`.

## Measurements and sharding (action 3)

| Quantity | Value |
|---|---|
| Build of `mxg_core_tests` at `-O0 -g` with the plug-in | 31 to 41 s |
| Baseline of the fast list `mxg_core_tests "~[slow]"` under the plug-in | 60 to 87 s (15 827 assertions, 27 test cases) |
| Mutants (dry run) | 871 |
| Estimate, one job: 871 x 60 s / 4 workers | about 3.6 h without early exit; over the 60 min limit |

Decision: one shard per source file (a shard is a build with its own `mull.yml`, written by `scripts/mull_include_paths.py`), run in
parallel, with Catch2 `-a` so that a mutant's run stops at its first failing assertion. Measured shard times in the full run of
2026-12-10 (run 48602592928): tables 4 min, alloc 3, pickup 4, params 5, blocks 7, modal 65, engine 76; the whole run takes 76 minutes.
Every job has `timeout-minutes: 330`; the largest shard (engine, 302 mutants) uses a quarter of that.
Each test process is capped with `ulimit -v 3000000`: without a cap the first modal shard starved its runner ("the hosted runner lost
communication", run 48568488112).

## Result (action 5)

Full run 48602592928 on commit e7028df, `mutation-gate` green. The runner never decides (`--mutation-score-threshold 0`); the score
comes from `scripts/mull_score.py` over the SQLite reports.

| Source | Killed | Survived | Score % |
|---|---|---|---|
| `alloc.cpp` | 21 | 3 | 87.5 |
| `blocks.cpp` | 109 | 12 | 90.1 |
| `engine.cpp` | 112 | 190 | 37.1 |
| `modal.cpp` | 175 | 79 | 68.9 |
| `params.cpp` | 46 | 39 | 54.1 |
| `pickup.cpp` | 57 | 1 | 98.3 |
| `tables.cpp` | 26 | 1 | 96.3 |
| **Total** | **546** | **325** | **62.69** |

An earlier full run (48582625713, commit 7b173d4) gave 544 killed and 327 survived (62.46 %, the first full score). The two modal
mutants that differ are timeouts versus kills; the report counts a timeout as killed.

- **Floor:** 57 (`scripts/mull_floor.txt`: the first full score, 62.46, minus 5 points, rounded down; never above 70).
- **Planted failure:** every gate run also runs `mull_score.py --floor 101` and fails if it passes; the log of run 48602592928 shows
  `TOTAL mutants 871 ... floor 101.00` and the step green, so the gate fails when it should. The score script also exits 2 when a
  survivor's test program exit status is non-zero (checked on a synthetic report).
- **Fast list:** the `[slow]` tests (T-CORE-030, -032, -034, -039) are left out of mutant runs; mutants that only those tests kill
  count as survivors here (DEVIATIONS.md).

## Survivors (action 7)

All 325 survivors are in `reviews/mutation-survivors.txt` (file:line:column, mutator, replacement). By mutator the biggest groups
are `cxx_mul_to_div` 68, `cxx_lt_to_le` 52, `cxx_add_to_sub` 35, `cxx_eq_to_ne` 27, `cxx_div_to_mul` 25, `cxx_sub_to_add` 21.
Engine survivors lie in four places: the set-up code (lines 80 to 160, filters and network), `configureVoice`/`updateWeights` (320 to 440),
the audio-rate loop and the control tick (480 to 680), and the public interface (720 to 800).

These regions are the paths that `reviews/CODE_REVIEW.md` section 3 lists as having no frozen test (voice stealing and legato,
Instrument and Topology switches while strings ring, most parameters, `view()` in the non-EBow topologies). Closing them takes new
frozen tests, which only the planner can add (HANDOFF amendment machinery), so none were written here; `TEST_PROPOSALS.md` lists
T-CORE-045 for them. Mutation testing never blocks S-LISTEN, and no survivor was ignored silently: each one is in the file above.
