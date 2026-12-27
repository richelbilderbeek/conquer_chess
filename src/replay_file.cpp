#include "replay_file.h"

#include "save_game.h"

#include "action_history.h"
#include "chess_color.h"
#include "game_controller.h"
#include "in_game_time.h"
#include "piece_action.h"
#include "piece_action_type.h"
#include "piece_type.h"
#include "replay.h"
#include "square.h"

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

#include <algorithm>
#include <cassert>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

std::string get_replays_folder() noexcept
{
  return "replays";
}

std::string to_replay_file_str(const action_history& h)
{
  // R27.10: one action per line, including its in-game time
  std::stringstream s;
  s << std::setprecision(std::numeric_limits<double>::max_digits10);
  for (const auto& [t, a]: h.get())
  {
    s << t.get() << ' '
      << magic_enum::enum_name(a.get_color()) << ' '
      << magic_enum::enum_name(a.get_piece_type()) << ' '
      << magic_enum::enum_name(a.get_action_type()) << ' '
      << to_str(a.get_from()) << ' '
      << to_str(a.get_to()) << '\n';
  }
  return s.str();
}

action_history create_action_history_from_replay_file_str(const std::string& s)
{
  action_history h;
  std::stringstream in(s);
  std::string line;
  while (std::getline(in, line))
  {
    std::stringstream words(line);
    double t{0.0};
    std::string color;
    std::string piece;
    std::string action;
    std::string from;
    std::string to;
    words >> t >> color >> piece >> action >> from >> to;
    assert(magic_enum::enum_cast<chess_color>(color).has_value());
    assert(magic_enum::enum_cast<piece_type>(piece).has_value());
    assert(magic_enum::enum_cast<piece_action_type>(action).has_value());
    h.add_action(
      in_game_time(t),
      piece_action(
        magic_enum::enum_cast<chess_color>(color).value_or(chess_color::white),
        magic_enum::enum_cast<piece_type>(piece).value_or(piece_type::pawn),
        magic_enum::enum_cast<piece_action_type>(action).value_or(piece_action_type::move),
        square(from),
        square(to)
      )
    );
  }
  return h;
}

std::string save_replay(const save_game& g, const std::string& folder)
{
  // R27.10: save the replay as a save game file, with the date and time in the filename
  std::filesystem::create_directories(folder);
  const std::time_t now{std::chrono::system_clock::to_time_t(std::chrono::system_clock::now())};
  std::stringstream name;
  name << folder << '/' << std::put_time(std::localtime(&now), "%Y%m%d_%H%M%S") << get_save_game_file_extension(); // NOLINT(concurrency-mt-unsafe)
  const std::string filename{name.str()};
  std::ofstream f(filename);
  f << to_ccr_str(g);
  return filename;
}

std::vector<std::string> get_replay_filenames(const std::string& folder)
{
  // R28.1: all replays
  std::vector<std::string> v;
  if (!std::filesystem::is_directory(folder))
  {
    return v;
  }
  for (const auto& entry: std::filesystem::directory_iterator(folder))
  {
    // Only the save game files (R27.10)
    if (entry.path().extension() == get_save_game_file_extension())
    {
      v.push_back(entry.path().string());
    }
  }
  std::sort(std::begin(v), std::end(v));
  return v;
}

replay load_replay(const std::string& filename)
{
  // R28.2: load a replay, to display it at the 'Replay' screen
  return replay(load_save_game(filename).get_action_history(), game_controller());
}

save_game load_save_game(const std::string& filename)
{
  const std::ifstream f(filename);
  std::stringstream s;
  s << f.rdbuf();
  return create_save_game_from_ccr_str(s.str());
}

std::vector<std::string> get_replay_overview_lines(const std::vector<std::string>& filenames)
{
  if (filenames.empty())
  {
    return {"There are no replays yet"};
  }
  constexpr int max_n_replays{9};
  const int n{std::min(max_n_replays, static_cast<int>(filenames.size()))};
  std::vector<std::string> lines;
  for (int number{1}; number <= n; ++number)
  {
    lines.push_back("Press '" + std::to_string(number) + "' to view " + get_replay_overview_filename(filenames, number));
  }
  return lines;
}

std::string get_replay_overview_filename(const std::vector<std::string>& filenames, const int number)
{
  assert(number >= 1);
  assert(number <= static_cast<int>(filenames.size()));
  // The filenames are sorted by date, so the newest is last
  return filenames[filenames.size() - number];
}

void test_replay_file()
{
#ifndef NDEBUG
  // An empty history gives an empty text
  {
    assert(to_replay_file_str(action_history()).empty());
    assert(create_action_history_from_replay_file_str("") == action_history());
  }
  // get_replay_overview_lines
  {
    assert(get_replay_overview_lines({}).size() == 1);
    const std::vector<std::string> filenames{"a", "b", "c", "d", "e", "f", "g", "h", "i", "j"};
    const auto lines{get_replay_overview_lines(filenames)};
    assert(lines.size() == 9);
    assert(lines[0] == "Press '1' to view j");
    assert(get_replay_overview_filename(filenames, 1) == "j");
    assert(get_replay_overview_filename(filenames, 10) == "a");
  }
#endif // NDEBUG
}
