#include "loading_screen_textures.h"
#include <SFML/Graphics/Texture.hpp>
#include <stdexcept>
#include <string>

#ifndef LOGIC_ONLY

//#include <functional>
#include <cassert>
#include <sstream>

loading_screen_textures::loading_screen_textures()
{
  // R11.4: only load the image that the 'Loading' screen shows,
  // so that the 'Loading' screen is shown fast.
  // The other images are loaded when needed
  load(1);
  /*
  const std::vector<std::pair<std::reference_wrapper<sf::Texture>, std::string>> v = {
    std::make_pair(std::ref(m_all_races_1), "all_races_1.jpg"),
    std::make_pair(std::ref(m_all_races_2), "all_races_2.jpg"),
    std::make_pair(std::ref(m_all_races_3), "all_races_3.jpg"),
    std::make_pair(std::ref(m_all_races_4), "all_races_4.jpg")
  };
  for (const auto& p: v)
  {
    const auto filename{p.second.c_str()};
    QFile f(":/resources/textures/artwork/" + filename);

    if (!p.first.get().loadFromFile(filename))
    {
      auto msg{"Cannot find image file '" + filename + "'"};
      throw std::runtime_error(msg);
    }
  }
  */
}

sf::Texture& loading_screen_textures::get_all_races(
  const int i
)
{
  if (m_all_races.find(i) == m_all_races.end())
  {
    load(i);
  }
  return m_all_races.at(i);
}

void loading_screen_textures::load(const int i)
{
  const std::string filename{get_filename(i)};
  if (!m_all_races[i].loadFromFile(filename))
  {
    auto msg{"Cannot find image file '" + filename + "'"};
    throw std::runtime_error(msg);
  }
}

std::string loading_screen_textures::get_filename(
  const int i
) const noexcept
{
  std::stringstream s;
  s << "resources/textures/artwork/all_races_" << i << ".jpg";
  return s.str();
}


#endif // LOGIC_ONLY
