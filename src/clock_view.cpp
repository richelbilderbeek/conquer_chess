#include "artwork_textures.h"
#include "clock_view.h"
#include "clock_view_item.h"
#include "controls_bar.h"
#include "delta_t.h"
#include <SFML/Window/Event.hpp>
#include <string>

#ifndef LOGIC_ONLY

#include "chess_clock.h"
#include "chess_color.h"
#include "draw.h"
#include "theme.h"
#include "game_resources.h"
#include "layout.h"
#include "program_state.h"
#include "render_window.h"
#include "screen_coordinate.h"
#include "screen_rect.h"
#include "sfml_helper.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/String.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <cassert>

clock_view::clock_view()
{
  m_controls_bar.set_draw_player_controls(false);
}

void clock_view::activate(const clock_view_item item)
{
  chess_clock_options o{m_game_options.get_chess_clock_options()};
  switch (item)
  {
    case clock_view_item::use_clock: o.set_use_clock(!o.get_use_clock()); break;
    case clock_view_item::time: o.set_time(get_next(o.get_time())); break;
    case clock_view_item::increment: o.set_increment(get_next(o.get_increment())); break;
    case clock_view_item::go_back: set_next_state(program_state::options); break;
  }
  m_game_options.set_chess_clock_options(o);
}

void clock_view::draw_impl()
{
  draw_texture(
    artwork_textures::get_all_races(1),
    m_layout.get_background()
  );
  draw_outline(m_layout.get_menu_panel(), get_primary_color(get_current_theme()));
  // R10.2: the name of the screen at the top-center, on the lighter chess square background
  draw_texture(get_strip_texture(chess_color::white), m_layout.get_title());
  draw_big_text(sf::String("Clock"), m_layout.get_title());
  const bool use_clock{m_game_options.get_chess_clock_options().get_use_clock()};
  for (const auto item: get_all_clock_view_items())
  {
    const auto& label{m_layout.get_label(item)};
    draw_texture(get_strip_texture(chess_color::black), label);
    draw_normal_text(sf::String(to_human_str(item)), label);
    if (item != clock_view_item::go_back)
    {
      const auto& value{m_layout.get_value(item)};
      draw_texture(get_strip_texture(chess_color::white), value);
      draw_normal_text(sf::String(get_value_str(*this, item)), value);
    }
    // R15.2: disabled options are shown greyed out
    if (!is_enabled(item, use_clock))
    {
      for (const auto& r: {label, m_layout.get_value(item)})
      {
        sf::RectangleShape rectangle;
        set_rect(rectangle, r);
        rectangle.setFillColor(semi_transparent_grey);
        get_render_window().draw(rectangle);
      }
    }
  }
  draw_outline(m_layout.get_label(m_selected));
  m_controls_bar.draw();
}

bool clock_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    return true; // Close the program
  }
  const bool use_clock{m_game_options.get_chess_clock_options().get_use_clock()};
  if (const auto *const key{event.getIf<sf::Event::KeyPressed>()})
  {
    switch (key->code)
    {
      case sf::Keyboard::Key::Up: m_selected = get_above(m_selected, use_clock); break;
      case sf::Keyboard::Key::Down: m_selected = get_below(m_selected, use_clock); break;
      case sf::Keyboard::Key::Left:
      case sf::Keyboard::Key::Right:
      case sf::Keyboard::Key::Space:
      case sf::Keyboard::Key::Enter: activate(m_selected); break;
      case sf::Keyboard::Key::Escape: activate(clock_view_item::go_back); break;
      default: break;
    }
  }
  else if (const auto *const moved{event.getIf<sf::Event::MouseMoved>()})
  {
    const screen_coordinate pos(moved->position.x, moved->position.y);
    for (const auto item: get_all_clock_view_items())
    {
      if (is_enabled(item, use_clock) && (is_in(pos, m_layout.get_label(item)) || is_in(pos, m_layout.get_value(item))))
      {
        m_selected = item;
      }
    }
  }
  else if (const auto *const pressed{event.getIf<sf::Event::MouseButtonPressed>()})
  {
    if (pressed->button == sf::Mouse::Button::Left)
    {
      const screen_coordinate pos(pressed->position.x, pressed->position.y);
      for (const auto item: get_all_clock_view_items())
      {
        if (is_enabled(item, use_clock) && (is_in(pos, m_layout.get_label(item)) || is_in(pos, m_layout.get_value(item))))
        {
          activate(item);
        }
      }
    }
  }
  // When the clock is turned off, the selected item may have become disabled
  if (!is_enabled(m_selected, m_game_options.get_chess_clock_options().get_use_clock()))
  {
    m_selected = clock_view_item::use_clock;
  }
  return false;
}

void clock_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_coordinate br{to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)};
  m_layout = clock_view_layout(
    screen_rect(screen_coordinate(0, 0), br),
    get_default_margin_width()
  );
  // R25.3: the Controls Bar is at the same height on all screens
  m_controls_bar.set_screen_rect(screen_rect(screen_coordinate(0, 0), br));
}

void clock_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
}

void clock_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

void clock_view::tick_impl(const delta_t /* dt */)
{
  assert(is_active());
}

std::string get_value_str(const clock_view& v, const clock_view_item item)
{
  const auto& o{v.get_game_options().get_chess_clock_options()};
  switch (item)
  {
    case clock_view_item::use_clock: return o.get_use_clock() ? "Yes" : "No";
    case clock_view_item::time: return to_human_str(o.get_time());
    case clock_view_item::increment: return to_human_str(o.get_increment());
    case clock_view_item::go_back: break;
  }
  return "";
}

#endif // LOGIC_ONLY
