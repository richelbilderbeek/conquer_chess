#ifndef MAP_TEXTURES_H
#define MAP_TEXTURES_H

#ifndef LOGIC_ONLY

#include "race.h"

#include <SFML/Graphics/Texture.hpp>

#include <map>
#include <utility>

/// The textures for the game maps.
/// Each race has two maps (R36.4)
class map_textures
{
public:
  map_textures();

  int get_n_textures() const noexcept
  {
    // R11.3: the number of images in this group
    return static_cast<int>(m_textures.size());
  }

  /// Get a map of a race, by its index (R36.4)
  sf::Texture& get_map(
    const race r,
    const int index = 0
  );

private:

  std::map<std::pair<race, int>, sf::Texture> m_textures;
};

#endif // LOGIC_ONLY

#endif // MAP_TEXTURES_H
