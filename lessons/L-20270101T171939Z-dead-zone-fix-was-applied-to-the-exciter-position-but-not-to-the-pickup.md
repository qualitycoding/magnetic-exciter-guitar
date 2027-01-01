---
id: L-20270101T171939Z-dead-zone-fix-was-applied-to-the-exciter-position-but-not-to-the-pickup
title: A dead-zone fix was applied to the exciter coil positions but the same defect in the pickup position went unchecked
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [domain:audio, phase:specification, kind:wrong-assumption]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:39Z
---
## Trigger
A model has several positions along the string (exciter drive coil, exciter sense coil, pickup centre) and a pre-mortem found notes that are silent when one position passes the fret.
## What went wrong
Pre-mortem R-004 found EBow notes at fret 20 and above silent and D-017 clamps both exciter coil positions. The pickup centre has no clamp: with the default PickupPosition 0.16 m and ScaleFactor 0.85, guitar notes at frets 22 to 24 are silent (break A-004, found by S-ADVERSARIAL; R-065). No frozen test sweeps the pickup over the fret range. Clamping changes the calibrated make-up gains, so the implementer could not decide it.
## Correction
Left open for the planner as R-065: clamp the pickup as D-017 does for the exciter, or document the dead zone.
## Prevention rule
When a sweep finds a dead zone for one position parameter, repeat the same fret sweep for every other position parameter of the model and record each outcome in the decision.
## Detection check
A frozen sweep covers every position parameter over frets 0 to 24 and asserts output above the silence floor, or the decision names the dead zone as by design.
## Evidence
reviews/ADVERSARIAL_REVIEW.md A-004; reviews/REVIEW_RISKS.md R-065; premortem/RISK_REGISTER.md R-004; plan/DECISIONS.md D-017.
