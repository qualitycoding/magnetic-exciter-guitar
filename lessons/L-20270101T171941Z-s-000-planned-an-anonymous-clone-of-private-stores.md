---
id: L-20270101T171941Z-s-000-planned-an-anonymous-clone-of-private-stores
title: S-000 planned an anonymous git clone of the lesson and knowledge stores, which are private repositories
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:git, phase:planning, kind:wrong-assumption]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:41Z
---
## Trigger
A plan step clones the lesson and knowledge stores by URL, although the planning session had read them through an authenticated session tool.
## What went wrong
PLAN S-000 action 2 runs `git clone --depth 50 https://github.com/qualitycoding/Lessons ../Lessons` (and the same for knowledge). Both repositories are private, so the clone failed unauthenticated (DEVIATIONS.md 2026-12-09). The same class as L-20261022T120000Z-store-not-found-ask-human (a private store looked absent).
## Correction
The stores were attached through the session's repository tool and cloned read-only to /home/claude/lessons; no planned content changed.
## Prevention rule
Write the authenticated route (the session's repository tool) into S-000 for every private store the plan reads, with the anonymous clone only as a first probe.
## Detection check
S-000's command list contains no anonymous clone of a repository that R0 read through an authenticated route.
## Evidence
DEVIATIONS.md 2026-12-09 (second entry); plan/PLAN.md S-000 action 2; research/PRIOR_KNOWLEDGE.md header.
