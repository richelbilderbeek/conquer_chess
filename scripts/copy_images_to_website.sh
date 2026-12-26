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
      # The same file as the game uses, see piece_textures::get_filename
      if [ "${race}" = "classic" ]
      then
        name="${race}_${color}_${type}_with_contour.png"
      else
        name="${race}_${color}_${type}.jpg"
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
