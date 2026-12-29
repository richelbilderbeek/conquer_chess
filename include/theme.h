#ifndef THEME_H
#define THEME_H

#include "race.h"

#include <SFML/Graphics/Color.hpp>

#include <string>
#include <vector>

/// A theme of the user interface,
/// the same four themes as the website (R42.1).
/// A theme only changes the colors of the user interface (R42.3)
enum class theme
{
  classic,
  kingdom,
  rooxx,
  spawn
};

/// Get all themes
std::vector<theme> get_all_themes() noexcept;

/// Get the accent color of a theme, as on the website.
/// This is the color of the highlight of the selected item
sf::Color get_accent_color(const theme t) noexcept;

/// Get the theme that is used now
theme get_current_theme() noexcept;

/// Get the next theme, as clicking the theme icon in the main menu does (R42.2)
theme get_next(const theme t) noexcept;

/// Get the color of the panels of a theme.
/// Themes with a light color scheme on the website have light panels,
/// themes with a dark color scheme have dark panels
sf::Color get_panel_color(const theme t) noexcept;

/// Get the primary color of a theme, as on the website.
/// This is the color of the outlines of the menus
sf::Color get_primary_color(const theme t) noexcept;

/// Get the race that belongs to a theme, of which the logo is the theme icon
race get_race(const theme t) noexcept;

/// Is the color scheme of the theme dark, as 'slate' on the website?
bool is_dark(const theme t) noexcept;

/// Set the theme that is used now
void set_current_theme(const theme t) noexcept;

/// Test this module
void test_theme();

/// Convert to a human-readable string, e.g. 'Classic'
std::string to_human_str(const theme t) noexcept;

#endif // THEME_H
