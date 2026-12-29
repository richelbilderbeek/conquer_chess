#include "theme.h"

#include "race.h"

#include <SFML/Graphics/Color.hpp>

#include <string>
#include <vector>

#include <cassert>

namespace {

/// The theme used now. The first theme of the website is Classic
theme current_theme{theme::classic}; // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

} // namespace

std::vector<theme> get_all_themes() noexcept
{
  return { theme::classic, theme::kingdom, theme::rooxx, theme::spawn };
}

// The colors are those of Material Design, as used by the website: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
sf::Color get_accent_color(const theme t) noexcept
{
  switch (t)
  {
    case theme::classic: return {83, 109, 254}; // indigo, #536DFE
    case theme::kingdom: return {255, 215, 64}; // amber, #FFD740
    case theme::rooxx: return {24, 255, 255}; // cyan, #18FFFF
    default:
    case theme::spawn:
      assert(t == theme::spawn);
      return {238, 255, 65}; // lime, #EEFF41
  }
}

sf::Color get_panel_color(const theme t) noexcept
{
  if (is_dark(t))
  {
    return {32, 32, 32};
  }
  return {224, 224, 224};
}

sf::Color get_primary_color(const theme t) noexcept
{
  switch (t)
  {
    case theme::classic: return {0, 0, 0}; // black, #000000
    case theme::kingdom: return {63, 81, 181}; // indigo, #3F51B5
    case theme::rooxx: return {96, 125, 139}; // blue-grey, #607D8B
    default:
    case theme::spawn:
      assert(t == theme::spawn);
      return {103, 58, 183}; // deep-purple, #673AB7
  }
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)

theme get_current_theme() noexcept
{
  return current_theme;
}

theme get_next(const theme t) noexcept
{
  switch (t)
  {
    case theme::classic: return theme::kingdom;
    case theme::kingdom: return theme::rooxx;
    case theme::rooxx: return theme::spawn;
    default:
    case theme::spawn:
      assert(t == theme::spawn);
      return theme::classic;
  }
}

race get_race(const theme t) noexcept
{
  switch (t)
  {
    case theme::classic: return race::classic;
    case theme::kingdom: return race::kingdom;
    case theme::rooxx: return race::rooxx;
    default:
    case theme::spawn:
      assert(t == theme::spawn);
      return race::spawn;
  }
}

bool is_dark(const theme t) noexcept
{
  return t == theme::rooxx || t == theme::spawn;
}

void set_current_theme(const theme t) noexcept
{
  current_theme = t;
}

void test_theme()
{
#ifndef NDEBUG
  // get_all_themes
  {
    assert(get_all_themes().size() == 4);
  }
  // get_next cycles through all themes
  {
    for (const auto t: get_all_themes())
    {
      assert(get_next(t) != t);
      assert(get_next(get_next(get_next(get_next(t)))) == t);
    }
  }
  // get_race
  {
    assert(get_race(theme::classic) == race::classic);
    assert(get_race(theme::kingdom) == race::kingdom);
    assert(get_race(theme::rooxx) == race::rooxx);
    assert(get_race(theme::spawn) == race::spawn);
  }
  // get_panel_color: light panels for light themes, dark panels for dark themes
  {
    assert(get_panel_color(theme::classic) == get_panel_color(theme::kingdom));
    assert(get_panel_color(theme::rooxx) == get_panel_color(theme::spawn));
    assert(get_panel_color(theme::classic).r > get_panel_color(theme::rooxx).r);
  }
  // set_current_theme
  {
    const auto before{get_current_theme()};
    set_current_theme(theme::spawn);
    assert(get_current_theme() == theme::spawn);
    set_current_theme(before);
    assert(get_current_theme() == before);
  }
  // to_human_str
  {
    assert(to_human_str(theme::classic) == "Classic");
    assert(to_human_str(theme::kingdom) == "Kingdom");
    assert(to_human_str(theme::rooxx) == "Rooxx");
    assert(to_human_str(theme::spawn) == "Spawn");
  }
#endif // NDEBUG
}

std::string to_human_str(const theme t) noexcept
{
  switch (t)
  {
    case theme::classic: return "Classic";
    case theme::kingdom: return "Kingdom";
    case theme::rooxx: return "Rooxx";
    default:
    case theme::spawn:
      assert(t == theme::spawn);
      return "Spawn";
  }
}
