#include "error_screen.h"

#include <cassert>
#include <string>
#include <vector>

std::vector<std::string> create_error_screen_text(const std::string& error_message)
{
  return {
    "Conquer Chess has an error:",
    error_message,
    "",
    "This error is also written to 'conquer_chess_error.txt'.",
    "Please report it at https://github.com/richelbilderbeek/conquer_chess/issues",
    "",
    "Press any key to quit"
  };
}

std::string get_copy_button_text() noexcept
{
  return "";
}

std::string create_error_clipboard_text(const std::string& /* error_message */)
{
  return "";
}

#ifndef LOGIC_ONLY

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>

#include <sstream>

void show_error_screen(const std::string& error_message)
{
  // A font of the game. If it cannot be loaded, only the terminal shows the error
  sf::Font font;
  if (!font.openFromFile("resources/fonts/arial.ttf"))
  {
    return;
  }
  constexpr unsigned int width{1200};
  constexpr unsigned int height{400};
  sf::RenderWindow window(sf::VideoMode({width, height}), "Conquer Chess: error");
  std::stringstream s;
  for (const auto& line: create_error_screen_text(error_message))
  {
    s << line << '\n';
  }
  constexpr unsigned int font_size{24};
  sf::Text text(font, s.str(), font_size);
  constexpr float margin{20.0F};
  text.setPosition({margin, margin});
  while (window.isOpen())
  {
    while (const auto event{window.pollEvent()})
    {
      if (event->is<sf::Event::Closed>() || event->is<sf::Event::KeyPressed>())
      {
        window.close();
      }
    }
    window.clear(sf::Color::Black);
    window.draw(text);
    window.display();
  }
}

#endif // LOGIC_ONLY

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
