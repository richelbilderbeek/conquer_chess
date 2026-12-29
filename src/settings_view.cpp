#include "settings_view.h"

#ifndef LOGIC_ONLY

#include "artwork_textures.h"
#include "chess_color.h"
#include "controls_bar.h"
#include "delta_t.h"
#include "draw.h"
#include "theme.h"
#include "game_resources.h"
#include "layout.h"
#include "program_state.h"
#include "screen_coordinate.h"
#include "screen_rect.h"
#include "settings.h"
#include "settings_view_layout.h"
#include "sfml_helper.h"

#include <SFML/System/String.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <cassert>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

settings_view::settings_view(sf::String title, std::vector<setting> settings)
  : m_layout(settings.size()),
    m_settings{std::move(settings)},
    m_title{std::move(title)}
{
  assert(!m_settings.empty());
  m_controls_bar.set_draw_player_controls(false);
  m_controls_bar.set_draw_invert(true);
  m_controls_bar.set_draw_left_right_increase_descrease(true);
  m_controls_bar.set_draw_enter(true);
  m_controls_bar.set_escape_button_text("Reject changes and go back");
}

void settings_view::change(const std::size_t i, const bool decrease)
{
  const auto& s{m_settings.at(i)};
  if (s.next_state.has_value())
  {
    set_next_state(s.next_state.value());
    return;
  }
  if (decrease)
  {
    s.decrease(m_game_options);
  }
  else
  {
    s.increase(m_game_options);
  }
}

void settings_view::draw_impl()
{
  draw_texture(artwork_textures::get_all_races(1), m_layout.get_background());
  draw_outline(m_layout.get_menu_panel(), get_primary_color(get_current_theme()));
  // R10.2: the name of the screen at the top-center, on the lighter chess square background
  draw_texture(get_strip_texture(chess_color::white), m_layout.get_title());
  draw_big_text(m_title, m_layout.get_title());
  for (std::size_t i{0}; i != m_settings.size(); ++i)
  {
    const auto& s{m_settings[i]};
    const auto& label{m_layout.get_label(i)};
    const auto& value{m_layout.get_value(i)};
    draw_texture(get_strip_texture(chess_color::black), label);
    draw_normal_text(sf::String(s.label), label);
    draw_texture(get_strip_texture(chess_color::white), value);
    draw_normal_text(sf::String(s.get_value ? s.get_value(m_game_options) : std::string(">")), value);
  }
  draw_outline(m_layout.get_label(m_selected));
  m_controls_bar.draw();
}

void settings_view::process_key_pressed(const sf::Keyboard::Key key)
{
  const std::size_t n{m_settings.size()};
  switch (key)
  {
    case sf::Keyboard::Key::Up: m_selected = (m_selected + n - 1) % n; return;
    case sf::Keyboard::Key::Down: m_selected = (m_selected + 1) % n; return;
    case sf::Keyboard::Key::Left: change(m_selected, true); return;
    case sf::Keyboard::Key::Right:
    case sf::Keyboard::Key::Space: change(m_selected, false); return;
    case sf::Keyboard::Key::Enter:
      m_has_accepted = true;
      set_next_state(program_state::options); // Go back to the Options screen (R14.1)
      return;
    case sf::Keyboard::Key::Escape:
      set_next_state(program_state::options); // Go back to the Options screen (R14.1)
      return;
    default: break;
  }
  // The key of a setting changes it, where shift goes back
  for (std::size_t i{0}; i != n; ++i)
  {
    if (m_settings[i].key == key)
    {
      m_selected = i;
      change(i, is_shift_pressed());
    }
  }
}

bool settings_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    set_next_state(program_state::options);
    return false;
  }
  if (const auto* const key{event.getIf<sf::Event::KeyPressed>()})
  {
    process_key_pressed(key->code);
    return false;
  }
  std::optional<screen_coordinate> pos;
  if (const auto* const moved{event.getIf<sf::Event::MouseMoved>()})
  {
    pos = screen_coordinate(moved->position.x, moved->position.y);
  }
  const auto* const pressed{event.getIf<sf::Event::MouseButtonPressed>()};
  if (pressed != nullptr)
  {
    pos = screen_coordinate(pressed->position.x, pressed->position.y);
  }
  for (std::size_t i{0}; pos.has_value() && i != m_settings.size(); ++i)
  {
    if (is_in(pos.value(), m_layout.get_label(i)) || is_in(pos.value(), m_layout.get_value(i)))
    {
      m_selected = i;
      if (pressed != nullptr)
      {
        change(i, pressed->button == sf::Mouse::Button::Right);
      }
    }
  }
  return false;
}

void settings_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_coordinate br{to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)};
  m_layout = settings_view_layout(
    m_settings.size(),
    screen_rect(screen_coordinate(0, 0), br),
    get_default_margin_width()
  );
  // R25.3: the Controls Bar is at the same height on all screens
  m_controls_bar.set_screen_rect(screen_rect(screen_coordinate(0, 0), br));
}

void settings_view::start_impl()
{
  assert(!is_active());
  m_has_accepted = false;
  set_is_active(true);
}

void settings_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

void settings_view::tick_impl(const delta_t /* dt */)
{
  assert(is_active());
}

#endif // LOGIC_ONLY
