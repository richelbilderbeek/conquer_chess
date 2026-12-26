#include "user_input.h"

#include "game_coordinate.h"
#include "physical_controller_type.h"
#include "side.h"
#include "user_input_type.h"

#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <random>
#include <sstream>

user_input::user_input(
  const user_input_type type,
  const side player,
  const std::optional<game_coordinate>& coordinat
) : m_user_input_type{type},
    m_coordinat{coordinat},
    m_player{player}
{
  #ifndef NDEBUG
  if (does_input_type_need_coordinat(m_user_input_type))
  {
    assert(m_coordinat);
  }
  else
  {
    assert(!m_coordinat);
  }
  #endif
}

user_input create_mouse_move_action(
  const game_coordinate& coordinat,
  const side player
)
{
  return user_input(user_input_type::mouse_move, player, coordinat);
}

user_input create_press_action_1(
  const side player
)
{
  return user_input(user_input_type::press_action_1, player);
}

user_input create_press_action_2(const side player)
{
  return user_input(user_input_type::press_action_2, player);
}

user_input create_press_action_3(const side player)
{
  return user_input(user_input_type::press_action_3, player);
}

user_input create_press_action_4(const side player)
{
  return user_input(user_input_type::press_action_4, player);
}

user_input create_press_down_action(const side player)
{
  return user_input(user_input_type::press_down, player);
}

user_input create_press_left_action(const side player)
{
  return user_input(user_input_type::press_left, player);
}

user_input create_press_lmb_action(
  const side player
)
{
  return user_input(user_input_type::lmb_down, player);
}

user_input create_press_right_action(const side player)
{
  return user_input(user_input_type::press_right, player);
}

user_input create_press_rmb_action(const side player)
{
  return user_input(user_input_type::rmb_down, player);
}

user_input create_press_up_action(const side player)
{
  return user_input(user_input_type::press_up, player);
}

user_input create_random_user_input(
  std::default_random_engine& rng_engine
)
{
  const user_input_type type{create_random_user_input_type(rng_engine)};
  const side player{create_random_side(rng_engine)};
  std::optional<game_coordinate> maybe_coordinat;
  if (does_input_type_need_coordinat(type))
  {
    maybe_coordinat = create_random_game_coordinate(rng_engine);
  }
  return user_input(
    type,
    player,
    maybe_coordinat
  );
}

user_input create_useful_random_user_input(
  std::default_random_engine& rng_engine
)
{
  const side player{create_random_side(rng_engine)};
  // There are 8 kinds of useful user inputs
  const int n_kinds{8};
  std::uniform_int_distribution<int> distribution(0, n_kinds - 1);
  switch (distribution(rng_engine))
  {
    case 0: return create_press_up_action(player);
    case 1: return create_press_right_action(player);
    case 2: return create_press_down_action(player);
    case 3: return create_press_left_action(player);
    default: return create_press_action_1(player);
  }
}

user_input get_user_input_to_do_action_1(
  const side player_side,
  const physical_controller_type t
)
{
  if (t == physical_controller_type::keyboard)
  {
    return create_press_action_1(player_side);
  }
  
      return create_press_lmb_action(player_side);
 
}

user_input get_user_input_to_select(
  const side player_side,
  const physical_controller_type t
)
{
  if (t == physical_controller_type::keyboard)
  {
    return create_press_action_1(player_side);
  }
  
      assert(t == physical_controller_type::mouse);
    return create_press_lmb_action(player_side);
 
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_user_input()
{
#ifndef NDEBUG
  // With a mouse, action 1 and selecting is done by the left mouse button
  {
    assert(get_user_input_to_do_action_1(side::lhs, physical_controller_type::mouse) == create_press_lmb_action(side::lhs));
    assert(get_user_input_to_select(side::lhs, physical_controller_type::mouse) == create_press_lmb_action(side::lhs));
  }
  {
    assert(create_mouse_move_action(game_coordinate(), side::lhs).get_user_input_type() == user_input_type::mouse_move);
    assert(create_press_action_1(side::lhs).get_user_input_type() == user_input_type::press_action_1);
    assert(create_press_action_2(side::lhs).get_user_input_type() == user_input_type::press_action_2);
    assert(create_press_action_3(side::lhs).get_user_input_type() == user_input_type::press_action_3);
    assert(create_press_action_4(side::lhs).get_user_input_type() == user_input_type::press_action_4);
    assert(create_press_down_action(side::lhs).get_user_input_type() == user_input_type::press_down);
    assert(create_press_left_action(side::lhs).get_user_input_type() == user_input_type::press_left);
    assert(create_press_lmb_action(side::lhs).get_user_input_type() == user_input_type::lmb_down);
    assert(create_press_right_action(side::lhs).get_user_input_type() == user_input_type::press_right);
    assert(create_press_rmb_action(side::lhs).get_user_input_type() == user_input_type::rmb_down);
    assert(create_press_up_action(side::lhs).get_user_input_type() == user_input_type::press_up);
  }
  // create_random_control_action
  {
    const int seed{314};
    std::default_random_engine rng_engine(seed);
    create_random_user_input(rng_engine);
  }
  // create_random_user_input, create a user_input that needs a coordinate
  {
    std::default_random_engine rng_engine;
    while (true)
    {
      const auto i{create_random_user_input(rng_engine)};
      if (i.get_user_input_type() == user_input_type::mouse_move)
      {
        break;
      }
    }
  }
  // create_useful_random_user_input
  {
    std::default_random_engine rng_engine(42);
    std::map<user_input_type, bool> tally;
    tally[user_input_type::press_up] = false;
    tally[user_input_type::press_right] = false;
    tally[user_input_type::press_down] = false;
    tally[user_input_type::press_left] = false;
    tally[user_input_type::press_action_1] = false;

    int i{0};
    for (i = 0; i!=1000; ++i)
    {
      const auto user_input{create_useful_random_user_input(rng_engine)};
      tally[user_input.get_user_input_type()] = true;

      if (tally[user_input_type::press_up]
        && tally[user_input_type::press_right]
        && tally[user_input_type::press_down]
        && tally[user_input_type::press_left]
        && tally[user_input_type::press_action_1]
      )
      {
        break;
      }
    }
    assert(i < 1000);
  }
  // operator==
  {
    const user_input a{create_press_action_1(side::lhs)};
    const user_input b{create_press_action_1(side::lhs)};
    const user_input c{create_press_action_2(side::lhs)};
    assert(a == b);
    assert(!(a == c));
  }
  // operator<<, keyboard input
  {
    const user_input i{create_press_action_1(side::lhs)};
    std::stringstream s;
    s << i;
    assert(!s.str().empty());

  }
  // operator<<, mouse input
  {
    const user_input i{create_mouse_move_action(game_coordinate(4.5, 4.5), side::lhs)};
    std::stringstream s;
    s << i;
    assert(!s.str().empty());
  }
#endif // DEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

bool operator==(const user_input& lhs, const user_input& rhs) noexcept
{
  return lhs.get_coordinat() == rhs.get_coordinat()
    && lhs.get_player() == rhs.get_player()
    && lhs.get_user_input_type() == rhs.get_user_input_type()
  ;
}

std::ostream& operator<<(std::ostream& os, const user_input& a) noexcept
{
  os
    << "coordinat: ";
  const auto maybe_coordinat{a.get_coordinat()};
  if (maybe_coordinat.has_value())
  {
    os << maybe_coordinat.value();
  }
  else
  {
    os << "{}";
  }
  os
    << '\n'
    << "player: " << a.get_player() << '\n'
    << "type: " << a.get_user_input_type()
  ;
  return os;
}
