#include "menu_view_layout.h"
#include "menu_view_item.h"
#include "screen_rect.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>

menu_view_layout::menu_view_layout(
  const screen_rect& r,
  const int margin_width
) : m_background_image{r}
{
  // Fit the title, subtitle and the 5 buttons above the Controls Bar:
  // the title is 2 panels high, the subtitle 1, then there is a gap of 1,
  // then the 5 buttons
  const int max_panel_height{100};
  const int min_panel_height{40};
  const int controls_bar_space{96};
  const int top{28 + margin_width};
  const int n_panels{2 + 1 + 1 + static_cast<int>(get_all_menu_view_items().size())};
  const int n_margins{n_panels + 2};
  const int panel_height{
    std::clamp(
      (get_height(r) - controls_bar_space - top - (n_margins * margin_width)) / n_panels,
      min_panel_height,
      max_panel_height
    )
  };
  const int panel_width{400};
  const int x1{128 + margin_width};
  const int x2{x1 + margin_width};
  const int x3{x2 + panel_width};
  const int x4{x3 + margin_width};
  const int x5{x4 + margin_width};
  const int x10{get_width(r) - margin_width};
  assert(x4 < x5);
  assert(x5 < x10);

  const int y1{top};
  const int y2{y1 + margin_width};
  const int y3{y2 + panel_height + margin_width + panel_height};
  const int y4{y3};
  const int y5{y4 + panel_height};
  // The buttons start after a gap
  int y{y5 + margin_width + panel_height + margin_width};
  auto next_button{[&y, panel_height, margin_width, x2, x3]()
    {
      const screen_rect button(screen_coordinate(x2, y), screen_coordinate(x3, y + panel_height));
      y += panel_height + margin_width;
      return button;
    }
  };
  m_title = screen_rect(
    screen_coordinate(x2, y2),
    screen_coordinate(x3, y3)
  );
  m_subtitle = screen_rect(
    screen_coordinate(x2, y4),
    screen_coordinate(x3, y5)
  );
  m_start = next_button();
  m_replays = next_button();
  m_options = next_button();
  m_about = next_button();
  m_quit = next_button();
  m_menu_panel = screen_rect(
    screen_coordinate(x1, y1),
    screen_coordinate(x4, y)
  );
  // R42.2: a subtle icon at the top-right, as on the website
  const int icon_size{32};
  m_theme_icon = screen_rect(
    screen_coordinate(x10 - icon_size, top),
    screen_coordinate(x10, top + icon_size)
  );
  // R12.9: a thick outline around the icon, as around a selected button
  const int outline_margin{8};
  m_theme_icon_outline = screen_rect(
    screen_coordinate(x10 - icon_size - outline_margin, top - outline_margin),
    screen_coordinate(x10 + outline_margin, top + icon_size + outline_margin)
  );
}

std::vector<screen_rect> get_panels(const menu_view_layout& layout)
{
  return
  {
    layout.get_title(),
    layout.get_subtitle(),
    layout.get_start(),
    layout.get_replays(),
    layout.get_options(),
    layout.get_about(),
    layout.get_quit()
    // layout.get_controls() // Blends in with background
  };
}


const screen_rect& menu_view_layout::get_selectable_rect(const menu_view_item item) const noexcept
{
  switch (item)
  {
    case menu_view_item::start: return m_start;
    case menu_view_item::replays: return m_replays;
    case menu_view_item::options: return m_options;
    case menu_view_item::about: return m_about;
    default:
    case menu_view_item::quit:
      assert(item == menu_view_item::quit);
      return m_quit;
  }
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_menu_view_layout()
{
  #ifndef NDEBUG
  // get_panels
  {
    const menu_view_layout layout;
    assert(!get_panels(layout).empty());

    // Menu panel
    assert(is_in(layout.get_menu_panel(), layout.get_background_image()));

    // Main menu panels
    assert(is_in(layout.get_about(), layout.get_menu_panel()));
    assert(is_in(layout.get_start(), layout.get_menu_panel()));
    assert(is_in(layout.get_quit(), layout.get_menu_panel()));
    assert(is_in(layout.get_options(), layout.get_menu_panel()));
  }
  // get_selectable_rect
  {
    const menu_view_layout layout;
    assert(layout.get_selectable_rect(menu_view_item::start) == layout.get_start());
    assert(layout.get_selectable_rect(menu_view_item::replays) == layout.get_replays());
    assert(layout.get_selectable_rect(menu_view_item::options) == layout.get_options());
    assert(layout.get_selectable_rect(menu_view_item::about) == layout.get_about());
    assert(layout.get_selectable_rect(menu_view_item::quit) == layout.get_quit());
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
