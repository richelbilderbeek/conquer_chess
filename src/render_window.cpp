#include "render_window.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>

#ifndef LOGIC_ONLY

#include "screen_rect.h"

sf::RenderWindow& get_render_window() noexcept {

  // const auto modes = sf::VideoMode::getFullscreenModes();


  static sf::RenderWindow window{
    sf::VideoMode(
      sf::Vector2u(
        get_width(get_default_screen_rect()),
        get_height(get_default_screen_rect())
      )
    ),
    "Conquer Chess",
    sf::State::Fullscreen
  };

  return window;
}

#endif // LOGIC_ONLY
