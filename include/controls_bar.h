#ifndef CONTROLS_BAR_H
#define CONTROLS_BAR_H

#ifndef LOGIC_ONLY

#include "ccfwd.h"
#include "physical_controllers.h"
#include "screen_rect.h"

#include <array>
#include <map>

/// The bar at the bottom of the screen,
/// that shows the user the things that can be done,
/// e.g. 'D' to go to the next item
class controls_bar
{
public:

  controls_bar(physical_controllers  pc = physical_controllers());

  void draw();

  /// Draw the Enter key, showing the text 'Accept'
  void set_draw_enter(const bool b) noexcept { m_draw_enter = b; }

  /// Show that there is a way to invert a direction, by pressing shift
  void set_draw_invert(const bool b) noexcept { m_draw_invert = b; }

  void set_draw_player_controls(const bool b) noexcept { m_draw_player_controls = b; }

  /// Draw the arrows to left and right, with the texts 'decrease' and 'increase'
  void set_draw_left_right_increase_descrease(const bool b) noexcept { m_draw_left_right_increase_descrease = b; }
  void set_draw_up_down(const bool b) noexcept { m_draw_up_down = b; }
  void set_draw_select(const bool b) noexcept { m_draw_select = b; }

  /// Set the rectangle of the whole window: the Controls Bar is drawn
  /// at the bottom of it, at the same height on all screens (R25.3)
  void set_screen_rect(const screen_rect& r) noexcept { m_background = r; }

  /// Use the controls that the players set up (R22.7, R25.4)
  void set_physical_controllers(const physical_controllers& pc) { m_pc = pc; }

  /// Set the text for the escape button, e.g. 'Quit'
  void set_escape_button_text(const std::string& s) { m_escape_button_text = s; }

  /// Show other keys for 'Up', 'Down' and 'Select' of a player,
  /// for a screen that does not use the key bindings of the player
  void set_player_keys(
    const side player_side,
    const sf::Keyboard::Key up,
    const sf::Keyboard::Key down,
    const sf::Keyboard::Key select
  );

private:

  screen_rect m_background;

  bool m_draw_enter{false};
  bool m_draw_invert{false};
  bool m_draw_left_right_increase_descrease{false};
  bool m_draw_player_controls{true};
  bool m_draw_select{true};
  bool m_draw_up_down{true};

  std::string m_escape_button_text{"Quit"};

  physical_controllers m_pc;

  /// The keys for 'Up', 'Down' and 'Select' per player,
  /// if these differ from the key bindings of the player
  std::map<side, std::array<sf::Keyboard::Key, 3>> m_player_keys;
};

/// At the bottom of each window, there is a bar for the controls.
/// Create it in a uniform way
screen_rect create_controls_bar_area(const screen_coordinate& window_size) noexcept;

#endif // LOGIC_ONLY

#endif // CONTROLS_BAR_H
