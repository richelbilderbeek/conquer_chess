#include "crash_report.h"

#include "version.h"

#include <csignal>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <optional>
#include <string>

std::string get_crash_report_filename()
{
  return "conquer_chess_crash.txt";
}

namespace {

/// A human description of a signal
std::string describe_signal(const int signal_number)
{
  switch (signal_number)
  {
    case SIGSEGV: return "a segmentation fault (SIGSEGV)";
    case SIGABRT: return "a failed assert or an abort (SIGABRT)";
    case SIGFPE: return "an arithmetic error (SIGFPE)";
    case SIGILL: return "an illegal instruction (SIGILL)";
    default: return "signal " + std::to_string(signal_number);
  }
}

} // namespace

std::string create_crash_report_text(const int signal_number)
{
  // R30.5: the kind of crash and the version of the game
  return "Conquer Chess crashed, due to " + describe_signal(signal_number) + ".\n"
    + "Version: " + get_game_version() + "\n";
}

void write_crash_report(const int signal_number)
{
  std::ofstream f(get_crash_report_filename());
  f << create_crash_report_text(signal_number);
}

std::optional<std::string> read_and_remove_crash_report()
{
  // R30.6: read the crash report of the previous run, if any, then remove it
  std::string text;
  {
    std::ifstream f(get_crash_report_filename());
    if (!f.is_open())
    {
      return std::nullopt;
    }
    text.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
  }
  static_cast<void>(std::remove(get_crash_report_filename().c_str()));
  return text;
}
