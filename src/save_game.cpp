#include "save_game.h"

#include "action_history.h"
#include "replay_file.h"

#include <algorithm>
#include <cassert>
#include <iterator>
#include <vector>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>

namespace {

/// The first line of a save game file
constexpr const char* header{"Conquer Chess Replay"};

/// Remove a prefix, such as 'White: ', from a line
std::string remove_prefix(const std::string& line, const std::string& prefix)
{
  assert(line.substr(0, prefix.size()) == prefix);
  return line.substr(prefix.size());
}

} // namespace

save_game::save_game(
  std::string white_name,
  std::string black_name,
  std::string start_date_time,
  action_history h
) : m_white_name{std::move(white_name)},
    m_black_name{std::move(black_name)},
    m_start_date_time{std::move(start_date_time)},
    m_action_history{std::move(h)}
{
}

save_game create_save_game_from_ccr_str(const std::string& s)
{
  std::stringstream in(s);
  std::string line;
  std::getline(in, line);
  assert(line == header);
  std::getline(in, line);
  const std::string white_name{remove_prefix(line, "White: ")};
  std::getline(in, line);
  const std::string black_name{remove_prefix(line, "Black: ")};
  std::getline(in, line);
  const std::string start_date_time{remove_prefix(line, "Start: ")};
  std::getline(in, line);
  assert(line == "Actions:");
  // The rest are the actions, one per line (R32.5)
  std::stringstream actions;
  actions << in.rdbuf();
  return {
    white_name,
    black_name,
    start_date_time,
    create_action_history_from_replay_file_str(actions.str())
  };
}

std::string get_current_date_time_str()
{
  const std::time_t now{std::chrono::system_clock::to_time_t(std::chrono::system_clock::now())};
  std::stringstream s;
  s << std::put_time(std::localtime(&now), "%Y-%m-%dT%H:%M:%S"); // NOLINT(concurrency-mt-unsafe)
  return s.str();
}

std::vector<std::string> get_replay_info_lines(const save_game& g)
{
  // R21.5: show the date and time with a space, such as '2026-12-27 19:30:00'
  std::string when{g.get_start_date_time()};
  std::replace(std::begin(when), std::end(when), 'T', ' ');
  return {
    "White: " + g.get_white_name(), // R21.4
    "Black: " + g.get_black_name(),
    "Played: " + when
  };
}

std::string get_save_game_file_extension() noexcept
{
  return ".ccr";
}

std::string to_ccr_str(const save_game& g)
{
  // R32.4: the names of the players, the start of the match, the action history
  std::stringstream s;
  s << header << '\n'
    << "White: " << g.get_white_name() << '\n'
    << "Black: " << g.get_black_name() << '\n'
    << "Start: " << g.get_start_date_time() << '\n'
    << "Actions:" << '\n'
    << to_replay_file_str(g.get_action_history());
  return s.str();
}

void test_save_game()
{
#ifndef NDEBUG
  // An empty save game
  {
    const save_game g("", "", "", action_history());
    const save_game loaded{create_save_game_from_ccr_str(to_ccr_str(g))};
    assert(loaded.get_action_history() == action_history());
  }
  // get_current_date_time_str, such as '2026-12-27T19:30:00'
  {
    assert(get_current_date_time_str().size() == 19);
  }
#endif // NDEBUG
}
