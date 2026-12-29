#include "fit_text.h"

#include <SFML/System/String.hpp>

#include <cassert>
#include <cstddef>
#include <functional>

sf::String fit_text_end(
  const sf::String& s,
  const std::function<float(const sf::String&)>& get_width,
  const float max_width
)
{
  std::size_t first{0};
  while (first != s.getSize() && get_width(s.substring(first)) > max_width)
  {
    ++first;
  }
  return s.substring(first);
}

sf::String fit_text_start(
  const sf::String& s,
  const std::function<float(const sf::String&)>& get_width,
  const float max_width
)
{
  std::size_t length{s.getSize()};
  while (length != 0 && get_width(s.substring(0, length)) > max_width)
  {
    --length;
  }
  return s.substring(0, length);
}

void test_fit_text()
{
#ifndef NDEBUG
  // NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
  // Each character is 10 pixels wide
  const auto get_width{[](const sf::String& s) { return 10.0F * static_cast<float>(s.getSize()); }};
  // A text that fits is shown as is
  {
    assert(fit_text_end("Alice", get_width, 100.0F) == "Alice");
    assert(fit_text_end("", get_width, 100.0F).isEmpty());
  }
  // A text that does not fit shows its end
  {
    assert(fit_text_end("Bartholomew", get_width, 50.0F) == "lomew");
  }
  // A text that does not fit shows its start
  {
    assert(fit_text_start("Bartholomew", get_width, 50.0F) == "Barth");
    assert(fit_text_start("Alice", get_width, 100.0F) == "Alice");
  }
  // Nothing fits
  {
    assert(fit_text_end("Alice", get_width, 5.0F).isEmpty());
    assert(fit_text_start("Alice", get_width, 5.0F).isEmpty());
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
#endif // NDEBUG
}
