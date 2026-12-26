#include "end_of_game.h"

#include "chess_color.h"
#include "game_controller.h"
#include "program_state.h"

#include <SFML/Window/Keyboard.hpp>

#include "game_statistic_type.h"
#include "game_statistics.h"
#include "lobby_options.h"
#include "side.h"

#include <cassert>
#include <cmath>
#include <vector>
#include <map>
#include <string>

std::string get_end_of_game_result_text(const game_controller& c, const bool is_aborted)
{
  if (is_aborted)
  {
    return "The game was aborted";
  }
  if (const auto winner{get_winner(c)}; winner.has_value())
  {
    return to_human_str(winner.value()) + " has won (" + to_result_str(c) + ")";
  }
  assert(is_draw(c));
  return "The game ended in a draw (" + to_result_str(c) + ")";
}

std::map<sf::Keyboard::Key, program_state> get_end_of_game_next_states(const bool is_aborted)
{
  // R27.6: the replay can always be viewed
  std::map<sf::Keyboard::Key, program_state> m{{sf::Keyboard::Key::R, program_state::replay}};
  if (is_aborted)
  {
    m[sf::Keyboard::Key::Escape] = program_state::main_menu; // R27.7
  }
  else
  {
    m[sf::Keyboard::Key::Enter] = program_state::lobby; // R27.8
  }
  return m;
}

std::string get_end_of_game_key_text(const sf::Keyboard::Key key, const program_state state)
{
  // On one line each, for the code coverage
  const std::map<sf::Keyboard::Key, std::string> key_names{{sf::Keyboard::Key::R, "R"}, {sf::Keyboard::Key::Enter, "Enter"}, {sf::Keyboard::Key::Escape, "Escape"}};
  const std::map<program_state, std::string> whats{{program_state::replay, "view the replay"}, {program_state::lobby, "go back to the Lobby"}, {program_state::main_menu, "go back to the main menu"}};
  return "Press '" + key_names.at(key) + "' to " + whats.at(state);
}

std::vector<std::string> get_end_of_game_statistics_lines(const game_controller& c)
{
  // R27.4: the statistics of the game, per color
  const game_statistics statistics(c);
  const side white_side{c.get_lobby_options().get_side(chess_color::white)};
  const side black_side{get_other_side(white_side)};
  const auto to_percentage{
    [](const double f) { return std::to_string(static_cast<int>(std::round(f * 100.0))) + "%"; }
  };
  std::vector<std::string> lines;
  for (const auto t: get_all_game_statistic_types())
  {
    if (t == game_statistic_type::time)
    {
      continue;
    }
    lines.push_back(
      to_human_str(t) + ": White " + to_percentage(statistics.get(t, white_side))
      + ", Black " + to_percentage(statistics.get(t, black_side))
    );
  }
  return lines;
}

void test_end_of_game()
{
#ifndef NDEBUG
  // The replay can always be viewed
  {
    assert(get_end_of_game_next_states(true).at(sf::Keyboard::Key::R) == program_state::replay);
    assert(get_end_of_game_next_states(false).at(sf::Keyboard::Key::R) == program_state::replay);
  }
  // get_end_of_game_key_text
  {
    assert(get_end_of_game_key_text(sf::Keyboard::Key::R, program_state::replay) == "Press 'R' to view the replay");
    assert(get_end_of_game_key_text(sf::Keyboard::Key::Enter, program_state::lobby) == "Press 'Enter' to go back to the Lobby");
    assert(get_end_of_game_key_text(sf::Keyboard::Key::Escape, program_state::main_menu) == "Press 'Escape' to go back to the main menu");
  }
#endif // NDEBUG
}
