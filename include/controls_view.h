#ifndef CONTROLS_VIEW_H
#define CONTROLS_VIEW_H

#ifndef LOGIC_ONLY

#include "controls_view_layout.h"
#include "controls_view_item.h"
#include "program_state.h"
#include "side.h"
#include "controls_bar.h"
#include "chess_color.h"
#include "view.h"

#include <SFML/Graphics.hpp>

#include <map>
#include <optional>

/// The 'Controls' screen (R17), where both players
/// determine which controllers (e.g. keyboard
/// or mouse) they use: the left player at the left half
/// of the screen, the right player at the right half (R17.1, R17.7)
///
/// \image html controls.jpg
class controls_view : public view
{
public:
  controls_view();

  /// Show the menu on-screen
  void draw_impl() override;


  /// The layout of the controls of a player
  const controls_view_layout& get_layout(const side s) const noexcept;

  /// The whole window
  const auto& get_background() const noexcept { return m_background; }

  const auto& get_physical_controllers() const noexcept { return m_pc; }

  /// Set the controls of the players
  void set_physical_controllers(const physical_controllers& pc) { m_pc = pc; }

  /// The player whose controls are selected
  side get_selected_side() const noexcept { return m_selected_side; }

  /// The selected item of a player (R17.5)
  controls_view_item get_selected(const side s) const { return m_selected.at(s); }

  /// Is the screen waiting for the user to press the new key or button? (R17.3, R17.4)
  bool is_waiting_for_input() const noexcept { return m_is_waiting_for_input; }

  /// Process all events
  /// @return if the user wants to quit
  bool process_event_impl(sf::Event& event) override;

  /// Resize
  void process_resize_event_impl(sf::Event& event) override;

  /// Set a uniform text style
  static void set_text_style(sf::Text& text);

  void start_impl() override;

  void stop_impl() override;

  void tick_impl(const delta_t dt) override;

private:

  controls_bar m_controls_bar;

  /// The whole window
  screen_rect m_background;

  /// The layout of the controls of the left player
  controls_view_layout m_layout_lhs;

  /// The layout of the controls of the right player
  controls_view_layout m_layout_rhs;

  /// The physical controllers being edited by this dialog
  physical_controllers m_pc;

  /// The player whose controls are selected
  side m_selected_side;

  /// The selected item
  std::map<side, controls_view_item> m_selected;

  /// Is the screen waiting for the user to press the new key or button? (R17.3, R17.4)
  bool m_is_waiting_for_input{false};

  /// Process a player navigating with his/her own keys (R17.5)
  void process_navigation(const side s, const controls_navigation n);

  /// Process a key press
  void process_key(const sf::Keyboard::Key key_pressed);

  /// Change the selected item, from spacebar or LMB click
  void change_selected();

};

/// @param is_active if the panel is active:
///   if true, draw with the real color,
///   else use a greyed out color
void draw_panel(
  const screen_rect& panel_position,
  const std::string& panel_text,
  const chess_color color,
  const bool is_active
);


sf::Keyboard::Key get_key_for_action_1(const controls_view& v, const side s);
sf::Keyboard::Key get_key_for_action_2(const controls_view& v, const side s);
sf::Keyboard::Key get_key_for_action_3(const controls_view& v, const side s);
sf::Keyboard::Key get_key_for_action_4(const controls_view& v, const side s);
sf::Mouse::Button get_button_for_do(const controls_view& v, const side s);
sf::Keyboard::Key get_key_for_move_down(const controls_view& v, const side s);
sf::Keyboard::Key get_key_for_move_left(const controls_view& v, const side s);
sf::Keyboard::Key get_key_for_move_right(const controls_view& v, const side s);
sf::Keyboard::Key get_key_for_move_up(const controls_view& v, const side s);
sf::Mouse::Button get_button_for_next(const controls_view& v, const side s);

void draw_background(controls_view& v);

/// Draw the title of a player, such as 'Left player' (R17.1)
void draw_title_panel(controls_view& v, const side s);

void draw_keyboard_panel(controls_view& v, const side s);

void draw_mouse_panel(controls_view& v, const side s);

/// Show where the panels will be drawn
void draw_layout_panels(controls_view& v, const side s);

/// Draw a warning if the controls of the players overlap (R17.10)
void draw_overlapping_controls_warning(controls_view& v);

void draw_selected_panel(controls_view& v);

void draw_type_panel(controls_view& v, const side s);


#endif // LOGIC_ONLY

#endif // CONTROLS_VIEW_H
