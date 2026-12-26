#include "end_of_game.h"

#include <cassert>

std::string get_end_of_game_result_text(const game_controller& /* c */, const bool /* is_aborted */)
{
  return "";
}

std::map<sf::Keyboard::Key, program_state> get_end_of_game_next_states(const bool /* is_aborted */)
{
  return {};
}

void test_end_of_game()
{
}
