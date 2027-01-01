#!/usr/bin/env python3
"""Mutation score from Mull SQLite reports (S-MUTATE). Standard library only.

  mull_score.py [--floor PERCENT] [--min-mutants N] report.sqlite [...]

score = killed / (killed + survived) * 100. Exit 0 when the score is at or above the floor and at least
--min-mutants mutants were decided, 1 otherwise, 2 on an unreadable or inconsistent report.

execution_status codes of Mull 0.39.1 (mull::ExecutionStatus): 1 Failed (the tests failed: killed), 2 Passed
(survived), 3 Timedout, 4 Crashed, 5 AbnormalExit (all three count as killed), 6 DryRun and 7 NotCovered
(not decided). The script checks the mapping against exit_status on every run: a "survivor" whose test
program exited non-zero, or a "killed" mutant whose test program exited 0 without a timeout, is a fatal
inconsistency, because the score would then be wrong.
"""
import argparse
import collections
import sqlite3
import sys

KILLED = {1, 3, 4, 5}
SURVIVED = {2}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--floor", type=float, default=0.0)
    ap.add_argument("--min-mutants", type=int, default=100)
    ap.add_argument("--survivors", action="store_true", help="list every surviving mutant (file:line:column mutator)")
    ap.add_argument("reports", nargs="+")
    a = ap.parse_args()

    per_file = collections.defaultdict(lambda: [0, 0])
    hist = collections.Counter()
    survivors = []
    for path in a.reports:
        try:
            con = sqlite3.connect(f"file:{path}?mode=ro", uri=True)
            rows = con.execute("select filename, directory, execution_status, exit_status, line_number, column_number, "
                               "mutator, mutation_replacement from mutant").fetchall()
        except sqlite3.Error as e:
            print(f"cannot read {path}: {e}", file=sys.stderr)
            return 2
        for filename, directory, status, exit_status, line, col, mutator, repl in rows:
            hist[(status, exit_status)] += 1
            if status in KILLED:
                if status == 1 and exit_status == 0:
                    print(f"inconsistent: killed mutant with exit status 0 in {filename}", file=sys.stderr)
                    return 2
                per_file[filename][0] += 1
            elif status in SURVIVED:
                if exit_status != 0:
                    print(f"inconsistent: survivor with exit status {exit_status} in {filename}", file=sys.stderr)
                    return 2
                per_file[filename][1] += 1
                survivors.append((filename, line, col, mutator, repl))

    print("execution_status, exit_status: count")
    for k, v in sorted(hist.items(), key=lambda kv: (str(kv[0]))):
        print(f"  {k[0]}, {k[1]}: {v}")
    killed = sum(v[0] for v in per_file.values())
    survived = sum(v[1] for v in per_file.values())
    print(f"{'file':40s} {'killed':>7s} {'survived':>9s} {'score %':>8s}")
    for f, (k, s) in sorted(per_file.items()):
        print(f"{f:40s} {k:7d} {s:9d} {100.0 * k / (k + s) if k + s else 0.0:8.1f}")
    if a.survivors:
        print("surviving mutants (file:line:column mutator -> replacement):")
        for f, line, col, mutator, repl in sorted(survivors):
            print(f"  {f.split('src/core/src/')[-1]}:{line}:{col} {mutator} -> {str(repl)[:60]!r}")
    decided = killed + survived
    score = 100.0 * killed / decided if decided else 0.0
    print(f"TOTAL mutants {decided} killed {killed} survived {survived} score {score:.2f} floor {a.floor:.2f}")
    if decided < a.min_mutants:
        print(f"FAIL: {decided} mutants decided, at least {a.min_mutants} required", file=sys.stderr)
        return 1
    if score < a.floor:
        print(f"FAIL: score {score:.2f} below floor {a.floor:.2f}", file=sys.stderr)
        return 1
    print("PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
