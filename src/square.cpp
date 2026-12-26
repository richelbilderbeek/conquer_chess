#include "square.h"

#include "castling_type.h"
#include "chess_color.h"
#include "game_coordinate.h"
#include "game_rect.h"
#include "helper.h"
#include "piece_action_type.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <numeric>
#include <random>
#include <regex>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

square::square(const std::string& pos)
{
  assert(pos.size() == 2);
  assert(std::regex_match(pos, std::regex("^[a-h][1-8]$")));
  m_y = pos[0] - 'a';
  m_x = pos[1] - '1';
  assert(is_valid_square_xy(m_x, m_y));
}

square::square(const game_coordinate& g)
  : m_x{static_cast<int>(std::trunc(g.get_x()))},
    m_y{static_cast<int>(std::trunc(g.get_y()))}
{
  assert(is_coordinat_on_board(g)); // Test the input
  assert(is_valid_square_xy(m_x, m_y)); //
}

// x and y are the coordinates, of which the order is obvious
square::square(const int x, const int y) // NOLINT(bugprone-easily-swappable-parameters)
  : m_x{x}, m_y{y}
{
  assert(is_valid_square_xy(m_x, m_y));
}

bool are_adjacent(const square& a, const square& b) noexcept
{
  return std::abs((a.get_x() - b.get_x())) <= 1
    && std::abs((a.get_y() - b.get_y())) <= 1
  ;
}
bool are_adjacent_for_knight(const square& a, const square& b) noexcept
{
  const int dx{std::abs((a.get_x() - b.get_x()))};
  const int dy{std::abs((a.get_y() - b.get_y()))};
  return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
}

bool are_all_unique(std::vector<square> squares)
{
  assert(!squares.empty());
  if (squares.size() == 1)
  {
    return true;
  }
  std::sort(std::begin(squares), std::end(squares));
  return std::unique(std::begin(squares), std::end(squares))
    == std::end(squares)
  ;
}

bool are_at_knights_jump_distance(const square& a, const square& b) noexcept
{
  const int dx{std::abs(a.get_x() - b.get_x())};
  const int dy{std::abs(a.get_y() - b.get_y())};
  if (dx > 2 || dy > 2)
  {
    return false;
  }
  return dx == dy * 2 || dy == dx * 2;
}

bool are_en_passant_capture_squares(
  const square& attacker_square,
  const square& target_square,
  const chess_color player_color
)
{
  const int en_passant_rank_of_attacker {
    player_color == chess_color::black ? 4 : 5
  };
  if (en_passant_rank_of_attacker != get_rank(attacker_square))
  {
    return false;
  }
  if (!is_forward(player_color, attacker_square, target_square))
  {
    return false;
  }
  return are_on_adjacent_diagonal(attacker_square, target_square);

}

bool are_on_adjacent_diagonal(const square& a, const square& b) noexcept
{
  return are_on_same_diagonal(a, b)
    && std::abs((a.get_x() - b.get_x())) == 1
  ;
}

bool are_on_same_diagonal(const square& a, const square& b) noexcept
{
  return std::abs(a.get_x() - b.get_x())
   == std::abs(a.get_y() - b.get_y())
  ;
}

bool are_on_same_file(const square& a, const square& b) noexcept
{
  return a.get_y() == b.get_y();
}

bool are_on_same_half_diagonal(const square& a, const square& b) noexcept
{
  const int dx{std::abs(a.get_x() - b.get_x())};
  const int dy{std::abs(a.get_y() - b.get_y())};
  return dx == dy * 2 || dy == dx * 2;
}


bool are_on_same_rank(const square& a, const square& b) noexcept
{
  return a.get_x() == b.get_x();
}

std::vector<std::pair<int, int>> collect_all_bishop_delta_pairs() noexcept
{
  return {
    std::make_pair( 1, -1), // NE
    std::make_pair( 1,  1), // SE
    std::make_pair(-1,  1), // SW
    std::make_pair(-1, -1)  // SE
  };
}

std::vector<std::vector<square>> collect_all_bishop_target_squares(const square& s) noexcept
{
  std::vector<std::vector<square>> targetses; // Reduplicated plural
  const auto x{s.get_x()};
  const auto y{s.get_y()};

  const std::vector<std::pair<int, int>> delta_pairs{
    collect_all_bishop_delta_pairs()
  };
  for (const auto& delta_pair: delta_pairs)
  {
    std::vector<square> targets;
    for (int distance{1}; distance != board_size; ++distance)
    {
      const int new_x{x + (delta_pair.first * distance)};
      const int new_y{y + (delta_pair.second * distance)};
      if (is_valid_square_xy(new_x, new_y))
      {
        targets.emplace_back(new_x, new_y);
      }
    }
    targetses.push_back(targets);
  }
  return targetses;
}

std::vector<square> collect_all_king_target_squares(const square& s) noexcept
{
  std::vector<square> targets;
  const std::vector<std::pair<int, int>> delta_pairs{
    std::make_pair( 0, -1), // N
    std::make_pair( 1, -1), // NE
    std::make_pair( 1,  0), // E
    std::make_pair( 1,  1), // SE
    std::make_pair( 0,  1), // S
    std::make_pair(-1,  1), // SW
    std::make_pair(-1,  0), // W
    std::make_pair(-1, -1)  // SE
  };
  for (const auto& delta_pair: delta_pairs)
  {
    const int x{s.get_x() + delta_pair.first};
    const int y{s.get_y() + delta_pair.second};
    if (is_valid_square_xy(x, y))
    {
      targets.emplace_back(x, y);
    }
  }
  assert(!targets.empty());
  return targets;
}

std::vector<std::pair<int, int>> collect_all_knight_delta_pairs() noexcept
{
  return {
    std::make_pair( 1, -2), // 1 o'clock
    std::make_pair( 2, -1), // 2 o'clock
    std::make_pair( 2,  1), // 4 o'clock
    std::make_pair( 1,  2), // 5 o'clock
    std::make_pair(-1,  2), // 7 o'clock
    std::make_pair(-2,  1), // 8 o'clock
    std::make_pair(-2, -1), // 10 o'clock
    std::make_pair(-1, -2)  // 11 o'clock
  };
}


std::vector<square> collect_all_knight_target_squares(const square& s) noexcept
{
  std::vector<square> targets;
  const std::vector<std::pair<int, int>> delta_pairs{
    collect_all_knight_delta_pairs()
  };
  for (const auto& delta_pair: delta_pairs)
  {
    const int x{s.get_x() + delta_pair.first};
    const int y{s.get_y() + delta_pair.second};
    if (is_valid_square_xy(x, y))
    {
      targets.emplace_back(x, y);
    }
  }
  assert(!targets.empty());
  return targets;
}

std::vector<std::pair<int, int>> collect_all_queen_delta_pairs() noexcept
{
  return {
    std::make_pair( 0, -1), // N
    std::make_pair( 1, -1), // NE
    std::make_pair( 1,  0), // E
    std::make_pair( 1,  1), // SE
    std::make_pair( 0,  1), // S
    std::make_pair(-1,  1), // SW
    std::make_pair(-1,  0), // W
    std::make_pair(-1, -1)  // SE
  };
}

std::vector<std::vector<square>> collect_all_queen_target_squares(const square& s) noexcept
{
  std::vector<std::vector<square>> targetses; // Reduplicated plural
  const auto x{s.get_x()};
  const auto y{s.get_y()};

  const std::vector<std::pair<int, int>> delta_pairs{
    collect_all_queen_delta_pairs()
  };
  for (const auto& delta_pair: delta_pairs)
  {
    std::vector<square> targets;
    for (int distance{1}; distance != board_size; ++distance)
    {
      const int new_x{x + (delta_pair.first * distance)};
      const int new_y{y + (delta_pair.second * distance)};
      if (is_valid_square_xy(new_x, new_y))
      {
        targets.emplace_back(new_x, new_y);
      }
    }
    targetses.push_back(targets);
  }
  return targetses;
}

std::vector<std::pair<int, int>> collect_all_rook_delta_pairs() noexcept
{
  return {
    std::make_pair( 0, -1), // N
    std::make_pair( 1,  0), // E
    std::make_pair( 0,  1), // S
    std::make_pair(-1,  0)  // W
  };
}

std::vector<std::vector<square>> collect_all_rook_target_squares(const square& s) noexcept
{
  std::vector<std::vector<square>> targetses; // Reduplicated plural
  const auto x{s.get_x()};
  const auto y{s.get_y()};

  const std::vector<std::pair<int, int>> delta_pairs{
    collect_all_rook_delta_pairs()
  };
  for (const auto& delta_pair: delta_pairs)
  {
    std::vector<square> targets;
    for (int distance{1}; distance != board_size; ++distance)
    {
      const int new_x{x + (delta_pair.first * distance)};
      const int new_y{y + (delta_pair.second * distance)};
      if (is_valid_square_xy(new_x, new_y))
      {
        targets.emplace_back(new_x, new_y);
      }
    }
    targetses.push_back(targets);
  }
  return targetses;
}

std::vector<square> concatenate(
  const std::vector<square>& a,
  const std::vector<square>& b
)
{
  std::vector<square> c = a;
  c.reserve(a.size() + b.size());
  std::copy(std::begin(b), std::end(b), std::back_inserter(c));
  assert(c.size() == a.size() + b.size());
  return c;
}

square create_random_square(
  std::default_random_engine& rng_engine
)
{
  std::uniform_int_distribution<int> distribution{0, board_size - 1}; // -1 as inclusive
  const auto x{distribution(rng_engine)};
  assert(x >= 0);
  assert(x < 8);
  const auto y{distribution(rng_engine)};
  assert(y >= 0);
  assert(y < 8);
  return square(x, y);
}


std::vector<char> get_all_files() noexcept
{
  return {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
}

std::vector<int> get_all_ranks() noexcept
{
  std::vector<int> ranks(static_cast<std::size_t>(board_size));
  std::iota(std::begin(ranks), std::end(ranks), 1);
  return ranks;
}

std::vector<int> get_all_ranks_in_reversed_order() noexcept
{
  auto v = get_all_ranks();
  std::reverse(std::begin(v), std::end(v));
  return v;
}

square get_behind(
  const square& pawn_square,
  const chess_color color
)
{
  const int dx{color == chess_color::white ? -1 : 1};
  return square(pawn_square.get_x() + dx, pawn_square.get_y());
}

square get_initial_king_square(const chess_color player_color) noexcept
{
  if (player_color == chess_color::white)
  {
    return square("e1");
  }
  assert(player_color == chess_color::black);
  return square("e8");
}

square get_initial_rook_square(
  const chess_color player_color,
  const castling_type t
) noexcept
{
  const std::string first_char{
    t == castling_type::queen_side ?
    "a" : "h"
  };
  const std::string second_char{
    player_color == chess_color::white ?
    "1" : "8"
  };
  return square(first_char + second_char);
}


square get_en_passant_capture_square(
  const square& attacker_square,
  const square& target_square
)
{
  assert(
       are_en_passant_capture_squares(attacker_square, target_square, chess_color::white)
    || are_en_passant_capture_squares(attacker_square, target_square, chess_color::black)
  );
  assert(get_rank(attacker_square) == 4 || get_rank(attacker_square) == 5);
  return square(get_file(target_square) + std::to_string(get_rank(attacker_square)));
}

char get_file(const square& s) noexcept
{
  return static_cast<char>('a' + s.get_y());
}

std::vector<square> get_intermediate_squares(
  const square& from,
  const square& to
)
{
  assert(from != to);
  std::vector<square> squares;
  const int dx{std::abs(to.get_x() - from.get_x())};
  const int dy{std::abs(to.get_y() - from.get_y())};
  // Horizontal
  if (dy == 0)
  {
    const int y{from.get_y()};
    const std::vector<int> xs{
      make_sequence(from.get_x(), to.get_x())
    };
    squares.reserve(xs.size());
    std::transform(
      std::begin(xs),
      std::end(xs),
      std::back_inserter(squares),
      [y](const int x) { return square(x, y); }
    );
  }
  else if (dx == 0)
  {
    const int x{from.get_x()};
    const std::vector<int> ys{
      make_sequence(from.get_y(), to.get_y())
    };
    squares.reserve(ys.size());
    std::transform(
      std::begin(ys),
      std::end(ys),
      std::back_inserter(squares),
      [x](const int y) { return square(x, y); }
    );

  }
  else if (dx == dy)
  {
    const std::vector<int> xs{
      make_sequence(from.get_x(), to.get_x())
    };
    const std::vector<int> ys{
      make_sequence(from.get_y(), to.get_y())
    };
    assert(xs.size() == ys.size());
    const int n{static_cast<int>(xs.size())};
    squares.reserve(ys.size());
    for (int i{0}; i != n; ++i)
    {
      squares.emplace_back(xs[i], ys[i]);
    }
  }
  else
  {
    assert(dx == 2 * dy || dy == 2 * dx);
    const int x_inc{dx > dy ? 2 : 1};
    const int y_inc{dx > dy ? 1 : 2};
    const std::vector<int> xs{
      make_sequence(from.get_x(), to.get_x(), x_inc)
    };
    const std::vector<int> ys{
      make_sequence(from.get_y(), to.get_y(), y_inc)
    };
    assert(xs.size() == ys.size());
    const int n{static_cast<int>(xs.size())};
    squares.reserve(ys.size());
    for (int i{0}; i != n; ++i)
    {
      squares.emplace_back(xs[i], ys[i]);
    }
  }
  assert(squares.size() >= 2);
  assert(squares.front() == from);
  assert(squares.back() == to);
  return squares;
}

square get_king_target_square(const chess_color player_color, const piece_action_type action)
{
  int digit{0};
  switch (player_color)
  {
    case chess_color::black: digit = board_size; break;
    default:
    case chess_color::white:
      assert(player_color == chess_color::white);
      digit = 1;
      break;
  }
  assert(digit);
  std::string c{"e"};
  switch (action)
  {
    case piece_action_type::castle_kingside: c = "g"; break;
    default:
    case piece_action_type::castle_queenside:
      assert(action == piece_action_type::castle_queenside);
      c = "c";
      break;
  }
  const std::string s{c +  std::to_string(digit)};
  return square(s);
}


int get_rank(const square& s) noexcept
{
  return 1 + s.get_x();
}

square get_rook_target_square(const chess_color player_color, const piece_action_type action)
{
  int digit{0};
  switch (player_color)
  {
    case chess_color::black: digit = board_size; break;
    default:
    case chess_color::white:
      assert(player_color == chess_color::white);
      digit = 1;
      break;
  }
  assert(digit);
  std::string c{"e"};
  switch (action)
  {
    case piece_action_type::castle_kingside: c = "f"; break;
    default:
    case piece_action_type::castle_queenside:
      assert(action == piece_action_type::castle_queenside);
      c = "d";
      break;
  }
  const std::string s{c +  std::to_string(digit)};
  return square(s);
}

square get_rotated_square(const square& position) noexcept
{
  return square(
    board_size - 1 - position.get_x(),
    board_size - 1 - position.get_y()
  );
}

bool is_occupied(
  const square& s,
  const std::vector<square>& occupied_squares
) noexcept
{
  return std::find(
    std::begin(occupied_squares),
    std::end(occupied_squares),
    s
  ) != std::end(occupied_squares);
}

bool is_valid_square_xy(const int x, const int y) noexcept
{
  return x >= 0 && x < board_size && y >= 0 && y < board_size;
}

bool is_invalid_square_xy(const int x, const int y) noexcept
{
  return x < 0
    || x >= board_size
    || y < 0
    || y >= board_size
  ;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_square()
{
#ifndef NDEBUG
  // are_all_unique: one square is unique
  {
    assert(are_all_unique({square("a1")}));
  }
  // are_en_passant_capture_squares: only forward
  {
    assert(!are_en_passant_capture_squares(square("e5"), square("d4"), chess_color::white));
  }
  // to_str of no squares is empty
  {
    assert(to_str(std::vector<square>{}).empty());
  }
  // square::get_x
  {
    const std::string pos("a2");
    const square s(pos);
    assert(s.get_x() == 1);
  }
  // square::get_y
  {
    const std::string pos("a2");
    const square s(pos);
    assert(s.get_y() == 0);
  }
  // are_en_passant_capture_squares
  {
    assert(are_en_passant_capture_squares(square("b5"), square("a6"), chess_color::white));
    assert(are_en_passant_capture_squares(square("b5"), square("c6"), chess_color::white));
    assert(are_en_passant_capture_squares(square("b4"), square("a3"), chess_color::black));
    assert(are_en_passant_capture_squares(square("b4"), square("c3"), chess_color::black));

    assert(!are_en_passant_capture_squares(square("b5"), square("a6"), chess_color::black)); // Wrong color
    assert(!are_en_passant_capture_squares(square("b5"), square("b6"), chess_color::white)); // Not directly in front
    assert(!are_en_passant_capture_squares(square("b5"), square("d6"), chess_color::white)); // Not too far away
  }

  // are_on_adjacent_diagonal
  {
    assert(are_on_adjacent_diagonal(square("d1"), square("c2")));
    assert(are_on_adjacent_diagonal(square("c2"), square("b1")));
    assert(are_on_adjacent_diagonal(square("c2"), square("b3")));
    assert(are_on_adjacent_diagonal(square("c2"), square("d1")));
    assert(are_on_adjacent_diagonal(square("c2"), square("d3")));
    assert(!are_on_adjacent_diagonal(square("d1"), square("a4")));
  }
  // are_on_same_diagonal
  {
    assert(are_on_same_diagonal(square("d1"), square("a4")));
  }
  // are_on_same_file
  {
    assert(are_on_same_file(square("e2"), square("e4")));
  }
  // are_on_same_half_diagonal
  {
    assert(are_on_same_half_diagonal(square("b1"), square("c3")));
  }
  // are_on_same_rank
  {
    assert(are_on_same_rank(square("a1"), square("h1")));
  }
  // create_random_square
  {
    const int seed{314};
    std::default_random_engine rng_engine(seed);
    for (int i{0}; i!=100; ++i)
    {
      create_random_square(rng_engine);
    }
  }
  // get_all_files
  {
    const std::vector<char> created = get_all_files();
    const std::vector<char> expected = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    assert(expected == created);
  }
  // get_all_ranks
  {
    const std::vector<int> created = get_all_ranks();
    const std::vector<int> expected = {1, 2, 3, 4, 5, 6, 7, 8};
    assert(expected == created);
  }
  // get_all_ranks_in_reversed_order
  {
    const std::vector<int> created = get_all_ranks_in_reversed_order();
    const std::vector<int> expected = {8, 7, 6, 5, 4, 3, 2, 1};
    assert(expected == created);
  }
  // get_behind
  {
    assert(get_behind(square("e4"), chess_color::white) == square("e3"));
    assert(get_behind(square("e5"), chess_color::black) == square("e6"));
  }
  // get_default_king_square
  {
    assert(get_initial_king_square(chess_color::white) == square("e1"));
    assert(get_initial_king_square(chess_color::black) == square("e8"));
  }
  // get_default_rook_square
  {
    assert(get_initial_rook_square(chess_color::white, castling_type::king_side) == square("h1"));
    assert(get_initial_rook_square(chess_color::white, castling_type::queen_side) == square("a1"));
    assert(get_initial_rook_square(chess_color::black, castling_type::king_side) == square("h8"));
    assert(get_initial_rook_square(chess_color::black, castling_type::queen_side) == square("a8"));
  }
  // get_en_passant_capture_square
  {
    assert(get_en_passant_capture_square(square("b5"), square("a6")) == square("a5"));
    assert(get_en_passant_capture_square(square("b5"), square("c6")) == square("c5"));
    assert(get_en_passant_capture_square(square("b4"), square("a3")) == square("a4"));
    assert(get_en_passant_capture_square(square("b4"), square("c3")) == square("c4"));
  }
  // get_file
  {
    assert(get_file(square("a1")) == 'a');
    assert(get_file(square("b2")) == 'b');
    assert(get_file(square("g3")) == 'g');
    assert(get_file(square("h4")) == 'h');
  }
  // get_intermediate_squares
  {
    // Horizontally
    assert(get_intermediate_squares(square("a1"), square("a2")).size() == 2);
    assert(get_intermediate_squares(square("b1"), square("b3")).size() == 3);
    assert(get_intermediate_squares(square("c1"), square("c8")).size() == 8);
    assert(get_intermediate_squares(square("d8"), square("d1")).size() == 8);
    assert(get_intermediate_squares(square("e7"), square("e2")).size() == 6);

    // Vertically
    assert(get_intermediate_squares(square("a1"), square("b1")).size() == 2);
    assert(get_intermediate_squares(square("a1"), square("c1")).size() == 3);
    assert(get_intermediate_squares(square("a1"), square("h1")).size() == 8);
    assert(get_intermediate_squares(square("h1"), square("a1")).size() == 8);
    assert(get_intermediate_squares(square("g1"), square("b1")).size() == 6);

    // Diagonally, accent grave
    assert(get_intermediate_squares(square("a1"), square("b2")).size() == 2);
    assert(get_intermediate_squares(square("a1"), square("c3")).size() == 3);
    assert(get_intermediate_squares(square("a1"), square("h8")).size() == 8);
    assert(get_intermediate_squares(square("h8"), square("a1")).size() == 8);
    assert(get_intermediate_squares(square("g7"), square("b2")).size() == 6);

    // Diagonally, accent aigu
    assert(get_intermediate_squares(square("h1"), square("g2")).size() == 2);
    assert(get_intermediate_squares(square("h1"), square("f3")).size() == 3);
    assert(get_intermediate_squares(square("h1"), square("a8")).size() == 8);
    assert(get_intermediate_squares(square("a8"), square("h1")).size() == 8);
    assert(get_intermediate_squares(square("b7"), square("g2")).size() == 6);

    // Knight jumps
    // 1 o'clock
    assert(get_intermediate_squares(square("h1"), square("f2")).size() == 2);
    assert(get_intermediate_squares(square("h1"), square("d3")).size() == 3);
    assert(get_intermediate_squares(square("h1"), square("b4")).size() == 4);

    // 2 o'clock
    assert(get_intermediate_squares(square("d1"), square("c3")).size() == 2);
    assert(get_intermediate_squares(square("d1"), square("b5")).size() == 3);
    assert(get_intermediate_squares(square("d1"), square("a7")).size() == 4);

    // 4 o'clock
    assert(get_intermediate_squares(square("a1"), square("b3")).size() == 2);
    assert(get_intermediate_squares(square("a1"), square("c5")).size() == 3);
    assert(get_intermediate_squares(square("a1"), square("d7")).size() == 4);

    // 5 o'clock
    assert(get_intermediate_squares(square("a1"), square("c2")).size() == 2);
    assert(get_intermediate_squares(square("a1"), square("e3")).size() == 3);
    assert(get_intermediate_squares(square("a1"), square("g4")).size() == 4);

    // 7 o'clock
    assert(get_intermediate_squares(square("f2"), square("h1")).size() == 2);
    assert(get_intermediate_squares(square("d3"), square("h1")).size() == 3);
    assert(get_intermediate_squares(square("b4"), square("h1")).size() == 4);
  }
  // get_king_target_square
  {
    // Color|Castling type|Target square
    // -----|-------------|-------------
    // Black|Kingside     |e8 -> g8
    // Black|Queenside    |e8 -> c8
    // White|Kingside     |e1 -> g1
    // White|Queenside    |e1 -> c1
    assert(get_king_target_square(chess_color::black, piece_action_type::castle_kingside) == square("g8"));
    assert(get_king_target_square(chess_color::black, piece_action_type::castle_queenside) == square("c8"));
    assert(get_king_target_square(chess_color::white, piece_action_type::castle_kingside) == square("g1"));
    assert(get_king_target_square(chess_color::white, piece_action_type::castle_queenside) == square("c1"));
  }
  // get_rook_target_square
  {
    // Color|Castling type|Target square
    // -----|-------------|-------------
    // Black|Kingside     |h8 -> f8
    // Black|Queenside    |a8 -> d8
    // White|Kingside     |h1 -> f1
    // White|Queenside    |a1 -> d1
    assert(get_rook_target_square(chess_color::black, piece_action_type::castle_kingside) == square("f8"));
    assert(get_rook_target_square(chess_color::black, piece_action_type::castle_queenside) == square("d8"));
    assert(get_rook_target_square(chess_color::white, piece_action_type::castle_kingside) == square("f1"));
    assert(get_rook_target_square(chess_color::white, piece_action_type::castle_queenside) == square("d1"));
  }

  // get_rotated_square
  {
    assert(get_rotated_square(square("a1")) == square("h8"));
    assert(get_rotated_square(square("a8")) == square("h1"));
    assert(get_rotated_square(square("h8")) == square("a1"));
    assert(get_rotated_square(square("h1")) == square("a8"));
  }
  // get_rank
  {
    assert(get_rank(square("a1")) == 1);
    assert(get_rank(square("b2")) == 2);
    assert(get_rank(square("g7")) == 7);
    assert(get_rank(square("h8")) == 8);
  }
  // to_color
  {
    assert(to_color(square("a1")) == chess_color::black);
    assert(to_color(square("d1")) == chess_color::white);
    assert(to_color(square("d8")) == chess_color::black);
  }
  // to_coordinat
  {
    assert(to_coordinat(square("a1")) == game_coordinate(0.5, 0.5));
    const auto a8{to_coordinat(square("a8"))};
    assert(a8 == game_coordinate(7.5, 0.5));
    assert(to_coordinat(square("a8")) == game_coordinate(7.5, 0.5));
    assert(to_coordinat(square("h1")) == game_coordinate(0.5, 7.5));
    assert(to_coordinat(square("h8")) == game_coordinate(7.5, 7.5));
  }
  // to_game_rect
  {
    const auto a1_created{to_game_rect(square("a1"))};
    const auto a1_expected{game_rect(game_coordinate(0.0, 0.0), game_coordinate(1.0, 1.0))};
    assert(a1_created == a1_expected);

    const auto a8_created{to_game_rect(square("a8"))};
    const auto a8_expected{game_rect(game_coordinate(7.0, 0.0), game_coordinate(8.0, 1.0))};
    assert(a8_created == a8_expected);
  }
  // to_str, one square
  {
    const std::string pos("a2");
    const square s(pos);
    assert(to_str(s) == pos);
  }
  // to_str, std::vector<square>
  {
    const std::vector<square> squares{square("a1"), square("b2")};
    assert(!to_str(squares).empty());
  }
  // operator==
  {
    const square a("a1");
    const square b("a1");
    const square c("b1");
    assert(a == b);
    assert(!(a == c));
  }
  // operator!=
  {
    const square a("a1");
    const square b("a1");
    const square c("b1");
    assert(!(a != b));
    assert(a != c);
  }
  // operator<< on square
  {
    const square a1("a1");
    std::stringstream s;
    s << a1;
    assert(!s.str().empty());
  }
  // operator<< on std::vector<square>
  {
    const std::vector<square> squares{
      square("a1"), square("a2")
    };
    std::stringstream s;
    s << squares;
    assert(!s.str().empty());
  }

#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

chess_color to_color(const square& s) noexcept
{
  if ((s.get_x() + s.get_y()) % 2 == 0)
  {
    return chess_color::black;
  }
  return chess_color::white;
}

game_coordinate to_coordinat(const square& s) noexcept
{
  // From the corner of a square to its center
  constexpr double half_square{0.5};
  return game_coordinate(
    half_square + static_cast<double>(s.get_x()),
    half_square + static_cast<double>(s.get_y())
  );
}

game_coordinate to_coordinat(const std::string& pos) noexcept
{
  return to_coordinat(square(pos));
}

game_rect to_game_rect(const square& s) noexcept
{
  const game_coordinate mid{to_coordinat(s)};
  const game_coordinate tl{
    std::trunc(mid.get_x()),
    std::trunc(mid.get_y())
  };
  const game_coordinate br{
    tl + game_coordinate(1.0, 1.0)
  };
  return game_rect(tl, br);
}

std::vector<square> to_squares(std::vector<std::pair<int, int>> xys)
{
  const auto new_end{
    std::remove_if(
      std::begin(xys),
      std::end(xys),
      [](const auto& p)
      {
        return is_invalid_square_xy(p.first, p.second);
      }
    )
  };
  xys.erase(new_end, std::end(xys));
  std::vector<square> squares;
  squares.reserve(xys.size());
  std::transform(
    std::begin(xys),
    std::end(xys),
    std::back_inserter(squares),
    [](const auto& p)
    {
      return square(p.first, p.second);
    }
  );
  return squares;
}

std::string to_str(const square& s) noexcept
{
  std::stringstream st;
  const char c1 = static_cast<char>('a' + s.get_y());
  const char c2 = static_cast<char>('1' + s.get_x());
  st << c1 << c2;
  return st.str();

}

std::string to_str(const std::vector<square>& squares) noexcept
{
  if (squares.empty())
  {
    return "";
  }
  std::stringstream s;
  std::transform(
    std::begin(squares),
    std::end(squares),
    std::ostream_iterator<std::string>(s, ", "),
    [](const square& sq) { return to_str(sq); }
  );
  std::string t = s.str();
  t.pop_back();
  t.pop_back();
  return t;
}

bool operator==(const square& lhs, const square& rhs) noexcept
{
  return lhs.get_x() == rhs.get_x()
    && lhs.get_y() == rhs.get_y()
  ;
}

bool operator!=(const square& lhs, const square& rhs) noexcept
{
  return !(lhs == rhs);
}

bool operator<(const square& lhs, const square& rhs) noexcept
{
  if (lhs.get_x() < rhs.get_x())
  {
    return true;
  }
  if (lhs.get_x() > rhs.get_x())
  {
    return false;
  }
  return lhs.get_y() < rhs.get_y();
}

std::ostream& operator<<(std::ostream& os, const square& s) noexcept
{
  os << to_str(s);
  return os;
}

std::ostream& operator<<(std::ostream& os, const std::vector<square>& s) noexcept
{
  os << to_str(s);
  return os;
}
