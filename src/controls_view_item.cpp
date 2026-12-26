#include "controls_view_item.h"

#include "action_number.h"
#include "key_bindings.h"
#include "mouse_bindings.h"
#include "physical_controller.h"

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <algorithm>
#include <cassert>

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

#include <iterator>
#include <vector>

std::vector<controls_view_item> get_all_controls_view_items() noexcept
{
  const auto a{magic_enum::enum_values<controls_view_item>()};
  std::vector<controls_view_item> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

controls_view_item get_next(const controls_view_item item) noexcept
{
  const auto v{get_all_controls_view_items()};
  auto there{std::find(std::begin(v), std::end(v), item)};
  assert(there != std::end(v));
  if (there == std::end(v) - 1)
  {
    assert(!v.empty());
    const auto t{v.front()};
    return t;
  }
  return *(++there);
}

controls_view_item get_previous(const controls_view_item item) noexcept
{
  const auto v{get_all_controls_view_items()};
  auto there{std::find(std::begin(v), std::end(v), item)};
  assert(there != std::end(v));
  if (there == std::begin(v))
  {
    assert(!v.empty());
    const auto t{v.back()};
    return t;
  }
  return *(--there);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
bool is_keyboard_item(const controls_view_item item) noexcept
{
  return item != controls_view_item::type
    && item != controls_view_item::do_action
    && item != controls_view_item::next_action
  ;
}

void set_key(physical_controller& c, const controls_view_item item, const sf::Keyboard::Key key)
{
  key_bindings k{c.get_key_bindings()};
  switch (item)
  {
    case controls_view_item::up: k.set_key_for_move_up(key); break;
    case controls_view_item::right: k.set_key_for_move_right(key); break;
    case controls_view_item::down: k.set_key_for_move_down(key); break;
    case controls_view_item::left: k.set_key_for_move_left(key); break;
    case controls_view_item::action_1: k.set_key_for_action(action_number(1), key); break;
    case controls_view_item::action_2: k.set_key_for_action(action_number(2), key); break;
    case controls_view_item::action_3: k.set_key_for_action(action_number(3), key); break;
    default:
    case controls_view_item::action_4:
      assert(item == controls_view_item::action_4);
      k.set_key_for_action(action_number(4), key);
      break;
  }
  c.set_key_bindings(k);
}

void set_button(physical_controller& c, const controls_view_item item, const sf::Mouse::Button button)
{
  mouse_bindings m{c.get_any_mouse_bindings()};
  if (item == controls_view_item::do_action)
  {
    m.set_button_for_action(action_number(1), button);
  }
  else
  {
    assert(item == controls_view_item::next_action);
    m.set_button_for_action(action_number(2), button);
  }
  c.set_mouse_bindings(m);
}

std::optional<std::pair<side, controls_navigation>> to_controls_navigation(
  const physical_controllers& /* pc */,
  const sf::Keyboard::Key /* key */
)
{
  return {};
}

void test_controls_view_item()
{
#ifndef NDEBUG
  // is_keyboard_item
  {
    assert(!is_keyboard_item(controls_view_item::type));
    assert(is_keyboard_item(controls_view_item::up));
    assert(is_keyboard_item(controls_view_item::action_4));
    assert(!is_keyboard_item(controls_view_item::do_action));
    assert(!is_keyboard_item(controls_view_item::next_action));
  }
  // Get next
  {
    for (const auto i: get_all_controls_view_items())
    {
      assert(get_next(i) != i);
    }
  }
  // Get previous
  {
    for (const auto i: get_all_controls_view_items())
    {
      assert(get_previous(i) != i);
      assert(get_previous(i) != get_next(i));
    }
  }
  // Get previous and get_next are symmetrical
  {
    for (const auto i: get_all_controls_view_items())
    {
      assert(get_next(get_previous(i)) == i);
      assert(get_previous(get_next(i)) == i);
    }
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
