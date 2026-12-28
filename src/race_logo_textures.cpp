#ifndef LOGIC_ONLY

#include "race_logo_textures.h"

#include "race.h"

#include <SFML/Graphics/Texture.hpp>

#include <stdexcept>
#include <string>

race_logo_textures::race_logo_textures()
{
  for (const auto r: get_all_races())
  {
    const std::string filename{get_race_logo_filename(r)};
    if (!m_textures[r].loadFromFile(filename))
    {
      throw std::runtime_error("Cannot find image file '" + filename + "'");
    }
  }
}

sf::Texture& race_logo_textures::get_logo(const race r)
{
  return m_textures[r];
}

#endif // LOGIC_ONLY
