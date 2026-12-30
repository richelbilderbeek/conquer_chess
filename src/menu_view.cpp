#include "artwork_textures.h"
#include "menu_view.h"
#include "delta_t.h"
#include "layout.h"
#include "menu_view_item.h"
#include "menu_view_layout.h"
#include "program_state.h"
#include "screen_rect.h"
#include <optional>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <random>

#ifndef LOGIC_ONLY

#include "draw.h"
#include "race.h"
#include "theme.h"
#include "game_resources.h"
#include "game_options.h"
#include "render_window.h"
#include "screen_coordinate.h"
#include "sfml_helper.h"


#include <cassert>
#include <cmath>

menu_view::menu_view(
) : m_background_image_index{
      create_seedless_random_background_image_index()
    },
    m_selected{menu_view_item::start}
{
  m_controls_bar.set_draw_player_controls(false);
}

int create_random_background_image_index(
  std::default_random_engine& rng_engine
) {
  std::uniform_int_distribution<int> distribution{
    0,
    4 - 1 // -1 as inclusive
  };
  const auto i{distribution(rng_engine)};
  assert(i >= 0);
  assert(i < 4);
  return i;
}

int create_seedless_random_background_image_index() {
  std::random_device device;
  std::default_random_engine rng_engine(device());
  return create_random_background_image_index(rng_engine);
}


void menu_view::draw_impl()
{
  draw_background_image(*this);

  draw_menu_outline(*this);

  draw_layout_panels(*this);

  draw_title_panel(*this);
  draw_subtitle_panel(*this);
  draw_start_panel(*this);
  draw_replays_button(m_layout.get_replays());
  draw_options_panel(*this);
  draw_about_panel(*this);
  draw_quit_panel(*this);
  m_controls_bar.draw();

  draw_selected_panel(*this);

  draw_theme_icon(*this);

}

void draw_about_panel(menu_view& v)
{
  draw_about_button(v.get_layout().get_about());
}

void draw_background_image(menu_view& v)
{
  const int index{v.get_background_image_index()};
  const int n{index + 1};
  draw_texture(
    artwork_textures::get_all_races(n),
    v.get_layout().get_background_image()
  );
}


void draw_menu_outline(menu_view& v)
{
  draw_outline(v.get_layout().get_menu_panel(), get_primary_color(get_current_theme()));
}

void draw_theme_icon(menu_view& v)
{
  // R42.2: as on the website, the icon shows the theme a click switches to
  const race r{get_race(get_next(get_current_theme()))};
  draw_texture(
    game_resources::get().get_race_logo_textures().get_logo(r),
    v.get_layout().get_theme_icon()
  );
  // R12.9: the icon is clearly visible, with a thick outline as around a selected button
  draw_outline(v.get_layout().get_theme_icon_outline());
}

void draw_options_panel(menu_view& v)
{
  draw_options_button(v.get_layout().get_options());
}

void draw_layout_panels(menu_view& v)
{
  for (const auto& screen_rect: get_panels(v.get_layout()))
  {
    sf::RectangleShape rectangle;
    set_rect(rectangle, screen_rect);
    rectangle.setFillColor(get_panel_color(get_current_theme()));
    get_render_window().draw(rectangle);
  }

}

void draw_quit_panel(menu_view& v)
{
  draw_quit_button(v.get_layout().get_quit());
}

void draw_selected_panel(menu_view& v)
{
  draw_outline(v.get_layout().get_selectable_rect(v.get_selected()));
}

void draw_start_panel(menu_view& v)
{
  draw_start_button(v.get_layout().get_start());
}

void draw_subtitle_panel(menu_view& v)
{
  draw_texture(
    get_subtitle_texture(),
    v.get_layout().get_subtitle()
  );
}

void draw_title_panel(menu_view& v)
{
  draw_texture(
    get_title_texture(),
    v.get_layout().get_title()
  );
}

bool menu_view::activate(const menu_view_item item)
{
  switch (item)
  {
    case menu_view_item::start: set_next_state(program_state::lobby); break;
    case menu_view_item::replays: set_next_state(program_state::replay_overview); break; // R12.7
    case menu_view_item::options: set_next_state(program_state::options); break;
    case menu_view_item::about: set_next_state(program_state::about); break;
    case menu_view_item::quit: return true;
  }
  return false;
}

std::optional<menu_view_item> menu_view::get_item_at(const screen_coordinate& pos) const
{
  for (const auto item: get_all_menu_view_items())
  {
    if (is_in(pos, m_layout.get_selectable_rect(item)))
    {
      return item;
    }
  }
  return {};
}

bool menu_view::process_key_pressed(const sf::Keyboard::Key key_pressed)
{
  switch (key_pressed)
  {
    case sf::Keyboard::Key::Escape:
    case sf::Keyboard::Key::F4:
      return true; // Close the program
    case sf::Keyboard::Key::Up: set_selected(get_up(m_selected)); break;
    case sf::Keyboard::Key::Right: set_selected(get_right(m_selected)); break;
    case sf::Keyboard::Key::Down: set_selected(get_down(m_selected)); break;
    case sf::Keyboard::Key::Left: set_selected(get_left(m_selected)); break;
    case sf::Keyboard::Key::Space:
    case sf::Keyboard::Key::Enter: return activate(m_selected);
    case sf::Keyboard::Key::A: return activate(menu_view_item::about);
    case sf::Keyboard::Key::O: return activate(menu_view_item::options);
    case sf::Keyboard::Key::R: return activate(menu_view_item::replays);
    case sf::Keyboard::Key::S: return activate(menu_view_item::start);
    case sf::Keyboard::Key::Q: return activate(menu_view_item::quit);
    case sf::Keyboard::Key::T: set_next_theme(); break;
    // Developer shortcuts
    case sf::Keyboard::Key::F1:
      // R12.8: a game to playtest quicker
      m_is_playtest = true;
      set_next_state(program_state::game);
      break;
    case sf::Keyboard::Key::F2: set_next_state(program_state::replay); break;
    case sf::Keyboard::Key::F7:
      // Crash on purpose, to test what happens upon a crash
      assert(1 == 2); // NOLINT(cert-dcl03-c,misc-static-assert,hicpp-static-assert)
      break;
    default: break;
  }
  return false;
}

bool menu_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    return true; // Close the program
  }
  if (const auto* const key{event.getIf<sf::Event::KeyPressed>()})
  {
    return process_key_pressed(key->code);
  }
  if (const auto* const moved{event.getIf<sf::Event::MouseMoved>()})
  {
    const auto item{get_item_at(screen_coordinate(moved->position.x, moved->position.y))};
    if (item.has_value())
    {
      set_selected(item.value());
    }
  }
  else if (const auto* const pressed{event.getIf<sf::Event::MouseButtonPressed>()})
  {
    if (pressed->button == sf::Mouse::Button::Left)
    {
      const screen_coordinate pos(pressed->position.x, pressed->position.y);
      if (is_in(pos, m_layout.get_theme_icon()))
      {
        set_next_theme();
        return false;
      }
      const auto item{get_item_at(pos)};
      if (item.has_value())
      {
        return activate(item.value());
      }
    }
  }
  return false;
}

void menu_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_rect w(
    screen_coordinate(0, 0),
    to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)
  );
  m_layout = menu_view_layout(
    w,
    get_default_margin_width()
  );
  m_controls_bar.set_screen_rect(w);
}

void menu_view::set_next_theme() // NOLINT(readability-convert-member-functions-to-static): part of the menu
{
  // R42.2: set the theme by clicking a subtle icon, as on the website
  set_current_theme(get_next(get_current_theme()));
  game_resources::get().get_sound_effects().play_hide();
}

void menu_view::set_selected(const menu_view_item i)
{
  if (m_selected != i)
  {
    game_resources::get().get_sound_effects().play_hide();
  }
  m_selected = i;
}

void menu_view::start_impl()
{
  m_is_playtest = false;
  get_render_window().setTitle("Conquer Chess: Main Menu");
  game_resources::get().get_songs().get_bliss().setVolume(
    static_cast<float>(get_music_volume_as_percentage(m_game_options))
  );
  game_resources::get().get_sound_effects().set_master_volume(
    m_game_options.get_sound_effects_volume()
  );
  game_resources::get().get_songs().get_bliss().play();
  assert(!is_active());
  set_is_active(true);
}

void menu_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

void menu_view::tick_impl(const delta_t /*dt*/)
{
  assert(is_active());
  // Nothing to do yet
}

#endif // LOGIC_ONLY
