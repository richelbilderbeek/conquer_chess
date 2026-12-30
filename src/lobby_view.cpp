#include "lobby_view.h"

#include "ai.h"
#include "line_edit.h"
#include "chess_color.h"
#include "delta_t.h"
#include "layout.h"
#include "lobby_view_item.h"
#include "lobby_view_layout.h"
#include "piece_type.h"
#include "program_state.h"
#include "race.h"
#include "screen_rect.h"
#include "side.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>

#ifndef LOGIC_ONLY

#include "render_window.h"
#include "screen_coordinate.h"

#include "draw.h"
#include "fit_text.h"
#include "theme.h"
#include "game_options.h"
#include "game_resources.h"
#include "race_logo_textures.h"
#include "lobby_options.h"
#include "sfml_helper.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <optional>

namespace {

/// The character sizes of the outer and inner text of a fancy text
constexpr int fancy_outer_character_size{64};
constexpr int fancy_inner_character_size{60};

/// The character sizes of the outer and inner text of a player name,
/// smaller, so that a name of a regular length fits in its edit box (R19.17)
constexpr int name_character_size{40};

/// The number of portraits of Themba
constexpr int n_themba_portraits{5};

} // namespace

lobby_view::lobby_view()
  : m_lhs_cursor{get_initial_lobby_view_item()},
    m_lhs_start{false},
    m_rhs_cursor{get_initial_lobby_view_item()},
    m_lobby_options{create_default_lobby_options()},
    m_rhs_start{false}
{
  m_controls_bar.set_draw_up_down(false);
  m_controls_bar.set_draw_select(false);
  // The keys used in process_event_impl
  m_controls_bar.set_player_keys(
    side::lhs, sf::Keyboard::Key::W, sf::Keyboard::Key::S, sf::Keyboard::Key::Q
  );
  m_controls_bar.set_player_keys(
    side::rhs, sf::Keyboard::Key::O, sf::Keyboard::Key::L, sf::Keyboard::Key::I
  );
}

void lobby_view::tick_impl(const delta_t /*dt*/)
{
  assert(is_active());
  if (m_clock)
  {
    if (m_clock.value().getElapsedTime().asSeconds() > static_cast<float>(m_countdown_secs))
    {
      // Store to the lobby options, as these settings are accepted
      m_has_accepted = true;

      // Move on
      set_next_state(program_state::game);
    }
  }
}

lobby_view_item lobby_view::get_selected(const side player_side) const noexcept
{
  if (player_side == side::lhs)
  {
    return m_lhs_cursor;
  }
  assert(player_side == side::rhs);
  return m_rhs_cursor;
}

void lobby_view::reset_ready()
{
  // R19.14: a change makes the players not ready.
  // R19.25: when the name of a player is set to 'AI', that player is ready
  m_lhs_start = is_ready_after_change(m_lobby_options, side::lhs);
  m_rhs_start = is_ready_after_change(m_lobby_options, side::rhs);
}

bool lobby_view::get_start(const side player_side) const noexcept
{
  if (player_side == side::lhs)
  {
    return m_lhs_start;
  }
  assert(player_side == side::rhs);
  return m_rhs_start;
}

void lobby_view::select(const side player_side)
{
  const lobby_view_item cursor{player_side == side::lhs ? m_lhs_cursor : m_rhs_cursor};
  switch (cursor)
  {
    case lobby_view_item::name:
      // R19.4: start or stop typing the name
      m_editing_name = m_editing_name.has_value() ? std::optional<side>() : std::optional<side>(player_side);
      if (m_editing_name.has_value())
      {
        // Start with an empty name, and ignore the character of the key that started the typing
        m_lobby_options.set_name("", player_side);
        m_ignore_next_text = true;
      }
      break;
    case lobby_view_item::color:
      m_lobby_options.set_color(
        get_next(m_lobby_options.get_color(player_side)),
        player_side
      );
      reset_ready();
      break;
    case lobby_view_item::race:
      m_lobby_options.set_race(
        get_next(m_lobby_options.get_race(player_side)),
        player_side
      );
      reset_ready();
      break;
    case lobby_view_item::start:
      if (player_side == side::lhs)
      {
        m_lhs_start = !m_lhs_start;
      }
      else
      {
        m_rhs_start = !m_rhs_start;
      }
      break;
  }
  game_resources::get().get_sound_effects().play_hide();
}

void lobby_view::process_name_event(const sf::Event& event)
{
  assert(m_editing_name.has_value());
  const side s{m_editing_name.value()};
  if (const auto* const key{event.getIf<sf::Event::KeyPressed>()};
    key != nullptr && (key->code == sf::Keyboard::Key::Enter || key->code == sf::Keyboard::Key::Escape)
  )
  {
    m_editing_name.reset();
    // An empty name is not a name
    if (m_lobby_options.get_name(s).empty())
    {
      m_lobby_options.set_name(to_human_str(s), s);
    }
    // R19.14 and R19.25: a change makes the players not ready, except an AI
    reset_ready();
    return;
  }
  if (const auto* const text{event.getIf<sf::Event::TextEntered>()}; text != nullptr)
  {
    if (m_ignore_next_text)
    {
      m_ignore_next_text = false;
      return;
    }
    m_lobby_options.set_name(edit_name(m_lobby_options.get_name(s), text->unicode), s);
  }
}

bool lobby_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    set_next_state(program_state::main_menu);
    return false;
  }
  // R19.4: while a player types his/her name, the keys are letters
  if (m_editing_name.has_value())
  {
    process_name_event(event);
    return false;
  }
  if (event.is<sf::Event::KeyPressed>())
  {
    const sf::Keyboard::Key key_pressed = event.getIf<sf::Event::KeyPressed>()->code;
    if (key_pressed == sf::Keyboard::Key::Escape)
    {
      set_next_state(program_state::main_menu);
      return false;
    }
    if (key_pressed == sf::Keyboard::Key::Q)
    {
      select(side::lhs);
    }
    else if (key_pressed == sf::Keyboard::Key::W)
    {
      m_lhs_cursor = get_previous(m_lhs_cursor);
      game_resources::get().get_sound_effects().play_hide();
    }
    else if (key_pressed == sf::Keyboard::Key::S)
    {
      m_lhs_cursor = get_next(m_lhs_cursor);
      game_resources::get().get_sound_effects().play_hide();
    }
    else if (key_pressed == sf::Keyboard::Key::T)
    {
      m_dog_mode = !m_dog_mode;
      if (m_dog_mode)
      {
        game_resources::get().get_sound_effects().play_bark(1);
      }
      else
      {
        game_resources::get().get_sound_effects().play_bark(2);
      }
    }
    else if (key_pressed == sf::Keyboard::Key::O)
    {
      m_rhs_cursor = get_previous(m_rhs_cursor);
      game_resources::get().get_sound_effects().play_hide();
    }
    else if (key_pressed == sf::Keyboard::Key::L)
    {
      m_rhs_cursor = get_next(m_rhs_cursor);
      game_resources::get().get_sound_effects().play_hide();
    }
    else if (key_pressed == sf::Keyboard::Key::I)
    {
      select(side::rhs);
    }
  }
  if (m_lhs_start && m_rhs_start && !m_clock.has_value())
  {
    m_clock = sf::Clock();
    game_resources::get().get_sound_effects().play_countdown();
  }
  else if (!(m_lhs_start && m_rhs_start) && m_clock.has_value())
  {
    m_clock = {};
  }

  return false; // Do not close the lobby :-)
}

void lobby_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_rect window_rect(
    screen_coordinate(0, 0),
    to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)
  );
  m_layout = lobby_view_layout(
    window_rect,
    get_default_margin_width()
  );
  m_controls_bar.set_screen_rect(window_rect);
}

void draw_instructions(lobby_view& v, const side player_side)
{
  // R19.3: describe what the players need to do
  const auto& r{v.get_layout().get_instructions(player_side)};
  draw_texture(get_strip_texture(chess_color::white), r);
  draw_normal_texts(
    {
      sf::String("1. Pick a color"),
      sf::String("2. Pick a race"),
      sf::String("3. Press 'Ready'"),
      sf::String(""),
      sf::String("The game starts when"),
      sf::String("both players are ready")
    },
    r
  );
}

void lobby_view::draw_impl()
{
  draw_background(*this);
  draw_layout_panels(*this);
  draw_lobby_title(*this);
  draw_name_panel(*this, side::lhs);
  draw_name_panel(*this, side::rhs);
  draw_color_panel(*this, side::lhs);
  draw_king_portrait(*this, side::lhs);
  draw_race_panel(*this, side::lhs);
  draw_ready_panel(*this, side::lhs);
  draw_color_panel(*this, side::rhs);
  draw_king_portrait(*this, side::rhs);
  draw_race_panel(*this, side::rhs);
  draw_ready_panel(*this, side::rhs);
  draw_selected_panel(*this, side::lhs);
  draw_selected_panel(*this, side::rhs);
  draw_instructions(*this, side::lhs);
  draw_instructions(*this, side::rhs);

  m_controls_bar.draw();

  if (m_clock)
  {
    const int n_left{
      m_countdown_secs
      - static_cast<int>(
        m_clock.value().getElapsedTime().asSeconds()
      )
    };
    draw_countdown(*this, n_left);
  }

}

void draw_name_panel(lobby_view& v, const side player_side)
{
  // R19.4: the name of the player, with a cursor while typing it
  const auto& r{v.get_layout().get_name(player_side)};
  const bool is_editing{v.get_editing_name() == player_side};
  const std::string& player_name{v.get_lobby_options().get_name(player_side)};
  const std::string text{get_line_edit_text(player_name, is_editing)};
  const sf::String name{sf::String::fromUtf8(text.begin(), text.end())};

  // R19.22: it looks like a standard line edit, with a thin, light border.
  // R19.23: with a plain black background
  sf::RectangleShape box;
  set_rect(box, r);
  box.setFillColor(get_line_edit_background_color());
  box.setOutlineColor(get_line_edit_border_color());
  box.setOutlineThickness(-static_cast<float>(get_line_edit_border_thickness()));
  get_render_window().draw(box);

  // R19.21: a simple font, to optimize readability
  const auto get_name_width{
    [](const sf::String& s)
    {
      const sf::Text t(get_arial_font(), s, name_character_size);
      return t.getLocalBounds().size.x;
    }
  };
  // R19.17: the name always fits within the edit box, as in a regular edit box:
  // while editing, the end with the cursor is shown, else the start
  constexpr float half{0.5F};
  const float padding{static_cast<float>(get_height(r)) * 0.2F};
  const float max_width{static_cast<float>(get_width(r)) - (padding + padding)};
  const sf::String shown{
    is_editing ? fit_text_end(name, get_name_width, max_width) : fit_text_start(name, get_name_width, max_width)
  };
  sf::Text t(get_arial_font(), shown, name_character_size);
  t.setFillColor(get_line_edit_text_color());
  // Left-aligned and vertically centered, as in a standard line edit
  const auto bounds{t.getLocalBounds()};
  t.setPosition(
    sf::Vector2f(
      static_cast<float>(r.get_tl().get_x()) + padding - bounds.position.x,
      static_cast<float>(r.get_tl().get_y()) + ((static_cast<float>(get_height(r)) - bounds.size.y) * half) - bounds.position.y
    )
  );
  get_render_window().draw(t);
}

void draw_color_panel(lobby_view& v, const side player_side)
{
  const auto screen_rect{v.get_layout().get_color(player_side)};
  sf::RectangleShape rectangle;
  set_rect(rectangle, screen_rect);
  rectangle.setTexture(
    &game_resources::get().get_lobby_menu_textures().get_color(
      v.get_lobby_options().get_color(player_side)
    )
  );
  get_render_window().draw(rectangle);

  draw_fancy_text(to_human_str(v.get_lobby_options().get_color(player_side)), screen_rect, fancy_outer_character_size, fancy_inner_character_size);
}

void draw_countdown(lobby_view& v, const int n_left_secs)
{
  const screen_rect window_rect{
    v.get_layout().get_background()
  };
  draw_huge_fancy_text(std::to_string(n_left_secs), window_rect);
}

void draw_race_panel(lobby_view& v, const side player_side)
{
  // R19.16: the logo of the race, with its name in big letters in the lower third
  const auto screen_rect{v.get_layout().get_race(player_side)};
  const race player_race{v.get_lobby_options().get_race(player_side)};
  sf::RectangleShape background;
  set_rect(background, screen_rect);
  background.setFillColor(sf::Color::Black);
  get_render_window().draw(background);

  // The logo is square, in the middle of the panel
  const int width{screen_rect.get_br().get_x() - screen_rect.get_tl().get_x()};
  const int height{screen_rect.get_br().get_y() - screen_rect.get_tl().get_y()};
  const int size{std::min(width, height)};
  const int left{screen_rect.get_tl().get_x() + ((width - size) / 2)};
  const int top{screen_rect.get_tl().get_y() + ((height - size) / 2)};
  draw_texture(
    game_resources::get().get_race_logo_textures().get_logo(player_race),
    ::screen_rect(screen_coordinate(left, top), screen_coordinate(left + size, top + size))
  );

  // As big as fits in the lower third
  const auto text_rect{get_lower_third(screen_rect)};
  const int outer_size{text_rect.get_br().get_y() - text_rect.get_tl().get_y()};
  const int inner_size{outer_size - 4};
  draw_fancy_text(to_human_str(player_race), text_rect, outer_size, inner_size);
}

void draw_background(lobby_view& v)
{
  const auto screen_rect{v.get_layout().get_background()};
  draw_texture(
    game_resources::get().get_map_textures().get_map(race::classic),
    //game_resources::get().get_textures().get_all_races_1(),
    screen_rect
  );
}

void draw_king_portrait(lobby_view& v, const side player_side)
{
  const auto player_color{v.get_lobby_options().get_color(player_side)};
  const auto player_race{v.get_lobby_options().get_race(player_side)};
  if (!v.get_dog_mode())
  {
    draw_texture(
      game_resources::get().get_piece_portrait_textures().get_portrait(
        player_race,
        player_color,
        piece_type::king
      ),
      v.get_layout().get_king_portrait(player_side)
    );
  }
  else
  {
    int index{
      (1 + static_cast<int>(player_color) + (1 + static_cast<int>(player_race)))
    };
    if (index > n_themba_portraits)
    {
      index -= n_themba_portraits;
    }
    draw_texture(
      game_resources::get().get_themba_textures().get_texture(index),
      v.get_layout().get_king_portrait(player_side)
    );
  }
  sf::Color outline_color;
  switch (player_side)
  {
    case side::lhs: outline_color = sf::Color::Red; break;
    case side::rhs: outline_color = sf::Color::Blue; break;
  }
  draw_outline(
    v.get_layout().get_king_portrait(player_side),
    outline_color
  );
}

void draw_layout_panels(lobby_view& v)
{
  for (const auto& screen_rect: get_panels(v.get_layout()))
  {
    sf::RectangleShape rectangle;
    set_rect(rectangle, screen_rect);
    rectangle.setFillColor(get_panel_color(get_current_theme()));
    get_render_window().draw(rectangle);
  }
}

void draw_selected_panel(lobby_view& v, const side player_side)
{
  const auto select_rect{
    get_cursor_rect(
      v.get_layout(),
      v.get_selected(player_side),
      player_side
    )
  };
  sf::Color c;
  switch (player_side)
  {
    case side::lhs: c = sf::Color::Red; break;
    case side::rhs: c = sf::Color::Blue; break;
  }
  draw_outline(select_rect, c);
}

void draw_ready_panel(lobby_view& v, const side player_side)
{
  const auto screen_rect{v.get_layout().get_ready(player_side)};
  draw_texture(
    game_resources::get().get_lobby_menu_textures().get_ready(v.get_start(player_side)),
    screen_rect
  );

  // Text
  const auto text_rect{
    get_lower_half(screen_rect)
  };
  const bool is_ready{v.get_start(player_side)};
  const std::string s{is_ready ? "Ready" : "Not ready"};
  draw_fancy_text(s, text_rect, fancy_outer_character_size, fancy_inner_character_size);
}

void draw_lobby_title(lobby_view& v)
{
  // R10.2: the name of the screen at the top-center.
  // R19.24: on a cool background that fits the style of the game, not a light chess square:
  // a dark panel, as the line edits below it, with a thick outline in the accent color of the theme
  const auto screen_rect{v.get_layout().get_title()};
  sf::RectangleShape rectangle;
  set_rect(rectangle, screen_rect);
  rectangle.setFillColor(get_panel_color(theme::spawn));
  get_render_window().draw(rectangle);
  draw_outline(screen_rect);
  constexpr int title_character_size{48};
  draw_text(sf::String("Lobby"), screen_rect, title_character_size, sf::Color::White);

}

void lobby_view::start_impl()
{
  game_resources::get().get_songs().get_soothing().setVolume(
    static_cast<float>(get_music_volume_as_percentage(m_game_options))
  );
  game_resources::get().get_sound_effects().set_master_volume(
    m_game_options.get_sound_effects_volume()
  );
  game_resources::get().get_songs().get_soothing().play();
  if (m_clock.has_value())
  {
    m_clock.value().restart();
  }
  m_clock = {};
  // R19.19: start at the 'Ready' button.
  // R19.20: the colors, races and names (in m_lobby_options) are kept
  // during a game session, allowing for a quick rematch
  m_lhs_cursor = get_initial_lobby_view_item();
  m_rhs_cursor = get_initial_lobby_view_item();
  // R19.25: an AI is ready
  reset_ready();
  m_has_accepted = false;
  assert(!is_active());
  set_is_active(true);
}

void lobby_view::stop_impl()
{
  assert(is_active());
  game_resources::get().get_songs().get_soothing().stop();
  if (m_clock.has_value())
  {
    m_clock.value().restart();
  }
  m_clock = {};
  m_lhs_start = false;
  m_rhs_start = false;
  clear_next_state();
  set_is_active(false);
}

#endif // LOGIC_ONLY
