---
id: L-20270101T171938Z-accepted-low-risk-on-velocity-was-the-owners-first-change-request
title: A risk accepted as Low because the listening gate would judge it, with its cheap spike not run, was the owner's first change request
status: active
supersedes: []
recurrence_of: L-20261007T150600Z-control-mapping-formulas-unverified
occurrences: 1
severity: Medium
tags: [domain:audio, phase:planning, kind:scope]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:38Z
---
## Trigger
A pre-mortem row proposes a minutes-long spike across a control's range and the plan accepts the risk 'G-LISTEN judges it' instead.
## What went wrong
Pre-mortem R-028 (Low, plausible) said velocity barely changes loudness and proposed a spike of tail level against velocity {0.1, 0.3, 0.6, 1.0}; the status was 'accepted: G-LISTEN judges velocity response', and PK-031 (L-20261007T150600Z, High) in the R0 list asks for every control mapping to be run across its full range. GATES question 7 described the behaviour in advance. At G-LISTEN round 1 the owner answered 'there doesn't seem to be much variation in max volume', and also 'not as pure a sound as I expected' for Harmonic mode (R-008, a calibration judged only by listening). Round 2 cost an engine change and new pairs.
## Correction
Round 2: velocity scales the exciter rail (about 6 dB per halving; demo 04 settles at -43.5 to -22 dBFS RMS) and Harmonic mode gets an output band-pass (Q 1; the strongest other partial moved from -24 to -31 dB). Proposed as T-CORE-046 and T-CORE-047; the oracle was not changed; GATES question 7 and R-028 still describe the old behaviour (planner-owed).
## Prevention rule
Run the proposed spike for every user-facing control mapping before accepting a risk on the ground that a listening gate will judge it, and write the spike's output file into the risk row.
## Detection check
Every risk row whose status contains 'G-LISTEN judges' cites a committed spike output.
## Evidence
premortem/RISK_REGISTER.md R-028, R-008; plan/GATES.md question 7; GATE-G-LISTEN.md Response (questions 2 and 7); GATE-G-LISTEN-r2.md; TEST_PROPOSALS.md T-CORE-046, T-CORE-047; DEVIATIONS.md 2026-12-29 (round 2 entry).
