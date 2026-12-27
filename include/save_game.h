#ifndef SAVE_GAME_H
#define SAVE_GAME_H

#include "action_history.h"

#include <string>
#include <vector>

/// A Conquer Chess save game (R32):
/// who played, when the match started, and the action history
class save_game
{
public:
  save_game(
    std::string white_name,
    std::string black_name,
    std::string start_date_time,
    action_history h
  );

  /// The action history, to replay the game (R32.6)
  const action_history& get_action_history() const noexcept { return m_action_history; }

  /// The name of the player that plays black
  const std::string& get_black_name() const noexcept { return m_black_name; }

  /// The date and time of the start of the match, such as '2026-12-27T19:30:00'
  const std::string& get_start_date_time() const noexcept { return m_start_date_time; }

  /// The name of the player that plays white
  const std::string& get_white_name() const noexcept { return m_white_name; }

private:
  std::string m_white_name;
  std::string m_black_name;
  std::string m_start_date_time;
  action_history m_action_history;
};

/// Read a save game from the text of a save game file (R32)
save_game create_save_game_from_ccr_str(const std::string& s);

/// The current date and time, such as '2026-12-27T19:30:00'
std::string get_current_date_time_str();

/// The file extension of a save game file, '.ccr' (R32.2)
std::string get_save_game_file_extension() noexcept;

/// Convert a save game to the text of a save game file (R32)
std::string to_ccr_str(const save_game& g);

/// The lines that the 'Replay' screen shows about the game:
/// the names of the players and when it was played (R21.4, R21.5)
std::vector<std::string> get_replay_info_lines(const save_game& g);

/// Test the functions in this file
void test_save_game();

#endif // SAVE_GAME_H
