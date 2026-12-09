---
id: L-20261205T112500Z-design-choice-contradicted-owner-document
title: A design choice contradicted an explicit recommendation in the owner's design document
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [domain:audio, phase:specification, kind:scope, applies:all]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:25:00Z
---
## Trigger
The owner supplies a design document, and a planning spike suggests a change that touches something the document states explicitly.
## What went wrong
Force was scaled with string mass so that every string bloomed equally, against the document's explicit advice to keep unnormalised force so that bass strings bloom more slowly; the R5 review found the contradiction.
## Correction
Chose a square-root scaling that keeps the document's slower bass bloom, recorded it as a calibration and listed it for the owner in the Phase 5 report and at G-LISTEN.
## Prevention rule
Before adopting a design choice, search the owner's document for statements on the same quantity; when they disagree, record the conflict as a decision listed for the owner.
## Detection check
Every decision that departs from the owner's document names the document's section and is listed in the Phase 5 report.
## Evidence
plan/DECISIONS.md D-014; research/rounds/round-2.md
