#include "board_game_textures.h"
#include "chess_color.h"
#include "game_statistic_type.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#ifndef LOGIC_ONLY

#include <cassert>

board_game_textures::board_game_textures()
{
  const std::vector<std::pair<std::reference_wrapper<sf::Texture>, std::string>> v = {
    std::make_pair(std::ref(m_dice_shield), "dice_shield.png"),
    std::make_pair(std::ref(m_dice_skull), "dice_skull.png"),
    std::make_pair(std::ref(m_dice_sword), "dice_sword.png"),
    std::make_pair(std::ref(m_dollar), "dollar.png"),
    std::make_pair(std::ref(m_flag_square), "flag_square.png"),
    std::make_pair(std::ref(m_flag_triangle), "flag_triangle.png"),
    std::make_pair(std::ref(m_hourglass), "hourglass.png"),
    std::make_pair(std::ref(m_pawn_up), "pawn_up.png"),
    std::make_pair(std::ref(m_shield), "shield.png"),
    std::make_pair(std::ref(m_skull), "skull.png"),
    std::make_pair(std::ref(m_sword), "sword.png")
  };

  for (const auto& p: v)
  {
    const auto filename{std::string("resources/textures/board_game/") + p.second};
    if (!p.first.get().loadFromFile(filename))
    {
      auto msg{"Cannot find image file '" + filename + "'"};
      throw std::runtime_error(msg);
    }
  }
}

sf::Color board_game_textures::get_outline_color(const game_statistic_type s)
{
  const sf::Color c{get_symbol_color(s)};
  return {c.r, c.g, c.b};
}

sf::Texture& board_game_textures::get_symbol(const game_statistic_type s)
{
  switch (s)
  {
    case game_statistic_type::activity: return get_flag_square();
    case game_statistic_type::protectedness: return get_shield();
    case game_statistic_type::time: return get_hourglass();
    default:
    case game_statistic_type::value:
      assert(s == game_statistic_type::value);
      return get_dollar();
  }

}

namespace {

/// The highest value of a color channel
constexpr std::uint8_t max_channel{255};

/// The opacity of a symbol: half transparent
constexpr std::uint8_t symbol_alpha{128};

/// The opacity of a bar: three quarters opaque
constexpr std::uint8_t bar_alpha{192};

} // namespace

sf::Color board_game_textures::get_symbol_color(const game_statistic_type s)
{
  switch (s)
  {
    case game_statistic_type::activity: return {0, max_channel, 0, symbol_alpha};
    case game_statistic_type::protectedness: return {0, 0, max_channel, symbol_alpha};
    case game_statistic_type::time: return {max_channel, max_channel, max_channel, symbol_alpha};
    default:
    case game_statistic_type::value:
      assert(s == game_statistic_type::value);
      return {max_channel, 0, 0, symbol_alpha};
  }
}

sf::Color board_game_textures::get_bar_color(const game_statistic_type s, const chess_color c)
{
  const sf::Color base{get_symbol_color(s)};
  const int hue{c == chess_color::white ? max_channel : 0};
  const int r{(base.r + hue) / 2};
  const int g{(base.g + hue) / 2};
  const int b{(base.b + hue) / 2};
  return {static_cast<std::uint8_t>(r), static_cast<std::uint8_t>(g), static_cast<std::uint8_t>(b), bar_alpha};
}




#endif // LOGIC_ONLY
