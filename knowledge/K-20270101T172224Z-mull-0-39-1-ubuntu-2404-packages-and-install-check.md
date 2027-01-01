---
id: K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check
statement: "Mull 0.39.1 for Ubuntu 24.04 amd64 is two packages that must be installed together: Mull-0.39.1-ubuntu-amd64-24.04.deb (the runner) and Mull-19-0.39.1-LLVM-19.1.1-ubuntu-amd64-24.04.deb (the LLVM 19 plug-in, which depends on mull (= 0.39.1)); asset names begin with a capital M."
status: current
supersedes: []
tags: [subject:mull, tech:mull, tech:github-actions, phase:implementation]
applies_to_version: 0.39.1
source: { url: "reviews/MUTATION.md", doi: "", title: "Install (action 1), CI run 48565115183", locator: "section Install", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: [C-008, C-009]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:24Z
---
SHA-256: Mull-0.39.1-ubuntu-amd64-24.04.deb 5a39de65f8e78b93cc9f15fce7b24583af1dd14d84f5b41baf742cc556149617; Mull-19-0.39.1-LLVM-19.1.1-ubuntu-amd64-24.04.deb a7bfe52757147e96058c02a4a52685142b16d8478600f92649be5d9fdb03af14. After `sudo apt-get install -y ./mull.deb ./mull-19.deb` on ubuntu-24.04 with clang-19, `mull-runner --version` printed `mull-runner 0.39.1` and `/usr/lib/mull-ir-frontend-19 (mull 0.39.1, LLVM 19.1.1)`.

A download pattern in lower case (`*mull-19*ubuntu*24.04*amd64*.deb`) matched nothing (run 48564273707), and installing the plug-in alone failed on the dependency (run 48564664333); the third attempt passed. `gh release view` inside a workflow (GH_TOKEN) lists the assets; the planning sandbox could not (403).
