#!/bin/bash
#
# Creates the run-time speed profile and the 'Run-time speed profile' page,
# docs/runtime_speed_profile.md, as in requirements R4.4 and R5
#
# To keep the history of the run-time speed, put the history
# of the website at build/profile/runtime_speed_profiles.csv first
#
# This needs a release build without a window, measured with gprof, made with:
#
#   cmake -S . -B build/cmake -DCMAKE_BUILD_TYPE=Release -DCONQUER_CHESS_LOGIC_ONLY=ON -DCONQUER_CHESS_PROFILE=ON
#   cmake --build build/cmake
#
# Usage, from the project root:
#
#   ./scripts/create_runtime_speed_profile.sh [path to conquer_chess]

set -e
exe="${1:-./conquer_chess}"
mkdir -p build/profile
"${exe}" --profile --no_test | tee build/profile/frames.txt
gprof "${exe}" gmon.out > build/profile/gprof.log
python3 scripts/create_runtime_speed_profile_page.py
python3 docs/scripts/create_runtime_speed_profile_plot.py
