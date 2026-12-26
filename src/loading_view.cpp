#include "loading_view.h"

#include "controls_bar.h"
#include "delta_t.h"
#include "game_resources.h"
#include "program_state.h"
#include "resource_loader.h"
#include "screen_rect.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

#ifndef LOGIC_ONLY

#include "screen_coordinate.h"
#include "sfml_helper.h"
#include "render_window.h"

#include <cassert>
#include <cmath>

namespace {

/// The character size of the text on the 'Loading' screen
constexpr unsigned int loading_text_character_size{44};

} // namespace

loading_view::loading_view()
= default;

void loading_view::tick_impl(const delta_t /*dt*/)
{
  assert(is_active());
  if (!m_resource_loader.is_done())
  {
    m_resource_loader.process_next();
    if (m_resource_loader.is_done()) {
      set_next_state(program_state::main_menu);

    }
  }
}

bool loading_view::process_event_impl(sf::Event& event)
{

  if (event.is<sf::Event::Closed>())
  {
    return true; // Close the program
  }
  if (event.is<sf::Event::KeyPressed>())
  {
    const sf::Keyboard::Key key_pressed = event.getIf<sf::Event::KeyPressed>()->code;
    // R10.3: the keys shown in the Controls Bar
    if (key_pressed == sf::Keyboard::Key::Escape || key_pressed == sf::Keyboard::Key::F4)
    {
      return true; // Close the program
    }
  }
  return false;
}

void loading_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  // The draw method checks the screen size
}

void loading_view::set_text_style(sf::Text& text)
{
  text.setFont(get_arial_font());
  text.setStyle(sf::Text::Bold);
  text.setCharacterSize(loading_text_character_size);
  text.setFillColor(sf::Color::White);
}

sf::Text get_loading_screen_text() noexcept
{
  sf::Text text(get_arial_font());
  text.setStyle(sf::Text::Bold);
  text.setCharacterSize(loading_text_character_size);
  text.setFillColor(sf::Color::White);
  return text;
}

void loading_view::draw_impl()
{
  const auto window_size{get_render_window().getSize()};

  const screen_rect window_rect{
    screen_coordinate(0, 0),
    screen_coordinate(
      static_cast<int>(window_size.x), static_cast<int>(window_size.y)
    )
  };
  // R10.3: the text and progress bar are above the Controls Bar
  constexpr int controls_bar_height{64};
  const screen_rect above_controls_bar{
    window_rect.get_tl(),
    screen_coordinate(window_rect.get_br().get_x(), window_rect.get_br().get_y() - controls_bar_height)
  };
  // background
  {
    sf::RectangleShape rectangle;
    set_rect(rectangle, window_rect);
    rectangle.setTexture(
      &game_resources::get().get_loading_screen_textures().get_all_races(1)
    );
    get_render_window().draw(rectangle);
  }
  // loading text
  {
    sf::Text text(get_arial_font());
    const auto text_rect{
      get_upper_half(get_lower_eighth(above_controls_bar))
    };
    set_text_style(text);
    text.setString(m_resource_loader.get_current());
    set_text_position(text, text_rect);
    get_render_window().draw(text);
  }
  // progress bar rectangle background
  {
    sf::RectangleShape rectangle;
    const auto progress_bar_rect{
      get_lower_half(get_lower_eighth(above_controls_bar))
    };
    set_rect(rectangle, progress_bar_rect);
    rectangle.setFillColor(sf::Color::White);
    get_render_window().draw(rectangle);
  }
  // progress bar rectangle
  {
    sf::RectangleShape rectangle;
    const auto full_progress_bar_rect{
      get_lower_half(get_lower_eighth(above_controls_bar))
    };
    const double f_progress{get_progress(m_resource_loader)};
    const screen_rect progress_bar_rect{
      screen_rect(
        full_progress_bar_rect.get_tl(),
        screen_coordinate(
          full_progress_bar_rect.get_tl().get_x()
          + static_cast<int>(f_progress * get_width(full_progress_bar_rect)),
          full_progress_bar_rect.get_br().get_y()
        )
      )
    };
    set_rect(rectangle, progress_bar_rect);
    rectangle.setFillColor(sf::Color::Black);
    get_render_window().draw(rectangle);
  }
  // R10.3, R25.2: the Controls Bar, as soon as its symbols are loaded
  if (m_resource_loader.are_input_prompt_textures_loaded())
  {
    controls_bar b;
    b.set_draw_player_controls(false);
    b.set_draw_up_down(false);
    b.set_draw_select(false);
    b.set_screen_rect(window_rect);
    b.draw();
  }
}

void loading_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
}

void loading_view::stop_impl()
{
  assert(is_active());
  game_resources::get().get_loading_screen_songs().get_heroes().stop();
  clear_next_state();
  set_is_active(false);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_loading_view()
{
  const loading_view v;
  assert(!v.get_next_state().has_value());
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

#endif // LOGIC_ONLY
