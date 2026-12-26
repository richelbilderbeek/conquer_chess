#ifndef SETTINGS_H
#define SETTINGS_H

#include "game_options.h"
#include "program_state.h"

#include <SFML/Window/Keyboard.hpp>

#include <functional>
#include <optional>
#include <string>
#include <vector>

/// A setting that can be changed in a settings screen,
/// such as the 'Laws', 'Controls' and 'Audio and video' screens
struct setting
{
  /// The text shown, such as 'Game speed'
  std::string label;

  /// The key to change the setting, such as 'G' for the game speed
  sf::Keyboard::Key key{sf::Keyboard::Key::Unknown};

  /// The text of the current value, such as 'Normal'.
  /// A setting that goes to another screen has no value
  std::function<std::string(const game_options&)> get_value;

  /// Go to the next value
  std::function<void(game_options&)> increase;

  /// Go to the previous value
  std::function<void(game_options&)> decrease;

  /// The screen the setting goes to, if any, such as the controls of a player
  std::optional<program_state> next_state;
};

/// The settings in the 'Laws' screen (R16)
std::vector<setting> get_laws_settings();

/// The settings in the 'Audio and video' screen (R18)
std::vector<setting> get_audio_and_video_settings();

/// The settings in the 'Controls' screen (R17)
std::vector<setting> get_controls_settings();

/// Get the labels of the settings
std::vector<std::string> get_labels(const std::vector<setting>& settings);

/// Test this file
void test_settings();

#endif // SETTINGS_H
