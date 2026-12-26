#include "settings.h"

#include "game_options.h"
#include "program_state.h"

#include <SFML/Window/Keyboard.hpp>

#include <algorithm>
#include <cassert>
#include <iterator>
#include <string>
#include <vector>

std::vector<setting> get_laws_settings()
{
  return {};
}

std::vector<setting> get_audio_and_video_settings()
{
  return {};
}

std::vector<setting> get_controls_settings()
{
  return {};
}

std::vector<std::string> get_labels(const std::vector<setting>& settings)
{
  std::vector<std::string> labels;
  labels.reserve(settings.size());
  std::transform(
    std::begin(settings),
    std::end(settings),
    std::back_inserter(labels),
    [](const setting& s) { return s.label; }
  );
  return labels;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_settings()
{
#ifndef NDEBUG
  /// Tests R16.1: In the 'Laws' screen, the player can determine the law when to make a move
  /// Tests R16.2: In the 'Laws' screen, the player can pick a starting position
  /// Tests R16.3: In the 'Laws' screen, there is an option 'Selecting a piece means touching a piece'
  {
    const std::vector<std::string> expected{
      "When to make a move",
      "Selecting a piece means touching a piece",
      "Starting position",
      "Game speed"
    };
    assert(get_labels(get_laws_settings()) == expected);
    game_options options;
    for (const auto& s: get_laws_settings())
    {
      const std::string before{s.get_value(options)};
      s.increase(options);
      assert(s.get_value(options) != before);
      s.decrease(options);
      assert(s.get_value(options) == before);
    }
  }
  /// Tests R18.1: In the 'Audio and video' screen, a user can set the music volume and the sound effects volume
  /// Tests R18.4: The 'Audio and video' screen does not display the game speed, nor starting position
  {
    const std::vector<std::string> expected{"Music volume", "Sound effects volume"};
    assert(get_labels(get_audio_and_video_settings()) == expected);
    game_options options;
    for (const auto& s: get_audio_and_video_settings())
    {
      const std::string before{s.get_value(options)};
      s.increase(options);
      assert(s.get_value(options) != before);
      s.decrease(options);
      assert(s.get_value(options) == before);
    }
  }
  /// Tests R17.6: The 'Controls' screen does not display the game speed, music volume,
  /// sound effects volume, nor starting position
  /// Tests R17.1: The 'Controls' screen shows for which player it is determining the controls
  {
    const std::vector<std::string> expected{"Controls of player 1", "Controls of player 2"};
    assert(get_labels(get_controls_settings()) == expected);
    assert(get_controls_settings()[0].next_state == program_state::left_controls);
    assert(get_controls_settings()[1].next_state == program_state::right_controls);
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
