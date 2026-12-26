#include "clock_view_layout.h"
#include "clock_view_item.h"
#include "screen_rect.h"
#include <cstddef>

#include "screen_coordinate.h"

#include <algorithm>
#include <cassert>

namespace
{
/// The width of the panel with the items
constexpr int panel_width{900};

/// The width of the labels
constexpr int label_width{560};

/// The height of the title and each row
constexpr int row_height{100};
} // namespace

clock_view_layout::clock_view_layout(
  const screen_rect& r,
  const int margin_width
) : m_background{r}
{
  const auto items{get_all_clock_view_items()};
  const int width{std::max(1, std::min(panel_width, get_width(r) - (4 * margin_width)))};
  const int x1{r.get_tl().get_x() + ((get_width(r) - width) / 2)};
  const int x2{x1 + (width * label_width / panel_width)};
  const int x3{x1 + width};
  int y{r.get_tl().get_y() + (2 * margin_width)};
  m_title = screen_rect(screen_coordinate(x1, y), screen_coordinate(x3, y + row_height));
  for (const auto item: items)
  {
    y += row_height + margin_width;
    if (item == clock_view_item::go_back)
    {
      m_labels[item] = screen_rect(screen_coordinate(x1, y), screen_coordinate(x3, y + row_height));
      m_values[item] = m_labels[item];
    }
    else
    {
      m_labels[item] = screen_rect(screen_coordinate(x1, y), screen_coordinate(x2, y + row_height));
      m_values[item] = screen_rect(screen_coordinate(x2 + margin_width, y), screen_coordinate(x3, y + row_height));
    }
  }
  m_menu_panel = screen_rect(
    screen_coordinate(x1 - margin_width, m_title.get_tl().get_y() - margin_width),
    screen_coordinate(x3 + margin_width, y + row_height + margin_width)
  );
}

const screen_rect& clock_view_layout::get_label(const clock_view_item item) const noexcept
{
  return m_labels.find(item)->second;
}

const screen_rect& clock_view_layout::get_value(const clock_view_item item) const noexcept
{
  return m_values.find(item)->second;
}

// Tests use literal values: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
void test_clock_view_layout()
{
#ifndef NDEBUG
  const screen_rect window(screen_coordinate(0, 0), screen_coordinate(1600, 900));
  const clock_view_layout layout(window);
  // `R15.2`, `R15.3`, `R15.4`, `R15.5`: the items of the 'Clock' screen, from top to bottom
  {
    const auto items{get_all_clock_view_items()};
    for (std::size_t i = 0; i != items.size(); ++i)
    {
      assert(is_in(layout.get_label(items[i]), layout.get_menu_panel()));
      assert(is_in(layout.get_value(items[i]), layout.get_menu_panel()));
      assert(is_in(layout.get_menu_panel(), window));
      if (i > 0)
      {
        assert(layout.get_label(items[i]).get_tl().get_y() >= layout.get_label(items[i - 1]).get_br().get_y());
      }
    }
  }
  // `R10.2`: The name of the screen is at the top-center
  {
    assert(layout.get_title().get_br().get_y() <= layout.get_label(clock_view_item::use_clock).get_tl().get_y());
    assert(get_center(layout.get_title()).get_x() == get_center(window).get_x());
    assert(layout.get_background() == window);
  }
#endif // NDEBUG
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
