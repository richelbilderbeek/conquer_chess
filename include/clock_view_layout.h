#ifndef CLOCK_VIEW_LAYOUT_H
#define CLOCK_VIEW_LAYOUT_H

#include "clock_view_item.h"
#include "layout.h"
#include "screen_rect.h"

#include <map>

/// The layout of the 'Clock' screen, as in requirement R15
///
/// ```text
/// +-----------------------------------+
/// |  +-----------------------------+  |
/// |  | title                       |  |
/// |  +-----------------+-----------+  |
/// |  | use clock?      | value     |  |
/// |  +-----------------+-----------+  |
/// |  | time            | value     |  |
/// |  +-----------------+-----------+  |
/// |  | increment       | value     |  |
/// |  +-----------------+-----------+  |
/// |  | go back                     |  |
/// |  +-----------------------------+  |
/// +-----------------------------------+
/// ```
class clock_view_layout
{
public:
  explicit clock_view_layout(
    const screen_rect& r = get_default_screen_rect(),
    int margin_width = get_default_margin_width()
  );

  /// The whole window
  const auto& get_background() const noexcept { return m_background; }

  /// The label of an item, which is the whole row for 'Go back'
  const screen_rect& get_label(clock_view_item item) const noexcept;

  /// The panel around the title and the items
  const auto& get_menu_panel() const noexcept { return m_menu_panel; }

  /// The title, 'Clock', at the top-center (R10.2)
  const auto& get_title() const noexcept { return m_title; }

  /// The value of an item. 'Go back' has no value
  const screen_rect& get_value(clock_view_item item) const noexcept;

private:
  screen_rect m_background;
  std::map<clock_view_item, screen_rect> m_labels;
  screen_rect m_menu_panel;
  screen_rect m_title;
  std::map<clock_view_item, screen_rect> m_values;
};

/// Test this class and its free functions
void test_clock_view_layout();

#endif // CLOCK_VIEW_LAYOUT_H
