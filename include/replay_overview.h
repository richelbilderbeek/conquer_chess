#ifndef REPLAY_OVERVIEW_H
#define REPLAY_OVERVIEW_H

#include <optional>
#include <string>
#include <vector>

/// The logic of the 'Replay overview' screen (R28):
/// all replays, the newest first, one of which is selected
class replay_overview
{
public:
  /// The filenames are sorted from oldest to newest, as get_replay_filenames gives them
  explicit replay_overview(const std::vector<std::string>& filenames);

  /// All replays, the newest first (R28.5)
  const auto& get_filenames() const noexcept { return m_filenames; }

  /// The lines to show, at most 'max_n_lines', with the selected replay marked by '> ' (R28.5, R28.6)
  std::vector<std::string> get_lines(const int max_n_lines) const;

  /// The selected replay, if there are replays (R28.6)
  std::optional<std::string> get_selected_filename() const;

  /// Select the next, older, replay
  void select_next() noexcept;

  /// Select the previous, newer, replay
  void select_previous() noexcept;

private:
  std::vector<std::string> m_filenames;
  int m_selected{0};
};

/// Test this class
void test_replay_overview();

#endif // REPLAY_OVERVIEW_H
