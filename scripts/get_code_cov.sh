#!/bin/bash

# The folder with the object files, as created by CMake (R2.13)
object_dir="${1:-build/CMakeFiles/conquer_chess.dir/src}"

echo "Copying gcov files to root folder"
cp "${object_dir}"/*.gcda .
cp "${object_dir}"/*.gcno .

echo "Extracting coverage info from the gcov files"
for filename in $(find . | grep -E '\.cpp$');
do 
  echo "Filename: ${filename}"
  gcov -n -o . "${filename}" > /dev/null
done

echo "Succes: done extracting code coverage information"
exit 0
