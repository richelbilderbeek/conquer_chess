#!/bin/bash
#
# Downloads the libraries that Conquer Chess depends on,
# each at a fixed commit, so that a changed library
# cannot change what is built (R2.9)
#
# Usage, from the project root:
#
#   # Download magic_enum, chess-library and SFGraphing next to this folder
#   ./scripts/download_dependencies.sh
#
#   # Download SFML 3 to a folder
#   ./scripts/download_dependencies.sh sfml /tmp/SFML
#
# To update a library, change its commit below

set -e

SFML_COMMIT=0fa201c969e48ecc253581c5841ce73f44d42f49           # 3.0.2
MAGIC_ENUM_COMMIT=e046b69a3736d314fad813e159b1c192eaef92cd     # v0.9.7
CHESS_LIBRARY_COMMIT=19b1ba5988df79135383892bd9c5131a7d2ce7b8  # 2026-12-21
SFGRAPHING_COMMIT=607141e3b88ab4ca8d3beea07a29e6960f1574e3     # patch-1, 2026-10-18

# Download a repository at a commit
# Usage: download <URL> <folder> <commit>
download() {
  local url=$1 folder=$2 commit=$3
  mkdir -p "${folder}"
  git -C "${folder}" init --quiet
  git -C "${folder}" fetch --quiet --depth 1 "${url}" "${commit}"
  git -C "${folder}" checkout --quiet FETCH_HEAD
  if [[ "$(git -C "${folder}" rev-parse HEAD)" != "${commit}" ]]; then
    echo "ERROR: ${folder} is not at commit ${commit}"
    exit 1
  fi
  echo "Downloaded ${url} at ${commit} to ${folder}"
}

if [[ "$1" == "sfml" ]]; then
  download https://github.com/SFML/SFML.git "${2:-/tmp/SFML}" "${SFML_COMMIT}"
  exit 0
fi

download https://github.com/Neargye/magic_enum.git ../magic_enum "${MAGIC_ENUM_COMMIT}"
download https://github.com/Disservin/chess-library.git ../chess-library "${CHESS_LIBRARY_COMMIT}"
download https://github.com/richelbilderbeek/SFGraphing.git ../SFGraphing "${SFGRAPHING_COMMIT}"
