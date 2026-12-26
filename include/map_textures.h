#ifndef MAP_TEXTURES_H
#define MAP_TEXTURES_H

#ifndef LOGIC_ONLY

#include "race.h"

#include <SFML/Graphics.hpp>

#include <map>

/// The textures for the game maps.
class map_textures
{
public:
  map_textures();

  static std::string get_filename(
    const race race
  ) noexcept;

  int get_n_textures() const noexcept
  {
    // R11.3: the number of images in this group
    return static_cast<int>(m_textures.size());
  }

  /// Get texture of a piece
  sf::Texture& get_map(
    const race race
  );

private:

  std::map<race, sf::Texture> m_textures;
};

#endif // LOGIC_ONLY

#endif // TEXTURES_H
