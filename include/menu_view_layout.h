#ifndef MENU_VIEW_LAYOUT_H
#define MENU_VIEW_LAYOUT_H

#include "menu_view_item.h"
#include "screen_rect.h"
#include "layout.h"

#include <vector>

/// The layout of the Menu dialog
///
/// ```text
/// Margins      _          _ _ _ _            _       _
/// ..........0 x x        x x x x x          x x     x width
/// ..........  1 2        3 4 5 6 7          8 9     1
/// ..........                                        0
/// ..........+-----------------------------------------+
/// ..........|   menu_panel                            |
/// ..........| +--------------+                        | y1
/// ..........| |              |                        |
/// ..........| | +----------+ |                        | y2
/// ..........| | |          | |                        |
/// ..........| | | title    | |                        |
/// ..........| | |          | |                        |
/// ..........| | +----------+ |                        | y3, y4
/// ..........| | | subtitle | |                        |
/// ..........| | +----------+ |                        | y5
/// ..........| |              |                        |
/// ..........| | +----------+ |                        | y6
/// ..........| | |spaces    | |  sub_menu_panel        |
/// ..........| | +----------+ | +--------------+       | y7
/// ..........| |              | |              |       |
/// ..........| | +----------+ | | +----------+ |       | y8
/// ..........| | | start    | | | | laws     | |       |
/// ..........| | +----------+ | | +----------+ |       | y9
/// ..........| |              | |              |       |
/// ..........| | +----------+ | | +----------+ |       | y10
/// ..........| | | options  | | | | controls | |       |
/// ..........| | +----------+ | | +----------+ |       | y11
/// ..........| |              | |              |       |
/// ..........| | +----------+ | | +----------+ |       | y12
/// ..........| | | about    | | | | vid&aud  | |       |
/// ..........| | +----------+ | | +----------+ |       | y13
/// ..........| |              | |              |       |
/// ..........| | +----------+ | +--------------+       | y14
/// ..........| | | quit     | |                        |
/// ..........| | +----------+ |                        | y15
/// ..........| |              |                        |
/// ..........| +--------------+                        | y16
/// ..........|                                         |
/// ..........| +-------------------------------------+ | y17
/// ..........| | Controls                            | |
/// ..........| +-------------------------------------+ | y18
/// ..........|                                         |
/// ..........+-----------------------------------------+
/// ..........
/// ..........    ^          ^
/// ..........    |          |
/// ..........    +----------+
/// ..........     panel_width
/// ```
class menu_view_layout
{
public:
  explicit menu_view_layout(
    const screen_rect& r = get_default_screen_rect(),
    const int margin_width = get_default_margin_width()
  );

  /// Get the rectangle to indicate selectness of an item
  const screen_rect& get_selectable_rect(const menu_view_item item) const noexcept;

  const auto& get_about() const noexcept { return m_about; }
  const auto& get_background_image() const noexcept { return m_background_image; }
  const auto& get_menu_panel() const noexcept { return m_menu_panel; }

  /// Main menu, options
  const auto& get_options() const noexcept { return m_options; }


  const auto& get_quit() const noexcept { return m_quit; }
  const auto& get_replays() const noexcept { return m_replays; }
  const auto& get_start() const noexcept { return m_start; }
  const auto& get_subtitle() const noexcept { return m_subtitle; }

  /// The subtle icon to click to set the next theme (R42.2),
  /// at the top-right of the screen, as on the website
  const auto& get_theme_icon() const noexcept { return m_theme_icon; }

  /// The thick outline around the theme icon, so it is clearly visible (R12.9)
  const auto& get_theme_icon_outline() const noexcept { return m_theme_icon_outline; }
  const auto& get_title() const noexcept { return m_title; }

private:

  screen_rect m_about;
  screen_rect m_background_image;
  screen_rect m_menu_panel;
  screen_rect m_options;
  screen_rect m_quit;
  screen_rect m_replays;
  screen_rect m_start;
  screen_rect m_subtitle;
  screen_rect m_theme_icon;
  screen_rect m_theme_icon_outline;
  screen_rect m_title;
};

/// Get the panels in the layout
std::vector<screen_rect> get_panels(const menu_view_layout& layout);

/// Test the menu_view_layout class
void test_menu_view_layout();

#endif // MENU_VIEW_LAYOUT_H
