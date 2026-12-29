#include "lobby_options.h"
#include "chess_color.h"
#include "race.h"
#include "side.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

lobby_options::lobby_options(
  const chess_color lhs_color,
  const race lhs_race,
  const race rhs_race
)
{
  m_color[side::lhs] = lhs_color;
  m_color[side::rhs] = get_other_color(lhs_color);
  m_race[side::lhs] = lhs_race;
  m_race[side::rhs] = rhs_race;
  // R19.4: the default names
  m_names[side::lhs] = to_human_str(side::lhs);
  m_names[side::rhs] = to_human_str(side::rhs);
}

chess_color lobby_options::get_color(const side player_side) const noexcept
{
  return m_color.at(player_side);
}

race lobby_options::get_race(const chess_color player_color) const noexcept
{
  if (get_color(side::lhs) == player_color)
  {
    return get_race(side::lhs);
  }
  assert(get_color(side::rhs) == player_color);
  return get_race(side::rhs);
}

race lobby_options::get_race(const side player_side) const noexcept
{
  return m_race.at(player_side);
}

side lobby_options::get_side(const chess_color player_color) const noexcept
{
  if (get_color(side::lhs) == player_color)
  {
    return side::lhs;
  }
  assert(get_color(side::rhs) == player_color);
  return side::rhs;
}

void lobby_options::set_color(const chess_color color, const side player_side) noexcept
{
  m_color[player_side] = color;
  m_color[get_other_side(player_side)] = get_other_color(color);
}

void lobby_options::set_race(const race r, const side player_side) noexcept
{
  m_race[player_side] = r;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
const std::string& lobby_options::get_name(const side player_side) const
{
  return m_names.at(player_side);
}

void lobby_options::set_name(const std::string& name, const side player_side)
{
  m_names[player_side] = name;
}

std::string edit_name(const std::string& name, const char32_t c)
{
  constexpr char32_t backspace{U'\b'};
  if (c == backspace)
  {
    return name.empty() ? name : name.substr(0, name.size() - 1);
  }
  // Only printable ASCII characters, up to the maximum length
  constexpr char32_t first_printable{U' '};
  constexpr char32_t last_printable{U'~'};
  if (c < first_printable || c > last_printable || name.size() >= get_max_name_length())
  {
    return name;
  }
  return name + static_cast<char>(c);
}

void test_lobby_options()
{
  #ifndef NDEBUG
  // default construction
  {
    const lobby_options lo;
    assert(lo.get_color(side::lhs) == chess_color::white);
    assert(lo.get_color(side::rhs) == chess_color::black);
    assert(lo.get_race(side::lhs) == race::classic);
    assert(lo.get_race(side::rhs) == race::classic);
    assert(lo.get_race(chess_color::white) == race::classic);
    assert(lo.get_race(chess_color::black) == race::classic);
    assert(lo.get_side(chess_color::white) == side::lhs);
    assert(lo.get_side(chess_color::black) == side::rhs);

  }
  // constructor, complex setting
  {
    const chess_color lhs_color{chess_color::black};
    const race lhs_race{race::rooxx};
    const race rhs_race{race::spawn};

    const lobby_options lo(lhs_color, lhs_race, rhs_race);
    assert(lo.get_color(side::lhs) == chess_color::black);
    assert(lo.get_color(side::rhs) == chess_color::white);
    assert(lo.get_race(side::lhs) == race::rooxx);
    assert(lo.get_race(side::rhs) == race::spawn);
    assert(lo.get_race(chess_color::white) == race::spawn);
    assert(lo.get_race(chess_color::black) == race::rooxx);
    assert(lo.get_side(chess_color::white) == side::rhs);
    assert(lo.get_side(chess_color::black) == side::lhs);
  }
  // get_color and set_color
  {
    lobby_options options;
    options.set_color(chess_color::white, side::lhs);
    assert(options.get_color(side::lhs) == chess_color::white);
    options.set_color(chess_color::black, side::lhs);
    assert(options.get_color(side::lhs) == chess_color::black);
    options.set_color(chess_color::white, side::rhs);
    assert(options.get_color(side::rhs) == chess_color::white);
    options.set_color(chess_color::black, side::rhs);
    assert(options.get_color(side::rhs) == chess_color::black);
  }
  // get_race and set_race
  {
    lobby_options options;
    options.set_race(race::rooxx, side::lhs);
    assert(options.get_race(side::lhs) == race::rooxx);
    options.set_race(race::spawn, side::lhs);
    assert(options.get_race(side::lhs) == race::spawn);
    options.set_race(race::rooxx, side::rhs);
    assert(options.get_race(side::rhs) == race::rooxx);
    options.set_race(race::spawn, side::rhs);
    assert(options.get_race(side::rhs) == race::spawn);
  }
  // get_race_of_side
  {
    lobby_options options;
    options.set_race(race::rooxx, side::lhs);
    assert(options.get_race(side::lhs) == race::rooxx);
    options.set_race(race::spawn, side::lhs);
    assert(options.get_race(side::lhs) == race::spawn);
    options.set_race(race::rooxx, side::rhs);
    assert(options.get_race(side::rhs) == race::rooxx);
    options.set_race(race::spawn, side::rhs);
    assert(options.get_race(side::rhs) == race::spawn);
  }
  // `R19.5`: set_color ensures the other player has the other color (issue #76)
  {
    lobby_options options;
    options.set_color(chess_color::white, side::lhs);
    assert(options.get_color(side::lhs) == chess_color::white);
    assert(options.get_color(side::rhs) == chess_color::black);
    options.set_color(chess_color::black, side::lhs);
    assert(options.get_color(side::lhs) == chess_color::black);
    assert(options.get_color(side::rhs) == chess_color::white);
    options.set_color(chess_color::white, side::rhs);
    assert(options.get_color(side::lhs) == chess_color::black);
    assert(options.get_color(side::rhs) == chess_color::white);
    options.set_color(chess_color::black, side::rhs);
    assert(options.get_color(side::lhs) == chess_color::white);
    assert(options.get_color(side::rhs) == chess_color::black);
  }
  // ::get_color
  {
    const lobby_options options;
    assert(options.get_color(side::lhs) == chess_color::white);
    assert(options.get_color(side::rhs) == chess_color::black);
  }
  // get_race_of_color
  {
    const lobby_options options;
    assert(options.get_color(side::lhs) == chess_color::white);
    assert(options.get_color(side::rhs) == chess_color::black);
    assert(options.get_race(chess_color::white) == options.get_race(side::lhs));
    assert(options.get_race(chess_color::black) == options.get_race(side::rhs));
    assert(options.get_race(chess_color::white) == options.get_race(side::lhs));
    assert(options.get_race(chess_color::black) == options.get_race(side::rhs));
  }
  // operator<<
  {
    const lobby_options options;
    std::stringstream s;
    s << options;
    assert(!s.str().empty());
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::ostream& operator<<(std::ostream& os, const lobby_options& options) noexcept
{
  os
    << "LHS color: " << options.get_color(side::lhs) << '\n'
    << "RHS color: " << options.get_color(side::rhs) << '\n'
    << "LHS race: " << options.get_race(side::lhs) << '\n'
    << "RHS race: " << options.get_race(side::rhs)
  ;
  return os;
}

lobby_options create_default_lobby_options()
{
  // R19.18: by default, the right player name is 'AI', to allow for a quick game against an AI
  lobby_options o;
  o.set_name("AI", side::rhs);
  return o;
}

lobby_options create_playtest_lobby_options()
{
  // R12.8: a human player as white with Kingdom, against an AI as black with Spawn
  lobby_options o;
  o.set_name("Richèl", side::lhs);
  o.set_color(chess_color::white, side::lhs);
  o.set_race(race::kingdom, side::lhs);
  o.set_name("AI", side::rhs);
  o.set_color(chess_color::black, side::rhs);
  o.set_race(race::spawn, side::rhs);
  return o;
}
