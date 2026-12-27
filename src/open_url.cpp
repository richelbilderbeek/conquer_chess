#ifndef LOGIC_ONLY

#include "open_url.h"

#include <cstdlib>
#include <string>

void open_url(const std::string& url)
{
#ifdef _WIN32
  const std::string command{"start \"\" \"" + url + "\""};
#elif __APPLE__
  const std::string command{"open \"" + url + "\""};
#else
  const std::string command{"xdg-open \"" + url + "\" &"};
#endif
  // The URLs are fixed texts of the game, or percent-encoded
  static_cast<void>(std::system(command.c_str())); // NOLINT(cert-env33-c,concurrency-mt-unsafe)
}

#endif // LOGIC_ONLY
