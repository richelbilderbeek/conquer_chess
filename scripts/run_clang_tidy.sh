#!/bin/bash
#
# Runs clang-tidy on all the code, as in requirement R2.7.
# The settings are in .clang-tidy.
#
# This needs the same libraries as building the game,
# such as SFML 3 and ../magic_enum
#
# Usage, from the project root:
#
#   ./scripts/run_clang_tidy.sh          # Check all code
#   ./scripts/run_clang_tidy.sh -fix     # Check and fix all code

set -e
mkdir -p build/clang_tidy
python3 - <<'PYTHON'
import glob, json, os
root = os.getcwd()
commands = [
    {
        'directory': root,
        'file': os.path.join(root, f),
        'arguments': [
            # The libraries are system headers, so that their warnings are ignored
            'g++', '-std=c++17', '-Iinclude', '-isystem', '../magic_enum/include',
            '-isystem', '../SFGraphing/include', '-isystem', '../chess-library/include',
            '-DUSE_SFGRAPHING', '-c', f
        ]
    }
    for f in sorted(glob.glob('src/*.cpp'))
]
with open('build/clang_tidy/compile_commands.json', 'w') as f:
    json.dump(commands, f, indent=1)
PYTHON
# Use the versioned names, as on Ubuntu, if the plain names are absent
run_clang_tidy=$(command -v run-clang-tidy || command -v run-clang-tidy-18)
clang_tidy=$(command -v clang-tidy || command -v clang-tidy-18)
"${run_clang_tidy}" -clang-tidy-binary "${clang_tidy}" -p build/clang_tidy -quiet -j "$(nproc)" "$@"
