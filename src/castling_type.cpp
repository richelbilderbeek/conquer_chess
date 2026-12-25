#include "castling_type.h"

#include <algorithm>
#include <cassert>
#include <magic_enum/magic_enum.hpp>


#include <iterator>
#include <string>
#include <vector>

std::vector<castling_type> get_all_castling_types() noexcept
{
  const auto a{magic_enum::enum_values<castling_type>()};
  std::vector<castling_type> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_castling_type()
{
#ifndef NDEBUG
  // get_all_castling_types
  {
    assert(!get_all_castling_types().empty());
  }
  // to_str
  {
    assert(to_str(castling_type::king_side) == "king_side");
    assert(to_str(castling_type::queen_side) == "queen_side");
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::string to_str(const castling_type t) noexcept
{
  return std::string(magic_enum::enum_name(t));
}
