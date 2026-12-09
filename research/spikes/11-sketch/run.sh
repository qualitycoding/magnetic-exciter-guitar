#!/bin/bash
# Builds the frozen core tests against the spike 11 sketch (instead of src/core/src/stubs.cpp) and runs every
# test that does not need Engine. Usage: bash research/spikes/11-sketch/run.sh  (from the repository root)
set -euo pipefail
B=/home/claude/build-sketch; mkdir -p $B
CATCH=/home/claude/build-core/_deps/catch2-src
[ -d "$CATCH" ] || { echo "configure /home/claude/build-core first"; exit 2; }
g++ -std=c++20 -O2 -ffp-contract=off -Isrc/core/include -Itests -I$CATCH/src -I/home/claude/build-core/_deps/catch2-build/generated-includes \
  research/spikes/11-sketch/sketch.cpp tests/core/*.cpp /home/claude/build-core/_deps/catch2-build/src/libCatch2Main.a /home/claude/build-core/_deps/catch2-build/src/libCatch2.a -o $B/sketch_tests
$B/sketch_tests "~[regime],~[robustness],~[engine]"
