#ifndef OPEN_URL_H
#define OPEN_URL_H

#include <string>

/// Open a URL in the web browser of the user.
/// The URL must be safe to give to the shell, i.e. a fixed text of the game
/// or a URL that is percent-encoded
void open_url(const std::string& url);

#endif // OPEN_URL_H
