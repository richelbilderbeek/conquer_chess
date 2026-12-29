#include "controls_view.h"
#include "chess_color.h"
#include "controls_view_item.h"
#include "controls_view_layout.h"
#include "delta_t.h"
#include "options_controls_item.h"
#include "physical_controller_type.h"
#include "program_state.h"
#include "screen_rect.h"
#include "side.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <string>
#include <utility>
#include <vector>

#ifndef LOGIC_ONLY

#include "screen_coordinate.h"
#include "physical_controllers.h"
#include "draw.h"
#include "theme.h"
#include "render_window.h"
#include "action_number.h"
#include "game_resources.h"
#include "sfml_helper.h"

#include <cassert>
#include <cmath>

namespace {

/// The width and height of a symbol of a control, in pixels
constexpr int symbol_size{64};

} // namespace

controls_view::controls_view()
  : m_selected_side{side::lhs},
    m_selected{{side::lhs, controls_view_item::type}, {side::rhs, controls_view_item::type}}
{
  m_controls_bar.set_draw_player_controls(false);
}
void controls_view::change_selected()
{
  auto& c{m_pc.get_controller(m_selected_side)};
  if (m_selected.at(m_selected_side) == controls_view_item::type)
  {
    c.set_type(get_next(c.get_type()));
    return;
  }
  // R17.3, R17.4: wait for the new key or button,
  // if the item fits the controller type
  if (is_keyboard_item(m_selected.at(m_selected_side)) == (c.get_type() == physical_controller_type::keyboard))
  {
    m_is_waiting_for_input = true;
  }
}

void draw_panel(
  const screen_rect& panel_position,
  const std::string& panel_text,
  const chess_color color,
  const bool is_active
)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, panel_position);
  rectangle.setTexture(
    &get_strip_texture(color)
  );
  if (!is_active)
  {
    rectangle.setFillColor(semi_transparent_grey);
  }
  get_render_window().draw(rectangle);

  draw_normal_text(panel_text, panel_position);
}

void controls_view::tick_impl(const delta_t /*dt*/)
{
  assert(is_active());
}

sf::Keyboard::Key get_key_for_action_1(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s)
    .get_key_bindings().get_key_for_action(action_number(1))
  ;
}

sf::Keyboard::Key get_key_for_action_2(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_key_bindings().get_key_for_action(action_number(2));
}

sf::Keyboard::Key get_key_for_action_3(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_key_bindings().get_key_for_action(action_number(3));
}

sf::Keyboard::Key  get_key_for_action_4(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_key_bindings().get_key_for_action(action_number(4));
}

sf::Mouse::Button get_button_for_do(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_any_mouse_bindings().get_button_for_action(action_number(1));
}

sf::Keyboard::Key get_key_for_move_down(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_key_bindings().get_key_for_move_down();
}

sf::Keyboard::Key get_key_for_move_left(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_key_bindings().get_key_for_move_left();
}
sf::Keyboard::Key get_key_for_move_right(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_key_bindings().get_key_for_move_right();
}
sf::Keyboard::Key get_key_for_move_up(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_key_bindings().get_key_for_move_up();
}

sf::Mouse::Button get_button_for_next(const controls_view& v, const side s)
{
  return v.get_physical_controllers().get_controller(s).get_any_mouse_bindings().get_button_for_action(action_number(2));
}

void controls_view::process_navigation(const side s, const controls_navigation n)
{
  m_selected_side = s;
  switch (n)
  {
    case controls_navigation::up:
      m_selected.at(m_selected_side) = get_previous(m_selected.at(m_selected_side));
      game_resources::get().get_sound_effects().play_hide();
      break;
    case controls_navigation::down:
      m_selected.at(m_selected_side) = get_next(m_selected.at(m_selected_side));
      game_resources::get().get_sound_effects().play_hide();
      break;
    default:
    case controls_navigation::select:
      change_selected();
      break;
  }
}

void controls_view::process_key(const sf::Keyboard::Key key_pressed)
{
  if (m_is_waiting_for_input)
  {
    // R17.3: set the key, unless the user cancels with Escape
    if (key_pressed != sf::Keyboard::Key::Escape)
    {
      set_key(m_pc.get_controller(m_selected_side), m_selected.at(m_selected_side), key_pressed);
    }
    m_is_waiting_for_input = false;
    return;
  }
  if (key_pressed == sf::Keyboard::Key::Escape)
  {
    set_next_state(program_state::options);
  }
  else if (const auto navigation{to_controls_navigation(m_pc, key_pressed)}; navigation.has_value())
  {
    // R17.5: each player navigates his/her own controls with his/her own keys
    process_navigation(navigation.value().first, navigation.value().second);
  }
  else if (key_pressed == sf::Keyboard::Key::Up)
  {
    m_selected.at(m_selected_side) = get_previous(m_selected.at(m_selected_side));
    game_resources::get().get_sound_effects().play_hide();
  }
  else if (key_pressed == sf::Keyboard::Key::Down)
  {
    m_selected.at(m_selected_side) = get_next(m_selected.at(m_selected_side));
    game_resources::get().get_sound_effects().play_hide();
  }
  else if (key_pressed == sf::Keyboard::Key::Left || key_pressed == sf::Keyboard::Key::Right)
  {
    // R17.7: go to the controls of the other player
    m_selected_side = key_pressed == sf::Keyboard::Key::Left ? side::lhs : side::rhs;
    game_resources::get().get_sound_effects().play_hide();
  }
  else if (key_pressed == sf::Keyboard::Key::Space || key_pressed == sf::Keyboard::Key::Enter)
  {
    change_selected();
  }
}

bool controls_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    set_next_state(program_state::main_menu);
    return false;
  }
  if (event.is<sf::Event::KeyPressed>())
  {
    process_key(event.getIf<sf::Event::KeyPressed>()->code);
  }
  else if (event.is<sf::Event::MouseMoved>())
  {
    const auto mouse_screen_pos{
      screen_coordinate(event.getIf<sf::Event::MouseMoved>()->position.x, event.getIf<sf::Event::MouseMoved>()->position.y)
    };
    for (const auto s: get_all_sides())
    {
      const auto& layout{get_layout(s)};
      for (const auto item: get_all_controls_view_items())
      {
        if (is_in(mouse_screen_pos, layout.get_selectable_rect(item)))
        {
          m_selected_side = s;
          m_selected.at(m_selected_side) = item;
        }
      }
    }
  }
  else if (event.is<sf::Event::MouseButtonPressed>())
  {
    if (m_is_waiting_for_input && !is_keyboard_item(m_selected.at(m_selected_side)))
    {
      // R17.4: set the mouse button
      set_button(
        m_pc.get_controller(m_selected_side),
        m_selected.at(m_selected_side),
        event.getIf<sf::Event::MouseButtonPressed>()->button
      );
      m_is_waiting_for_input = false;
    }
    else if (!m_is_waiting_for_input)
    {
      change_selected();
    }
  }
  return false; // Do not close the window :-)
}

void controls_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_rect w(
    screen_coordinate(0, 0),
    to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)
  );
  m_background = w;
  m_layout_lhs = create_controls_view_layout(w, side::lhs);
  m_layout_rhs = create_controls_view_layout(w, side::rhs);
  m_controls_bar.set_screen_rect(w);
}

void controls_view::set_text_style(sf::Text& text)
{
  text.setFont(get_arial_font());
  text.setStyle(sf::Text::Bold);
  constexpr int character_size{32};
  text.setCharacterSize(character_size);
  text.setFillColor(sf::Color::Black);
}
void controls_view::draw_impl()
{
  draw_background(*this);
  for (const auto s: get_all_sides())
  {
    draw_layout_panels(*this, s);
    draw_title_panel(*this, s);
    draw_type_panel(*this, s);
    draw_keyboard_panel(*this, s);
    draw_mouse_panel(*this, s);
  }
  draw_selected_panel(*this);
  draw_overlapping_controls_warning(*this);
  m_controls_bar.draw();
}

void draw_background(controls_view& v)
{
  draw_texture(
    game_resources::get().get_options_controls_textures().get_texture(options_controls_item::left_controls),
    v.get_background()
  );
}

void draw_title_panel(controls_view& v, const side s)
{
  const bool is_active{true};
  draw_panel(v.get_layout(s).get_title(), to_human_str(s), chess_color::white, is_active);
}

const controls_view_layout& controls_view::get_layout(const side s) const noexcept
{
  if (s == side::lhs)
  {
    return m_layout_lhs;
  }
  return m_layout_rhs;
}

void draw_keyboard_panel(controls_view& v, const side s)
{
  const auto& layout = v.get_layout(s);
  const std::vector<std::pair<screen_rect, std::string>> labels =
  {
    std::make_pair(layout.get_up_label(), "Up"),
    std::make_pair(layout.get_right_label(), "Right"),
    std::make_pair(layout.get_down_label(), "Down"),
    std::make_pair(layout.get_left_label(), "Left"),
    std::make_pair(layout.get_action_1_label(), "1"),
    std::make_pair(layout.get_action_2_label(), "2"),
    std::make_pair(layout.get_action_3_label(), "3"),
    std::make_pair(layout.get_action_4_label(), "4")
  };
  const bool is_active{
    v.get_physical_controllers().get_controller(s).get_type() == physical_controller_type::keyboard
  };

  chess_color color{chess_color::black};
  for (const auto& p: labels)
  {
    draw_panel(p.first, p.second, color, is_active);
    color = get_other_color(color);
  }

  const std::vector<std::pair<screen_rect, sf::Keyboard::Key>> values =
  {
    std::make_pair(layout.get_up_value(), get_key_for_move_up(v, s)),
    std::make_pair(layout.get_right_value(), get_key_for_move_right(v, s)),
    std::make_pair(layout.get_down_value(), get_key_for_move_down(v, s)),
    std::make_pair(layout.get_left_value(), get_key_for_move_left(v, s)),
    std::make_pair(layout.get_action_1_value(), get_key_for_action_1(v, s)),
    std::make_pair(layout.get_action_2_value(), get_key_for_action_2(v, s)),
    std::make_pair(layout.get_action_3_value(), get_key_for_action_3(v, s)),
    std::make_pair(layout.get_action_4_value(), get_key_for_action_4(v, s))
  };
  color = get_other_color(color);
  for (const auto& p: values)
  {
    draw_input_prompt_symbol(
      p.second,
      create_centered_rect(get_center(p.first), symbol_size, symbol_size)
    );

    color = get_other_color(color);
  }
}

void draw_mouse_panel(controls_view& v, const side s)
{
  const auto& layout = v.get_layout(s);
  const std::vector<std::pair<screen_rect, std::string>> labels =
  {
    std::make_pair(layout.get_do_label(), "do"),
    std::make_pair(layout.get_next_label(), "next")
  };
  const bool is_active{
    v.get_physical_controllers().get_controller(s).get_type() == physical_controller_type::mouse
  };
  chess_color color{chess_color::black};
  for (const auto& p: labels)
  {
    draw_panel(p.first, p.second, color, is_active);
    color = get_other_color(color);
  }

  const std::vector<std::pair<screen_rect, sf::Mouse::Button>> values =
  {
    std::make_pair(layout.get_do_value(), get_button_for_do(v, s)),
    std::make_pair(layout.get_next_value(), get_button_for_next(v, s)),
  };
  color = get_other_color(color);
  for (const auto& p: values)
  {
    draw_input_prompt_symbol(
      p.second,
      create_centered_rect(get_center(p.first), symbol_size, symbol_size)
    );

    //draw_panel(p.first, p.second, color, is_active);
    color = get_other_color(color);
  }
}

void draw_layout_panels(controls_view& v, const side s)
{
  for (const auto& screen_rect: get_panels(v.get_layout(s)))
  {
    sf::RectangleShape rectangle;
    set_rect(rectangle, screen_rect);
    rectangle.setFillColor(get_panel_color(get_current_theme()));
    get_render_window().draw(rectangle);
  }
}

void draw_overlapping_controls_warning(controls_view& v)
{
  // R17.10: warn when controls overlap
  std::string text{get_overlapping_controls_warning(v.get_physical_controllers())};
  if (text.empty())
  {
    return;
  }
  // Put it over multiple lines, to fit between the players' panels
  for (const std::string& part: { std::string("Warning: "), std::string("both players use ") })
  {
    const auto pos{text.find(part)};
    if (pos != std::string::npos)
    {
      text.replace(pos, part.size(), part.substr(0, part.size() - 1) + "\n");
    }
  }
  const auto& lhs{v.get_layout(side::lhs)};
  const auto& rhs{v.get_layout(side::rhs)};
  const int margin{16};
  const screen_rect r(
    screen_coordinate(lhs.get_do_label().get_tl().get_x(), lhs.get_down_label().get_tl().get_y()),
    screen_coordinate(rhs.get_title().get_tl().get_x() - margin, lhs.get_action_2_label().get_br().get_y())
  );
  draw_panel(r, text, chess_color::white, true);
}

void draw_selected_panel(controls_view& v)
{
  // R17.5: each player has his/her own selected item
  for (const auto s: get_all_sides())
  {
    const auto select_rect{v.get_layout(s).get_selectable_rect(v.get_selected(s))};
    draw_outline(select_rect);
    if (v.is_waiting_for_input() && s == v.get_selected_side())
    {
      // R17.3, R17.4: show that the game waits for the new key or button
      draw_panel(select_rect, "?", chess_color::white, true);
    }
  }
}

void draw_type_panel(controls_view& v, const side s)
{
  const bool is_active{true};
  draw_panel(
    v.get_layout(s).get_controller_type_label(),
    "Controller",
    chess_color::white,
    is_active
  );
  const auto type{
    v.get_physical_controllers().get_controller(s).get_type()
  };
  draw_texture(
    game_resources::get().get_physical_controller_textures().get_symbol(type),
    create_centered_rect(get_center(v.get_layout(s).get_controller_type_value()), symbol_size, symbol_size)
  );
}

void controls_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
}

void controls_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}


#endif // LOGIC_ONLY
