#!/bin/bash
#
# Builds and runs Conquer Chess (R46.1).
#
# Usage, from anywhere:
#
#   ./docs/scripts/build_and_run.sh
#
# Download the dependencies first, with ./scripts/download_dependencies.sh
set -e

# Go to the root of this repository
cd "$(dirname "$0")/../.."

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
./build/conquer_chess
