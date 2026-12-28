#ifndef PHYSICAL_CONTROLLERS_H
#define PHYSICAL_CONTROLLERS_H

#include "ccfwd.h"
#include "physical_controller.h"

#include <vector>
#include <map>
#include <string>

/// The physical controllers used by all players.
class physical_controllers
{
public:
  physical_controllers(
    const std::vector<physical_controller>& controllers = {
      create_left_keyboard_controller(),
      create_right_keyboard_controller()
    }
  );

  /// Get the controller of a player
  [[nodiscard]] const physical_controller& get_controller(const side player_side) const noexcept;

  /// Get the controller of a player
  [[nodiscard]] physical_controller& get_controller(const side player_side) noexcept;

  /// Get the physical controllers
  [[nodiscard]] const auto& get_controllers() const noexcept { return m_physical_controllers; }

  /// Set a controller
  void set(const side player_side, const physical_controller& controller);

private:

  std::map<side, physical_controller> m_physical_controllers;
};

/// Count the number of controllers that use the keyboard
[[nodiscard]] int count_keyboard_controllers(const physical_controllers& controllers) noexcept;

/// Count the number of controllers that use the keyboard
[[nodiscard]] int count_mouse_controllers(const physical_controllers& controllers) noexcept;

/// A warning that tells which controls are used by both players, if any (R17.10).
/// Returns an empty string if the controls do not overlap
[[nodiscard]] std::string get_overlapping_controls_warning(const physical_controllers& controllers);

/// Count the number of controllers
[[nodiscard]] int count_n_controllers(const physical_controllers& controllers) noexcept;

/// Get two controllers,
/// where LHS player uses keyboard,
/// and RHS player uses mouse
///
/// Alternatives:
/// - \link{create_keyboard_mouse_controllers}
/// - \link{use_mouse_keyboard_controllers}
/// - \link{use_two_keyboard_controllers}
[[nodiscard]] physical_controllers create_keyboard_mouse_controllers() noexcept;

/// Get two controllers,
/// where LHS player uses mouse,
/// and RHS player uses keyboard
///
/// Alternatives:
/// - \link{use_keyboard_mouse_controllers}
/// - \link{create_mouse_keyboard_controllers}
/// - \link{use_two_keyboard_controllers}
[[nodiscard]] physical_controllers create_mouse_keyboard_controllers() noexcept;

/// Get two keyboard controllers.
/// @see use \link{create_default_controllers}
/// to create the defaults one-keyboard-one-mouse controllers
///
/// Alternatives:
/// - \link{use_keyboard_mouse_controllers}
/// - \link{use_mouse_keyboard_controllers}
/// - \link{create_two_keyboard_controllers}
[[nodiscard]] physical_controllers create_two_keyboard_controllers() noexcept;

/// Determine if there is at least one controller that use the keyboard
[[nodiscard]] bool has_keyboard_controller(const physical_controllers& controllers) noexcept;

/// Determine if there is at least one controller that use the mouse
[[nodiscard]] bool has_mouse_controller(const physical_controllers& controllers) noexcept;

/// Test this class and its free functions
void test_physical_controllers();

#endif // PHYSICAL_CONTROLLERS_H
