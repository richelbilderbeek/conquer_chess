#ifndef END_OF_GAME_H
#define END_OF_GAME_H

#include "game_controller.h"
#include "program_state.h"

#include <SFML/Window/Keyboard.hpp>

#include <map>
#include <string>
#include <vector>

/// The result of a game, as shown at the 'End of game' screen (R27.3),
/// such as 'White has won (1-0)'
std::string get_end_of_game_result_text(const game_controller& c, const bool is_aborted);

/// The screens the 'End of game' screen can go to, per key (R27.6, R27.7, R27.8)
std::map<sf::Keyboard::Key, program_state> get_end_of_game_next_states(const bool is_aborted);

/// The text that explains a key at the 'End of game' screen,
/// such as "Press 'Enter' to go back to the Lobby"
std::string get_end_of_game_key_text(const sf::Keyboard::Key key, const program_state state);

/// The statistics of a game, as shown at the 'End of game' screen (R27.4),
/// such as 'Value: White 100%, Black 95%'
std::vector<std::string> get_end_of_game_statistics_lines(const game_controller& c);

/// Test the functions in this file
void test_end_of_game();

#endif // END_OF_GAME_H
