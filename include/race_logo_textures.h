#ifndef RACE_LOGO_TEXTURES_H
#define RACE_LOGO_TEXTURES_H

#ifndef LOGIC_ONLY

#include "race.h"

#include <SFML/Graphics/Texture.hpp>

#include <map>

/// The textures of the logos of the races (R19.16)
class race_logo_textures
{
public:
  race_logo_textures();

  /// Get the logo of a race
  sf::Texture& get_logo(const race r);

private:
  std::map<race, sf::Texture> m_textures;
};

#endif // LOGIC_ONLY

#endif // RACE_LOGO_TEXTURES_H
