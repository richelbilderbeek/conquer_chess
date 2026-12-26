#include "check_checkmate_method.h"

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

#include <algorithm>
#include <cassert>
#include <iterator>
#include <string>
#include <vector>

std::vector<check_checkmate_method> get_all_check_checkmate_methods() noexcept
{
  const auto a{magic_enum::enum_values<check_checkmate_method>()};
  std::vector<check_checkmate_method> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

check_checkmate_method get_default_check_checkmate_method() noexcept
{
  // The fastest way (R5.9, R9.20)
  return check_checkmate_method::claude;
}

void test_check_checkmate_method()
{
#ifndef NDEBUG
  // There are two algorithms to determine if the game is checkmate (`R9.18`)
  {
    assert(get_all_check_checkmate_methods().size() == 2);
    assert(to_str(check_checkmate_method::disservin) == "disservin");
    assert(to_str(check_checkmate_method::claude) == "claude");
  }
  // The `disservin` algorithm is used by default, for now (`R9.20`)
  {
    // `R9.20`: The `claude` algorithm is used by default, as it is the fastest
    assert(get_default_check_checkmate_method() == check_checkmate_method::claude);
  }
#endif // NDEBUG
}

std::string to_str(const check_checkmate_method m) noexcept
{
  return std::string(magic_enum::enum_name(m));
}
