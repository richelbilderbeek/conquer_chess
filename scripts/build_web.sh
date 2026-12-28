#!/bin/bash
#
# Builds the online version of Conquer Chess (R39) with Emscripten,
# and puts conquer_chess_web.js, conquer_chess_web.wasm and the images
# of the pieces in docs/play, next to the web page that uses these.
#
# The repository holds no WebAssembly code (R39.2):
# this script is run by the CI scripts that need it.
#
# Usage, from the project root:
#
#   ./scripts/build_web.sh

set -e

# Emscripten at a fixed version and commit (R2.9)
emsdk_version="7.0.5"
emsdk_commit="5ae2b4675db7bf3f066f9b2c74f6e45837e2c0dd"
emsdk_folder="build/emsdk"

if ! command -v emcmake > /dev/null
then
  if [ ! -d "${emsdk_folder}" ]
  then
    git clone --quiet https://github.com/emscripten-core/emsdk.git "${emsdk_folder}"
    git -C "${emsdk_folder}" checkout --quiet "${emsdk_commit}"
  fi
  "${emsdk_folder}/emsdk" install "${emsdk_version}"
  "${emsdk_folder}/emsdk" activate "${emsdk_version}"
  # shellcheck disable=SC1091
  source "${emsdk_folder}/emsdk_env.sh"
fi

emcmake cmake -S web -B build/web -DCMAKE_BUILD_TYPE=Release
cmake --build build/web -j "$(nproc)"
cp build/web/conquer_chess_web.js build/web/conquer_chess_web.wasm docs/play/

# R23.10: the images of the pieces, next to the page,
# so that the online version needs no other files, such as on itch.io
mkdir -p docs/play/images
cp resources/textures/pieces/classic_*_with_contour.png \
  resources/textures/pieces/kingdom_*.png \
  resources/textures/pieces/rooxx_*.png \
  resources/textures/pieces/spawn_*.png \
  docs/play/images/
echo "Done: the online version is in docs/play"
