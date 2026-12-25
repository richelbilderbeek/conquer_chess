#include "game_statistics_view_layout.h"
#include "screen_rect.h"

#include <cassert>
#include <cmath>
#include <vector>

game_statistics_view_layout::game_statistics_view_layout(const screen_rect& r) : m_background{r}
{
  const int panel_width{1200};
  const int panel_height{800};
  const int x1{64};
  const int x2{x1 + panel_width};

  const int y1{24};
  const int y2{y1 + panel_height};

  m_plot = screen_rect(
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  );
}

std::vector<screen_rect> get_panels(const game_statistics_view_layout& layout)
{
  return
  {
    layout.get_plot()
  };
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_game_statistics_view_layout()
{
  #ifndef NDEBUG
  // get_panels
  {
    const game_statistics_view_layout layout;
    assert(!get_panels(layout).empty());
    assert(get_width(layout.get_background()) > 0);
    assert(get_width(layout.get_plot()) > 0);
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
