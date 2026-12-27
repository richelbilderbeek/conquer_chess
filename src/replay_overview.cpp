#include "replay_overview.h"

replay_overview::replay_overview(const std::vector<std::string>& filenames) : m_filenames{filenames} {}
std::vector<std::string> replay_overview::get_lines(const int) const { return {}; }
std::optional<std::string> replay_overview::get_selected_filename() const { return {}; }
void replay_overview::select_next() noexcept {}
void replay_overview::select_previous() noexcept {}
void test_replay_overview() {}
