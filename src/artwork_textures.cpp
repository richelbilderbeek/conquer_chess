#include "artwork_textures.h"
#include <SFML/Graphics/Texture.hpp>

#ifndef LOGIC_ONLY

#include "game_resources.h"

#include <cassert>

artwork_textures::artwork_textures()
{
  // R11.4: the 'Loading' screen has loaded the first image already,
  // here the other images are loaded, as a group in the 'Loading' screen
  for (int i=2 ; i!=n_images + 1; ++i)
  {
    game_resources::get().get_loading_screen_textures().get_all_races(i);
  }
}


sf::Texture& artwork_textures::get_all_races(
  const int i
)
{
  return game_resources::get().get_loading_screen_textures().get_all_races(i);
}

#endif // LOGIC_ONLY
