#include "crash_report.h"

#include <optional>
#include <string>

std::string get_crash_report_filename() { return ""; }

std::string create_crash_report_text(int) { return ""; }

void write_crash_report(int) {}

std::optional<std::string> read_and_remove_crash_report() { return {}; }
