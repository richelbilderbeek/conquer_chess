#include "program_state.h"

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum
#include <algorithm>
#include <cassert>
#include <iterator>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

std::vector<program_state> get_all_program_states() noexcept
{
  const auto a{magic_enum::enum_values<program_state>()};
  std::vector<program_state> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_program_state()
{
#ifndef NDEBUG
  // get_all_program_states
  {
    assert(!get_all_program_states().empty());
  }
  // to_str
  {
    assert(to_str(program_state::about) == "about");
    assert(to_str(program_state::game) == "game");
    // There is an 'Options' screen (`R12.5`)
    // `R12.5`: In the main menu, navigating to 'Options' takes the player to the 'Options' screen
    assert(to_str(program_state::options) == "options");
    // R27: there is an 'End of game' screen
    assert(to_str(program_state::end_of_game) == "end_of_game");
    // R28: there is a 'Replay overview' screen
    assert(to_str(program_state::replay_overview) == "replay_overview");
  }
  // operator<<
  {
    std::stringstream s;
    s << program_state::about;
    assert(s.str() == "about");
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::string to_str(const program_state t) noexcept
{
  return std::string(magic_enum::enum_name(t));
}

std::ostream& operator<<(std::ostream& os, const program_state t) noexcept
{
  os << to_str(t);
  return os;
}
