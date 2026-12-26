#ifndef LOBBY_MENU_TEXTURES_H
#define LOBBY_MENU_TEXTURES_H

#ifndef LOGIC_ONLY

#include "race.h"
#include "chess_color.h"

#include <SFML/Graphics.hpp>

#include <map>

/// The textures used in the Lobby dialog.
class lobby_menu_textures
{
public:
  lobby_menu_textures();

  /// Get an abstract chess color
  sf::Texture& get_color(const chess_color color) noexcept;

  static std::string get_color_filename(
    const chess_color c
  ) noexcept;

  /// Get the head of a representative of the race
  sf::Texture& get_head(const race r) noexcept;

  static std::string get_head_filename(
    const race race
  ) noexcept;

  /// Get a texture to state if the person is ready yes/no
  sf::Texture& get_ready(const bool b) noexcept;

  static std::string get_ready_filename(
    const bool is_ready
  ) noexcept;

  int get_n_textures() const noexcept
  {
    // R11.3: the number of images in this group
    return static_cast<int>(m_heads.size() + m_color.size() + m_ready.size());
  }

private:

  std::map<race, sf::Texture> m_heads;

  std::map<chess_color, sf::Texture> m_color;

  std::map<bool, sf::Texture> m_ready;

};

#endif // LOGIC_ONLY

#endif // TEXTURES_H
