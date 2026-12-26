#include "options_laws_view.h"
#include "chess_color.h"
#include "delta_t.h"
#include "game.h"
#include "layout.h"
#include "options_laws_view_layout.h"
#include "options_video_and_audio_item.h"
#include "program_state.h"
#include "screen_rect.h"
#include "side.h"
#include "starting_position_type.h"
#include <vector>
#include <utility>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#ifndef LOGIC_ONLY

#include "draw.h"
#include "draw_board.h"
#include "game_controller.h"
#include "game_options.h"
#include "game_resources.h"
#include "physical_controller.h"
#include "physical_controller_type.h"
#include "physical_controllers.h"
#include "screen_coordinate.h"
//#include "pieces.h"
#include "sfml_helper.h"
#include "options_laws_view_item.h"
#include "render_window.h"

#include <cassert>

options_laws_view::options_laws_view()
  : m_selected{options_laws_view_item::when_to_make_a_move}
{
  m_controls_bar.set_draw_player_controls(false);
  m_controls_bar.set_draw_invert(true);
  m_controls_bar.set_draw_left_right_increase_descrease(true);
  m_controls_bar.set_draw_enter(true);
  m_controls_bar.set_escape_button_text("Reject changes and go back");

}

void options_laws_view::decrease_selected()
{
  switch (m_selected)
  {
    case options_laws_view_item::when_to_make_a_move: decrease_when_to_make_a_move(m_game_options); break;
    case options_laws_view_item::touch_move: toggle_touch_move(m_game_options); break;
    case options_laws_view_item::sound_effects_volume: decrease_sound_effects_volume(m_game_options); break;
    case options_laws_view_item::starting_position: decrease_starting_position(m_game_options); break;
    case options_laws_view_item::left_controls:
    {
      set_next_state(program_state::left_controls);
    }
    break;
    case options_laws_view_item::right_controls:
    {
      set_next_state(program_state::right_controls);
    }
    break;
  }
  game_resources::get().get_sound_effects().play_hide();
}

void options_laws_view::increase_selected()
{
  switch (m_selected)
  {
    case options_laws_view_item::when_to_make_a_move: increase_when_to_make_a_move(m_game_options); break;
    case options_laws_view_item::touch_move: toggle_touch_move(m_game_options); break;
    case options_laws_view_item::sound_effects_volume: increase_sound_effects_volume(m_game_options); break;
    case options_laws_view_item::starting_position: increase_starting_position(m_game_options); break;
    case options_laws_view_item::left_controls:
    {
      set_next_state(program_state::left_controls);
    }
    break;
    case options_laws_view_item::right_controls:
    {
      set_next_state(program_state::right_controls);
    }
    break;
  }
  game_resources::get().get_sound_effects().play_hide();
}

void draw_panel(
  options_laws_view&  /*unused*/,
  const screen_rect& panel_position,
  const std::string& panel_text,
  const chess_color color
)
{
  draw_texture(
    get_strip_texture(color),
    panel_position
  );
  draw_normal_text(panel_text, panel_position);
}

namespace {

/// Increase the option, or decrease it when shift is pressed
void increase_or_decrease(
  game_options& options,
  void (*increase)(game_options&), // NOLINT(bugprone-easily-swappable-parameters)
  void (*decrease)(game_options&)
)
{
  if (is_shift_pressed())
  {
    decrease(options);
  }
  else
  {
    increase(options);
  }
}

} // namespace

void options_laws_view::press_left()
{
  switch (m_selected)
  {
    case options_laws_view_item::when_to_make_a_move:
    default:
    assert(m_selected == options_laws_view_item::when_to_make_a_move);
    case options_laws_view_item::touch_move:
    case options_laws_view_item::sound_effects_volume:
    case options_laws_view_item::starting_position:
      decrease_selected();
    break;
    case options_laws_view_item::left_controls:
    case options_laws_view_item::right_controls:
      set_selected(get_left_of(m_selected));
    break;
  }
}

void options_laws_view::press_right()
{
  switch (m_selected)
  {
    case options_laws_view_item::when_to_make_a_move:
    default:
    assert(m_selected == options_laws_view_item::when_to_make_a_move);
    case options_laws_view_item::touch_move:
    case options_laws_view_item::sound_effects_volume:
    case options_laws_view_item::starting_position:
      increase_selected();
    break;
    case options_laws_view_item::left_controls:
    case options_laws_view_item::right_controls:
      set_selected(get_right_of(m_selected));
    break;
  }
}

void options_laws_view::process_key_pressed(const sf::Keyboard::Key key_pressed)
{
  if (key_pressed == sf::Keyboard::Key::Escape)
  {
    set_next_state(program_state::options); // Go back to the Options screen (R14.1)
    return;
  }
  if (key_pressed == sf::Keyboard::Key::Enter)
  {
    m_has_accepted = true;
    set_next_state(program_state::options); // Go back to the Options screen (R14.1)
    return;
  }
  if (key_pressed == sf::Keyboard::Key::G)
  {
    increase_or_decrease(m_game_options, increase_game_speed, decrease_game_speed);
    return;
  }
  if (key_pressed == sf::Keyboard::Key::P)
  {
    toggle_touch_move(m_game_options); // R16.3
    return;
  }
  if (key_pressed == sf::Keyboard::Key::Q)
  {
    set_next_state(program_state::options); // Go back to the Options screen (R14.1)
    return;
  }
  if (key_pressed == sf::Keyboard::Key::S)
  {
    increase_or_decrease(m_game_options, increase_sound_effects_volume, decrease_sound_effects_volume);
    return;
  }
  if (key_pressed == sf::Keyboard::Key::T)
  {
    increase_or_decrease(m_game_options, increase_starting_position, decrease_starting_position);
    return;
  }
  if (key_pressed == sf::Keyboard::Key::Num1)
  {
    set_next_state(program_state::left_controls);
    return;
  }
  if (key_pressed == sf::Keyboard::Key::Num2)
  {
    set_next_state(program_state::right_controls);
    return;
  }
  if (key_pressed == sf::Keyboard::Key::Up)
  {
    set_selected(get_above(m_selected));
  }
  else if (key_pressed == sf::Keyboard::Key::Right)
  {
    press_right();
  }
  else if (key_pressed == sf::Keyboard::Key::Down)
  {
    set_selected(get_below(m_selected));
  }
  else if (key_pressed == sf::Keyboard::Key::Left)
  {
    press_left();
  }
  else if (key_pressed == sf::Keyboard::Key::Space)
  {
    increase_selected();
  }
}

void options_laws_view::process_mouse_moved(const screen_coordinate& mouse_screen_pos)
{
  // The first area that contains the mouse is selected
  const std::vector<std::pair<screen_rect, options_laws_view_item>> areas{
    {m_layout.get_when_to_make_a_move_value(), options_laws_view_item::when_to_make_a_move},
    {m_layout.get_controller_type_value(side::lhs), options_laws_view_item::left_controls},
    {m_layout.get_touch_move_value(), options_laws_view_item::touch_move},
    {m_layout.get_controller_type_value(side::rhs), options_laws_view_item::right_controls},
    {m_layout.get_sound_effects_volume_value(), options_laws_view_item::sound_effects_volume},
    {m_layout.get_starting_pos_value(), options_laws_view_item::starting_position}
  };
  for (const auto& [area, area_item]: areas)
  {
    if (is_in(mouse_screen_pos, area))
    {
      set_selected(area_item);
      return;
    }
  }
}

bool options_laws_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    set_next_state(program_state::options); // Go back to the Options screen (R14.1)
    return false;
  }
  if (const auto* const key{event.getIf<sf::Event::KeyPressed>()})
  {
    process_key_pressed(key->code);
  }
  else if (const auto* const moved{event.getIf<sf::Event::MouseMoved>()})
  {
    process_mouse_moved(screen_coordinate(moved->position.x, moved->position.y));
  }
  else if (const auto* const pressed{event.getIf<sf::Event::MouseButtonPressed>()})
  {
    if (pressed->button == sf::Mouse::Button::Left)
    {
      increase_selected();
    }
    else if (pressed->button == sf::Mouse::Button::Right)
    {
      decrease_selected();
    }
  }
  return false;
}


void options_laws_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_rect w(
    screen_coordinate(0, 0),
    to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)
  );
  m_layout = options_laws_view_layout(
    w,
    get_default_margin_width()
  );
  m_controls_bar.set_screen_rect(w);
}

void options_laws_view::set_selected(const options_laws_view_item i)
{
  if (m_selected != i)
  {
    game_resources::get().get_sound_effects().play_hide();
  }
  m_selected = i;
}

void options_laws_view::draw_impl()
{
  draw_background(*this);
  draw_layout_panels(*this);

  draw_top(*this);
  draw_bottom(*this);
  draw_selected_panel(*this);

  const bool show_semitransparent{true};
  draw_squares(
    m_layout.get_chess_board(),
    show_semitransparent
  );
  draw_pieces(*this);

  // Update the controls bar
  m_controls_bar.set_draw_left_right_increase_descrease(
       m_selected == options_laws_view_item::when_to_make_a_move
    || m_selected == options_laws_view_item::touch_move
    || m_selected == options_laws_view_item::sound_effects_volume
    || m_selected == options_laws_view_item::starting_position
  );
  m_controls_bar.set_draw_select(
       m_selected == options_laws_view_item::left_controls
    || m_selected == options_laws_view_item::right_controls
  );
  m_controls_bar.draw();

}

void draw_background(options_laws_view& v)
{
  draw_texture(
    game_resources::get().get_options_video_and_audio_textures().get_texture(options_video_and_audio_item::sound_effects_volume),
    v.get_layout().get_background()
  );
}

void draw_bottom(options_laws_view& v)
{
  draw_bottom_header(v);
  draw_bottom_row(v, side::lhs);
  draw_bottom_row(v, side::rhs);
}

void draw_bottom_header(options_laws_view& v)
{
  const auto& layout{v.get_layout()};
  const auto& screen_rect = layout.get_controls_label();
  draw_controls_label(screen_rect);
}

void draw_bottom_row(options_laws_view& v, const side player_side)
{
  const auto& layout{v.get_layout()};
  const auto sr{layout.get_controller_type_value(player_side)};
  const physical_controller_type t{v.get_physical_controllers().get_controller(player_side).get_type()};
  draw_fancy_physical_controller_label(t, sr);
  const sf::Keyboard::Key k{
    player_side == side::lhs ? sf::Keyboard::Key::Num1 : sf::Keyboard::Key::Num2
  };
  const int x1{sr.get_tl().get_x() + 16};
  const int x2{x1 + 64};
  const int y1{sr.get_tl().get_y() + 16};
  const int y2{y1 + 64};
  const screen_rect r{
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  };
  draw_input_prompt_symbol_on_background(k, r, semi_transparent_grey);
}

void draw_when_to_make_a_move(options_laws_view& v)
{
  const auto& layout = v.get_layout();
  draw_when_to_make_a_move_icon(layout.get_when_to_make_a_move_label());
  draw_when_to_make_a_move_value(layout.get_when_to_make_a_move_value(), v.get_game_options().get_when_to_make_a_move_law());
}


void draw_pieces(options_laws_view& view)
{
  const game_controller c(
    create_game_with_starting_position(get_starting_position(view.get_game_options()))
  );
  const bool indicate_protectedness{false};
  draw_pieces(
    c,
    view.get_layout().get_chess_board(),
    indicate_protectedness
  );
}

void draw_starting_position(options_laws_view& v)
{
  const auto& layout = v.get_layout();
  draw_starting_position_label(layout.get_starting_pos_label());
  draw_starting_position_value(layout.get_starting_pos_value(), get_starting_position(v.get_game_options()));
}

void draw_top(options_laws_view& v)
{
  assert(!to_str(get_starting_position(v.get_game_options())).empty());

  draw_when_to_make_a_move(v);
  draw_touch_move(v);
  draw_sound_effects_volume(v);
  draw_starting_position(v);

  assert(!to_str(get_starting_position(v.get_game_options())).empty());
}


void draw_layout_panels(options_laws_view& v)
{
  for (const auto& screen_rect: get_panels(v.get_layout()))
  {
    sf::RectangleShape rectangle;
    set_rect(rectangle, screen_rect);
    rectangle.setFillColor(semi_transparent_white);
    get_render_window().draw(rectangle);
  }
}

void draw_touch_move(options_laws_view& v)
{
  const auto& layout = v.get_layout();
  // R16.3: the option 'Selecting a piece means touching a piece'
  const screen_rect& label{layout.get_touch_move_label()};
  draw_texture(get_strip_texture(chess_color::black), label);
  draw_normal_texts({sf::String("        Selecting a piece"), sf::String("        means touching a piece")}, label);
  constexpr int key_margin{16};
  constexpr int key_size{64};
  draw_input_prompt_symbol_on_background(
    sf::Keyboard::Key::P,
    screen_rect(
      screen_coordinate(label.get_tl().get_x() + key_margin, label.get_tl().get_y() + key_margin),
      screen_coordinate(label.get_tl().get_x() + key_margin + key_size, label.get_tl().get_y() + key_margin + key_size)
    ),
    semi_transparent_grey
  );
  draw_texture(get_strip_texture(chess_color::white), layout.get_touch_move_value());
  draw_normal_text(v.get_game_options().get_touch_move() ? "Yes" : "No", layout.get_touch_move_value());
}

void draw_selected_panel(options_laws_view& v)
{
  draw_outline(v.get_layout().get_selectable_rect(v.get_selected()));
}

void draw_sound_effects_volume(options_laws_view& v)
{
  const auto& layout = v.get_layout();
  draw_sound_effects_volume_label(layout.get_sound_effects_volume_label());
  draw_sound_effects_volume_value(layout.get_sound_effects_volume_value(), v.get_game_options().get_sound_effects_volume());
}

void options_laws_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
}

void options_laws_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

void options_laws_view::tick_impl(const delta_t /*dt*/)
{
  assert(is_active());
  // Nothing here yet
}


#endif // LOGIC_ONLY
