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
| R-060 | A-005 | Low | After the runaway guard cuts a voice the held key does not sound again until it is struck anew (needs hostile bend or legato rates). | accepted |
| R-061 | A-006 | Low | After an Instrument switch, re-striking the same string index inherits the old modal state. | accepted |
| R-062 | A-007 | Low | Note-on costs 15 to 27 us and is unbounded per block (10 000 note-ons in one block take 149 ms). | accepted |
| R-063 | A-008 | Low | `mxg_render` exits 0 when the final flush fails or a directory is given as the event file. | accepted (test-support tool) |
| R-064 | A-009 | Low | Out-of-contract public API values: `noteOn(INT_MIN)`, `prepare(NaN)`. | accepted |
| R-065 | A-004 | Medium | The pickup centre is not clamped to the sounding string: notes whose fret passes the pickup are silent (guitar frets 22..24 at the default position with `ScaleFactor` 0.85). Needs a planner decision (clamp as D-017 does for the exciter, or document the dead zone), because clamping changes the calibrated levels. | open (planner) |

Merged into `premortem/RISK_REGISTER.md` on 2027-01-01 (issue #9). Closed since: R-054 (JUCE 9.0.7, issue #3), R-058 (D-049), R-065 (D-048).
