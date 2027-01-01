---
id: K-20270101T172239Z-github-web-upload-left-dot-zero-placeholders-and-arrived-as-seven-commits
statement: "GitHub's web uploader left one-byte placeholder files named `.0` in references/audio/REF-01, REF-02 and REF-03, and an upload of 20 audio files with readmes arrived as seven commits between 2026-12-28T23:57Z and 2026-12-29T00:36Z, so the owner's answer `done` to gate G-REFS came while the four REF-02 audio files were still missing."
status: current
supersedes: []
tags: [subject:github-web-upload, tech:github, phase:implementation]
applies_to_version: 2026-12-29
source: { url: "GATE-G-REFS.md", doi: "", title: "Check of the committed references; git log commits 8dad743, 26f5fc4, 2f1d896, 7c7a1a3, 90ffe2c, f27223f, ad0ff8e", locator: "Check section", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: []
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:39Z
---
The REF-02 drone files arrived in commit ad0ff8e after the response was recorded; the implementer had checked the tree first and continued with REF-01 and REF-03. The `.0` file in REF-02 (one byte) is the owner's and was left in place; the publication check ignores it because it is not audio.
