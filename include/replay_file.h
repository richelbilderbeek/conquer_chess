#ifndef REPLAY_FILE_H
#define REPLAY_FILE_H

#include "action_history.h"
#include "replay.h"
#include "save_game.h"

#include <string>
#include <vector>

/// The folder in which the replays are saved (R27.10)
std::string get_replays_folder() noexcept;

/// Convert an action history to the text of a replay file:
/// one action per line, including its in-game time (R27.10)
std::string to_replay_file_str(const action_history& h);

/// Read an action history from the text of a replay file (R27.10)
action_history create_action_history_from_replay_file_str(const std::string& s);

/// Save the replay in the folder, returns the filename (R27.5)
std::string save_replay(const save_game& g, const std::string& folder = get_replays_folder());

/// Get the filenames of all replays in the folder,
/// sorted alphabetically (R28.1).
/// Returns an empty vector if the folder does not exist
std::vector<std::string> get_replay_filenames(const std::string& folder = get_replays_folder());

/// Load a replay from a file (R28.2)
replay load_replay(const std::string& filename);

/// Load a save game from a file (R21.4, R21.5)
save_game load_save_game(const std::string& filename);

/// The lines of the 'Replay overview' screen:
/// the newest replays first, at most 9, numbered from 1 (R28.1)
std::vector<std::string> get_replay_overview_lines(const std::vector<std::string>& filenames);

/// The filename of the replay with a number at the 'Replay overview' screen,
/// where 1 is the newest replay (R28.2)
std::string get_replay_overview_filename(const std::vector<std::string>& filenames, const int number);

/// Test the functions in this file
void test_replay_file();

#endif // REPLAY_FILE_H
