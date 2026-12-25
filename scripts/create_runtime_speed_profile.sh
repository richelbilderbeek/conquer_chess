#!/bin/bash
#
# Creates the run-time speed profile and the 'Run-time speed profile' page,
# docs/runtime_speed_profile.md, as in requirements R4.4 and R5
#
# This needs a release build without graphics, made with:
#
#   qmake "DEFINES+=LOGIC_ONLY" game.pro
#   make release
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
