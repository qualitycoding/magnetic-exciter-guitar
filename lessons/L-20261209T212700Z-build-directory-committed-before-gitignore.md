---
id: L-20261209T212700Z-build-directory-committed-before-gitignore
title: build/ and a venv were committed with `git add -A` before the scaffold step wrote .gitignore
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:git, phase:implementation, kind:process]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T21:27:00Z
---
## Trigger
The first commit of a run is made with `git add -A` after a build tree and a Python venv were created inside the working copy, but the step that writes `.gitignore` comes later in the plan (S-001 writes it; S-000 builds first).
## What went wrong
S-000 committed 174 files of `build/` (including a gitlink to the fetched Catch2 checkout) and pushed them. A force-push to repair the branch was refused by the environment's permission check, so the junk stays in the branch's history and a second commit stops tracking it.
## Correction
`git rm -r --cached build`, `.gitignore` with `build*/`, `.venv/`, `.refs/` and `*.wav` (except `demos/`), pushed as a normal commit.
## Prevention rule
Before the first commit of a step that built anything in the working copy, run `git status --short | grep -E '^\?\? (build|\.venv)'` and add the paths to `.gitignore` (or stage named files only) first; never use `git add -A` before `.gitignore` exists.
## Detection check
`git ls-files | grep -cE '^(build|\.venv)/'` prints 0 on every commit of the branch (`git log --stat --format= | grep -c ' build/'` prints 0 for new commits).
## Evidence
Commit d1a7a44 (added) and 910779a (untracked); the two commits cancel in the net diff to `main`.
