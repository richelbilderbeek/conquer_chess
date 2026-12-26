#include "settings_view_layout.h"

#include "screen_coordinate.h"
#include "screen_rect.h"

#include <algorithm>
#include <cassert>
#include <cstddef>

namespace
{
/// The width of the panel with the settings
constexpr int panel_width{1100};

/// The width of the labels
constexpr int label_width{700};

/// The height of the title and each row
constexpr int row_height{100};
} // namespace

settings_view_layout::settings_view_layout(
  const std::size_t n_settings,
  const screen_rect& r,
  const int margin_width
) : m_background{r}
{
  const int width{std::max(1, std::min(panel_width, get_width(r) - (4 * margin_width)))};
  const int x1{r.get_tl().get_x() + ((get_width(r) - width) / 2)};
  const int x2{x1 + (width * label_width / panel_width)};
  const int x3{x1 + width};
  int y{r.get_tl().get_y() + (2 * margin_width)};
  m_title = screen_rect(screen_coordinate(x1, y), screen_coordinate(x3, y + row_height));
  for (std::size_t i{0}; i != n_settings; ++i)
  {
    y += row_height + margin_width;
    m_labels.emplace_back(screen_coordinate(x1, y), screen_coordinate(x2, y + row_height));
    m_values.emplace_back(screen_coordinate(x2 + margin_width, y), screen_coordinate(x3, y + row_height));
  }
  m_menu_panel = screen_rect(
    screen_coordinate(x1 - margin_width, m_title.get_tl().get_y() - margin_width),
    screen_coordinate(x3 + margin_width, y + row_height + margin_width)
  );
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_settings_view_layout()
{
#ifndef NDEBUG
  // R10.2: the title is at the top-center, above the settings
  {
    const screen_rect window(screen_coordinate(0, 0), screen_coordinate(1600, 900));
    const settings_view_layout layout(4, window);
    assert(layout.get_n_settings() == 4);
    assert(get_center(layout.get_title()).get_x() == get_center(window).get_x());
    for (std::size_t i{0}; i != layout.get_n_settings(); ++i)
    {
      assert(layout.get_title().get_br().get_y() < layout.get_label(i).get_tl().get_y());
      assert(layout.get_label(i).get_br().get_x() < layout.get_value(i).get_tl().get_x());
      assert(is_in(layout.get_label(i), layout.get_menu_panel()));
      assert(is_in(layout.get_value(i), layout.get_menu_panel()));
    }
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
