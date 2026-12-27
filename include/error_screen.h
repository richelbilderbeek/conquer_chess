#ifndef ERROR_SCREEN_H
#define ERROR_SCREEN_H

#include <string>
#include <vector>

/// Create the lines of text that the error screen shows, as in requirement R23.8
std::vector<std::string> create_error_screen_text(const std::string& error_message);

/// The text of the button to copy the full message to the clipboard (R30.3)
std::string get_copy_button_text() noexcept;

/// The full message that is copied to the clipboard (R30.3)
std::string create_error_clipboard_text(const std::string& error_message);

/// Encode a text to be used in a URL, e.g. a space becomes '%20' (R30.4)
std::string url_encode(const std::string& s);

/// The text of the button to report the error on GitHub (R30.4)
std::string get_report_button_text() noexcept;

/// The URL of a 'new issue' page, with the error message and the version filled in (R30.4)
std::string create_error_report_url(const std::string& error_message);

#ifndef LOGIC_ONLY
/// Show the error screen, until the player closes it or presses a key (R23.8)
void show_error_screen(const std::string& error_message);
#endif // LOGIC_ONLY

/// Test this function
void test_error_screen();

#endif // ERROR_SCREEN_H
