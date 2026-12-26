#include "game_rect.h"
#include "game_coordinate.h"

#include <cassert>
#include <iostream>
#include <sstream>

game_rect::game_rect(
  const game_coordinate& top_left, // NOLINT(bugprone-easily-swappable-parameters)
  const game_coordinate& bottom_right
) : m_top_left{top_left},
    m_bottom_right{bottom_right}
{

}

game_coordinate get_center(const game_rect& r) noexcept
{
  return game_coordinate(
    (r.get_tl().get_x() + r.get_br().get_x()) / 2,
    (r.get_tl().get_y() + r.get_br().get_y()) / 2
  );
}

int get_height(const game_rect& r) noexcept
{
  return static_cast<int>(r.get_br().get_y() - r.get_tl().get_y());
}
int get_width(const game_rect& r) noexcept
{
  return static_cast<int>(r.get_br().get_x() - r.get_tl().get_x());
}

bool is_in(const game_coordinate& pos, const game_rect& r) noexcept
{
  return pos.get_x() >= r.get_tl().get_x()
    && pos.get_x() <= r.get_br().get_x()
    && pos.get_y() >= r.get_tl().get_y()
    && pos.get_y() <= r.get_br().get_y()
  ;
}


// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_game_rect()
{
#ifndef NDEBUG
  // get_width and get_height
  {
    //   012345678901
    // 0 ............
    // 1 ..+---|---+.
    // 2 ..|   |   |.
    // 3 ..----X----.
    // 4 ..|   |   |.
    // 5 ..+---|---+.
    // 6 ............

    const game_rect r(game_coordinate(2, 1), game_coordinate(10, 5));
    assert(get_width(r) == 8); // The bottom-left is excluded?
    assert(get_height(r) == 4); // The bottom-left is excluded?
  }
  // get_center
  {
    //   012345678901
    // 0 ............
    // 1 ..+---|---+.
    // 2 ..|   |   |.
    // 3 ..----X----.
    // 4 ..|   |   |.
    // 5 ..+---|---+.
    // 6 ............

    const game_rect r(game_coordinate(2, 1), game_coordinate(10, 5));
    const auto c{get_center(r)};
    assert(c.get_x() == 6);
    assert(c.get_y() == 3);
  }
  // is_in, points
  {
    const game_rect r(
      game_coordinate(10, 20),
      game_coordinate(100, 200)
    );
    assert(is_in(game_coordinate(50, 60), r));
    assert(!is_in(game_coordinate(0, 60), r));
    assert(!is_in(game_coordinate(1000, 60), r));
    assert(!is_in(game_coordinate(50, 0), r));
    assert(!is_in(game_coordinate(60, 600), r));
  }
  // operator==
  {
    const game_rect a;
    const game_rect b;
    const game_rect c(game_coordinate(1.1, 2.2), game_coordinate(3.3, 4.4));
    assert(a == b);
    assert(!(a == c));
  }
  // operator<<
  {
    std::stringstream s;
    s << game_rect();
    assert(!s.str().empty());
  }
#endif // DEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

bool operator==(const game_rect& lhs, const game_rect& rhs) noexcept
{
  return lhs.get_tl() == rhs.get_tl()
    && lhs.get_br() == rhs.get_br()
  ;
}

std::ostream& operator<<(std::ostream& os, const game_rect& r) noexcept
{
  os << "(" << r.get_tl() << "-" << r.get_br() << ")";
  return os;
}
