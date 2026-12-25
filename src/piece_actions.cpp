#include "piece_actions.h"
#include "chess_color.h"
#include "piece_action.h"
#include "piece_action_type.h"
#include "piece_type.h"
#include "square.h"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <sstream>
#include <utility>
#include <vector>

std::vector<std::pair<square, chess_color>>
  collect_attacked_squares(const std::vector<piece_action>& actions)
{
  std::vector<std::pair<square, chess_color>> v;
  for (const auto& action: actions)
  {
     if (action.get_action_type() == piece_action_type::move)
     {
       v.emplace_back(action.get_to(), action.get_color());
     }
  }
  return v;
}

std::vector<piece_action> concatenate(
  const std::vector<piece_action>& lhs_actions,
  const std::vector<piece_action>& rhs_actions
)
{
  std::vector<piece_action> actions{lhs_actions};
  actions.reserve(lhs_actions.size() + rhs_actions.size());
  std::copy(
    std::begin(rhs_actions),
    std::end(rhs_actions),
    std::back_inserter(actions)
  );
  return actions;
}

bool is_in(const piece_action& action, const std::vector<piece_action>& actions) noexcept
{
  return std::find(std::begin(actions), std::end(actions), action) != std::end(actions);
}

bool is_square_attacked_by(
  const std::vector<std::pair<square, chess_color>>& attacked_squares,
  const square& s,
  const chess_color enemy_color
)
{
  const auto p{std::make_pair(s, enemy_color)};
  return std::find(
    std::begin(attacked_squares),
    std::end(attacked_squares),
    p
  ) != std::end(attacked_squares);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_piece_actions()
{
#ifndef NDEBUG
  // is_in
  {
    const auto action{
      piece_action(chess_color::white, piece_type::king, piece_action_type::move, square("e1"), square("e2"))
    };
    std::vector<piece_action> actions;
    assert(!is_in(action, actions));
    actions.push_back(action);
    assert(is_in(action, actions));
  }
  // operator<<
  {
    const std::vector<piece_action> v{
      piece_action(chess_color::white, piece_type::king, piece_action_type::attack, square("a1"), square("a8"))
    };
    std::stringstream s;
    s << v;
    assert(!s.str().empty());
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}


std::ostream& operator<<(std::ostream& os, const std::vector<piece_action>& p) noexcept
{
  os << to_str(p);
  return os;
}
