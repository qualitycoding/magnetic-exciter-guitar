---
id: L-20261205T112400Z-actuator-constant-chosen-without-amplitude-check
title: An actuator force constant was chosen without checking the resulting amplitude
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [domain:audio, phase:research, kind:wrong-assumption]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:24:00Z
---
## Trigger
A physical constant of an actuator (force per ampere, efficiency) is picked as a round number for a topology that was not in the calibration run.
## What went wrong
The Lorentz constant 0.02 N/A gave a 2.8 mm string amplitude and +10 cents of tension pitch rise; it had never been checked against the amplitude the other topologies reach (spike 09 caught it).
## Correction
Swept the constant (spike 09, spike 10) and chose 0.0025 N/A, which gives an amplitude of the same order as the reluctance driver.
## Prevention rule
Calibrate every actuator constant against a stated target amplitude in a spike before it enters DECISIONS, for each topology separately.
## Detection check
DECISIONS cites a spike output beside every actuator constant.
## Evidence
research/spikes/09-pitch/output.txt; research/spikes/10-mass/output.txt
