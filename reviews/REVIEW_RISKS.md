# Residual risks from S-REVIEW (for the planner to merge into `premortem/RISK_REGISTER.md`)

IDs continue the register (last row R-052). Severity classes as in `premortem/RISK_REGISTER.md`.

| ID | From | Severity | Description | Status |
|---|---|---|---|---|
| R-053 | F-002 | Medium | A large tension step (BendRange up to 12, bend flipping +1/-1) pumps energy into a sounding string because D-022 keeps displacement and velocity across a frequency change. The runaway guard cuts the string at 20 pickup gaps; an energy-conserving retune would change D-022 and T-CORE-022. | accepted until G-LISTEN |
| R-054 | F-007 | Medium | JUCE 9.0.6 is pinned; 9.0.7 (2026-12-07) hardens VST3 state-stream reading and bus negotiation. Needs a D-001 amendment, then a CI re-run and pluginval. | open (planner) |
| R-055 | F-011 | Low | Host rates outside 22.05..192 kHz play at the wrong pitch. | accepted |
| R-056 | F-012 | Low | CPU at 192 kHz is 0.34 to 0.41 of a core for six strings or bass; only 48 kHz is gated. | accepted, documented |
| R-057 | F-013 | Low | `parseState` rejects whole states with an unknown non-numeric key or CR line ends. | accepted |
| R-058 | F-014 | Low | CI hygiene: `persist-credentials`, unhashed pip installs. | open (planner) |
| R-059 | F-015 | Low | No FTZ branch for Windows on ARM in `ScopedFtz` (render tool and unit tests only). | accepted |
