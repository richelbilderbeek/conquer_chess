#include "piece_action_type.h"

#include "piece_type.h"

#include <algorithm>
#include <cassert>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

std::vector<piece_action_type> get_all_piece_action_types() noexcept
{
  const auto a{magic_enum::enum_values<piece_action_type>()};
  std::vector<piece_action_type> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

std::string get_image_filename(const piece_action_type t) noexcept
{
  switch (t)
  {
    case piece_action_type::attack_en_passant: return "resources/textures/piece_actions/attack.png";
    case piece_action_type::promote_to_bishop: return "resources/textures/pieces/classic_white_bishop.png";
    case piece_action_type::promote_to_knight: return "resources/textures/pieces/classic_white_knight.png";
    case piece_action_type::promote_to_queen: return "resources/textures/pieces/classic_white_queen.png";
    case piece_action_type::promote_to_rook: return "resources/textures/pieces/classic_white_rook.png";
    default: return "resources/textures/piece_actions/" + to_str(t) + ".png";
  }
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
piece_action_type to_promotion_action_type(const piece_type t)
{
  switch (t)
  {
    case piece_type::knight: return piece_action_type::promote_to_knight;
    case piece_type::bishop: return piece_action_type::promote_to_bishop;
    case piece_type::rook: return piece_action_type::promote_to_rook;
    default:
    case piece_type::queen:
      assert(t == piece_type::queen);
      return piece_action_type::promote_to_queen;
  }
}

bool is_promotion(const piece_action_type t) noexcept
{
  return t == piece_action_type::promote_to_knight
    || t == piece_action_type::promote_to_bishop
    || t == piece_action_type::promote_to_rook
    || t == piece_action_type::promote_to_queen
  ;
}

void test_piece_action_type()
{
#ifndef NDEBUG
  // is_promotion
  {
    assert(is_promotion(piece_action_type::promote_to_queen));
    assert(is_promotion(piece_action_type::promote_to_knight));
    assert(!is_promotion(piece_action_type::move));
  }
  // to_promotion_action_type
  {
    assert(to_promotion_action_type(piece_type::knight) == piece_action_type::promote_to_knight);
    assert(to_promotion_action_type(piece_type::bishop) == piece_action_type::promote_to_bishop);
    assert(to_promotion_action_type(piece_type::rook) == piece_action_type::promote_to_rook);
    assert(to_promotion_action_type(piece_type::queen) == piece_action_type::promote_to_queen);
  }
  // get_image_filename: all images exist, and some are shared
  {
    for (const auto t: get_all_piece_action_types())
    {
      assert(std::filesystem::exists(get_image_filename(t)));
    }
    assert(get_image_filename(piece_action_type::attack_en_passant)
      == get_image_filename(piece_action_type::attack)
    );
  }
  // to_human_str
  {
    assert(to_human_str(piece_action_type::attack) == "Attack");
    assert(to_human_str(piece_action_type::attack_en_passant) == "Capture en-passant");
    assert(to_human_str(piece_action_type::castle_kingside) == "Castle kingside");
    assert(to_human_str(piece_action_type::castle_queenside) == "Castle queenside");
    assert(to_human_str(piece_action_type::move) == "Move");
    assert(to_human_str(piece_action_type::promote_to_bishop) == "Promote to bishop");
    assert(to_human_str(piece_action_type::promote_to_knight) == "Promote to knight");
    assert(to_human_str(piece_action_type::promote_to_queen) == "Promote to queen");
    assert(to_human_str(piece_action_type::promote_to_rook) == "Promote to rook");
    assert(to_human_str(piece_action_type::select) == "Select");
    assert(to_human_str(piece_action_type::unselect) == "Unselect");

    // Check if there are new values
    for (const auto t: get_all_piece_action_types())
    {
      assert(!to_human_str(t).empty());
    }
  }
  // to_str
  {
    assert(to_str(piece_action_type::move) == "move");
    assert(to_str(piece_action_type::attack) == "attack");
    for (const auto t: get_all_piece_action_types())
    {
      assert(!to_str(t).empty());
    }
  }
  // operator<<
  {
    std::stringstream s;
    s << piece_action_type::move;
    assert(s.str() == to_str(piece_action_type::move));
  }
#endif // DEBUG

  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::string to_human_str(const piece_action_type t) noexcept
{
 switch (t)
 {
    case piece_action_type::attack: return "Attack";
    case piece_action_type::attack_en_passant: return "Capture en-passant";
    case piece_action_type::castle_kingside: return "Castle kingside";
    case piece_action_type::castle_queenside: return "Castle queenside";
    case piece_action_type::move: return "Move";
    case piece_action_type::promote_to_bishop: return "Promote to bishop";
    case piece_action_type::promote_to_knight: return "Promote to knight";
    case piece_action_type::promote_to_queen: return "Promote to queen";
    case piece_action_type::promote_to_rook: return "Promote to rook";
    case piece_action_type::select: return "Select";
    default:
    case piece_action_type::unselect:
      assert(t == piece_action_type::unselect);
    return "Unselect";
  }
}

std::string to_str(const piece_action_type t) noexcept
{
  return std::string(magic_enum::enum_name(t));
}

std::ostream& operator<<(std::ostream& os, const piece_action_type& p) noexcept
{
  os << to_str(p);
  return os;
}
