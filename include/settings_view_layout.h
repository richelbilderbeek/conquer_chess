#ifndef SETTINGS_VIEW_LAYOUT_H
#define SETTINGS_VIEW_LAYOUT_H

#include "layout.h"
#include "screen_rect.h"

#include <cstddef>
#include <vector>

/// The layout of a settings screen,
/// such as the 'Laws', 'Controls' and 'Audio and video' screens
///
/// ```text
/// +-----------------------------------+
/// |  +-----------------------------+  |
/// |  | title                       |  |
/// |  +-----------------+-----------+  |
/// |  | label 1         | value 1   |  |
/// |  +-----------------+-----------+  |
/// |  | label 2         | value 2   |  |
/// |  +-----------------+-----------+  |
/// +-----------------------------------+
/// ```
class settings_view_layout
{
public:
  explicit settings_view_layout(
    std::size_t n_settings = 1,
    const screen_rect& r = get_default_screen_rect(),
    int margin_width = get_default_margin_width()
  );

  /// The whole window
  const auto& get_background() const noexcept { return m_background; }

  /// The label of the setting at the index
  const screen_rect& get_label(std::size_t i) const { return m_labels.at(i); }

  /// The panel around the title and the settings
  const auto& get_menu_panel() const noexcept { return m_menu_panel; }

  /// The number of settings
  std::size_t get_n_settings() const noexcept { return m_labels.size(); }

  /// The title at the top-center (R10.2)
  const auto& get_title() const noexcept { return m_title; }

  /// The value of the setting at the index
  const screen_rect& get_value(std::size_t i) const { return m_values.at(i); }

private:
  screen_rect m_background;
  std::vector<screen_rect> m_labels;
  screen_rect m_menu_panel;
  screen_rect m_title;
  std::vector<screen_rect> m_values;
};

/// Test this class and its free functions
void test_settings_view_layout();

#endif // SETTINGS_VIEW_LAYOUT_H
