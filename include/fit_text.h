#ifndef FIT_TEXT_H
#define FIT_TEXT_H

#include <SFML/System/String.hpp>

#include <functional>

/// Get the end of a text that fits within a maximum width,
/// as a regular edit box shows the end of a text that is too long (R19.17).
/// @param s the text
/// @param get_width function to get the width of a text
/// @param max_width the maximum width
/// @return the text if it fits, else the longest end of the text that fits
sf::String fit_text_end(
  const sf::String& s,
  const std::function<float(const sf::String&)>& get_width,
  const float max_width
);

/// Get the start of a text that fits within a maximum width,
/// as a regular edit box shows the start of a text that is too long
/// when it is not being edited (R19.17).
/// @param s the text
/// @param get_width function to get the width of a text
/// @param max_width the maximum width
/// @return the text if it fits, else the longest start of the text that fits
sf::String fit_text_start(
  const sf::String& s,
  const std::function<float(const sf::String&)>& get_width,
  const float max_width
);

/// Test this module
void test_fit_text();

#endif // FIT_TEXT_H
