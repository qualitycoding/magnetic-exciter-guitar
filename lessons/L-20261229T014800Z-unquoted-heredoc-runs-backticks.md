---
id: L-20261229T014800Z-unquoted-heredoc-runs-backticks
title: Markdown with backticks inside an unquoted shell heredoc ran its code spans as commands
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:bash, phase:implementation, kind:tooling]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-29T01:48:00Z
---
## Trigger
Appending a line with `references/LINKS.json` in backticks to a gate file through `python3 - <<EOF` (unquoted delimiter, so the shell expanded the body).
## What went wrong
The shell tried to execute `references/LINKS.json` ("Permission denied") and put nothing in its place, so the pushed line read "sha256 values are in ." until I read the file back.
## Correction
Restored the text with an editor tool and read the line back before the next push.
## Prevention rule
Use a quoted delimiter (`<<'EOF'`) for any body that contains backticks or dollar signs, and pass shell values as arguments; read back every file line written by a script before committing.
## Detection check
After writing prose through a shell, `grep -n ' in \.' <file>` style read-backs, or simply open the changed lines.
## Evidence
GATE-G-REFS.md, commit 98ef6bd and the fix after it.
