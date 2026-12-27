#include "replay_view_layout.h"
#include "board_layout.h"
#include "game_statistics_widget_layout.h"
#include "screen_rect.h"

#include <algorithm>
#include <cassert>
#include <cmath>

replay_view_layout::replay_view_layout(
  const screen_rect& r
) : m_background{r}
{
  // R21.6: everything fits above the Controls Bar
  const int w{get_width(r)};
  const int h{get_height(r)};
  const int margin{16};
  const int top_height{24};
  const int controls_bar_height{64};
  const int widget_height{80};
  const int x1{32};
  const int x4{w - 32};
  const int y1{top_height};
  const int y4{h - controls_bar_height - margin};
  const int y3{y4 - widget_height};
  // The board is square, as big as fits, and has squares of equal size
  const int board_size_too_big{std::min(y3 - margin - y1, (x4 - x1) / 2)};
  const int board_width{board_size_too_big - (board_size_too_big % 8)};
  const int board_height{board_width};
  const int x2{x1 + board_width};
  const int x3{x2 + 32};
  const int y2{y1 + board_height};

  m_board = screen_rect(
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  );

  // R21.4, R21.5: who played and when, above the statistics
  const int info_height{100};
  m_info = screen_rect(
    screen_coordinate(x3, y1),
    screen_coordinate(x4, y1 + info_height)
  );
  m_statistics = screen_rect(
    screen_coordinate(x3, y1 + info_height),
    screen_coordinate(x4, y2)
  );

  m_statistics_widget = game_statistics_widget_layout(
    screen_rect(
      screen_coordinate(x1, y3),
      screen_coordinate(x4, y4)
    )
  );
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_replay_view_layout()
{
  #ifndef NDEBUG
  //
  {
    const replay_view_layout layout;
    assert(get_width(layout.get_background()) > 0);
    assert(get_width(layout.get_board()) > 0);
    assert(get_width(layout.get_statistics()) > 0);
    assert(get_width(layout.get_statistics_widget()) > 0);
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
