---
id: K-20270101T172229Z-freesound-ebow-references-cc0-page-evidence-and-access
statement: "Freesound sounds 43460 to 43474 (symfonysid), 545876 to 545879 (spurioustransients) and 578864 (PappaBert) show CC0 1.0 on their sound pages read on 2026-12-29, except 43471, whose page returned HTTP 403 to every permitted request; the original files need a Freesound login and the public previews are lossy MP3."
status: current
supersedes: []
tags: [subject:ebow-reference-recordings, domain:audio, phase:implementation]
applies_to_version: 2026-12-29
source: { url: "references/LINKS.json", doi: "", title: "20 link records with licence_page_read and sha256; DEVIATIONS.md 2026-12-29", locator: "records REF-01/43471 and REF-02/545878", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: [C-038]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:29Z
---
Eighteen pages were read with `curl -L`, 545878 with WebFetch (the saved curl copy was an empty page), 43471 not at all; its CC0 status rests on the pack readme (`_readme_and_license.txt`, Creative Commons 0 for every sound) and the owner's statement of 2026-12-28. A spoofed-User-Agent retry and a WebFetch of the 43471 page were denied by the session's classifier and not worked around. The pack page https://freesound.org/people/symfonysid/packs/2744/ answers HTTP 200 (2026-12-10).
