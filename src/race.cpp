#include "race.h"

#include <algorithm>
#include <cassert>
#include <cctype>
#include <iostream>
#include <iterator>
#include <sstream>
#include <vector>

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

std::vector<race> get_all_races() noexcept
{
  const auto a{magic_enum::enum_values<race>()};
  std::vector<race> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

// These values balance the races: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
double get_attack_speed(const race r) noexcept
{
  // R41.8: these values make a fight between two pawns of different races close
  switch (r)
  {
    case race::classic: return 1.0;
    case race::rooxx: return 1.125;
    case race::kingdom: return 1.0;
    default:
    case race::spawn:
      assert(r == race::spawn);
      return 1.5;
  }
}

double get_health_regeneration_rate(const race r) noexcept
{
  return r == race::spawn ? 0.25 : 0.0;
}

double get_max_health(const race r)
{
  // R41.8: these values make a fight between two pawns of different races close
  switch (r)
  {
    case race::classic: return 1.0;
    case race::rooxx: return 0.4;
    case race::kingdom: return 1.0;
    default:
    case race::spawn:
      assert(r == race::spawn);
      return 0.5;
  }
}

double get_max_shield(const race r)
{
  switch (r)
  {
    case race::classic: return 0.0;
    case race::rooxx: return 0.4;
    case race::kingdom: return 0.0;
    default:
    case race::spawn:
      assert(r == race::spawn);
      return 0.0;
  }
}

double get_movement_speed(const race r) noexcept
{
  switch (r)
  {
    case race::classic: return 1.0;
    case race::rooxx: return 0.9;
    case race::kingdom: return 1.0;
    default:
    case race::spawn:
      assert(r == race::spawn);
      return 1.1;
  }
}


double get_protected_attack_speed_factor(const race r) noexcept
{
  return r == race::spawn ? 1.2 : 1.0;
}

double get_protected_movement_speed_factor(const race r) noexcept
{
  return r == race::rooxx ? 1.2 : 1.0;
}

double get_protected_health_regeneration_rate(const race r) noexcept
{
  return r == race::kingdom ? 0.25 : 0.0;
}

double get_shield_regeneration_rate(const race r) noexcept
{
  // R41.8: this value makes a fight between two pawns of different races close
  return r == race::rooxx ? 0.1 : 0.0;
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)

race get_next(const race r) noexcept
{
  const auto v{get_all_races()};
  auto there{std::find(std::begin(v), std::end(v), r)};
  assert(there != std::end(v));
  if (there == std::end(v) - 1)
  {
    assert(!v.empty());
    const auto t{v.front()};
    return t;
  }
  return *(++there);
}

race get_previous(const race r) noexcept
{
  const auto v{get_all_races()};
  auto there{std::find(std::begin(v), std::end(v), r)};
  assert(there != std::end(v));
  if (there == std::begin(v))
  {
    assert(!v.empty());
    const auto t{v.back()};
    return t;
  }
  return *(--there);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_race()
{
#ifndef NDEBUG
  // get_attack_speed, rule `F1.2.CC.9`
  // `F1.2.CC.9`: All pieces of a race do an equal amount of damage to a piece-to-be-captured, where this attack speed is...
  {
    assert(get_attack_speed(race::classic) == 1.0);
    assert(get_attack_speed(race::kingdom) == 1.0);
    assert(get_attack_speed(race::rooxx) == 1.125);
    assert(get_attack_speed(race::spawn) == 1.5);
  }
  // get_health_regeneration_rate, rule `F1.2.CC.6`
  // `F1.2.CC.6`: A piece of the Spawn race can regenerate its health
  {
    assert(get_health_regeneration_rate(race::classic) == 0.0);
    assert(get_health_regeneration_rate(race::rooxx) == 0.0);
    assert(get_health_regeneration_rate(race::kingdom) == 0.0);
    assert(get_health_regeneration_rate(race::spawn) == 0.25);
  }
  // get_shield_regeneration_rate, rule `F1.2.CC.7`
  // `F1.2.CC.7`: A piece of the Rooxx race can regenerate its shield
  {
    assert(get_shield_regeneration_rate(race::classic) == 0.0);
    assert(get_shield_regeneration_rate(race::rooxx) == 0.1);
    assert(get_shield_regeneration_rate(race::kingdom) == 0.0);
    assert(get_shield_regeneration_rate(race::spawn) == 0.0);
  }
  // get_protected_health_regeneration_rate, rule `F1.2.CC.10`
  // `F1.2.CC.10`: A piece that is protected by another piece of its color may receive a benefit, depending on the race of...
  {
    assert(get_protected_health_regeneration_rate(race::classic) == 0.0);
    assert(get_protected_health_regeneration_rate(race::rooxx) == 0.0);
    assert(get_protected_health_regeneration_rate(race::kingdom) == 0.25);
    assert(get_protected_health_regeneration_rate(race::spawn) == 0.0);
  }
  // get_protected_movement_speed_factor, rule `F1.2.CC.10`
  // `F1.2.CC.10`: A piece that is protected by another piece of its color may receive a benefit, depending on the race of...
  {
    assert(get_protected_movement_speed_factor(race::classic) == 1.0);
    assert(get_protected_movement_speed_factor(race::rooxx) == 1.2);
    assert(get_protected_movement_speed_factor(race::kingdom) == 1.0);
    assert(get_protected_movement_speed_factor(race::spawn) == 1.0);
  }
  // get_protected_attack_speed_factor, rule `F1.2.CC.10`
  // `F1.2.CC.10`: A piece that is protected by another piece of its color may receive a benefit, depending on the race of...
  {
    assert(get_protected_attack_speed_factor(race::classic) == 1.0);
    assert(get_protected_attack_speed_factor(race::rooxx) == 1.0);
    assert(get_protected_attack_speed_factor(race::kingdom) == 1.0);
    assert(get_protected_attack_speed_factor(race::spawn) == 1.2);
  }
  // get_max_health (`F1.2.CC.4`)
  // `F1.2.CC.4`: All pieces of the a race have an equal amount of maximum health, where the maximum health level is defined...
  {
    assert(get_max_health(race::classic) == 1.0);
    assert(get_max_health(race::rooxx) == 0.4);
    assert(get_max_health(race::kingdom) == 1.0);
    assert(get_max_health(race::spawn) == 0.5);
  }
  // get_max_shield (`F1.2.CC.5`)
  // `F1.2.CC.5`: All pieces of the Rooxx race have a shield, other races do not have a shield
  {
    assert(get_max_shield(race::classic) == 0.0);
    assert(get_max_shield(race::rooxx) == 0.4);
    assert(get_max_shield(race::kingdom) == 0.0);
    assert(get_max_shield(race::spawn) == 0.0);

  }
  // get_movement_speed (`F1.2.CC.8`)
  // `F1.2.CC.8`: All pieces of a race take an equal amount of time to move to a new square, where the speed is defined to...
  {
    for (const auto c: get_all_races())
    {
      assert(get_movement_speed(c) > 0.0);
    }
  }
  // get_next and get_prev
  {
    for (const auto c: get_all_races())
    {
      assert(get_previous(get_next(c)) == c);
      assert(get_next(get_previous(c)) == c);
    }
  }
  // to_human_str
  {
    assert(to_human_str(race::classic) == "Classic");
    assert(to_human_str(race::spawn) == "Spawn");
    assert(to_human_str(race::rooxx) == "Rooxx");
    assert(to_human_str(race::kingdom) == "Kingdom");
  }
  // to_str
  {
    assert(to_str(race::classic) == "classic");
    assert(to_str(race::spawn) == "spawn");
    assert(to_str(race::rooxx) == "rooxx");
    assert(to_str(race::kingdom) == "kingdom");
  }
  // to_str
  {
    for (const auto c: get_all_races())
    {
      assert(!to_str(c).empty());
    }
  }
  // operator<<
  {
    std::stringstream s;
    s << race::spawn;
    assert(!s.str().empty());
  }
#endif // DEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::string to_human_str(const race c) noexcept
{
  std::string s{to_str(c)};
  assert(!s.empty());
  s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
  return s;
}

std::string get_race_logo_filename(const race r)
{
  // R19.16: the logo of the race
  return "resources/textures/race_logos/" + to_str(r) + "_logo_128_x_128.jpg";
}

std::string to_str(const race c) noexcept
{
  return std::string(magic_enum::enum_name(c));
}

std::ostream& operator<<(std::ostream& os, const race c) noexcept
{
  os << to_str(c);
  return os;
}
