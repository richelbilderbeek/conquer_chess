#!/bin/bash
#
# Copies the images that the website uses from elsewhere in the repository
# to the 'docs' folder, so that no image is stored in two places (R4.9).
# The copies are ignored by git, see .gitignore.
#
# Run this before building the website.
#
# Usage, from the project root:
#
#   ./scripts/copy_images_to_website.sh

set -e

cp resources/textures/misc/discord_logo.png docs/discord_symbol_blurple.png
cp images/steam_logo_16_x_16.png docs/steam_logo_16_x_16.png
cp resources/textures/title.png docs/screenshots/title.png
for race in classic kingdom rooxx spawn
do
  cp "resources/textures/race_logos/${race}_logo_128_x_128.jpg" "docs/${race}_logo_128_x_128.jpg"
done
