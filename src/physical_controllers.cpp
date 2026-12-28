#include "physical_controllers.h"
#include "physical_controller.h"
#include "physical_controller_type.h"
#include "side.h"
#include "sfml_helper.h"
#include "action_number.h"
#include "key_bindings.h"

#include <SFML/Window/Keyboard.hpp>

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <string>
#include <vector>

physical_controllers::physical_controllers(
  const std::vector<physical_controller>& controllers
)
{
  assert(controllers.size() == 2);
  m_physical_controllers[side::lhs] = controllers[0];
  m_physical_controllers[side::rhs] = controllers[1];
}

int count_keyboard_controllers(const physical_controllers& controllers) noexcept
{
  const auto& cs{controllers.get_controllers()};
  return static_cast<int>(std::count_if(
    std::begin(cs),
    std::end(cs),
    [](const auto& p)
    {
      return p.second.get_type() == physical_controller_type::keyboard;
    }
  ));
}

int count_mouse_controllers(const physical_controllers& controllers) noexcept
{
  const auto& cs{controllers.get_controllers()};
  return static_cast<int>(std::count_if(
    std::begin(cs),
    std::end(cs),
    [](const auto& p)
    {
      return p.second.get_type() == physical_controller_type::mouse;
    }
  ));
}

namespace {

/// The keys used by a keyboard controller, in the order of the 'Controls' screen
std::vector<sf::Keyboard::Key> get_keys(const physical_controller& c)
{
  const key_bindings& b{c.get_key_bindings()};
  return {
    b.get_key_for_move_up(),
    b.get_key_for_move_right(),
    b.get_key_for_move_down(),
    b.get_key_for_move_left(),
    b.get_key_for_action(action_number(1)),
    b.get_key_for_action(action_number(2)),
    b.get_key_for_action(action_number(3)),
    b.get_key_for_action(action_number(4))
  };
}

/// Join texts as 'a, b and c'
std::string join_with_and(const std::vector<std::string>& texts)
{
  assert(!texts.empty());
  std::string s{texts.front()};
  for (std::size_t i{1}; i != texts.size(); ++i)
  {
    s += (i + 1 == texts.size() ? " and " : ", ") + texts[i];
  }
  return s;
}

} // namespace

std::string get_overlapping_controls_warning(const physical_controllers& controllers)
{
  // R17.9: overlapping controls are allowed, R17.10: but give a warning
  const physical_controller& lhs{controllers.get_controller(side::lhs)};
  const physical_controller& rhs{controllers.get_controller(side::rhs)};
  if (lhs.get_type() != rhs.get_type())
  {
    return "";
  }
  if (lhs.get_type() == physical_controller_type::mouse)
  {
    return "Warning: both players use the mouse";
  }
  const auto rhs_keys{get_keys(rhs)};
  std::vector<std::string> shared;
  for (const auto key: get_keys(lhs))
  {
    if (std::find(std::begin(rhs_keys), std::end(rhs_keys), key) != std::end(rhs_keys))
    {
      shared.push_back(to_one_char_str(key));
    }
  }
  if (shared.empty())
  {
    return "";
  }
  return "Warning: both players use " + join_with_and(shared);
}

int count_n_controllers(const physical_controllers& controllers) noexcept
{
  return static_cast<int>(controllers.get_controllers().size());
}

physical_controllers create_keyboard_mouse_controllers() noexcept
{
  return physical_controllers(
    { create_left_keyboard_controller(), create_default_mouse_controller() }
  );
}

physical_controllers create_mouse_keyboard_controllers() noexcept
{
  return physical_controllers(
    { create_default_mouse_controller(), create_right_keyboard_controller() }
  );
}

physical_controllers create_two_keyboard_controllers() noexcept
{
  return physical_controllers(
    { create_left_keyboard_controller(), create_right_keyboard_controller() }
  );
}

const physical_controller& physical_controllers::get_controller(const side player_side) const noexcept
{
  return m_physical_controllers.at(player_side);
}

physical_controller& physical_controllers::get_controller(const side player_side) noexcept
{
  return m_physical_controllers.at(player_side);
}

bool has_keyboard_controller(const physical_controllers& controllers) noexcept
{
  return count_keyboard_controllers(controllers) != 0;
}

bool has_mouse_controller(const physical_controllers& controllers) noexcept
{
  return count_mouse_controllers(controllers) != 0;
}

void physical_controllers::set(const side player_side, const physical_controller& controller)
{
  m_physical_controllers[player_side] = controller;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_physical_controllers()
{
#ifndef NDEBUG
  // count_keyboard_controllers
  {
    const physical_controllers pc_km{create_keyboard_mouse_controllers()};
    assert(count_keyboard_controllers(pc_km) == 1);
    const physical_controllers pc_kk{create_two_keyboard_controllers()};
    assert(count_keyboard_controllers(pc_kk) == 2);
  }
  // count_mouse_controllers
  {
    const physical_controllers pc_km{create_keyboard_mouse_controllers()};
    assert(count_mouse_controllers(pc_km) == 1);
    const physical_controllers pc_mk{create_mouse_keyboard_controllers()};
    assert(count_mouse_controllers(pc_mk) == 1);
    const physical_controllers pc_kk{create_two_keyboard_controllers()};
    assert(count_mouse_controllers(pc_kk) == 0);
  }
  // get_controller, const
  {
    const physical_controllers pc{create_keyboard_mouse_controllers()};
    const auto& lhs{pc.get_controller(side::lhs)};
    const auto& rhs{pc.get_controller(side::rhs)};
    assert(lhs != rhs);
  }
  // get_controller, non-const
  {
    physical_controllers pc{create_two_keyboard_controllers()};
    assert(count_mouse_controllers(pc) == 0);
    pc.get_controller(side::lhs).set_type(physical_controller_type::mouse);
    assert(count_mouse_controllers(pc) == 1);
  }
  // get_two_keyboard_controllers
  {
    const physical_controllers pc{create_two_keyboard_controllers()};
    assert(count_n_controllers(pc) == 2);
  }
  // has_keyboard_controllers
  {
    const physical_controllers pc_km{create_keyboard_mouse_controllers()};
    assert(has_keyboard_controller(pc_km));
    const physical_controllers pc_mk{create_mouse_keyboard_controllers()};
    assert(has_keyboard_controller(pc_mk) == 1);
    const physical_controllers pc_kk{create_two_keyboard_controllers()};
    assert(has_keyboard_controller(pc_kk));
  }
  // has_mouse_controller
  {
    const physical_controllers pc_km{create_keyboard_mouse_controllers()};
    assert(has_mouse_controller(pc_km));
    const physical_controllers pc_mk{create_mouse_keyboard_controllers()};
    assert(has_mouse_controller(pc_mk) == 1);
    const physical_controllers pc_kk{create_two_keyboard_controllers()};
    assert(!has_mouse_controller(pc_kk));
  }
  // physical_controllers::set
  {
    physical_controllers pc{create_two_keyboard_controllers()};
    pc.set(side::lhs, create_default_mouse_controller());
    assert(pc.get_controller(side::lhs).get_type() == physical_controller_type::mouse);
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
