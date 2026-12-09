# Plan profile

- **Run ID:** `20261205T104110Z-magnetic-exciter-vst-plan`
- **Generation branch:** `gen-20261205T104110Z-magnetic-exciter-vst-plan`
- **Target repository:** `qualitycoding/magnetic-exciter-guitar` (public, default branch `main`)

## Profiles and mode flags

| Item | Value | Justification |
|---|---|---|
| Profile `software` | active | The deliverable is a C++ audio plug-in (VST3 + Standalone) built, tested and maintained in the repository. |
| Profile `math` | not active | No new mathematical statement is proved; the research document's equations are checked by spikes and frozen as test oracles (A-013). |
| Profile `computational` | not active | No numerical result is itself the deliverable; numerical correctness of the DSP is enforced by frozen software tests (A-013). |
| Profile `publication` | not active | No manuscript, preprint or archive deposit. |
| `math.exploration` | false | — |
| `software.deploys` | false | No running service, no public release (A-014). |
| `courseware` | false | — |
| `audio` | **true** | The plug-in generates audio. |

## Rigour level

`standard` (A-013). `light` was eligible (software only, no personal data, no publication); the owner adopted the proposed default.

## Protocol files read

| File | Version (first line) | Commit read |
|---|---|---|
| `protocols/planning-protocol.md` (core) | core v4.0 | qualitycoding/skills `main` at the clone taken 2026-12-05 |
| `protocols/modules/software-ci.md` | v1.0 | same |
| `protocols/modules/audio.md` | v1.0 | same |
| `skills/create-plan/SKILL.md` | (skill, no version line) | same |
| `skills/audio-blind-listening-validation/SKILL.md` | (skill) | same |
| `skills/mutation-testing-in-ci/SKILL.md`, `skills/mutation-sharding/SKILL.md` | (skill) | same |

| `protocols/modules/ephemeral.md` | v1.0 | read 2026-12-09 after the container was recycled (environment reclassified `ephemeral`, `.checkpoints/state.json`) |

Modules not read, and why: `math.md` (no `math`), `computational.md` (no `computational`), `figures.md` (neither `computational` nor `publication`), `publication.md` (no `publication`), `courseware.md` (flag false).

## Model tiers

| Tier | Model |
|---|---|
| T1 | Claude Opus 5.5 (planning agent; Fable is not available as a subagent model in this session) — substitution logged |
| T2 | Claude Opus 5.5 (fresh-context subagents) |
| T3 | Claude Sonnet 5.5 (subagent) |
| T4 | Claude Haiku 5.5 (subagent) |

## Not-applicable sections

0.3.3, 0.3.4, 0.3.5, 2A, 2B.2, 2B.4, 2C, 2D, 3.11, R2b; layout entries tagged `[math]`, `[computational]`, `[publication]`, `[software, if software.deploys]` (`plan/OPERATIONS.md`, `research/NOVELTY.md`, `math/`, `figures/`, `manuscript/`); gate `G-001`; gate `G-002` (no external or irreversible action is planned — see D-002); 3.4 `[computational]` bullet. Section 1.5 and the 3.4 `[ephemeral]` bullet apply (environment class `ephemeral` since 2026-12-09).
