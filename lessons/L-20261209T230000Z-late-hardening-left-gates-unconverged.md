---
id: L-20261209T230000Z-late-hardening-left-gates-unconverged
title: Pre-mortem fixes made after most cold-read passes were spent left the cold read and assumption audit unconverged
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [domain:planning, phase:review, kind:process]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T23:00:00Z
---
## Trigger
Pre-mortem rounds change many documents after the cold-read gate has already used most of its passes.
## What went wrong
Four cold-read passes ran before the pre-mortem; three pre-mortem rounds then changed decisions, tests and workflows. Cold-read pass 5 (the last) found 10 new text items, and the assumption audit failed all three passes, each fix exposing the next layer (reference-safety rules, an unrecorded force direction).
## Correction
All items were fixed in text; the Phase 5 report states that neither gate reached a clean pass and that the last fixes are unreviewed.
## Prevention rule
Reserve at least two cold-read passes and one assumption-audit pass for after the pre-mortem converges, and check every changed decision against HANDOFF's verbatim rules before handing it to a reviewer.
## Detection check
Before the pre-mortem starts, count the cold-read passes left; if fewer than two, stop and report.
## Evidence
research/coldread/coldread-5-T2.md; premortem/ASSUMPTION_AUDIT-3.md
