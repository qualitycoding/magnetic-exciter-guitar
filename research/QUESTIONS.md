# Question tree

One branch per active profile. `software` is the only profile; the `audio` flag adds the listening branch. Each leaf names what it informs. Status: **answered** (claim IDs), **open**, or **pruned**.

## Engineering (software)

### E1 Tool chain and pins
- E1.1 Which JUCE tag, and does it build a VST3 + Standalone on the target platforms? → D-001, ENVIRONMENT. **Answered**: 9.0.6 (C-001, C-002); sandbox build of the plug-in in spike 06.
- E1.2 Which test framework and version? → D-001, T-###. **Answered**: Catch2 v3.16.1 (C-003).
- E1.3 Which plug-in validator, version and flags? → S-CI, T-PLUG. **Answered**: pluginval v1.0.4 (C-004; knowledge items on its CLI).
- E1.4 Which GitHub-hosted runner labels cover the five platform/architecture pairs, and which Visual Studio does the Windows image carry? → 3.9 matrix. **Answered** (C-005, C-006).
- E1.5 Which action pins? → workflows. **Answered** (C-007).
- E1.6 Which mutation tool and version for C++ on Ubuntu 24.04, and how is it installed? → S-MUTATE. **Answered** (C-008, C-009); install command verified as S-MUTATE's first action (1.3.6.4).
- E1.7 Can JUCE's Linux dependencies be installed in the planning sandbox? → red verification of the glue. **Answered**: yes, the sandbox runs as root (spike 05).

### E2 Architecture
- E2.1 Which string solver? → D-010. **Answered** by intake A-003 (modal/FTM); equations verified (C-010..C-016).
- E2.2 Does a 6-string guitar fit the CPU target (A-009)? → T-PERF, D-0xx. **Answered** (C-030, spike 04).
- E2.3 How many modes per string at f_cut 10 kHz and 96 kHz? → D-012. **Answered** (spike 04 header: guitar 332, bass5 562).
- E2.4 How is the plug-in tested without a host GUI? → T-PLUG. **Answered**: headless engine tests + pluginval (C-004, C-031).
- E2.5 Where must the parameter table live so that editor, processor and docs agree? → D-020. **Answered** by skill `juce-plugin-glue-checks` rule 3 (single table).

### E3 Security and robustness (threat model A-018)
- E3.1 What does JUCE 9.0.5+ do with deeply nested state? → state-loading tests. **Answered** (C-032: ValueTree readers reject > 256 levels).
- E3.2 Which inputs are hostile? → S-ADVERSARIAL. **Answered** by A-018: state blobs, parameter extremes, MIDI floods, sample-rate and block-size extremes.

## Physics and DSP (software, informing frozen numeric tests)

### P1 Equations in the research document
- P1.1 Reluctance-force harmonic ratio, RL trapezoid, impulse-invariant modal update, Kirchhoff–Carrier projection, pole-width sinc, inharmonic frequencies, damping calibration, Novak derivative, RLC coefficients, tone-down example, ADAA antiderivatives, loop damping/frequency shift. → T-### oracles. **Answered**: all 14 checks pass (spike 01; C-010..C-023).
- P1.2 Is the string table internally consistent? → instrument presets. **Answered**: yes, all 11 rows (spike 02; C-024).
- P1.3 Is the Novak shape a quotient by a cube root? → pickup and sense flux. **Answered** (C-025, two sources).

### P2 Loop behaviour (the open design question)
- P2.1 With the document's fixed loop (high-pass, all-pass, polarity flip), does Normal lock to the fundamental and Harmonic to an overtone for every fingering? → D-013. **Answered: no** (spike 03 quick runs; C-026). Normal locks to the octave on open low E; polarity reversal leaves several fingerings silent.
- P2.2 Does a note-tracking, phase-compensated band-pass lock Normal to p = 1 and Harmonic to p = 2 or 3 for every fingering, topology and instrument? → D-013, T-REGIME. **Answered** by the full matrix (spike 03; C-027).
- P2.3 How large is the force constant implied by the ideal-core formula, and what efficiency gives realistic amplitude and bloom? → D-014. **Answered** (C-028).
- P2.4 How should force scale between strings? → D-014. **Answered**: with steel cross-section, i.e. with linear mass (C-029).
- P2.5 Mono capture with a shared amplifier: does the strongest string take over? → T-MONO. **Answered** (spike 03b; C-033).
- P2.6 What does Harmonic mode do on a real EBow? → D-013 wording, listening questions. **Answered** (C-034, C-035).

### P3 Defaults
- P3.1 String T60 defaults. → D-015. **Answered** as engineering estimates (C-036, inferred) with a test that they produce non-negative damping (spike 01 #7).
- P3.2 EBow coil figures. → D-014 defaults. **Answered** (document: community teardown, nominal; C-037 single-source, exposed as parameters).

## Listening (audio flag)
- L1 Which redistributable EBow/sustainer recordings exist with a named author, a read licence and a dry single note of known pitch? → S-LISTEN reference set. **Answered: too few** (C-038; round 1 log).
- L2 What does the listening gate compare against when references fall short? → D-030. **Answered** by decision.
