#include "error_screen.h"

#include <cassert>
#include <string>
#include <vector>

std::vector<std::string> create_error_screen_text(const std::string& /* error_message */)
{
  // Stub, to be implemented
  return {};
}

void test_error_screen()
{
#ifndef NDEBUG
  // `R23.8`: When the game has an error, it shows an error screen
  // with the error message and where to report it
  {
    const auto lines{create_error_screen_text("Cannot find image file 'title.png'")};
    assert(!lines.empty());
    assert(lines[0] == "Conquer Chess has an error:");
    assert(lines[1] == "Cannot find image file 'title.png'");
    bool has_url{false};
    for (const auto& line: lines)
    {
      if (line.find("https://github.com/richelbilderbeek/conquer_chess/issues") != std::string::npos)
      {
        has_url = true;
      }
    }
    assert(has_url);
  }
#endif // NDEBUG
}
