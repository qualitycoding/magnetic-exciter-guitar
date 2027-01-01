# Environment

Every pin below was looked up on 2026-12-05 (1.3.6). Verification column: **spike** = executed in `research/spikes/` with output committed; **doc** = checked against the pinned version's own documentation (locator in `research/SOURCES.md`); **CI-first** = can only run on a GitHub-hosted runner and is the first action of the named step, with a decision rule in DECISIONS.

## 0. Pins

| Item | Pin | Existence check | Verification |
|---|---|---|---|
| JUCE | tag 9.0.7, commit ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a (amended from 9.0.6, `654bdbc7`, see D-001) | `git ls-remote https://github.com/juce-framework/JUCE refs/tags/9.0.7` | spike 05 (clone), spike 06 (build) |
| Catch2 | tag v3.16.1, commit 08092139210881f01a34e60c5f2fd6afa0ea4024 | `git ls-remote https://github.com/catchorg/Catch2 'refs/tags/v3.16.1*'` | spike 06 (FetchContent build) |
| pluginval | v1.0.4, tag commit ed19c2c16b57a6d94db391bea3ef4a80b769d5bf; assets `pluginval_Linux.zip` sha256 c01c49d8063965c4c2dea8324468336768f5c9139e0b1caebde14c2400b55352, `pluginval_macOS.zip` 3c4c533bda0c5059eea3ddaea752d757ee2025041f0f47e6bcb0e87f6082b29f, `pluginval_Windows.zip` c08e61ce3b96db41636f8ec7e76f4c7e2c13ebdac7fa1b5a1f52b4f32ec715ab | ls-remote; hashes from knowledge store (verified downloads) | doc + knowledge; CI-first (S-011) |
| Mull | 0.39.1 (2026-11-19), `mull-19` plugin, clang-19 | fetch of tag 0.39.1, CHANGELOG, docs/Installation.rst | doc; CI-first (S-MUTATE action 1) |
| CMake | ≥ 3.22 (JUCE minimum); sandbox 3.28.3; oldest-toolchain job 3.22.6 | Kitware release `cmake-3.22.6-linux-x86_64.tar.gz` | spike 06 (3.28.3); CI-first for 3.22.6 |
| Compilers | Ubuntu 24.04 g++ 13.3 (spike 06), g++-12 (oldest job), clang-18 (sanitizers), MSVC from Visual Studio 2022 on windows-2022, Apple clang from Xcode 16.4 on macos-15 | runner images (C-005, R5) | spike 06 (g++ 13.3); CI-first others |
| Python | 3.12 with numpy 2.3.5, scipy 1.16.3, sympy 1.14.0, soundfile 0.13.1 | pip install succeeded 2026-12-05 | spike 01..10 |
| actions/checkout | v7.0.1 @ 3d3c42e5aac5ba805825da76410c181273ba90b1 | ls-remote | knowledge item + ls-remote |
| actions/upload-artifact | v7.0.2 @ cf430e030ddbb5b0abf93d22962f4752f3646cd9 | ls-remote | same |
| actions/cache | v6.1.0 @ 55cc8345863c7cc4c66a329aec7e433d2d1c52a9 | ls-remote | same |
| Runner labels | ubuntu-24.04, ubuntu-24.04-arm, windows-2022, macos-15, macos-15-intel | docs.github.com runner table; runner-images README | doc (C-005) |

Actions are referenced by commit SHA with the tag in a comment.

## 1. Linux (Ubuntu 24.04) packages
```
sudo apt-get update
sudo apt-get install -y libasound2-dev libjack-jackd2-dev ladspa-sdk libcurl4-openssl-dev libfreetype-dev \
  libfontconfig1-dev libx11-dev libxcomposite-dev libxcursor-dev libxext-dev libxinerama-dev libxrandr-dev \
  libxrender-dev libxi-dev libglu1-mesa-dev mesa-common-dev libegl-dev ninja-build xvfb imagemagick
```
Verified in spike 05 (`research/spikes/05-juce-sandbox/apt.txt`); `libxi-dev` is missing from JUCE's own list but needed for `X11/extensions/XInput2.h` (spike 06 build error). `xvfb` and `imagemagick` serve T-PLUG-004 and the S-010 screenshot.

## 2. Python
```
python3 -m venv .venv
.venv/bin/pip install numpy==2.3.5 scipy==1.16.3 sympy==1.14.0 soundfile==0.13.1
```
Verified 2026-12-05 in the planning sandbox.

## 3. Build and test (all platforms)
```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/mxg_core_tests
./build/mxg_rt_tests
xvfb-run -a ./build/mxg_plugin_tests        # Linux; plain ./build/mxg_plugin_tests on macOS/Windows
./build/mxg_perf 0.25                        # gating only in job perf-linux-x64
python3 tests/meta/check_freeze.py
.venv/bin/python tests/meta/check_golden.py # needs section 2
python3 tests/meta/check_headers.py
python3 tests/meta/check_workflows.py
python3 tests/meta/check_render.py build/mxg_render
```
The configure and build commands, `mxg_core_tests`, `mxg_rt_tests` and `mxg_perf` were run in spike 06 against the stubs (red); the plug-in test target was built in spike 06 (see output). On Windows the job uses the Visual Studio generator (`-G "Visual Studio 17 2022" -A x64`, build with `--config Release`), so no third-party action is needed to set up the compiler; executables are under `build/Release/` with `.exe`.

## 4. Workflow `.github/workflows/ci.yml`
On macOS `CMAKE_OSX_DEPLOYMENT_TARGET` is left unset or set to 13.3 or later (Apple libc++ floating-point `std::to_chars`, used by the state format; assumption audit AA-07; the macOS jobs detect a violation). `ci.yml` is written in S-001 exactly as follows (job names are unique; T-META-004 lints it).

```yaml
name: ci
on:
  push:
  pull_request:
  workflow_dispatch:
permissions:
  contents: read
defaults:
  run:
    shell: bash
jobs:
  build-test:
    timeout-minutes: 90
    name: build-test-${{ matrix.id }}
    strategy:
      fail-fast: false
      matrix:
        include:
          - { id: linux-x64,   os: ubuntu-24.04,     pluginval: Linux,   gen: Ninja }
          - { id: linux-arm64, os: ubuntu-24.04-arm, pluginval: none,    gen: Ninja }
          - { id: windows-x64, os: windows-2022,     pluginval: Windows, gen: "Visual Studio 17 2022" }
          - { id: macos-arm64, os: macos-15,         pluginval: macOS,   gen: Ninja }
          - { id: macos-x64,   os: macos-15-intel,   pluginval: macOS,   gen: Ninja }
    runs-on: ${{ matrix.os }}
    steps:
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: linux packages
        if: runner.os == 'Linux'
        run: |
          set -euo pipefail
          sudo apt-get update
          sudo apt-get install -y libasound2-dev libjack-jackd2-dev ladspa-sdk libcurl4-openssl-dev libfreetype-dev libfontconfig1-dev libx11-dev libxcomposite-dev libxcursor-dev libxext-dev libxinerama-dev libxrandr-dev libxrender-dev libxi-dev libglu1-mesa-dev mesa-common-dev libegl-dev ninja-build xvfb
      - name: macos packages
        if: runner.os == 'macOS'
        run: brew install ninja
      - name: toolchain versions
        run: |
          set -euo pipefail
          cmake --version
          echo "ImageOS=${ImageOS:-} ImageVersion=${ImageVersion:-}"
      - name: configure
        run: |
          set -euo pipefail
          if [ "${{ runner.os }}" = "Windows" ]; then
            cmake -S . -B build -G "Visual Studio 17 2022" -A x64
          else
            cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
          fi
      - name: build
        run: cmake --build build --config Release -j 4
      - name: core tests
        run: |
          set -euo pipefail
          B=build; [ "${{ runner.os }}" = "Windows" ] && B=build/Release
          "$B/mxg_core_tests" --reporter console --reporter junit::out=core-tests.xml
          test -s core-tests.xml
      - name: rt tests
        run: |
          set -euo pipefail
          B=build; [ "${{ runner.os }}" = "Windows" ] && B=build/Release
          "$B/mxg_rt_tests" --reporter console --reporter junit::out=rt-tests.xml
      - name: plugin tests
        run: |
          set -euo pipefail
          B=build; [ "${{ runner.os }}" = "Windows" ] && B=build/Release
          if [ "${{ runner.os }}" = "Linux" ]; then xvfb-run -a "$B/mxg_plugin_tests" --reporter console --reporter junit::out=plugin-tests.xml; else "$B/mxg_plugin_tests" --reporter console --reporter junit::out=plugin-tests.xml; fi
      - name: pluginval
        if: matrix.pluginval != 'none'
        run: |
          set -euo pipefail
          case "${{ matrix.pluginval }}" in
            Linux)   SUM=c01c49d8063965c4c2dea8324468336768f5c9139e0b1caebde14c2400b55352 ;;
            macOS)   SUM=3c4c533bda0c5059eea3ddaea752d757ee2025041f0f47e6bcb0e87f6082b29f ;;
            Windows) SUM=c08e61ce3b96db41636f8ec7e76f4c7e2c13ebdac7fa1b5a1f52b4f32ec715ab ;;
          esac
          curl -sSfL -o pv.zip "https://github.com/Tracktion/pluginval/releases/download/v1.0.4/pluginval_${{ matrix.pluginval }}.zip"
          if [ "${{ runner.os }}" = "macOS" ]; then echo "$SUM  pv.zip" | shasum -a 256 -c -; else echo "$SUM  pv.zip" | sha256sum -c -; fi
          # the Windows runner image's Git Bash has no unzip (run 52420126174); PowerShell extracts there
          if [ "${{ runner.os }}" = "Windows" ]; then powershell -NoProfile -Command "Expand-Archive -Path pv.zip -DestinationPath pv"; else unzip -q pv.zip -d pv; fi
          VST=$(find build -name "Magnetic Exciter.vst3" -maxdepth 6 -type d | head -n 1)
          test -n "$VST"
          case "${{ runner.os }}" in
            Linux)   PV=pv/pluginval ;;
            macOS)   PV=pv/pluginval.app/Contents/MacOS/pluginval ;;
            Windows) PV=pv/pluginval.exe ;;
          esac
          PRE=""; [ "${{ runner.os }}" = "Linux" ] && PRE="xvfb-run -a"
          $PRE "$PV" --strictness-level 8 --timeout-ms 120000 --validate "$VST" 2>&1 | tee pluginval.log
          # pluginval 1.0.4 prints a single SUCCESS line when every test passed (TEST_CHALLENGE.md, run 48501960711)
          tr -d "\r" < pluginval.log | grep -qx "SUCCESS"
      - name: reports
        if: always()
        uses: actions/upload-artifact@cf430e030ddbb5b0abf93d22962f4752f3646cd9 # v7.0.2
        with:
          name: reports-${{ matrix.id }}
          path: |
            core-tests.xml
            rt-tests.xml
            plugin-tests.xml
            pluginval.log
          if-no-files-found: error
  sanitizers:
    timeout-minutes: 90
    runs-on: ubuntu-24.04
    steps:
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: build with ASan and UBSan
        run: |
          set -euo pipefail
          sudo apt-get update && sudo apt-get install -y ninja-build clang-18
          CC=clang-18 CXX=clang++-18 cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DMXG_BUILD_PLUGIN=OFF -DMXG_SANITIZE=ON
          cmake --build build -j 4
      - name: run
        run: |
          set -euo pipefail
          export ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1
          ./build/mxg_core_tests "~[slow]"
          ./build/mxg_core_tests "[robustness]"
          ./build/mxg_rt_tests
  oldest-toolchain:
    timeout-minutes: 90
    runs-on: ubuntu-24.04
    steps:
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: cmake 3.22.6 and g++-12
        run: |
          set -euo pipefail
          sudo apt-get update && sudo apt-get install -y g++-12 ninja-build
          curl -sSfL -o cm.tgz https://github.com/Kitware/CMake/releases/download/v3.22.6/cmake-3.22.6-linux-x86_64.tar.gz
          # SHA-256 from Kitware's cmake-3.22.6-SHA-256.txt, read at planning time (pre-mortem R-020)
          echo "09e1b34026c406c5bf4d1b053eadb3a8519cb360e37547ebf4b70ab766d94fbc  cm.tgz" | sha256sum -c -
          tar xzf cm.tgz
          CXX=g++-12 ./cmake-3.22.6-linux-x86_64/bin/cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMXG_BUILD_PLUGIN=OFF
          ./cmake-3.22.6-linux-x86_64/bin/cmake --build build -j 4
          ./build/mxg_core_tests "~[slow]"
  alpine:
    timeout-minutes: 90
    runs-on: ubuntu-24.04
    container: alpine:3.22
    steps:
      - name: tools
        shell: sh
        run: apk add --no-cache bash git cmake ninja g++ python3
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: core tests on musl
        run: |
          set -euo pipefail
          cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMXG_BUILD_PLUGIN=OFF
          cmake --build build -j 4
          ./build/mxg_core_tests "~[slow]"
  perf-linux-x64:
    timeout-minutes: 90
    runs-on: ubuntu-24.04
    steps:
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: build and gate
        run: |
          set -euo pipefail
          sudo apt-get update && sudo apt-get install -y ninja-build
          cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMXG_BUILD_PLUGIN=OFF
          cmake --build build -j 4 --target mxg_perf
          nproc; grep -m1 "model name" /proc/cpuinfo
          # three runs; the gate uses the median (pre-mortem R-025)
          for i in 1 2 3; do ./build/mxg_perf 100 | tee -a perf.txt; done
          python3 -c "import re,sys; v=sorted(float(x) for x in re.findall(r'realtime_fraction=([0-9.]+)', open('perf.txt').read())); print('median', v[1]); sys.exit(0 if len(v)==3 and v[1] <= 0.25 else 1)"
  meta:
    timeout-minutes: 90
    runs-on: ubuntu-24.04
    steps:
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: freeze, headers, workflows, render
        run: |
          set -euo pipefail
          python3 tests/meta/check_freeze.py
          python3 tests/meta/check_headers.py
          python3 tests/meta/check_workflows.py
          if [ -f tools/render/main.cpp ]; then
            sudo apt-get update && sudo apt-get install -y ninja-build
            cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMXG_BUILD_PLUGIN=OFF -DMXG_BUILD_TESTS=OFF
            cmake --build build -j 4 --target mxg_render
            python3 tests/meta/check_render.py build/mxg_render
          else
            echo "render tool not yet implemented (before S-008)"; exit 1
          fi
  golden:
    timeout-minutes: 90
    runs-on: ubuntu-24.04
    steps:
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: regenerate golden fixtures
        run: |
          set -euo pipefail
          python3 -m venv .venv
          .venv/bin/pip install numpy==2.3.5 scipy==1.16.3 sympy==1.14.0 soundfile==0.13.1
          .venv/bin/python tests/meta/check_golden.py
  listening-evidence:
    timeout-minutes: 90
    permissions:
      contents: write
    if: contains(github.event.head_commit.message, '[gate-evidence G-LISTEN]')
    needs: [build-test, meta]
    runs-on: ubuntu-24.04
    concurrency: { group: listening-evidence, cancel-in-progress: false }
    steps:
      - uses: actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1
      - name: render demos and publish to evidence/G-LISTEN
        run: |
          set -euo pipefail
          sudo apt-get update && sudo apt-get install -y ninja-build
          cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMXG_BUILD_PLUGIN=OFF -DMXG_BUILD_TESTS=OFF
          cmake --build build -j 4 --target mxg_render
          mkdir -p out
          for f in demos/*.events; do ./build/mxg_render "$f" "out/$(basename "${f%.events}").wav"; done
          test "$(ls out/*.wav | wc -l)" -ge 12
          # token passed in an HTTP header, never written into a URL (Rule 16; pre-mortem R-021)
          AUTH=$(printf 'x-access-token:%s' "${{ github.token }}" | base64 -w0)
          URL="https://github.com/${{ github.repository }}"
          mkdir ev && cd ev && git init -q
          # append to the branch so earlier rounds stay in its history (no force push; pre-mortem R-021)
          if git -c http.extraheader="AUTHORIZATION: basic $AUTH" fetch -q "$URL" evidence/G-LISTEN; then
            git checkout -q -b evidence/G-LISTEN FETCH_HEAD && git rm -q -r --ignore-unmatch .
          else
            git checkout -q --orphan evidence/G-LISTEN
          fi
          cp ../out/*.wav .
          # blind pairs from CC0 references (D-044), copied with their manifest; the key stays on impl-<run_id>
          if [ -d ../listening/pairs ]; then mkdir -p pairs && cp -r ../listening/pairs/. pairs/; fi
          # fail-closed publication check (D-043): required as soon as reference records exist
          if [ -f ../references/LINKS.json ]; then (cd .. && python3 scripts/check_reference_publish.py ev); fi
          find . -name '*.wav' -not -path './.git/*' | sort | xargs sha256sum > SHA256SUMS
          printf '# G-LISTEN evidence\n\nDemos rendered by mxg_render from demos/*.events at commit %s; each demo'"'"'s settings are in that events file. Blind pairs (if present) are built from CC0 references only (plan D-044); the answer key is not in this branch.\n\nFiles:\n' "$GITHUB_SHA" > README.md && find . -name '*.wav' -not -path './.git/*' | sort | sed 's/^/- /' >> README.md
          git add . && git -c user.name=ci -c user.email=ci@users.noreply.github.com commit -q -m "G-LISTEN evidence for $GITHUB_SHA"
          git -c http.extraheader="AUTHORIZATION: basic $AUTH" push "$URL" evidence/G-LISTEN
          echo "evidence commit: $(git rev-parse HEAD)"   # GATE-G-LISTEN.md links archive/<this SHA>.zip
```
Note: the `meta` job fails until S-008 delivers the render tool; S-001's expectation lists it among the jobs allowed to be red before S-008 (stubs and missing tool), and S-011 requires it green.

## 5. Mutation testing (S-MUTATE action 1; CI-first)
Verified in CI (run 48565115183, third attempt; `reviews/MUTATION.md`, knowledge item `K-20270101T172224Z-mull-0-39-1-ubuntu-2404-packages-and-install-check`). Mull 0.39.1 for Ubuntu 24.04 amd64 is **two** packages that must be installed together; the asset names begin with a capital M:
```
sudo apt-get update && sudo apt-get install -y clang-19 llvm-19 lld-19
gh release view 0.39.1 --repo mull-project/mull --json assets --jq '.assets[].name'   # lists the assets (needs GH_TOKEN in a workflow)
gh release download 0.39.1 --repo mull-project/mull --pattern 'Mull-0.39.1-ubuntu-amd64-24.04.deb' --output mull.deb
gh release download 0.39.1 --repo mull-project/mull --pattern 'Mull-19-0.39.1-LLVM-19.1.1-ubuntu-amd64-24.04.deb' --output mull-19.deb
sha256sum mull.deb mull-19.deb
# 5a39de65f8e78b93cc9f15fce7b24583af1dd14d84f5b41baf742cc556149617  mull.deb
# a7bfe52757147e96058c02a4a52685142b16d8478600f92649be5d9fdb03af14  mull-19.deb
sudo apt-get install -y ./mull.deb ./mull-19.deb    # the plug-in depends on mull (= 0.39.1): installing it alone fails
mull-runner --version     # prints: mull-runner 0.39.1 and /usr/lib/mull-ir-frontend-19 (mull 0.39.1, LLVM 19.1.1)
```
These commands run in a workflow job with `GH_TOKEN: ${{ github.token }}` (`gh` GraphQL commands are blocked inside Claude Code sessions, so they are not run locally, and the planning sandbox could not list the release assets: 403). A lower-case pattern such as `*mull-19*ubuntu*24.04*amd64*.deb` matches nothing (run 48564273707).

Running it (knowledge item `K-20270101T172225Z-mull-mxg-core-shards-timings-memory-cap-and-scores`): the seven source files of `src/core/src` give 871 mutants and the fast-list baseline takes 60 to 87 s, so one job would need about 3.6 h; run one shard per source file (3 to 76 minutes, the whole run 76 minutes). Every test process is capped with `ulimit -v 3000000`: without the cap the first modal shard starved its hosted runner ("lost communication", run 48568488112). A timeout counts as killed. The score is computed by `scripts/mull_score.py`; the floor is 57 %.

## 6. NOTICE.md text
```
Magnetic Exciter — copyright the qualitycoding contributors. Source code: Apache License 2.0 (LICENSE).
Built plug-in binaries link JUCE 9.0.7 under the GNU Affero General Public License v3 and are therefore
distributed, if ever, under AGPLv3 as a whole. JUCE bundles the Steinberg VST3 SDK (MIT licence).
The research document in docs/research/ is the owner's own work.
```
