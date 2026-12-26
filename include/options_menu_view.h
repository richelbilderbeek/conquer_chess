#ifndef OPTIONS_MENU_VIEW_H
#define OPTIONS_MENU_VIEW_H

#ifndef LOGIC_ONLY

#include "controls_bar.h"
#include "menu_view_options_item.h"
#include "options_menu_view_layout.h"
#include "view.h"

#include <optional>
#include <SFML/Window/Event.hpp>

/// The 'Options' screen, as in requirement R14.1,
/// from which the player goes to the 'Clock', 'Laws', 'Controls'
/// and 'Audio and video' screens, or goes back to the main menu
///
/// The 'Options' screen (R26.5):
///
/// \image html options.jpg
class options_menu_view : public view
{
public:
  options_menu_view();

  const auto& get_layout() const noexcept { return m_layout; }

  /// The item that is selected
  auto get_selected() const noexcept { return m_selected; }

private:

  /// Get the item at a position, if any
  std::optional<menu_view_options_item> get_item_at(const screen_coordinate& pos) const;

  /// Process a key press
  void process_key_pressed(sf::Keyboard::Key key);
  controls_bar m_controls_bar;
  options_menu_view_layout m_layout;
  menu_view_options_item m_selected{menu_view_options_item::clock};

  /// Go to the screen of an item
  void activate(menu_view_options_item item);

  void draw_impl() override;

  /// @return if the user wants to quit
  bool process_event_impl(sf::Event& event) override;

  void process_resize_event_impl(sf::Event& event) override;

  void start_impl() override;

  void stop_impl() override;

  void tick_impl(delta_t dt) override;
};

/// Get the key to press to activate an item
sf::Keyboard::Key get_key(menu_view_options_item item) noexcept;

#endif // LOGIC_ONLY

#endif // OPTIONS_MENU_VIEW_H
