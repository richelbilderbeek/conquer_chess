#!/bin/bash
#
# Checks that the version in the build files is the same (R6.2):
# the version in CMakeLists.txt and in vcpkg.json.
# If a version tag is given, such as 'v0.21', it checks that
# the build files have the same version, such as '0.21.0'
#
# Usage, from the project root:
#
#   ./scripts/check_version.sh
#   ./scripts/check_version.sh v0.21

set -e

cmake_version=$(grep -oP 'project\(conquer-chess VERSION \K[0-9]+\.[0-9]+\.[0-9]+' CMakeLists.txt)
vcpkg_version=$(grep -oP '"version": "\K[0-9]+\.[0-9]+\.[0-9]+' vcpkg.json)

echo "Version in CMakeLists.txt: ${cmake_version}"
echo "Version in vcpkg.json: ${vcpkg_version}"

if [ "${cmake_version}" != "${vcpkg_version}" ]; then
  echo "ERROR: the versions in CMakeLists.txt and vcpkg.json differ"
  exit 1
fi

if [ $# -eq 1 ]; then
  tag=$1
  expected="${tag#v}.0"
  echo "Version from tag '${tag}': ${expected}"
  if [ "${cmake_version}" != "${expected}" ]; then
    echo "ERROR: the version in the build files does not match the tag"
    exit 1
  fi
fi

echo "The versions match"
