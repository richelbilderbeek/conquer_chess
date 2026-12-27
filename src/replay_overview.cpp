#include "replay_overview.h"

#include "replay_file.h"
#include "save_game.h"

#include <algorithm>
#include <cassert>
#include <filesystem>
#include <iterator>
#include <optional>
#include <string>
#include <vector>

namespace {

/// The text that describes a replay file, such as
/// '2026-12-27 21:43 Alice vs Bob'.
/// If the file cannot be read, this is its filename
std::string get_replay_label(const std::string& filename)
{
  if (!std::filesystem::exists(filename))
  {
    return filename;
  }
  const save_game g{load_save_game(filename)};
  // The date and time without the seconds, such as '2026-12-27 21:43'
  std::string when{g.get_start_date_time().substr(0, std::string("2026-12-27T21:43").size())};
  std::replace(std::begin(when), std::end(when), 'T', ' ');
  return when + " " + g.get_white_name() + " vs " + g.get_black_name();
}

} // namespace

replay_overview::replay_overview(const std::vector<std::string>& filenames)
  : m_filenames(std::rbegin(filenames), std::rend(filenames))
{
}

std::vector<std::string> replay_overview::get_lines(const int max_n_lines) const
{
  // R28.5: all replays, R28.6: the selected one is marked
  if (m_filenames.empty())
  {
    return {"There are no replays yet"};
  }
  const int n{static_cast<int>(m_filenames.size())};
  const int n_lines{std::min(n, max_n_lines)};
  // Scroll, so that the selected replay is shown
  const int first{std::clamp(m_selected - (n_lines / 2), 0, n - n_lines)};
  std::vector<std::string> lines;
  for (int i{first}; i != first + n_lines; ++i)
  {
    const std::string marker{i == m_selected ? "> " : "  "};
    lines.push_back(marker + get_replay_label(m_filenames[i]));
  }
  return lines;
}

std::optional<std::string> replay_overview::get_selected_filename() const
{
  if (m_filenames.empty())
  {
    return {};
  }
  return m_filenames[m_selected];
}

void replay_overview::select_next() noexcept
{
  if (m_filenames.empty())
  {
    return;
  }
  m_selected = (m_selected + 1) % static_cast<int>(m_filenames.size());
}

void replay_overview::select_previous() noexcept
{
  if (m_filenames.empty())
  {
    return;
  }
  const int n{static_cast<int>(m_filenames.size())};
  m_selected = (m_selected + n - 1) % n;
}

void test_replay_overview()
{
#ifndef NDEBUG
  // Selecting without replays does nothing
  {
    replay_overview o({});
    o.select_next();
    o.select_previous();
    assert(!o.get_selected_filename().has_value());
  }
  // The label of a replay file that exists
  {
    const std::string folder{"test_replay_overview_folder"};
    std::filesystem::remove_all(folder);
    const std::string filename{save_replay(save_game("Alice", "Bob", "2026-12-27T19:30:00", action_history()), folder)};
    const replay_overview o({filename});
    assert(o.get_lines(5).front() == "> 2026-12-27 19:30 Alice vs Bob");
    std::filesystem::remove_all(folder);
  }
#endif // NDEBUG
}
