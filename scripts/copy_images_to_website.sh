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

# The in-game sprites that the themes of the website use (R4.13.5),
# made smaller, as the website shows these small
mkdir -p docs/images/sprites
for sprite in classic_white_king classic_black_rook \
  kingdom_white_king kingdom_white_rook \
  rooxx_white_king rooxx_white_rook \
  spawn_white_king spawn_white_rook
do
  from="resources/textures/pieces/${sprite}.png"
  to="docs/images/sprites/${sprite}.png"
  if command -v convert > /dev/null
  then
    convert "${from}" -resize 128x128 "${to}"
  else
    cp "${from}" "${to}"
  fi
done

# The in-game sprites and portraits of all pieces, for the 'Pieces' section
# of the 'Gameplay' page (R4.14), made smaller
mkdir -p docs/images/pieces
for race in classic kingdom rooxx spawn
do
  for color in white black
  do
    for type in king queen rook bishop knight pawn
    do
      # The same file as the game uses, see get_piece_filename:
      # a PNG with a transparent background (R37.4)
      if [ "${race}" = "classic" ]
      then
        name="${race}_${color}_${type}_with_contour.png"
      else
        name="${race}_${color}_${type}.png"
      fi
      from="resources/textures/pieces/${name}"
      to="docs/images/pieces/${name}"
      if command -v convert > /dev/null
      then
        convert "${from}" -resize 64x64 "${to}"
      else
        cp "${from}" "${to}"
      fi
      # The portrait of the piece, see piece_portrait_textures::get_filename
      portrait="${race}_${color}_${type}_portrait.jpg"
      from="resources/textures/portraits/${portrait}"
      to="docs/images/pieces/${portrait}"
      if command -v convert > /dev/null
      then
        convert "${from}" -resize 64x64 "${to}"
      else
        cp "${from}" "${to}"
      fi
    done
  done
done

# The obsolete portraits of the Classic pieces,
# shown in the 'Obsolete graphics' section of the 'Graphics overview' page (R4.17)
mkdir -p docs/images/obsolete
for from in resources/textures/portraits/obsolete/classic_*_portrait.jpg
do
  to="docs/images/obsolete/$(basename "${from}")"
  if command -v convert > /dev/null
  then
    convert "${from}" -resize 64x64 "${to}"
  else
    cp "${from}" "${to}"
  fi
done

# The other graphics, for the 'Graphics overview' page (R4.18)
mkdir -p docs/images/artwork
cp resources/textures/artwork/*.png resources/textures/artwork/*.jpg docs/images/artwork/ 2>/dev/null || true
mkdir -p docs/images/maps
cp resources/textures/maps/*.png resources/textures/maps/*.jpg docs/images/maps/ 2>/dev/null || true
mkdir -p docs/images/lobby_menu
cp resources/textures/lobby_menu/*.png resources/textures/lobby_menu/*.jpg docs/images/lobby_menu/ 2>/dev/null || true
mkdir -p docs/images/options_menu
cp resources/textures/options_menu/*.png resources/textures/options_menu/*.jpg docs/images/options_menu/ 2>/dev/null || true
mkdir -p docs/images/board_game
cp resources/textures/board_game/*.png resources/textures/board_game/*.jpg docs/images/board_game/ 2>/dev/null || true
mkdir -p docs/images/piece_actions
cp resources/textures/piece_actions/*.png resources/textures/piece_actions/*.jpg docs/images/piece_actions/ 2>/dev/null || true
mkdir -p docs/images/physical_controller
cp resources/textures/physical_controller/*.png resources/textures/physical_controller/*.jpg docs/images/physical_controller/ 2>/dev/null || true
mkdir -p docs/images/race_logos
cp resources/textures/race_logos/*.png resources/textures/race_logos/*.jpg docs/images/race_logos/ 2>/dev/null || true
mkdir -p docs/images/textures
cp resources/textures/*.png docs/images/textures/
mkdir -p docs/images/misc
cp resources/textures/misc/*.png resources/textures/misc/*.jpg docs/images/misc/ 2>/dev/null || true
mkdir -p docs/images/input_prompts
cp resources/textures/input_prompts/*.png resources/textures/input_prompts/*.jpg docs/images/input_prompts/ 2>/dev/null || true
