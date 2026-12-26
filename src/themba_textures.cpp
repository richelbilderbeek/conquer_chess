#include "themba_textures.h"
#include <SFML/Graphics/Texture.hpp>
#include <stdexcept>
#include <string>

#ifndef LOGIC_ONLY

#include <cassert>

themba_textures::themba_textures()
{
  // The portraits are numbered from 1 to and including 5
  constexpr int n_portraits{5};
  for (int i=1; i!=n_portraits + 1; ++i)
  {
    const std::string filename_str{get_filename(i)};
    const auto filename{
      std::string("resources/textures/themba/")
      + filename_str
    };
    if (!m_textures[i].loadFromFile(filename))
    {
      auto msg{"Cannot find image file '" + filename + "'"};
      throw std::runtime_error(msg);
    }
  }
}

std::string themba_textures::get_filename(
  const int item
) noexcept
{
  assert(item >= 1);
  assert(item < 6);
  return "themba_" + std::to_string(item) + ".jpg";
}

sf::Texture& themba_textures::get_texture(
  const int item
)
{
  assert(item >= 1);
  assert(item < 6);
  return m_textures[item];
}

#endif // LOGIC_ONLY
