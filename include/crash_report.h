#ifndef CRASH_REPORT_H
#define CRASH_REPORT_H

#include <optional>
#include <string>

/// The name of the file with the crash report (R30.5)
std::string get_crash_report_filename();

/// The text of a crash report, for a signal such as SIGSEGV (R30.5)
std::string create_crash_report_text(int signal_number);

/// Write a crash report for a signal such as SIGSEGV (R30.5)
void write_crash_report(int signal_number);

/// Read the crash report, if any, and remove it (R30.6)
std::optional<std::string> read_and_remove_crash_report();

#endif // CRASH_REPORT_H
