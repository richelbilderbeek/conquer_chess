#ifndef STUB_VIEW_H
#define STUB_VIEW_H

#ifndef LOGIC_ONLY

#include "controls_bar.h"
#include "program_state.h"
#include "screen_rect.h"
#include "view.h"

#include <SFML/System/String.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <functional>
#include <map>
#include <string>
#include <vector>

/// A screen that is not finished yet, a so-called stub:
/// it shows its title and a text, and the player can go to other screens
/// with the keys, as used for the 'End of game' (R27)
/// and 'Replay overview' (R28) screens
class stub_view : public view
{
public:
  stub_view(
    sf::String title,
    std::vector<sf::String> lines,
    std::map<sf::Keyboard::Key, program_state> next_states
  );

  const auto& get_lines() const noexcept { return m_lines; }
  const auto& get_title() const noexcept { return m_title; }

  /// Set the lines of text
  void set_lines(const std::vector<sf::String>& lines) { m_lines = lines; }

  /// Set the actions to do, per key, such as saving a replay.
  /// An action is done before going to the next screen, if any
  void set_actions(const std::map<sf::Keyboard::Key, std::function<void()>>& actions) { m_actions = actions; }

  /// Set the screens to go to, per key
  void set_next_states(const std::map<sf::Keyboard::Key, program_state>& next_states) { m_next_states = next_states; }

private:
  controls_bar m_controls_bar;
  std::vector<sf::String> m_lines;
  std::map<sf::Keyboard::Key, std::function<void()>> m_actions;
  std::map<sf::Keyboard::Key, program_state> m_next_states;
  sf::String m_title;

  /// The whole window
  screen_rect m_window{get_default_screen_rect()};

  void draw_impl() override;
  bool process_event_impl(sf::Event& event) override;
  void process_resize_event_impl(sf::Event& event) override;
  void start_impl() override;
  void stop_impl() override;
  void tick_impl(delta_t dt) override;
};

/// The 'End of game' screen, as a stub (R27)
///
/// The 'End of game' screen (R26.5):
///
/// \image html end_of_game.jpg
stub_view create_end_of_game_view();

/// Set the result and the keys of the 'End of game' screen,
/// after a game (R27.3, R27.6, R27.7, R27.8)
void set_end_of_game(stub_view& v, const std::string& result_text, const bool is_aborted);

/// The 'Replay overview' screen, as a stub (R28)
///
/// The 'Replay overview' screen (R26.5):
///
/// \image html replay_overview.jpg
stub_view create_replay_overview_view();

#endif // LOGIC_ONLY

#endif // STUB_VIEW_H
