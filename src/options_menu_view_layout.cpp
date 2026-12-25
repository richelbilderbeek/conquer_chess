#include "options_menu_view_layout.h"

#include "menu_view_options_item.h"
#include "screen_coordinate.h"
#include "screen_rect.h"

#include <cassert>
#include <vector>

options_menu_view_layout::options_menu_view_layout(
  const screen_rect& r,
  const int /* margin_width */
) : m_background{r}
{
  // Stub, to be implemented
}

const screen_rect& options_menu_view_layout::get_button(const menu_view_options_item item) const noexcept
{
  // Stub, to be implemented
  static const screen_rect empty;
  if (m_buttons.find(item) == m_buttons.end())
  {
    return empty;
  }
  return m_buttons.at(item);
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
  // in the order 'Clock', 'Laws', 'Controls', 'Audio and video' and 'Go back' (`R10.4.1`)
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
