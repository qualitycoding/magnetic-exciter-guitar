---
id: L-20261210T130200Z-cli-tool-numeric-input-unbounded
title: A test-support CLI accepted unbounded times and numbers, so hostile input aborted it
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:cpp, phase:implementation, kind:input-validation]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-10T13:00:00Z
---
## Trigger
A command-line tool that parses doubles from a text file and turns them into allocation sizes and `static_cast<int>` values.
## What went wrong
`mxg_render` exited 134 (`bad_alloc`) on `1e12 end`, cast out-of-range doubles to int (undefined behaviour) and could wrap a 32-bit WAV size. Its documented exit codes (0, 1, 2) were not honoured.
## Correction
Times are limited to 0..600 s and numeric arguments to +-1e6, validated before any allocation, exit 2 otherwise.
## Prevention rule
Every number read from a file is bounded before it is converted or used as a size; state the bound in the tool's header comment and test it with one hostile file per kind.
## Detection check
`printf '0 on 60 1\n1e12 end\n' > a.events; mxg_render a.events o.wav` exits 2.
## Evidence
reviews/CODE_REVIEW.md F-006.
