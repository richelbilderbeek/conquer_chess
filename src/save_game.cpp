#include "save_game.h"

#include <string>
#include <utility>

save_game::save_game(std::string white_name, std::string black_name, std::string start_date_time, action_history h)
  : m_white_name{std::move(white_name)}, m_black_name{std::move(black_name)}, m_start_date_time{std::move(start_date_time)}, m_action_history{std::move(h)}
{
}

save_game create_save_game_from_ccr_str(const std::string&) { return save_game("", "", "", action_history()); }
std::string get_current_date_time_str() { return ""; }
std::string get_save_game_file_extension() noexcept { return ""; }
std::string to_ccr_str(const save_game&) { return ""; }
void test_save_game() {}
