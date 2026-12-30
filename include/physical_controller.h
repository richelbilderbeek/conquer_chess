#ifndef PHYSICAL_CONTROLLER_H
#define PHYSICAL_CONTROLLER_H

#include "ccfwd.h"
#include "key_bindings.h"
#include "mouse_bindings.h"
#include "physical_controller_type.h"
#include "side.h"
#include <SFML/Window/Joystick.hpp>
#include "user_input_type.h"

#include <iosfwd>
#include <optional>
#include <array>

/// A physical controller.
///
/// A physical controller is a class that takes input from
/// a mouse or keyboard and converts these into
/// the right 'user_input'.
/// sf::Event -> controllers -> user_input
class physical_controller
{
public:
  explicit physical_controller(
    const physical_controller_type type = physical_controller_type::keyboard,
    key_bindings  kbs = create_left_keyboard_key_bindings(),
    mouse_bindings  mbs = mouse_bindings()
  );

  /// Get the key bindings, if this is a keyboard
  [[nodiscard]] const key_bindings& get_key_bindings() const;

  /// Get the mouse bindings, if this is a mouse
  [[nodiscard]] const mouse_bindings& get_mouse_bindings() const;

  /// Get the mouse bindings, also when this is a keyboard,
  /// e.g. to show these in the 'Controls' screen (R17.4)
  [[nodiscard]] const mouse_bindings& get_any_mouse_bindings() const noexcept { return m_mouse_bindings; }

  [[nodiscard]] const physical_controller_type& get_type() const noexcept { return m_type; }

  /// Process the input for this controller.
  /// Returns an an empty vector if this controller is uneffected by the event
  [[nodiscard]] user_inputs process_input(
    const sf::Event& event,
    const side player_side,
    const game_view_layout& layout
  ) const;

  void set_type(const physical_controller_type t) noexcept { m_type = t; }

  /// Set the key bindings (R17.3)
  void set_key_bindings(const key_bindings& k) { m_key_bindings = k; }

  /// Set the mouse bindings (R17.4)
  void set_mouse_bindings(const mouse_bindings& m) { m_mouse_bindings = m; }

private:

  /// Key binding, only used when the type is a keyboard
  key_bindings m_key_bindings;

  /// Key binding, only used when the type is a keyboard
  mouse_bindings m_mouse_bindings;

  physical_controller_type m_type;

  /// The last direction of each joystick axis: -1, 0 or 1,
  /// so that holding a stick or D-pad moves the cursor once (R17.12)
  mutable std::array<int, sf::Joystick::AxisCount> m_axis_directions{};

  /// Process a button press on a game controller (R17.11)
  static user_inputs process_joystick_button_pressed(
    const sf::Event& event,
    const side player_side
  );

  /// Process a move of a stick or D-pad on a game controller (R17.11)
  user_inputs process_joystick_moved(
    const sf::Event& event,
    const side player_side
  ) const;

  /// Process a key press from a keyboard
  user_inputs process_key_press(
    const sf::Event& event,
    const side player_side
  ) const;

  /// Process the input from a mouse button press
  static user_inputs process_mouse_pressed(
    const sf::Event& event,
    const side player_side
  );

  /// Process the input from a mouse movement
  static user_inputs process_mouse_moved(
    const sf::Event& event,
    const side player_side,
    const game_view_layout& layout
  );
};

/// Create an sf::Event with type sf::Event::JoystickButtonPressed
[[nodiscard]] sf::Event create_joystick_button_pressed_event(const unsigned int joystick_id, const unsigned int button);

/// Create an sf::Event with type sf::Event::JoystickMoved
[[nodiscard]] sf::Event create_joystick_moved_event(const unsigned int joystick_id, const sf::Joystick::Axis axis, const float position);

/// Get the ID of the game controller a player uses (R17.13):
/// the left player uses the first, the right player the second
[[nodiscard]] unsigned int get_joystick_id(const side player_side) noexcept;

/// Convert a button on a game controller to an action, if any (R17.12):
/// buttons 0 to 3 (A, B, X and Y on many game controllers) do actions 1 to 4
[[nodiscard]] std::optional<user_input_type> to_user_input_type_from_joystick_button(const unsigned int button) noexcept;

/// Create a default keyboard controller,
/// which is the left keyboard controller
[[nodiscard]] physical_controller create_default_keyboard_controller() noexcept;

/// Create a mouse controller
[[nodiscard]] physical_controller create_default_mouse_controller() noexcept;

/// Create an sf::Event with type sf::Event::KeyPressed
[[nodiscard]] sf::Event create_key_pressed_event(const sf::Keyboard::Key k);

/// Create a keyboard controller
/// for a user at the left side of the keyboard
[[nodiscard]] physical_controller create_left_keyboard_controller() noexcept;

/// Create an sf::Event with type sf::Event::MouseButtonPressed
[[nodiscard]] sf::Event create_mouse_button_pressed_event(
  const screen_coordinate& cursor_pos,
  const sf::Mouse::Button mouse_button
);

/// Create an sf::Event with type sf::Event::MouseMoved
[[nodiscard]] sf::Event create_mouse_moved_event(const screen_coordinate& cursor_pos);

/// Create a keyboard controller
/// for a user at the right side of the keyboard
[[nodiscard]] physical_controller create_right_keyboard_controller() noexcept;

/// Get the key for a action 1, 2, 3 or 4 for a controller
[[nodiscard]] sf::Keyboard::Key get_key_for_action(const physical_controller& c, const action_number& action);

/// Get the text for action 1, 2, 3 or 4, e.g.
/// 'Q\nSelect' for a keyboard player that has nothing selected
/// 'E\nAttack' for a keyboard player that has a piece select
/// 'LMB\nSelect' for a mouse player that has nothing selected'
[[nodiscard]] std::string get_text_for_action(
  const physical_controller& c,
  const bool has_selected_units,
  const bool is_promoting_pawn,
  const bool is_king_that_may_castle_kingside,
  const bool is_king_that_may_castle_queenside,
  const action_number& action_key_number
) noexcept;

/// Test this class and its free functions
void test_controller();

[[nodiscard]] bool operator==(const physical_controller& lhs, const physical_controller& rhs) noexcept;
[[nodiscard]] bool operator!=(const physical_controller& lhs, const physical_controller& rhs) noexcept;

std::ostream& operator<<(std::ostream& os, const physical_controller& c) noexcept;

#endif // PHYSICAL_CONTROLLER_H
