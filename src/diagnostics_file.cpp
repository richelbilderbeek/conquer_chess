#include "diagnostics_file.h"

#include "replay_file.h"

#include "cc_cli_options.h"
#include "sfml_helper.h"

#include <sstream>
#include <iomanip>
#include <filesystem>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <ios>
#include <iterator>
#include <string>
#include <utility>


namespace {

/// Get the local time as text, such as 'Sat Dec 26 13:00:00 2026'.
/// Unlike std::ctime, this is thread safe
std::string to_local_time_str(const std::time_t t)
{
  std::tm local_time{};
#ifdef _WIN32
  localtime_s(&local_time, &t);
#else
  localtime_r(&t, &local_time);
#endif
  std::stringstream s;
  s << std::put_time(&local_time, "%c");
  return s.str();
}

} // namespace

diagnostics_file::diagnostics_file(
  std::string filename
) : m_filename{std::move(filename)}
{

}

void diagnostics_file::add_cli_options(const cc_cli_options& options)
{
  std::ofstream f(m_filename, std::ios::app); // Append
  f
    << "---------------------------------------------------------------" << '\n'
    << options << '\n'
  ;
}

void diagnostics_file::add_footer()
{
  const auto now = std::chrono::system_clock::now();
  const std::time_t now_time = std::chrono::system_clock::to_time_t(now);
  const std::string now_str{to_local_time_str(now_time)};

  std::ofstream f(m_filename, std::ios::app); // Append
  f
    << "Game ended successfully at " << now_str << '\n'
  ;
}

void diagnostics_file::add_header()
{
  const auto now = std::chrono::system_clock::now();
  const std::time_t now_time = std::chrono::system_clock::to_time_t(now);
  const std::string now_str{to_local_time_str(now_time)};

  std::ofstream f(m_filename, std::ios::app); // Append
  f
    << " " << '\n'
    << "===============================================================" << '\n'
    << "Conquer Chess log file." << '\n'
    << "Compile date: " << __DATE__ << '\n'
    << "Compile time: " << __TIME__ << '\n'
    << "Current time and date: " << now_str << '\n'
    << "SFML version: " << get_sfml_version() << '\n'
  ;
}

void diagnostics_file::add_screen_size(const int width, const int height)
{
  std::ofstream f(m_filename, std::ios::app);
  f
    << "Screen size (width x height): " << width << " x " << height << '\n';
}

std::string get_default_diagnostics_filename()  noexcept
{
  return "conquer_chess_error.txt";
}

std::string get_file_paths_text(const std::filesystem::path& game_folder)
{
  // R23.14: show the paths where the crash log and the replays will be stored
  std::stringstream s;
  s
    << "Crash log: " << (game_folder / get_default_diagnostics_filename()).string() << '\n'
    << "Replays: " << (game_folder / get_replays_folder()).string() << '\n'
  ;
  return s.str();
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_diagnostics_file()
{
#ifndef NDEBUG
  const std::string filename{"test_diagnostics_file.txt"};
  std::filesystem::remove(filename);
  diagnostics_file f(filename);
  f.add_header();
  f.add_screen_size(320, 200);
  f.add_footer();
  // The diagnostics are written to a file (`R23.6`)
  // `R23.6`: When the game crashes, it writes an error log, conquer_chess_error.txt, in the folder of the game
  {
    std::ifstream in(filename);
    const std::string text{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    assert(text.find("Screen size (width x height): 320 x 200") != std::string::npos);
  }
  std::filesystem::remove(filename);
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
