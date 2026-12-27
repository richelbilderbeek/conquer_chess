#include "key_bindings.h"

#include "action_number.h"
#include "user_input_type.h"

#include <SFML/Window/Keyboard.hpp>
#include <cassert>
#include <iostream>
#include <sstream>
#include <vector>

// The keys are named, so their order is clear
key_bindings::key_bindings(
  const sf::Keyboard::Key up, // NOLINT(bugprone-easily-swappable-parameters)
  const sf::Keyboard::Key right,
  const sf::Keyboard::Key down,
  const sf::Keyboard::Key left,
  const sf::Keyboard::Key action_1,
  const sf::Keyboard::Key action_2,
  const sf::Keyboard::Key action_3,
  const sf::Keyboard::Key action_4
) : m_actions{action_1, action_2, action_3, action_4},
  m_down{down},
  m_left{left},
  m_right{right},
  m_up{up}
{

}

std::vector<user_input_type> key_bindings::create_actions(
  const sf::Keyboard::Key key_pressed
) const noexcept
{
  if (key_pressed == get_key_for_move_up())
  {
    return { user_input_type::press_up };
  }
  if (key_pressed == get_key_for_move_right())
  {
    return { user_input_type::press_right };
  }
  if (key_pressed == get_key_for_move_down())
  {
    return { user_input_type::press_down };
  }
  if (key_pressed == get_key_for_move_left())
  {
    return { user_input_type::press_left };
  }
  if (key_pressed == get_key_for_action(action_number(1)))
  {
    return { user_input_type::press_action_1 };
  }
  if (key_pressed == get_key_for_action(action_number(2)))
  {
    return { user_input_type::press_action_2 };
  }
  if (key_pressed == get_key_for_action(action_number(3)))
  {
    return { user_input_type::press_action_3 };
  }
  if (key_pressed == get_key_for_action(action_number(4)))
  {
    return { user_input_type::press_action_4 };
  }
  return {};

}

key_bindings create_left_keyboard_key_bindings() noexcept
{
  return {
    sf::Keyboard::Key::W,
    sf::Keyboard::Key::D,
    sf::Keyboard::Key::S,
    sf::Keyboard::Key::A,
    sf::Keyboard::Key::Q,
    sf::Keyboard::Key::E,
    sf::Keyboard::Key::Z,
    sf::Keyboard::Key::C
  };
}

key_bindings create_right_keyboard_key_bindings() noexcept
{
  return {
    sf::Keyboard::Key::I,
    sf::Keyboard::Key::L,
    sf::Keyboard::Key::K,
    sf::Keyboard::Key::J,
    sf::Keyboard::Key::U,
    sf::Keyboard::Key::O,
    sf::Keyboard::Key::M,
    sf::Keyboard::Key::Period
  };
}

sf::Keyboard::Key key_bindings::get_key_for_action(const action_number& number) const
{
  const int i{number.get_number() - 1};
  assert(i >= 0);
  assert(i < static_cast<int>(m_actions.size()));
  return m_actions[i];
}

void key_bindings::set_key_for_action(const action_number& number, const sf::Keyboard::Key key)
{
  const int i{number.get_number() - 1};
  assert(i >= 0);
  assert(i < static_cast<int>(m_actions.size()));
  m_actions[i] = key;
}

sf::Keyboard::Key get_key_for_action(const key_bindings& k, const action_number& action) noexcept
{
  return k.get_key_for_action(action);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_key_bindings()
{
#ifndef NDEBUG
  // key_bindings::key_bindings
  {
    const key_bindings k{create_left_keyboard_key_bindings()};
    assert(k.get_key_for_action(action_number(1)) != k.get_key_for_action(action_number(2)));
    assert(k.get_key_for_action(action_number(3)) != k.get_key_for_action(action_number(4)));
    assert(k.get_key_for_move_up() != k.get_key_for_move_down());
    assert(k.get_key_for_move_left() != k.get_key_for_move_right());
  }
  // `R22.8`: A key that is not in the bindings results in no actions
  {
    const key_bindings k = create_left_keyboard_key_bindings();
    assert(k.create_actions(sf::Keyboard::Key::X).empty());
  }
  {
    const auto a{create_left_keyboard_key_bindings()};
    const auto b{create_left_keyboard_key_bindings()};
    const auto c{create_right_keyboard_key_bindings()};
    assert(a == b);
    assert(!(a == c));
  }
  // create_actions
  {
    const key_bindings k{create_left_keyboard_key_bindings()};
    assert(!k.create_actions(k.get_key_for_move_up()).empty());
    assert(!k.create_actions(k.get_key_for_move_right()).empty());
    assert(!k.create_actions(k.get_key_for_move_down()).empty());
    assert(!k.create_actions(k.get_key_for_move_left()).empty());
    assert(!k.create_actions(k.get_key_for_action(action_number(1))).empty());
    assert(!k.create_actions(k.get_key_for_action(action_number(2))).empty());
    assert(!k.create_actions(k.get_key_for_action(action_number(3))).empty());
    assert(!k.create_actions(k.get_key_for_action(action_number(4))).empty());
    const key_bindings l{create_right_keyboard_key_bindings()};
    assert(k.create_actions(l.get_key_for_move_up()).empty());
    assert(k.create_actions(l.get_key_for_move_right()).empty());
    assert(k.create_actions(l.get_key_for_move_down()).empty());
    assert(k.create_actions(l.get_key_for_move_left()).empty());
    assert(k.create_actions(l.get_key_for_action(action_number(1))).empty());
    assert(k.create_actions(l.get_key_for_action(action_number(2))).empty());
    assert(k.create_actions(l.get_key_for_action(action_number(3))).empty());
    assert(k.create_actions(l.get_key_for_action(action_number(4))).empty());

  }
  // get_key_for_action
  {
    const key_bindings k{create_left_keyboard_key_bindings()};
    assert(k.get_key_for_action(action_number(1)) == get_key_for_action(k, action_number(1)));
  }
  // 44: operator<<
  {
    const auto keys{create_left_keyboard_key_bindings()};
    std::stringstream s;
    s << keys;
    assert(!s.str().empty());
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

bool operator==(const key_bindings& lhs, const key_bindings& rhs) noexcept
{
  return lhs.get_key_for_action(action_number(1)) == rhs.get_key_for_action(action_number(1))
    && lhs.get_key_for_action(action_number(2)) == rhs.get_key_for_action(action_number(2))
    && lhs.get_key_for_action(action_number(3)) == rhs.get_key_for_action(action_number(3))
    && lhs.get_key_for_action(action_number(4)) == rhs.get_key_for_action(action_number(4))
    && lhs.get_key_for_move_down() == rhs.get_key_for_move_down()
    && lhs.get_key_for_move_left() == rhs.get_key_for_move_left()
    && lhs.get_key_for_move_right() == rhs.get_key_for_move_right()
    && lhs.get_key_for_move_up() == rhs.get_key_for_move_up()
  ;
}

std::ostream& operator<<(std::ostream& os, const key_bindings& keys) noexcept
{
  os
    << "Key for move up: " << static_cast<int>(keys.get_key_for_move_up()) << '\n'
    << "Key for move right: " << static_cast<int>(keys.get_key_for_move_right()) << '\n'
    << "Key for move down: " << static_cast<int>(keys.get_key_for_move_down()) << '\n'
    << "Key for move left: " << static_cast<int>(keys.get_key_for_move_left()) << '\n'
    << "Key for action 1: " << static_cast<int>(keys.get_key_for_action(action_number(1))) << '\n'
    << "Key for action 2: " << static_cast<int>(keys.get_key_for_action(action_number(2))) << '\n'
    << "Key for action 3: " << static_cast<int>(keys.get_key_for_action(action_number(3))) << '\n'
    << "Key for action 4: " << static_cast<int>(keys.get_key_for_action(action_number(4)))
  ;
  return os;
}
