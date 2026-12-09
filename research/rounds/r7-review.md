# R7 review of the source register (K-20261205T114000Z)

Method: live WebFetch of each source (page text, footer, licence box or licence file). Wikipedia could not be re-read at the byte level (curl through the proxy returned 403).

## Mandated rows

| Row | Licence as found (where) | Licence cell correct? | Content summary correct? | Correction |
|---|---|---|---|---|
| 13 (and duplicate 56) DAFx-18 paper 39 | None stated; only the proceedings header and page footers, no CC or copyright line (PDF text) | Yes ("none stated"). Row 56 ("not seen in the extract") is weaker but not wrong | Yes. Eq. (6) is the three-parameter static nonlinearity, eq. (9) its gradient, and the parameters (A, Leq, req) are in Figure 9 annotations | Minor: there is no parameter table, only Figure 9 annotations. Row 56's "parameter table" should read "Figure 9 parameter estimates". Absence of a licence means all rights reserved, so "read only" is correct |
| 24 freesound smallclone 655519 | CC0 (sound page licence box) | Yes | Yes. The description says the ebow was "put through some delay and reverb" | None. Rejected and not used is consistent. Freesound sources are not "dry reference" |
| 10 docs.github.com runners page | No licence statement in the page footer (it shows "GitHub Inc. © 2026" with Terms and Privacy links). The docs repo is separate: CC-BY-4.0 for content (github/docs LICENSE) and MIT for code (LICENSE-CODE) | NO. "MIT (LICENSE)" is wrong for the page content | Yes. The labels shown include ubuntu-slim, ubuntu-24.04/26.04, windows-2025-vs2026, macos-15-intel, macos-26 and xcode-27 | Licence cell: "No licence stated on page (footer: GitHub Inc. © 2026, Terms); docs repo licences content CC-BY-4.0 (github/docs LICENSE)". Permitted use: read only (facts used, no copying) |
| 18 ebow.com EBowPlayersGuide.pdf | None stated in the PDF text | Yes | Yes. It covers standard and harmonic modes, harmonics from notes fingered near the nut, and the blue LED at the DriveChannel end. Caveat: the PDF text describes the PlusEBow | Minor: say the guide is for the PlusEBow |
| 20 en.wikipedia.org/wiki/EBow | The fetched page text carried no footer, so "(footer)" was not re-confirmed by me. Wikipedia text is CC BY-SA 4.0 under the Wikimedia terms | Plausibly yes, not independently confirmed | Yes. Harmonic mode is an octave higher (EBow Plus, 1998), and there is a "magnetic feedback circuit". Caveat: the "feedback loop" description is thin, only a link | Say "feedback loop described only as a 'magnetic feedback circuit'". Keep "quote briefly with attribution" |
| 41 VST3 licence page (my own pick) | MIT for the VST 3 SDK from 3.8; trademark rules apply to the "VST" name and logo (page text) | Yes | Yes | None |

Discrepancies were found (row 10), so five further rows were checked.

## Further rows

| Row | Licence as found | Cell correct? | Content correct? | Correction |
|---|---|---|---|---|
| 11 raw.githubusercontent runner-images README | README has no licence statement. The repo LICENSE is MIT, © 2026 GitHub (fetched) | Yes, but the cell should cite the repo LICENSE, not the README | Labels match the README (ubuntu-26.04, xcode-27, windows-2025-vs2026, ...). The register says "search snippet of the README", but I read the file directly, so no problem | None, optionally clarify that MIT is the repo LICENSE |
| 12 github.blog 2026-05-14 changelog (via redirect to blog.github.com) | Footer: © 2026 GitHub, Inc., Terms and Privacy links, no licence | Yes ("not read in full" is honest) | Partly. The page says windows-latest and windows-2025 "will be migrated to use Visual Studio 2026" over 8 to 15 June 2026. The summary "windows-2025 carries VS2026" omits that this is a migration, with windows-2025-vs2026 as the early-test label | Rewrite as "windows-2025 migrated to VS2026 by default from 8 to 15 June 2026". The row also needs the redirect noted, because the URL redirects to blog.github.com |
| 14 dafx.de details page | No licence or copyright statement; links to the PDF | Yes | Yes. Authors match and the abstract (shaker, three pickups, empirical model) matches | None |
| 19 ebow.com/players-guide | Footer: "Copyright © 2026 Heet Sound Products" | NO. "none stated" is wrong | Yes. Modes, harmonics near the nut, hot spot over the bass pickup and the blue LED are all present | Licence cell: "All rights reserved implied: footer 'Copyright © 2026 Heet Sound Products'". Same correction for rows 58 and (check) 18 as a PDF with no notice |
| 29 Pate et al. decay-time PDF (lam.jussieu.fr) | "© 2014 Acoustical Society of America" with a DOI (first page) | NO. "none stated" is wrong | Yes. It says decay depends on the isolated string damping and neck conductance, with no measurable pickup damping | Licence cell: "© 2014 Acoustical Society of America (page 1), no open licence; DOI 10.1121/1.4871360". Permitted use remains read only |

Related rows to fix the same way: 58 (same page as 19, "none stated" is wrong), and row 10 versus 11 (use the same wording for the runner-images repo and for the docs page).

## Mechanical URL check

Script: extracted every http(s) URL from column 2 of all 64 rows and tested for membership in the text of the "## Sources checked" sections only of research/rounds/round-1.md and research/rounds/round-2-adversarial.md.

- Result: no URL is missing. All URLs in rows 1 to 61 appear in those two sections.
- Rows 31, 62, 63 and 64 have no URL (knowledge store, owner document, search-result lists). They cannot be checked this way.
- Caveat: this is a substring test, so a URL that is a prefix of another longer URL would pass. I did not check that row-level attributions (such as round tag R5) match the table in which the URL appears.

## Summary

Of 11 rows read against live sources, the content summaries were accurate except for row 12, where the "windows-2025 carries VS2026" claim should say "migrated by default from 8 to 15 June 2026". The licence cells were wrong in four rows: row 10 (the docs page is not "MIT (LICENSE)"; the footer states no licence and the docs repo is CC-BY-4.0 for content), row 19 and its duplicate row 58 (the footer says "Copyright © 2026 Heet Sound Products", not "none stated"), and row 29 (page 1 shows "© 2014 Acoustical Society of America", not "none stated"). Rows 13, 24, 18, 41, 14 and 11 were correct, with minor wording points (row 13 and 56 have no parameter table, only Figure 9 annotations; row 18 describes the PlusEBow). Row 20's Wikipedia footer could not be re-confirmed here because the proxy blocked a raw fetch, though CC BY-SA 4.0 is Wikipedia's standard licence. No permitted-use value is unsafe, but the "none stated" cells imply a permissiveness that the sources do not give, and "read only" remains the right use for those rows. The URL check found every URL in the register present in the two "Sources checked" tables, apart from four rows that carry no URL.
