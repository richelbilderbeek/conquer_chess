#include "replay_file.h"

std::string get_replays_folder() noexcept { return ""; }
std::string to_replay_file_str(const action_history&) { return ""; }
action_history create_action_history_from_replay_file_str(const std::string&) { return action_history(); }
std::string save_replay(const action_history&, const std::string&) { return ""; }
std::vector<std::string> get_replay_filenames(const std::string&) { return {"x"}; }
replay load_replay(const std::string&) { return replay(); }
void test_replay_file() {}
