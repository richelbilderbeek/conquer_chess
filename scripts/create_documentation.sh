#!/bin/bash
#
# Creates the Doxygen documentation in build/doxygen,
# and the 'Documentation' page, docs/documentation.md
#
# Usage:
#
#   ./scripts/create_documentation.sh

if [[ "$PWD" =~ scripts$ ]]; then
    echo "FATAL ERROR."
    echo "Please run the script from the project root. "
    echo "Present working director: $PWD"
    echo " "
    echo "Tip: like this"
    echo " "
    echo "  ./scripts/create_documentation.sh"
    echo " "
    exit 42
fi

set -e
rm -rf build/doxygen
mkdir -p build/doxygen
doxygen Doxyfile
python3 scripts/create_documentation_page.py
