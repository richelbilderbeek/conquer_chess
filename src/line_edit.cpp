#include "line_edit.h"

#include <SFML/Graphics/Color.hpp>

#include <cstdint>
#include <string>

sf::Color get_line_edit_background_color() noexcept
{
  // R19.23: a plain black background
  return sf::Color::Black;
}

sf::Color get_line_edit_border_color() noexcept
{
  // R19.22: a light border, as a standard line edit
  constexpr std::uint8_t light{192};
  return {light, light, light};
}

int get_line_edit_border_thickness() noexcept
{
  // R19.22: a thin border, as a standard line edit
  return 2;
}

std::string get_line_edit_font_name() noexcept
{
  // R19.21: a simple font, to optimize readability
  return "arial";
}

std::string get_line_edit_text(const std::string& text, const bool is_editing)
{
  // R19.22: a text cursor at the end while editing, as a standard line edit
  return is_editing ? text + "|" : text;
}

sf::Color get_line_edit_text_color() noexcept
{
  return sf::Color::White;
}
