#include "physical_controller.h"

#include "action_number.h"
#include "game_view_layout.h"
#include "key_bindings.h"
#include "mouse_bindings.h"
#include "physical_controller_type.h"
#include "screen_coordinate.h"
#include "sfml_helper.h"
#include "side.h"
#include "user_input.h"
#include "user_input_type.h"
#include "user_inputs.h"
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Joystick.hpp>

#include <cassert>
#include <cstddef>
#include <optional>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

physical_controller::physical_controller(
  const physical_controller_type type,
  key_bindings  kbs,
  mouse_bindings  mbs
)
  : m_key_bindings{std::move(kbs)},
    m_mouse_bindings{std::move(mbs)},
    m_type{type}
{

}

physical_controller create_default_keyboard_controller() noexcept
{
  return create_left_keyboard_controller();
}

physical_controller create_default_mouse_controller() noexcept
{
  return physical_controller(
    physical_controller_type::mouse,
    create_right_keyboard_key_bindings(),
    mouse_bindings()
  );
}

sf::Event create_joystick_button_pressed_event(const unsigned int joystick_id, const unsigned int button)
{
  return sf::Event::JoystickButtonPressed{joystick_id, button};
}

sf::Event create_joystick_moved_event(const unsigned int joystick_id, const sf::Joystick::Axis axis, const float position)
{
  return sf::Event::JoystickMoved{joystick_id, axis, position};
}

unsigned int get_joystick_id(const side player_side) noexcept
{
  // R17.13: the left player uses the first game controller, the right player the second
  return player_side == side::lhs ? 0 : 1;
}

std::optional<user_input_type> to_user_input_type_from_joystick_button(const unsigned int button) noexcept
{
  // R17.12: buttons 0 to 3 (A, B, X and Y on many game controllers) do actions 1 to 4
  switch (button)
  {
    case 0: return user_input_type::press_action_1;
    case 1: return user_input_type::press_action_2;
    case 2: return user_input_type::press_action_3;
    case 3: return user_input_type::press_action_4;
    default: return {};
  }
}

sf::Event create_key_pressed_event(const sf::Keyboard::Key k)
{
  sf::Event::KeyPressed key_pressed;
  key_pressed.code = k;
  return {key_pressed};
}

physical_controller create_left_keyboard_controller() noexcept
{
  return physical_controller(
    physical_controller_type::keyboard,
    create_left_keyboard_key_bindings(),
    mouse_bindings()
  );
}

sf::Event create_mouse_button_pressed_event(
  const screen_coordinate& cursor_pos,
  const sf::Mouse::Button mouse_button
)
{
  sf::Event::MouseButtonPressed button_pressed;
  button_pressed.button = mouse_button;
  button_pressed.position = sf::Vector2i(cursor_pos.get_x(), cursor_pos.get_y());
  return {button_pressed};
}

sf::Event create_mouse_moved_event(const screen_coordinate& cursor_pos)
{
  sf::Event::MouseMoved mouse_moved;
  mouse_moved.position = sf::Vector2i(cursor_pos.get_x(), cursor_pos.get_y());
  return {mouse_moved};
}

physical_controller create_right_keyboard_controller() noexcept
{
  return physical_controller(
    physical_controller_type::keyboard,
    create_right_keyboard_key_bindings(),
    mouse_bindings()
  );
}

const key_bindings& physical_controller::get_key_bindings() const
{
  // When accidentally switching to mouse, the (inactive) keyboard keys
  // must be shown
  assert(
       m_type == physical_controller_type::keyboard
    || m_type == physical_controller_type::mouse
  );
  return m_key_bindings;
}


sf::Keyboard::Key get_key_for_action(const physical_controller& c, const action_number& action)
{
  return get_key_for_action(c.get_key_bindings(), action);
}

const mouse_bindings& physical_controller::get_mouse_bindings() const
{
  assert(m_type == physical_controller_type::mouse);
  return m_mouse_bindings;
}

std::string get_text_for_action(
  const physical_controller& c,
  const bool has_selected_units,
  const bool is_promoting_pawn,
  const bool is_king_that_may_castle_kingside,
  const bool is_king_that_may_castle_queenside,
  const action_number& action_key_number
) noexcept
{
  std::string key_str; // Can be QEZC (keyboard) or 1234 (mouse)
  if (c.get_type() == physical_controller_type::keyboard)
  {
    key_str = to_str(c.get_key_bindings().get_key_for_action(action_key_number));
  }
  else
  {
    assert(c.get_type() == physical_controller_type::mouse);
    key_str = std::to_string(action_key_number.get_number());
  }
  if (has_selected_units)
  {
    if (is_promoting_pawn)
    {
      switch (action_key_number.get_number())
      {
        case 1: return key_str + "\nPromote\nto\nqueen";
        case 2: return key_str + "\nPromote\nto\nrook";
        case 3: return key_str + "\nPromote\nto\nbishop";
        case 4:
          default:
          assert(action_key_number.get_number() == 4);
          return key_str + "\nPromote\nto\nknight";
      }
    }
    switch (action_key_number.get_number())
    {
      case 1: return key_str + "\nMove";
      case 2: return key_str + "\nAttack";
      case 3:
      {
        if (is_king_that_may_castle_kingside)
        {
          return key_str + "\nCastle\nkingside";
        }
        return key_str;
      }
      case 4:
        default:
        assert(action_key_number.get_number() == 4);
        {
          if (is_king_that_may_castle_queenside)
          {
            return key_str + "\nCastle\nqueenside";
          }
          return key_str;
        }
    }
  }
  else
  {
    switch (action_key_number.get_number())
    {
      case 1: return key_str + "\nSelect";
      case 2:
      case 3: return key_str;
      case 4:
        default:
        assert(action_key_number.get_number() == 4);
        return key_str;
    }
  }
}

user_inputs physical_controller::process_input(
  const sf::Event& event,
  const side player_side,
  const game_view_layout& layout
) const
{
  if (m_type == physical_controller_type::keyboard)
  {
    if (event.is<sf::Event::KeyPressed>())
    {
      return process_key_press(event, player_side);
    }
    // R17.11: a player that uses a keyboard can also use a game controller
    if (event.is<sf::Event::JoystickButtonPressed>())
    {
      return process_joystick_button_pressed(event, player_side);
    }
    if (event.is<sf::Event::JoystickMoved>())
    {
      return process_joystick_moved(event, player_side);
    }
  }
  else
  {
    assert(m_type == physical_controller_type::mouse);
    if (event.is<sf::Event::MouseMoved>())
    {
      return process_mouse_moved(event, player_side, layout);
    }
    if (event.is<sf::Event::MouseButtonPressed>())
    {
      return process_mouse_pressed(event, player_side);
    }
  }
  // Ignore the rest
  return {};
}

user_inputs physical_controller::process_joystick_button_pressed(
  const sf::Event& event,
  const side player_side
)
{
  const auto* const pressed{event.getIf<sf::Event::JoystickButtonPressed>()};
  assert(pressed);
  // R17.13: each player uses his/her own game controller
  if (pressed->joystickId != get_joystick_id(player_side))
  {
    return {};
  }
  const auto t{to_user_input_type_from_joystick_button(pressed->button)};
  if (!t.has_value())
  {
    return {};
  }
  return user_inputs({ user_input(t.value(), player_side) });
}

user_inputs physical_controller::process_joystick_moved(
  const sf::Event& event,
  const side player_side
) const
{
  const auto* const moved{event.getIf<sf::Event::JoystickMoved>()};
  assert(moved);
  // R17.13: each player uses his/her own game controller
  if (moved->joystickId != get_joystick_id(player_side))
  {
    return {};
  }
  // R17.12: the D-pad or left stick moves the cursor,
  // one square each time it is pushed in a direction
  const bool is_horizontal{moved->axis == sf::Joystick::Axis::X || moved->axis == sf::Joystick::Axis::PovX};
  const bool is_vertical{moved->axis == sf::Joystick::Axis::Y || moved->axis == sf::Joystick::Axis::PovY};
  if (!is_horizontal && !is_vertical)
  {
    return {};
  }
  constexpr float push_threshold{50.0F};
  constexpr float release_threshold{25.0F};
  int& last_direction{m_axis_directions.at(static_cast<std::size_t>(moved->axis))};
  if (std::abs(moved->position) < release_threshold)
  {
    last_direction = 0;
    return {};
  }
  if (std::abs(moved->position) < push_threshold)
  {
    return {};
  }
  const int direction{moved->position > 0.0F ? 1 : -1};
  if (direction == last_direction)
  {
    // Still pushed in the same direction
    return {};
  }
  last_direction = direction;
  // Up is negative, as for SFML's Y axis
  user_input_type t{user_input_type::press_up};
  if (is_horizontal)
  {
    t = direction > 0 ? user_input_type::press_right : user_input_type::press_left;
  }
  else if (direction > 0)
  {
    t = user_input_type::press_down;
  }
  return user_inputs({ user_input(t, player_side) });
}

user_inputs physical_controller::process_key_press(
  const sf::Event& event,
  const side player_side
) const
{
  assert(event.is<sf::Event::KeyPressed>());
  std::vector<user_input> v;
  const auto actions_types{m_key_bindings.create_actions(event.getIf<sf::Event::KeyPressed>()->code)};
  v.reserve(actions_types.size());
for (const auto t: actions_types)
  {
     v.emplace_back(t, player_side);
  }
  return v;
}

user_inputs physical_controller::process_mouse_pressed(
  const sf::Event& event,
  const side player_side
)
{
  assert(event.is<sf::Event::MouseButtonPressed>());
  if (event.getIf<sf::Event::MouseButtonPressed>()->button == sf::Mouse::Button::Left)
  {
    return user_inputs(
      {
        create_press_lmb_action(
          player_side
        )
      }
    );
  }
  assert(event.getIf<sf::Event::MouseButtonPressed>()->button == sf::Mouse::Button::Right);
  return user_inputs(
    {
      create_press_rmb_action(player_side)
    }
  );
}

user_inputs physical_controller::process_mouse_moved(
  const sf::Event& event,
  const side player_side,
  const game_view_layout& layout
)
{
  assert(event.is<sf::Event::MouseMoved>());
  const auto mouse_screen_pos{
    screen_coordinate(event.getIf<sf::Event::MouseMoved>()->position.x, event.getIf<sf::Event::MouseMoved>()->position.y)
  };
  const auto mouse_game_pos{
    convert_to_game_coordinate(
      mouse_screen_pos,
      layout
    )
  };
  return user_inputs(
    { create_mouse_move_action(mouse_game_pos, player_side) }
  );
}


// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_controller()
{
#ifndef NDEBUG
  // controller::get_type
  {
    const physical_controller c{create_default_mouse_controller()};
    assert(c.get_type() == physical_controller_type::mouse);
    const physical_controller d{create_left_keyboard_controller()};
    assert(d.get_type() == physical_controller_type::keyboard);
    const physical_controller e{create_right_keyboard_controller()};
    assert(e.get_type() == physical_controller_type::keyboard);
  }
  // controller::process_input, mouse moved
  {
    const game_view_layout layout;
    const physical_controller c{create_default_mouse_controller()};
    const user_inputs inputs(
      {
        c.process_input(
          create_mouse_moved_event(screen_coordinate()),
          side::lhs,
          layout
        )
      }
    );
    assert(!is_empty(inputs));
  }
  // controller::process_input, LMB mouse pressed
  {
    const game_view_layout layout;
    const physical_controller c{create_default_mouse_controller()};
    const user_inputs inputs(
      {
        c.process_input(
          create_mouse_button_pressed_event(screen_coordinate(), sf::Mouse::Button::Left),
          side::lhs,
          layout
        )
      }
    );
    assert(!is_empty(inputs));
  }
  // controller::process_input, RMB mouse pressed
  {
    const game_view_layout layout;
    const physical_controller c{create_default_mouse_controller()};
    const user_inputs inputs(
      {
        c.process_input(
          create_mouse_button_pressed_event(screen_coordinate(), sf::Mouse::Button::Right),
          side::lhs,
          layout
        )
      }
    );
    assert(!is_empty(inputs));
  }
  // create_default_keyboard_controller
  {
    const auto c{create_default_keyboard_controller()};
    assert(c.get_type() == physical_controller_type::keyboard);
  }
  // create_left_keyboard_controller
  {
    const auto c{create_left_keyboard_controller()};
    assert(c.get_type() == physical_controller_type::keyboard);
  }
  // create_right_keyboard_controller
  {
    const auto c{create_right_keyboard_controller()};
    assert(c.get_type() == physical_controller_type::keyboard);
    const auto d{create_right_keyboard_controller()};
    assert(d.get_type() == physical_controller_type::keyboard);
  }
  // get_key_for_action
  {
    const auto c{create_left_keyboard_controller()};
    assert(get_key_for_action(c, action_number(1)) == sf::Keyboard::Key::Q);
  }
  // get_text_for_action
  {
    assert(get_text_for_action(create_left_keyboard_controller(), false, false, false, false, action_number(1)) == "Q\nSelect");
    assert(get_text_for_action(create_left_keyboard_controller(), false, false, false, false, action_number(2)) == "E");
    assert(get_text_for_action(create_left_keyboard_controller(), false, false, false, false, action_number(3)) == "Z");
    assert(get_text_for_action(create_left_keyboard_controller(), false, false, false, false, action_number(4)) == "C");
    assert(get_text_for_action(create_left_keyboard_controller(), true, false, false, false, action_number(1)) == "Q\nMove");
    assert(get_text_for_action(create_left_keyboard_controller(), true, false, false, false, action_number(2)) == "E\nAttack");
    assert(get_text_for_action(create_left_keyboard_controller(), true, false, false, false, action_number(3)) == "Z");
    assert(get_text_for_action(create_left_keyboard_controller(), true, false, false, false, action_number(4)) == "C");

    assert(get_text_for_action(create_default_mouse_controller(), false, false, false, false, action_number(1)) == "1\nSelect");
    assert(get_text_for_action(create_default_mouse_controller(), false, false, false, false, action_number(2)) == "2");
    assert(get_text_for_action(create_default_mouse_controller(), false, false, false, false, action_number(3)) == "3");
    assert(get_text_for_action(create_default_mouse_controller(), false, false, false, false, action_number(4)) == "4");
    assert(get_text_for_action(create_default_mouse_controller(), true, false, false, false, action_number(1)) == "1\nMove");
    assert(get_text_for_action(create_default_mouse_controller(), true, false, false, false, action_number(2)) == "2\nAttack");
    assert(get_text_for_action(create_default_mouse_controller(), true, false, false, false, action_number(3)) == "3");
    assert(get_text_for_action(create_default_mouse_controller(), true, false, false, false, action_number(4)) == "4");

    // Castling
    assert(get_text_for_action(create_default_mouse_controller(), true, false, true, false, action_number(3)) == "3\nCastle\nkingside");
    assert(get_text_for_action(create_default_mouse_controller(), true, false, false, true, action_number(4)) == "4\nCastle\nqueenside");

    // Promotion
    assert(get_text_for_action(create_default_mouse_controller(), true, true, false, false, action_number(1)) == "1\nPromote\nto\nqueen");
    assert(get_text_for_action(create_default_mouse_controller(), true, true, false, false, action_number(2)) == "2\nPromote\nto\nrook");
    assert(get_text_for_action(create_default_mouse_controller(), true, true, false, false, action_number(3)) == "3\nPromote\nto\nbishop");
    assert(get_text_for_action(create_default_mouse_controller(), true, true, false, false, action_number(4)) == "4\nPromote\nto\nknight");

  }
  // press up works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_move_up()
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  // press right works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_move_right()
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  // press down works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_move_down()
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  // press left works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_move_left()
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  // press action 1 works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_action(action_number(1))
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  // press action 2 works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_action(action_number(2))
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  // press action 3 works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_action(action_number(3))
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  // press action 4 works with a keyboard
  {
    const game_view_layout layout;
    const physical_controller c{create_left_keyboard_controller()};
    const auto event{
      create_key_pressed_event(
        c.get_key_bindings().get_key_for_action(action_number(4))
      )
    };
    const auto actions{c.process_input(event, side::lhs, layout)};
    assert(!is_empty(actions));
  }
  {
    const game_view_layout layout;
    const physical_controller c{create_default_mouse_controller()};
    const sf::Event e{sf::Event::KeyPressed()};
    assert(c.get_type() == physical_controller_type::mouse);
    assert(is_empty(c.process_input(e, side::lhs, layout)));
  }
  // operator==
  {
    const physical_controller a{create_left_keyboard_controller()};
    const physical_controller b{create_left_keyboard_controller()};
    const physical_controller c{create_right_keyboard_controller()};
    const physical_controller d{create_default_mouse_controller()};
    const physical_controller e{create_default_mouse_controller()};
    assert(a == b);
    assert(!(a == c));
    assert(!(a == d));
    assert(d == e);
  }
  // operator<<, keyboard
  {
    const physical_controller c{create_left_keyboard_controller()};
    std::stringstream s;
    s << c;
    assert(!s.str().empty());
  }
  // operator<<, keyboard
  {
    const physical_controller c{create_default_mouse_controller()};
    std::stringstream s;
    s << c;
    assert(!s.str().empty());
  }
#endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

bool operator==(const physical_controller& lhs, const physical_controller& rhs) noexcept
{
  if (lhs.get_type() != rhs.get_type())
  {
    return false;
  }

  if (lhs.get_type() == physical_controller_type::keyboard)
  {
    return lhs.get_key_bindings() == rhs.get_key_bindings();
  }
  
      assert(lhs.get_type() == physical_controller_type::mouse);
    return lhs.get_mouse_bindings() == rhs.get_mouse_bindings();
 
}

bool operator!=(const physical_controller& lhs, const physical_controller& rhs) noexcept
{
  return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& os, const physical_controller& c) noexcept
{
  os << "Type: " << c.get_type() << '\n';

  if (c.get_type() == physical_controller_type::keyboard)
  {
    os << "Key bindings: " << c.get_key_bindings();
  }
  else
  {
    assert(c.get_type() == physical_controller_type::mouse);
    os << "Mouse bindings: " << c.get_mouse_bindings();
  }
  return os;
}
