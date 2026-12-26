#include "options_menu_view_layout.h"

#include "menu_view_options_item.h"
#include "screen_coordinate.h"
#include "screen_rect.h"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

namespace
{
/// The width of the panel with the buttons
constexpr int panel_width{560};

/// The height of the title and of each button
constexpr int row_height{100};

/// The height of the controls bar at the bottom
constexpr int controls_bar_height{100};
} // namespace

options_menu_view_layout::options_menu_view_layout(
  const screen_rect& r,
  const int margin_width
) : m_background{r}
{
  const auto items{get_all_menu_view_options_items()};
  const int n_rows{static_cast<int>(items.size()) + 1}; // The title and the buttons
  const int available_height{get_height(r) - controls_bar_height - (3 * margin_width)};
  // Shrink the rows if the window is small
  const int height{std::max(1, std::min(row_height, (available_height - ((n_rows + 1) * margin_width)) / n_rows))};
  const int width{std::max(1, std::min(panel_width, get_width(r) - (4 * margin_width)))};
  const int x1{r.get_tl().get_x() + ((get_width(r) - width) / 2)};
  const int x2{x1 + width};
  int y{r.get_tl().get_y() + (2 * margin_width)};
  m_title = screen_rect(screen_coordinate(x1, y), screen_coordinate(x2, y + height));
  for (const auto item: items)
  {
    y += height + margin_width;
    m_buttons[item] = screen_rect(screen_coordinate(x1, y), screen_coordinate(x2, y + height));
  }
  m_menu_panel = screen_rect(
    screen_coordinate(x1 - margin_width, m_title.get_tl().get_y() - margin_width),
    screen_coordinate(x2 + margin_width, y + height + margin_width)
  );
}

const screen_rect& options_menu_view_layout::get_button(const menu_view_options_item item) const noexcept
{
  assert(m_buttons.find(item) != m_buttons.end());
  return m_buttons.find(item)->second;
}

std::vector<screen_rect> get_panels(const options_menu_view_layout& layout)
{
  std::vector<screen_rect> v{layout.get_title()};
  for (const auto item: get_all_menu_view_options_items())
  {
    v.push_back(layout.get_button(item));
  }
  return v;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_options_menu_view_layout()
{
#ifndef NDEBUG
  const screen_rect window(screen_coordinate(0, 0), screen_coordinate(1600, 900));
  const options_menu_view_layout layout(window);
  // The 'Options' screen shows its buttons from top to bottom,
  // in the order 'Clock', 'Laws', 'Controls', 'Audio and video' and 'Go back' (`R14.1`)
  // `R14.1`: The 'Options' screen has the following buttons: 'Clock', 'Laws', 'Controls', 'Audio and video' and 'Go back'
  {
    const auto items{get_all_menu_view_options_items()};
    for (std::size_t i = 0; i != items.size(); ++i)
    {
      const auto& button{layout.get_button(items[i])};
      assert(get_width(button) > 0);
      assert(get_height(button) > 0);
      assert(is_in(button, window));
      assert(is_in(button, layout.get_menu_panel()));
      if (i > 0)
      {
        // Below the previous button
        assert(button.get_tl().get_y() >= layout.get_button(items[i - 1]).get_br().get_y());
      }
    }
  }
  // The title is above the buttons
  {
    assert(get_height(layout.get_title()) > 0);
    assert(layout.get_title().get_br().get_y() <= layout.get_button(menu_view_options_item::clock).get_tl().get_y());
  }
  // get_panels
  {
    assert(get_panels(layout).size() == 6);
  }
  // get_background
  {
    assert(layout.get_background() == window);
  }
#endif // NDEBUG
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
