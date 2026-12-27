#include "board_layout.h"

#include "screen_coordinate.h"
#include "screen_rect.h"
#include "square.h"

#include <cassert>
#include <cstddef>
#include <vector>

board_layout::board_layout(const screen_rect& r)
  : m_background(r)
{
  assert(get_width(r) >= board_size);
  assert(get_height(r) >= board_size);
  assert(get_width(r) % board_size == 0 && "All squares must be of equal size");
  assert(get_height(r) % board_size == 0 && "All squares must be of equal size");


  // Create the x coordinates of the squares
  std::vector<double> xs;
  {
    double x = r.get_tl().get_x();
    const double dx = get_width(r) / static_cast<double>(board_size);
    xs.push_back(x);
    for (int i = 0; i != board_size; ++i)
    {
      x += dx;
      xs.push_back(x);
    }
  }
  assert(xs.size() == board_size + 1);

  // Create the y coordinates of the squares
  std::vector<double> ys;
  {
    double y = r.get_tl().get_y();
    const double dy = get_height(r) / static_cast<double>(board_size);
    ys.push_back(y);
    for (int i = 0; i != board_size; ++i)
    {
      y += dy;
      ys.push_back(y);
    }
  }

  m_rects.resize(static_cast<std::size_t>(board_size));
  for (int y = 0; y != board_size; ++y)
  {
    m_rects[y].resize(static_cast<std::size_t>(board_size));
    for (int x = 0; x != board_size; ++x)
    {
      const screen_rect square_rect{
        screen_coordinate(static_cast<int>(xs[x]), static_cast<int>(ys[y])),
        screen_coordinate(static_cast<int>(xs[x + 1]), static_cast<int>(ys[y + 1]))
      };
      m_rects[y][x] = square_rect;
    }
  }
}

const screen_rect& board_layout::get_board() const noexcept
{
  return m_background;
}

int get_height(const board_layout& b)
{
  return get_height(b.get_board());
}

int get_width(const board_layout& b)
{
  return get_width(b.get_board());

}

const square_layout& board_layout::get_square(const int x, const int y) const
{
  assert(x >= 0);
  assert(x < 8);
  assert(y >= 0);
  assert(y < 8);
  assert(m_rects.size() == 8);
  assert(m_rects[y].size() == 8);
  return m_rects[y][x];
}


// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_board_layout()
{
#ifndef NDEBUG
  // Constructor
  {
    const board_layout layout(
      screen_rect(
        screen_coordinate(0, 0),
        screen_coordinate(64, 64)
      )
    );
    const auto& a1{layout.get_square(0, 0)};
    assert(a1.get_square().get_tl().get_x() == 0);
    assert(a1.get_square().get_tl().get_y() == 0);
    assert(a1.get_square().get_br().get_x() == 8);
    assert(a1.get_square().get_br().get_y() == 8);

    const auto& a8{layout.get_square(7, 0)};
    assert(a8.get_square().get_tl().get_x() == 64 - 8);
    assert(a8.get_square().get_tl().get_y() == 0);
    assert(a8.get_square().get_br().get_x() == 64);
    assert(a8.get_square().get_br().get_y() == 8);

    assert(get_width(layout) == 64);
    assert(get_height(layout) == 64);
    assert(get_width(layout.get_board()) == 64);
    assert(get_height(layout.get_board()) == 64);
  }
  // `R20.18`: All squares have the same width and height, #152
  {
    const screen_coordinate tl(618, 40);
    // This invalid bottom-right caused the problem
    //const screen_coordinate br(1302, 724);

    const screen_coordinate br(618 + 64, 40 + 64);
    const board_layout layout(screen_rect(tl, br));
    const int w{get_width(layout.get_square(0, 0).get_square())};
    const int h{get_width(layout.get_square(0, 0).get_square())};
    for (int i{0}; i!=8; ++i)
    {
      for (int j{0}; j!=8; ++j)
      {
        const int w_here{get_width(layout.get_square(i, j).get_square())};
        const int h_here{get_width(layout.get_square(i, j).get_square())};
        assert(w == w_here);
        assert(h == h_here);
      }
    }
  }

#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
