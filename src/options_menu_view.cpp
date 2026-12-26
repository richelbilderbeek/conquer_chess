#include "artwork_textures.h"
#include "options_menu_view.h"
#include <optional>
#include <SFML/Window/Event.hpp>
#include "controls_bar.h"
#include "delta_t.h"

#ifndef LOGIC_ONLY

#include "chess_color.h"
#include "draw.h"
#include "game_resources.h"
#include "layout.h"
#include "menu_view_options_item.h"
#include "program_state.h"
#include "screen_coordinate.h"
#include "screen_rect.h"
#include "sfml_helper.h"

#include <SFML/System/String.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <cassert>

namespace
{
/// The size of the key symbol on a button
constexpr int key_size{64};

/// The distance of the key symbol to the edges of a button
constexpr int key_margin{16};

/// Draw the button of an item
void draw_button(const menu_view_options_item item, const screen_rect& sr)
{
  draw_texture(get_strip_texture(chess_color::black), sr);
  draw_big_text(sf::String(to_human_str(item)), sr);
  const screen_rect key_rect{
    screen_coordinate(sr.get_tl().get_x() + key_margin, sr.get_tl().get_y() + key_margin),
    screen_coordinate(sr.get_tl().get_x() + key_margin + key_size, sr.get_tl().get_y() + key_margin + key_size)
  };
  draw_input_prompt_symbol_on_background(get_key(item), key_rect, semi_transparent_grey);
}
} // namespace

options_menu_view::options_menu_view()
{
  m_controls_bar.set_draw_player_controls(false);
}

void options_menu_view::activate(const menu_view_options_item item)
{
  switch (item)
  {
    case menu_view_options_item::clock: set_next_state(program_state::option_clock); break; // R15.6
    case menu_view_options_item::laws: set_next_state(program_state::option_laws); break;
    case menu_view_options_item::controls: set_next_state(program_state::option_controls); break;
    case menu_view_options_item::audio_and_video: set_next_state(program_state::option_video_and_audio); break;
    case menu_view_options_item::go_back: set_next_state(program_state::main_menu); break;
  }
}

void options_menu_view::draw_impl()
{
  draw_texture(
    artwork_textures::get_all_races(1),
    m_layout.get_background()
  );
  draw_outline(m_layout.get_menu_panel());
  draw_texture(get_strip_texture(chess_color::white), m_layout.get_title());
  draw_big_text(sf::String("Options"), m_layout.get_title());
  for (const auto item: get_all_menu_view_options_items())
  {
    draw_button(item, m_layout.get_button(item));
  }
  draw_outline(m_layout.get_button(m_selected));
  m_controls_bar.draw();
}

std::optional<menu_view_options_item> options_menu_view::get_item_at(const screen_coordinate& pos) const
{
  for (const auto item: get_all_menu_view_options_items())
  {
    if (is_in(pos, m_layout.get_button(item)))
    {
      return item;
    }
  }
  return {};
}

void options_menu_view::process_key_pressed(const sf::Keyboard::Key key)
{
  switch (key)
  {
    case sf::Keyboard::Key::Up: m_selected = get_previous(m_selected); break;
    case sf::Keyboard::Key::Down: m_selected = get_next(m_selected); break;
    case sf::Keyboard::Key::Space:
    case sf::Keyboard::Key::Enter: activate(m_selected); break;
    default:
      for (const auto item: get_all_menu_view_options_items())
      {
        if (key == get_key(item))
        {
          activate(item);
        }
      }
      break;
  }
}

bool options_menu_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    return true; // Close the program
  }
  if (const auto *const key{event.getIf<sf::Event::KeyPressed>()})
  {
    process_key_pressed(key->code);
  }
  else if (const auto *const moved{event.getIf<sf::Event::MouseMoved>()})
  {
    const auto item{get_item_at(screen_coordinate(moved->position.x, moved->position.y))};
    if (item.has_value())
    {
      m_selected = item.value();
    }
  }
  else if (const auto *const pressed{event.getIf<sf::Event::MouseButtonPressed>()})
  {
    const auto item{get_item_at(screen_coordinate(pressed->position.x, pressed->position.y))};
    if (pressed->button == sf::Mouse::Button::Left && item.has_value())
    {
      activate(item.value());
    }
  }
  return false;
}

void options_menu_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_coordinate br{to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)};
  m_layout = options_menu_view_layout(
    screen_rect(screen_coordinate(0, 0), br),
    get_default_margin_width()
  );
  // R25.3: the Controls Bar is at the same height on all screens
  m_controls_bar.set_screen_rect(screen_rect(screen_coordinate(0, 0), br));
}

void options_menu_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
}

void options_menu_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

void options_menu_view::tick_impl(const delta_t /* dt */)
{
  assert(is_active());
}

sf::Keyboard::Key get_key(const menu_view_options_item item) noexcept
{
  switch (item)
  {
    case menu_view_options_item::clock: return sf::Keyboard::Key::T;
    case menu_view_options_item::laws: return sf::Keyboard::Key::L;
    case menu_view_options_item::controls: return sf::Keyboard::Key::C;
    case menu_view_options_item::audio_and_video: return sf::Keyboard::Key::V;
    default:
    case menu_view_options_item::go_back:
      assert(item == menu_view_options_item::go_back);
      return sf::Keyboard::Key::Escape;
  }
}

#endif // LOGIC_ONLY
