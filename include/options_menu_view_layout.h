#ifndef OPTIONS_MENU_VIEW_LAYOUT_H
#define OPTIONS_MENU_VIEW_LAYOUT_H

#include "layout.h"
#include "menu_view_options_item.h"
#include "screen_rect.h"

#include <map>
#include <vector>

/// The layout of the 'Options' screen, as in requirement R10.4.1
///
/// ```text
/// +-------------------------------+
/// |  +-------------------------+  |
/// |  | title                   |  |
/// |  +-------------------------+  |
/// |  | clock                   |  |
/// |  +-------------------------+  |
/// |  | laws                    |  |
/// |  +-------------------------+  |
/// |  | controls                |  |
/// |  +-------------------------+  |
/// |  | audio and video         |  |
/// |  +-------------------------+  |
/// |  | go back                 |  |
/// |  +-------------------------+  |
/// |                               |
/// |  +-------------------------+  |
/// |  | controls bar            |  |
/// |  +-------------------------+  |
/// +-------------------------------+
/// ```
class options_menu_view_layout
{
public:
  explicit options_menu_view_layout(
    const screen_rect& r = get_default_screen_rect(),
    int margin_width = get_default_margin_width()
  );

  /// The whole window
  const auto& get_background() const noexcept { return m_background; }

  /// The button of an item
  const screen_rect& get_button(menu_view_options_item item) const noexcept;

  /// The panel around the title and the buttons
  const auto& get_menu_panel() const noexcept { return m_menu_panel; }

  /// The title, 'Options'
  const auto& get_title() const noexcept { return m_title; }

private:
  screen_rect m_background;
  std::map<menu_view_options_item, screen_rect> m_buttons;
  screen_rect m_menu_panel;
  screen_rect m_title;
};

/// Get the panels of the layout, to show where these will be drawn
std::vector<screen_rect> get_panels(const options_menu_view_layout& layout);

/// Test this class and its free functions
void test_options_menu_view_layout();

#endif // OPTIONS_MENU_VIEW_LAYOUT_H
