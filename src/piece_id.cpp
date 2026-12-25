#include "piece_id.h"

#include <cassert>
#include <iostream>
#include <sstream>

int piece_id::sm_next_value{0};

piece_id::piece_id()
  : m_value{sm_next_value++}
{
  // I assume less then two billion IDs :-)
  assert(m_value >= 0);
}

piece_id create_new_id() noexcept
{
  return {};
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_id()
{
#ifndef NDEBUG
  {
    const auto a{create_new_id()};
    const auto b{create_new_id()};
    assert(a == a);
    assert(!(a == b));
    assert(a != b);
  }
  // operator<<
  {
    const piece_id i = create_new_id();
    std::stringstream s;
    s << i;
    assert(!s.str().empty());
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

bool operator==(const piece_id& lhs, const piece_id& rhs) noexcept
{
  return lhs.get() == rhs.get();
}

bool operator!=(const piece_id& lhs, const piece_id& rhs) noexcept
{
  return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& os, const piece_id& i) noexcept
{
  os << i.get();
  return os;
}
