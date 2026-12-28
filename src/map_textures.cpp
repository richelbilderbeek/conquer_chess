#ifndef LOGIC_ONLY

#include "map_textures.h"

#include "map_filenames.h"
#include "race.h"

#include <SFML/Graphics/Texture.hpp>

#include <stdexcept>
#include <string>
#include <utility>

map_textures::map_textures()
{
  for (const auto r: get_all_races())
  {
    // R36.4: each race has two maps
    int index{0};
    for (const std::string& filename: get_map_filenames(r))
    {
      if (!m_textures[std::make_pair(r, index)].loadFromFile(filename))
      {
        throw std::runtime_error("Cannot find image file '" + filename + "'");
      }
      ++index;
    }
  }
}

sf::Texture& map_textures::get_map(
  const race r,
  const int index
)
{
  return m_textures.at(std::make_pair(r, index));
}

#endif // LOGIC_ONLY
