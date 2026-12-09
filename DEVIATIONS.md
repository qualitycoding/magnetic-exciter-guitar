# Deviations

- 2026-12-09, S-000: the sandbox's system Python is 3.13.18, not the 3.12 named in D-001. The venv packages are the pinned versions (numpy 2.3.5, scipy 1.16.3, sympy 1.14.0, soundfile 0.13.1); T-META-002 passes to 1e-12 under this interpreter, as it did for the planner (D-023 notes Python 3.13.5). CI uses the runner's Python.
- 2026-12-09, S-000: the planned store clones `git clone https://github.com/qualitycoding/Lessons ../Lessons` failed unauthenticated (private repositories); the stores were attached with the session's repository tool and cloned read-only to /home/claude/lessons (lowercase name as the tool returned it). No planned content changed.
