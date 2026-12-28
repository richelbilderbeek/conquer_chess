#include "error_screen.h"

#include "open_url.h"
#include "version.h"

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
    "Press 'C' or 'R' or click a button, press any other key to quit"
  };
}

std::string get_copy_button_text() noexcept
{
  return "Copy the message to the clipboard (C)";
}

std::string create_error_clipboard_text(const std::string& error_message)
{
  // R30.3: the full message, without the instructions how to use the screen
  return "Conquer Chess has an error:\n"
    + error_message + "\n"
    + "Please report it at https://github.com/richelbilderbeek/conquer_chess/issues\n";
}

std::string url_encode(const std::string& s)
{
  // Only these characters are kept, all others are percent-encoded
  const std::string unreserved{"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_.~"};
  const std::string hex{"0123456789ABCDEF"};
  std::string t;
  for (const char c: s)
  {
    if (unreserved.find(c) != std::string::npos)
    {
      t += c;
      continue;
    }
    const auto byte{static_cast<unsigned char>(c)};
    t += '%';
    t += hex[byte / 16U]; // NOLINT(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
    t += hex[byte % 16U]; // NOLINT(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
  }
  return t;
}

std::string get_report_button_text() noexcept
{
  return "Report the error on GitHub (R)";
}

std::string create_error_report_url(const std::string& error_message)
{
  // R30.4: the title and the description are filled in
  const std::string title{"Error: " + error_message};
  const std::string body{
    "Conquer Chess has an error:\n\n"
    + error_message + "\n\n"
    + "Version: " + get_game_version() + "\n\n"
    + "What did you do before the error happened?\n"
  };
  return "https://github.com/richelbilderbeek/conquer_chess/issues/new?title="
    + url_encode(title) + "&body=" + url_encode(body);
}

#ifndef LOGIC_ONLY

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Clipboard.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <cstdint>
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
  constexpr unsigned int height{460};
  sf::RenderWindow window(sf::VideoMode({width, height}), "Conquer Chess: error");
  // Put the window in the middle of the screen, so that it is fully visible
  const auto desktop{sf::VideoMode::getDesktopMode().size};
  window.setPosition(
    {
      (static_cast<int>(desktop.x) - static_cast<int>(width)) / 2,
      (static_cast<int>(desktop.y) - static_cast<int>(height)) / 2
    }
  );
  std::stringstream s;
  for (const auto& line: create_error_screen_text(error_message))
  {
    s << line << '\n';
  }
  constexpr unsigned int font_size{24};
  sf::Text text(font, s.str(), font_size);
  constexpr float margin{20.0F};
  text.setPosition({margin, margin});
  // R30.3: a button to copy the full message to the clipboard
  constexpr float button_width{560.0F};
  constexpr float button_height{50.0F};
  sf::RectangleShape button({button_width, button_height});
  button.setPosition({margin, static_cast<float>(height) - button_height - margin});
  constexpr std::uint8_t button_grey{64};
  constexpr float outline_thickness{2.0F};
  constexpr float text_offset{margin / 2.0F}; // NOLINT(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
  button.setFillColor(sf::Color(button_grey, button_grey, button_grey));
  button.setOutlineColor(sf::Color::White);
  button.setOutlineThickness(outline_thickness);
  sf::Text button_text(font, get_copy_button_text(), font_size);
  button_text.setPosition(button.getPosition() + sf::Vector2f(text_offset, text_offset));
  // R30.4: a button to report the error on GitHub
  sf::RectangleShape report_button{button};
  report_button.move({button_width + margin, 0.0F});
  sf::Text report_button_text(font, get_report_button_text(), font_size);
  report_button_text.setPosition(report_button.getPosition() + sf::Vector2f(text_offset, text_offset));
  while (window.isOpen())
  {
    while (const auto event{window.pollEvent()})
    {
      const auto* const key{event->getIf<sf::Event::KeyPressed>()};
      const auto* const click{event->getIf<sf::Event::MouseButtonPressed>()};
      if ((key != nullptr && key->code == sf::Keyboard::Key::C)
        || (click != nullptr && button.getGlobalBounds().contains(sf::Vector2f(click->position)))
      )
      {
        sf::Clipboard::setString(create_error_clipboard_text(error_message));
        button_text.setString("The message has been copied to the clipboard");
      }
      else if ((key != nullptr && key->code == sf::Keyboard::Key::R)
        || (click != nullptr && report_button.getGlobalBounds().contains(sf::Vector2f(click->position)))
      )
      {
        open_url(create_error_report_url(error_message));
        report_button_text.setString("Opened in the web browser");
      }
      else if (event->is<sf::Event::Closed>() || key != nullptr)
      {
        window.close();
      }
    }
    window.clear(sf::Color::Black);
    window.draw(text);
    window.draw(button);
    window.draw(button_text);
    window.draw(report_button);
    window.draw(report_button_text);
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
