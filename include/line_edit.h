#ifndef LINE_EDIT_H
#define LINE_EDIT_H

#include <SFML/Graphics/Color.hpp>

#include <cstdint>
#include <string>

/// The style of a line edit, such as where the player names are set in the lobby.
/// It looks like a standard line edit, so that it is recognizable (R19.22)

/// The background color of a line edit: plain black (R19.23)
sf::Color get_line_edit_background_color() noexcept;

/// The color of the thin border of a line edit (R19.22)
sf::Color get_line_edit_border_color() noexcept;

/// The thickness of the border of a line edit, in pixels: thin, as a standard line edit (R19.22)
int get_line_edit_border_thickness() noexcept;

/// The name of the simple font of a line edit, to optimize readability (R19.21)
std::string get_line_edit_font_name() noexcept;

/// The text shown in a line edit: with a text cursor at the end while editing (R19.22)
std::string get_line_edit_text(const std::string& text, const bool is_editing);

/// The color of the text of a line edit
sf::Color get_line_edit_text_color() noexcept;

#endif // LINE_EDIT_H
