---
id: K-20270101T172228Z-ebow-references-19-files-3-pass-the-pitch-check
statement: "Of 19 CC0 EBow reference files checked on 2026-12-29 (REF-01 symfonysid, 15 files; REF-02 spurioustransients, 4 files), only 3 (43460 A#5, 43462 A5, 43464 B5) sound at the pitch on their page with that pitch's partial 1 strongest; 9 REF-01 files and 3 REF-02 files sound an octave or more above their named pitch with the fundamental 66 to 95 dB below the strongest partial."
status: current
supersedes: []
tags: [subject:ebow-reference-recordings, domain:audio, phase:implementation]
applies_to_version: 2026-12-29
source: { url: "listening/README.md", doi: "", title: "Pitch check (scripts/check_reference_pitch.py, listening/pitch_check.json)", locator: "table", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: [C-038]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:28Z
---
Rule used (D-043 step 3): YIN on the middle 50 percent of the file; exclude a file more than 50 cents from the named pitch or whose strongest partial is not partial 1. Other exclusions: REF-01 43461 and 43463 (partial 3 strongest, fundamental 1 to 6 dB below it), REF-01 43471 (page unread, no named pitch), REF-02 545877 (right pitch, partial 5 6 dB above the fundamental). REF-03 (PappaBert) has no named pitch and is outside the check. A Normal-mode render cannot be compared with the excluded files by this rule.
