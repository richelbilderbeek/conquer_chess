#include "test_rules.h"

#include "chess_color.h"
#include "delta_t.h"
#include "fen_string.h"
#include "game.h"
#include "chess_clock.h"
#include "game_controller.h"
#include "game_options.h"
#include "when_to_make_a_move_law.h"
#include "lobby_options.h"
#include "piece.h"
#include "piece_action_type.h"
#include "piece_type.h"
#include "pieces.h"
#include "race.h"
#include "side.h"
#include "square.h"
#include "starting_position_type.h"
#include "user_input.h"
#include "user_inputs.h"

#include <cassert>
#include <cmath>
#include <map>
#include <utility>
#include <vector>

#ifndef NDEBUG // no tests in release

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_1_2()
{
  /// F1.2 The player with the light-coloured pieces (White) makes the first move,
  /// then the players move alternately,
  /// with the player with the dark-coloured pieces (Black) making the next move.
  ///
  /// In Conquer Chess, white can make multiple moves during the time of the first
  /// move. After waiting for the duration of one chess move, black can start
  /// doing its many moves.
  ///
  /// `F4.4`: In Conquer Chess, a player always has the move, except for black for one chess move
  {
    game_controller c;

    move_cursor_to(c, "e2", side::lhs);
    move_cursor_to(c, "e7", side::rhs);

    // Can move already
    assert(!get_piece_actions(c, side::lhs).empty());
    // Cannot move yet
    assert(get_piece_actions(c, side::rhs).empty());

    c.tick(delta_t(1.0));

    // Could move already
    assert(!get_piece_actions(c, side::lhs).empty());
    // Can move now
    assert(!get_piece_actions(c, side::rhs).empty());
  }
  /// `F1.2` In Conquer Chess, one can decide how this works,
  /// with the law when to make a move (`R16.1`): by default, this is `white_first`,
  /// as in `R20.1`: White can start at once, where Black has to wait one chess move
  {
    const game_controller c;
    assert(c.get_when_to_make_a_move_law() == when_to_make_a_move_law::white_first);
    assert(game_options().get_when_to_make_a_move_law() == when_to_make_a_move_law::white_first);
  }
  /// `F1.2` With the `rts` law, both players always can make a move
  {
    game_controller c;
    c.set_when_to_make_a_move_law(when_to_make_a_move_law::rts);
    move_cursor_to(c, "e7", side::rhs);
    assert(!get_piece_actions(c, side::rhs).empty());
  }
  /// `F1.2` With the `classic` law, the players move alternately (#111):
  /// White can give actions during the first chess move, Black during the second, and so on
  {
    game_controller c;
    c.set_when_to_make_a_move_law(when_to_make_a_move_law::classic);
    move_cursor_to(c, "e2", side::lhs);
    move_cursor_to(c, "e7", side::rhs);
    c.tick(delta_t(0.5));
    assert(!get_piece_actions(c, side::lhs).empty());
    assert(get_piece_actions(c, side::rhs).empty());
    c.tick(delta_t(1.0));
    assert(get_piece_actions(c, side::lhs).empty());
    assert(!get_piece_actions(c, side::rhs).empty());
    c.tick(delta_t(1.0));
    assert(!get_piece_actions(c, side::lhs).empty());
    assert(get_piece_actions(c, side::rhs).empty());
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

/// Are two doubles about equal?
bool is_about_equal(const double a, const double b)
{
  const double max_difference{0.0001};
  return std::abs(a - b) < max_difference;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_1_2_cc()
{
  const chess_color white{chess_color::white};
  const chess_color black{chess_color::black};
  /// `F1.2.CC.2` It is allowed that different colors play with a same race.
  /// When this is the case, the match is called a 'mirror match'.
  for (const race r: get_all_races())
  {
    lobby_options options;
    options.set_race(r, side::lhs);
    options.set_race(r, side::rhs);
    assert(options.get_race(white) == options.get_race(black));
    const game g(get_standard_starting_pieces(r, r));
    assert(get_piece_at(g, "e1").get_race() == r);
    assert(get_piece_at(g, "e8").get_race() == r);
  }
  /// `F1.2.CC.6` A piece of the Spawn race can regenerate its health.
  for (const race r: get_all_races())
  {
    game g(
      {
        piece(white, piece_type::king, square("e1"), r),
        piece(black, piece_type::king, square("e8"), r)
      }
    );
    piece& king{get_piece_at(g, "e1")};
    king.receive_damage(get_max_shield(r) + 0.25);
    const double health_before{king.get_health()};
    g.tick(delta_t(1.0));
    const double health_after{get_piece_at(g, "e1").get_health()};
    if (r == race::spawn)
    {
      assert(is_about_equal(health_after, get_max_health(r)));
    }
    else
    {
      assert(is_about_equal(health_after, health_before));
    }
  }
  /// `F1.2.CC.7` A piece of the Rooxx race can regenerate its shield.
  {
    game g(
      {
        piece(white, piece_type::king, square("e1"), race::rooxx),
        piece(black, piece_type::king, square("e8"), race::rooxx)
      }
    );
    piece& king{get_piece_at(g, "e1")};
    const double max_shield{get_max_shield(race::rooxx)};
    const double rate{get_shield_regeneration_rate(race::rooxx)};
    king.receive_damage(0.25);
    assert(is_about_equal(king.get_shield(), max_shield - 0.25));
    g.tick(delta_t(0.5));
    assert(is_about_equal(get_piece_at(g, "e1").get_shield(), max_shield - 0.25 + (0.5 * rate)));
    for (int i{0}; i != 10; ++i) { g.tick(delta_t(1.0)); }
    assert(is_about_equal(get_piece_at(g, "e1").get_shield(), get_max_shield(race::rooxx)));
  }
  /// `F1.2.CC.8` All pieces of a race take an equal amount of time to move
  /// to a new square, where the speed is defined to be 1.0 chess move
  /// for the Classic race to do a move
  for (const race r: get_all_races())
  {
    const auto play = [r](const double t)
    {
      game g(
        {
          piece(white, piece_type::king, square("e1"), r),
          piece(white, piece_type::rook, square("a1"), r),
          piece(black, piece_type::king, square("e8"))
        }
      );
      get_piece_at(g, "a1").add_action(
        piece_action(white, piece_type::rook, piece_action_type::move, square("a1"), square("a3"))
      );
      const int n_ticks{static_cast<int>(t / 0.01)};
      for (int i{0}; i != n_ticks; ++i)
      {
        g.tick(delta_t(0.01));
      }
      return is_piece_at(g, square("a3")) && get_piece_at(g, "a3").get_actions().empty();
    };
    const double duration{1.0 / get_movement_speed(r)};
    assert(!play(duration - 0.02));
    assert(play(duration + 0.02));
  }
  /// `F1.2.CC.9` All pieces of a race do an equal amount of damage
  /// to a piece-to-be-captured
  for (const race r: get_all_races())
  {
    game g(
      {
        piece(white, piece_type::king, square("e1"), r),
        piece(white, piece_type::rook, square("a1"), r),
        piece(black, piece_type::king, square("e8")),
        piece(black, piece_type::rook, square("a8"))
      }
    );
    get_piece_at(g, "a1").add_action(
      piece_action(white, piece_type::rook, piece_action_type::attack, square("a1"), square("a8"))
    );
    g.tick(delta_t(0.25));
    const double damage{1.0 - get_piece_at(g, "a8").get_health()};
    assert(is_about_equal(damage, 0.25 * get_attack_speed(r)));
  }
  /// `F1.2.CC.10` A piece that is protected by another piece of its color
  /// may receive a benefit, depending on the race of that piece.
  /// Kingdom: heal at a rate of 0.25 health per time unit
  for (const bool is_protected: { true, false })
  {
    std::vector<piece> pieces{
      piece(white, piece_type::king, square("e1"), race::kingdom),
      piece(white, piece_type::pawn, square("b2"), race::kingdom),
      piece(black, piece_type::king, square("e8"))
    };
    if (is_protected) { pieces.emplace_back(white, piece_type::rook, square("b1"), race::kingdom);
}
    game g(pieces);
    get_piece_at(g, "b2").receive_damage(0.5);
    g.tick(delta_t(0.5));
    const double health{get_piece_at(g, "b2").get_health()};
    const double health_after_damage{get_max_health(race::kingdom) - 0.5};
    assert(is_about_equal(health, is_protected ? health_after_damage + (0.5 * 0.25) : health_after_damage));
  }
  /// Rooxx: increase movement speed by 20%
  for (const bool is_protected: { true, false })
  {
    std::vector<piece> pieces{
      piece(white, piece_type::king, square("e1"), race::rooxx),
      piece(white, piece_type::rook, square("a1"), race::rooxx),
      piece(black, piece_type::king, square("e8"))
    };
    if (is_protected)
    {
      pieces.emplace_back(white, piece_type::queen, square("b1"), race::rooxx);
    }
    game g(pieces);
    get_piece_at(g, "a1").add_action(
      piece_action(white, piece_type::rook, piece_action_type::move, square("a1"), square("a2"))
    );
    // Slower than 1.0 chess move per move, unless protected
    g.tick(delta_t(1.0));
    assert(get_piece_at(g, "a2").get_actions().empty() == is_protected);
  }
  /// Spawn: increase attack rate by 20%
  for (const bool is_protected: { true, false })
  {
    std::vector<piece> pieces{
      piece(white, piece_type::king, square("e1"), race::spawn),
      piece(white, piece_type::rook, square("a1"), race::spawn),
      piece(black, piece_type::king, square("e8")),
      piece(black, piece_type::rook, square("a8"))
    };
    if (is_protected)
    {
      pieces.emplace_back(white, piece_type::rook, square("b1"), race::spawn);
    }
    game g(pieces);
    get_piece_at(g, "a1").add_action(
      piece_action(white, piece_type::rook, piece_action_type::attack, square("a1"), square("a8"))
    );
    g.tick(delta_t(0.25));
    const double damage{1.0 - get_piece_at(g, "a8").get_health()};
    const double expected{0.25 * get_attack_speed(race::spawn) * (is_protected ? 1.2 : 1.0)};
    assert(is_about_equal(damage, expected));
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_1_4_1()
{
  /// F1.4.1
  /// The player who achieves this goal is said to have ‘checkmated’
  /// the opponent’s king and to have won the game.
  /// Leaving one’s own king under attack,
  /// exposing one’s own king to attack and also
  /// 'capturing' the opponent’s king is not allowed.
  ///

  // F1.4.1a
  // `F1.4`: The objective of each player is to place the opponent's king 'under attack' in such a way that the...
  // The player who achieves this goal is said to have ‘checkmated’
  //   the opponent’s king and to have won the game.
  {
    game_controller c{
      game(get_pieces_before_scholars_mate())
    };
    assert(is_piece_at(c, square("h5"))); // White queen
    assert(count_selected_units(c, chess_color::white) == 0);
    assert(!is_checkmate(c.get_game().get_pieces(), chess_color::white));
    assert(!is_checkmate(c.get_game().get_pieces(), chess_color::black));
    assert(!has_winner(c));

    // h5xf7#
    do_select(c, "h5", side::lhs); // White queen
    move_cursor_to(c, "f7", side::lhs);
    assert(count_selected_units(c, chess_color::white) == 1);
    add_user_input(c, create_press_action_1(side::lhs));
    c.apply_user_inputs_to_game();

    for (int i{0}; i!=5; ++i)
    {
      c.tick(delta_t(0.25));
    }
    assert(!is_piece_at(c, square("h5")));
    assert(is_piece_at(c, square("f7")));
    assert(get_piece_at(c, square("f7")).get_type() == piece_type::queen);
    assert(is_checkmate(c.get_game().get_pieces(), chess_color::black));
    assert(!is_checkmate(c.get_game().get_pieces(), chess_color::white));
    assert(has_winner(c));
    assert(get_winner(c).value() == chess_color::white);
  }
  // F1.4.1b
  // `F1.4`: The objective of each player is to place the opponent's king 'under attack' in such a way that the...
  // Leaving one’s own king under attack is not allowed.
  {
    game_controller c{
      game(create_game_from_fen_string(fen_string("4k3/8/4q3/8/8/8/8/4K3 w - - 0 1")))
    };

    // King at e1 wants to move to an attacked square
    do_select(c, "e1", side::lhs); // White king
    move_cursor_to(c, "e2", side::lhs); // Attacked square
    assert(count_selected_units(c, chess_color::white) == 1);

    assert(get_piece_actions(c, side::lhs).empty()); // Cannot
  }
  // F1.4.1c
  // `F1.4`: The objective of each player is to place the opponent's king 'under attack' in such a way that the...
  // Exposing one’s own king to attack is not allowed
  {
    game_controller c{
      game(create_game_from_fen_string(fen_string("4k3/8/4q3/8/8/4Q3/8/4K3 w - - 0 1")))
    };

    // Queen at e3 wants to move away from the pin
    do_select(c, "e3", side::lhs); // White king
    move_cursor_to(c, "a3", side::lhs); // Out of pin
    assert(count_selected_units(c, chess_color::white) == 1);

    assert(get_piece_actions(c, side::lhs).empty()); // Cannot
  }
  // F1.4.1d
  // `F1.4`: The objective of each player is to place the opponent's king 'under attack' in such a way that the...
  //
  // ’capturing’ the opponent’s king is not allowed in regular chess.
  //
  // In Conquer Chess, 'capturing' the opponent's king is possible
  // (i.e. reducing that king's health to zero)
  // and results in a win.
  {
    game_controller c{
      game(create_game_from_fen_string(fen_string("4k3/8/8/8/4Q3/8/8/4K3 w - - 0 1")))
    };
    assert(is_piece_at(c, square("e4"))); // White queen
    assert(count_selected_units(c, chess_color::white) == 0);
    assert(!is_checkmate(c.get_game().get_pieces(), chess_color::white));
    assert(!is_checkmate(c.get_game().get_pieces(), chess_color::black));
    assert(!has_winner(c));

    // e4 attacks king at e8
    do_select(c, "e4", side::lhs); // White queen
    move_cursor_to(c, "e8", side::lhs); // Black king
    assert(count_selected_units(c, chess_color::white) == 1);
    add_user_input(c, create_press_action_1(side::lhs));
    c.apply_user_inputs_to_game();

    for (int i{0}; i!=5; ++i)
    {
      c.tick(delta_t(0.25));
    }
    assert(!is_piece_at(c, square("e4"))); // Queen captured king
    assert(get_piece_at(c, square("e8")).get_type() == piece_type::queen); // White queen
    assert(has_winner(c));
    assert(get_winner(c).value() == chess_color::white);
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_1_5()
{
  /// F1.5. If the position is such that neither player can possibly checkmate
  /// the opponent’s king, the game is drawn (see Article 5.2.2).

  // Position without checkmate possible (`F1.5`)
  // `F1.5`: If the position is such that neither player can possibly checkmate the opponent's king, the game is drawn...
  {
    const game_controller c{
      game(create_game_from_fen_string(fen_string("4k3/8/8/8/8/8/8/4K3 w - - 0 1")))
    };
    assert(!has_winner(c));
    assert(is_draw(c));

  }
  // `R9.25`: The game detects a draw when neither player can checkmate the opponent's king
  {
    // A FEN string and if it is a draw
    std::vector<std::pair<std::string, bool>> cases;
    // King versus king
    cases.emplace_back("4k3/8/8/8/8/8/8/4K3 w - - 0 1", true);
    // King and bishop versus king
    cases.emplace_back("4k3/8/8/8/8/8/8/2B1K3 w - - 0 1", true);
    // King and knight versus king
    cases.emplace_back("4k3/8/8/8/8/8/8/1N2K3 w - - 0 1", true);
    // King versus king and knight
    cases.emplace_back("1n2k3/8/8/8/8/8/8/4K3 w - - 0 1", true);
    // King and bishop versus king and bishop, with the bishops on squares of the same colour
    cases.emplace_back("2b1k3/8/8/8/8/8/8/5BK1 w - - 0 1", true);
    // King and bishop versus king and bishop, with the bishops on squares of different colours
    cases.emplace_back("3bk3/8/8/8/8/8/8/5BK1 w - - 0 1", false);
    // King and two knights versus king: checkmate is possible (with help)
    cases.emplace_back("4k3/8/8/8/8/8/8/1NN1K3 w - - 0 1", false);
    // King and pawn versus king
    cases.emplace_back("4k3/8/8/8/8/8/4P3/4K3 w - - 0 1", false);
    // King and rook versus king
    cases.emplace_back("4k3/8/8/8/8/8/8/R3K3 w - - 0 1", false);
    for (const auto& [fen, expected]: cases)
    {
      const game_controller c{game(create_game_from_fen_string(fen_string(fen)))};
      assert(is_draw(c) == expected);
    }
  }
  // Position with checkmate possible (`F1.5`)
  // `F1.5`: If the position is such that neither player can possibly checkmate the opponent's king, the game is drawn...
  {
    const game_controller c;
    assert(!has_winner(c));
    assert(!is_draw(c));
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_2_1()
{
  /// `F2.1` The chessboard is composed of an 8 x 8 grid of 64 equal squares
  /// alternately light (the ‘white’ squares) and dark (the ‘black’ squares).
  ///
  /// The chessboard is placed between the players in such a way
  /// that the near corner square to the right of the player is white.
  //
  assert(get_all_files().size() == 8);
  assert(get_all_ranks().size() == 8);
  assert(to_color(square("d1")) == chess_color::white);
  assert(to_color(square("e1")) == chess_color::black);
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_2_2()
{
  /// `F2.2` At the beginning of the game White has 16 light-coloured pieces
  /// (the ‘white’ pieces); Black has 16 dark-coloured pieces (the ‘black’ pieces).

  const auto pieces = get_standard_starting_pieces();
  assert(pieces.size() == 32);
  std::map<chess_color, int> colors;
  colors[chess_color::white] = 0;
  colors[chess_color::black] = 0;
  for (const auto& p: pieces)
  {
   ++colors[p.get_color()];
  }
  assert(colors[chess_color::white] == 16);
  assert(colors[chess_color::black] == 16);
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_2_3()
{
  /// `F2.3`. The initial position of the pieces on the chessboard is as follows:
  ///
  /// ```text
  /// rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
  /// ```

  const auto pieces = get_standard_starting_pieces();
  // Types
  assert(get_piece_at(pieces, square("a1")).get_type() == piece_type::rook);
  assert(get_piece_at(pieces, square("b1")).get_type() == piece_type::knight);
  assert(get_piece_at(pieces, square("c1")).get_type() == piece_type::bishop);
  assert(get_piece_at(pieces, square("d1")).get_type() == piece_type::queen);
  assert(get_piece_at(pieces, square("e1")).get_type() == piece_type::king);
  assert(get_piece_at(pieces, square("f1")).get_type() == piece_type::bishop);
  assert(get_piece_at(pieces, square("g1")).get_type() == piece_type::knight);
  assert(get_piece_at(pieces, square("h1")).get_type() == piece_type::rook);

  assert(get_piece_at(pieces, square("a2")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("b2")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("c2")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("d2")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("e2")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("f2")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("g2")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("h2")).get_type() == piece_type::pawn);

  assert(get_piece_at(pieces, square("a7")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("b7")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("c7")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("d7")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("e7")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("f7")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("g7")).get_type() == piece_type::pawn);
  assert(get_piece_at(pieces, square("h7")).get_type() == piece_type::pawn);

  assert(get_piece_at(pieces, square("a8")).get_type() == piece_type::rook);
  assert(get_piece_at(pieces, square("b8")).get_type() == piece_type::knight);
  assert(get_piece_at(pieces, square("c8")).get_type() == piece_type::bishop);
  assert(get_piece_at(pieces, square("d8")).get_type() == piece_type::queen);
  assert(get_piece_at(pieces, square("e8")).get_type() == piece_type::king);
  assert(get_piece_at(pieces, square("f8")).get_type() == piece_type::bishop);
  assert(get_piece_at(pieces, square("g8")).get_type() == piece_type::knight);
  assert(get_piece_at(pieces, square("h8")).get_type() == piece_type::rook);

  // Colors
  assert(get_piece_at(pieces, square("a1")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("b1")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("c1")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("d1")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("e1")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("f1")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("g1")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("h1")).get_color() == chess_color::white);

  assert(get_piece_at(pieces, square("a2")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("b2")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("c2")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("d2")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("e2")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("f2")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("g2")).get_color() == chess_color::white);
  assert(get_piece_at(pieces, square("h2")).get_color() == chess_color::white);

  assert(get_piece_at(pieces, square("a7")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("b7")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("c7")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("d7")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("e7")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("f7")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("g7")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("h7")).get_color() == chess_color::black);

  assert(get_piece_at(pieces, square("a8")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("b8")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("c8")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("d8")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("e8")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("f8")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("g8")).get_color() == chess_color::black);
  assert(get_piece_at(pieces, square("h8")).get_color() == chess_color::black);
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_1()
{
  /// `F3.1` It is not permitted to move a piece to a square occupied
  /// by a piece of the same colour.
  {
    game_controller c;
    do_select(c, "d1", side::lhs); // White queen
    move_cursor_to(c, "d2", side::lhs); // White pawn
    assert(get_piece_actions(c, side::lhs).size() == 1);
    assert(get_piece_actions(c, side::lhs)[0] == piece_action_type::select);
  }
  /// `F3.1.1` If a piece moves to a square occupied by an opponent's piece
  /// the latter is captured and removed from the chessboard
  /// as part of the same move.
  {
    game_controller c{
      game(get_pieces_before_scholars_mate())
    };

    // The attacker
    assert(is_piece_at(c, square("h5")));
    assert(get_piece_at(c.get_game(), square("h5")).get_type() == piece_type::queen);
    assert(get_piece_at(c.get_game(), square("h5")).get_color() == chess_color::white);

    // The piece under attack
    assert(is_piece_at(c, square("f7")));
    assert(get_piece_at(c.get_game(), square("f7")).get_type() == piece_type::pawn);
    assert(get_piece_at(c.get_game(), square("f7")).get_color() == chess_color::black);

    do_select(c, "h5", side::lhs);
    move_cursor_to(c, "f7", side::lhs);
    add_user_input(c, create_press_action_1(side::lhs)); // Attack
    c.apply_user_inputs_to_game();

    c.tick(delta_t(1.00));
    // Must be captured
    assert(get_piece_at(c, square("f7")).get_color() == chess_color::white);
  }
  /// `F3.1.1.CC.1`
  /// If two pieces attack the same piece,
  /// the piece that started the attack first, will end up
  /// on the square of the captured piece.
  //
  // scenario 1: a4xb5, beats c4xb5
  {
    game_controller c{
      create_game_with_starting_position(starting_position_type::pawn_all_out_assault)
    };


    do_select(c, "a4", side::lhs);
    move_cursor_to(c, "b5", side::lhs);
    add_user_input(c, create_press_action_1(side::lhs)); // Attack
    c.apply_user_inputs_to_game();
    c.tick(delta_t(0.5));

    do_select(c, "c4", side::lhs);
    move_cursor_to(c, "b5", side::lhs);
    add_user_input(c, create_press_action_1(side::lhs)); // Attack
    c.apply_user_inputs_to_game();

    c.tick(delta_t(1.0));

    assert(!is_piece_at(c.get_game(), square("a4")));
    assert(is_piece_at(c.get_game(), square("c4")));
  }
  // scenario 2: c4xb5, beats a4xb5 (`F3.1.1.CC.1`)
  // `F3.1.1.CC.1`: If two pieces attack the same piece, the piece that started the attack first, will end up on the square of...
  {
    game_controller c{
      create_game_with_starting_position(starting_position_type::pawn_all_out_assault)
    };

    do_select(c, "c4", side::lhs);
    move_cursor_to(c, "b5", side::lhs);
    add_user_input(c, create_press_action_1(side::lhs)); // Attack
    c.apply_user_inputs_to_game();
    c.tick(delta_t(0.5));

    do_select(c, "a4", side::lhs);
    move_cursor_to(c, "b5", side::lhs);
    add_user_input(c, create_press_action_1(side::lhs)); // Attack
    c.apply_user_inputs_to_game();

    c.tick(delta_t(1.0));

    assert(is_piece_at(c.get_game(), square("a4")));
    assert(!is_piece_at(c.get_game(), square("c4")));
  }
  /// `F3.1.2` A piece is said to attack an opponent's piece
  /// if the piece could make a capture on that square according
  /// to Articles 3.2 to 3.8.
  {
    game_controller c{
      game(get_pieces_before_scholars_mate())
    };

    // The attacker
    assert(is_piece_at(c, square("h5")));
    assert(get_piece_at(c.get_game(), square("h5")).get_type() == piece_type::queen);
    assert(get_piece_at(c.get_game(), square("h5")).get_color() == chess_color::white);

    // The piece under attack
    assert(is_piece_at(c, square("f7")));
    assert(get_piece_at(c.get_game(), square("f7")).get_type() == piece_type::pawn);
    assert(get_piece_at(c.get_game(), square("f7")).get_color() == chess_color::black);

    assert(is_square_attacked(c, square("f7"), chess_color::white));
  }
  /// `F3.1.3` A piece is considered to attack a square even if this piece
  /// is constrained from moving to that square because it would then leave
  /// or place the king of its own colour under attack.
  {
    game_controller c{
      game(create_game_from_fen_string(fen_string("4k3/4q3/p7/8/8/8/4Q3/4K3 w - - 0 1")))
    };

    // The pinned attacker
    assert(is_piece_at(c, square("e2")));
    assert(get_piece_at(c.get_game(), square("e2")).get_type() == piece_type::queen);
    assert(get_piece_at(c.get_game(), square("e2")).get_color() == chess_color::white);

    // The piece under attack
    assert(is_piece_at(c, square("a6")));
    assert(get_piece_at(c.get_game(), square("a6")).get_type() == piece_type::pawn);
    assert(get_piece_at(c.get_game(), square("a6")).get_color() == chess_color::black);

    assert(is_square_attacked(c, square("a6"), chess_color::white));
  }

  //
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_2()
{
  /// - `F3.2` The bishop may move to any square along a diagonal on which it stands.
  assert(can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("d3")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("d4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("d5")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("e3")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("e5")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("f3")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("f4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("f5")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::bishop, square("e4"), square("f6")));

  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_3()
{
  /// - `F3.3` The rook may move to any square along the file or the rank on which it stands.
  assert(!can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("d3")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("d4")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("d5")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("e3")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("e5")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("f3")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("f4")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("f5")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::rook, square("e4"), square("f6")));

  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_4()
{
  /// `F3.4` The queen may move to any square along the file, the rank or a diagonal on which it stands.
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("d3")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("d4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("d5")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e3")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e5")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("f3")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("f4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("f5")));

  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e1")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e2")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e3")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e4"))); // Can move home
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e5")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e6")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e7")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e8")));

  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("a4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("b4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("c4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("d4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("e4"))); // Can move home
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("f4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("g4")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("h4")));

  assert(!can_move_on_empty_board(chess_color::white, piece_type::queen, square("e4"), square("f6")));

  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_5()
{
  /// `F3.5` When making these moves, the bishop, rook or queen may not move over
  /// any intervening pieces.
  const chess_color white{chess_color::white};
  game g(
    {
      piece(chess_color::white, piece_type::king, square("e1")),
      piece(chess_color::black, piece_type::king, square("e8")),
      piece(chess_color::white, piece_type::rook, square("a1")),
      piece(chess_color::white, piece_type::pawn, square("a2")),
      piece(chess_color::white, piece_type::bishop, square("c1")),
      piece(chess_color::white, piece_type::queen, square("d1")),
      piece(chess_color::white, piece_type::pawn, square("d2")),
      piece(chess_color::black, piece_type::pawn, square("a5"))
    }
  );
  // Rook: not over its own pawn, not even to capture
  assert(can_do_move(g, get_piece_at(g, "a1"), square("b1"), white));
  assert(!can_do_move(g, get_piece_at(g, "a1"), square("a3"), white));
  assert(!can_do_attack(g, get_piece_at(g, "a1"), square("a5"), white));
  // Bishop: not over the pawn on d2
  assert(!can_do_move(g, get_piece_at(g, "c1"), square("e3"), white));
  // Queen: not over the pawn on d2, but diagonally along e2 is fine
  assert(!can_do_move(g, get_piece_at(g, "d1"), square("d3"), white));
  assert(can_do_move(g, get_piece_at(g, "d1"), square("e2"), white));
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_6()
{
  /// `F3.6` The knight may move to one of the squares nearest to that
  /// on which it stands but not on the same rank, file or diagonal.
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("d3")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("d4")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("d5")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("e3")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("e5")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("f3")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("f4")));
  assert(!can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("f5")));
  assert(can_move_on_empty_board(chess_color::white, piece_type::knight, square("e4"), square("f6")));
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}


// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_7()
{
  /// `F3.7` The pawn:
  /// - `F3.7.1` The pawn may move forward to the square immediately in front of it
  /// on the same file, provided that this square is unoccupied, or
  {
    assert(can_move_on_empty_board(chess_color::white, piece_type::pawn, square("e4"), square("e5")));
  }
  /// `F3.7.2` on its first move the pawn may move as in 3.7.1 or
  /// `F3.7.2`: The pawn: on its first move the pawn may move as in 3.7.1 or alternatively it may advance two squares along the same...
  ///  alternatively it may advance two squares along the same file,
  ///  provided that both squares are unoccupied, or
  {
    const chess_color white{chess_color::white};
    game g(
      {
        piece(chess_color::white, piece_type::king, square("e1")),
        piece(chess_color::black, piece_type::king, square("e8")),
        piece(chess_color::white, piece_type::pawn, square("a2")), // Free to advance
        piece(chess_color::white, piece_type::pawn, square("c2")), // c3 is occupied
        piece(chess_color::black, piece_type::knight, square("c3")),
        piece(chess_color::white, piece_type::pawn, square("g2")), // g4 is occupied
        piece(chess_color::black, piece_type::knight, square("g4")),
        piece(chess_color::white, piece_type::pawn, square("h3"))  // Not on its first move
      }
    );
    assert(can_do_move(g, get_piece_at(g, "a2"), square("a4"), white));
    assert(!can_do_move(g, get_piece_at(g, "c2"), square("c4"), white));
    assert(!can_do_move(g, get_piece_at(g, "g2"), square("g4"), white));
    assert(!can_do_move(g, get_piece_at(g, "h3"), square("h5"), white));
  }
  /// `F3.7.3` the pawn may move to a square occupied by an opponent's piece
  /// `F3.7.3`: The pawn: the pawn may move to a square occupied by an opponent's piece diagonally in front of it on an adjacent...
  ///  diagonally in front of it on an adjacent file, capturing that piece.
  {
    const chess_color white{chess_color::white};
    game g(
      {
        piece(chess_color::white, piece_type::king, square("e1")),
        piece(chess_color::black, piece_type::king, square("e8")),
        piece(chess_color::white, piece_type::pawn, square("e4")),
        piece(chess_color::black, piece_type::knight, square("d5")),
        piece(chess_color::black, piece_type::knight, square("e5"))
      }
    );
    assert(can_do_attack(g, get_piece_at(g, "e4"), square("d5"), white)); // Diagonally
    assert(!can_do_attack(g, get_piece_at(g, "e4"), square("e5"), white)); // Not straight ahead
    assert(!can_do_move(g, get_piece_at(g, "e4"), square("f5"), white)); // Not diagonally without capturing
  }

  /// `F3.7.3.1` A pawn occupying a square on the same rank as and
  ///  on an adjacent file to an opponent's pawn which has just advanced
  ///  two squares in one move from its original square may capture
  ///  this opponent's pawn as though the latter had been moved only one square.
  {
    game g(
      {
        piece(chess_color::white, piece_type::king, square("a1")),
        piece(chess_color::black, piece_type::king, square("a8")),
        piece(chess_color::white, piece_type::pawn, square("e5")),
        piece(chess_color::black, piece_type::pawn, square("d7")),
        piece(chess_color::black, piece_type::knight, square("f5"))
      }
    );
    // d7-d5
    get_piece_at(g, "d7").add_action(
      piece_action(chess_color::black, piece_type::pawn, piece_action_type::move, square("d7"), square("d5"))
    );
    tick_until_idle(g);
    g.tick(delta_t(0.1));
    assert(can_do_en_passant(g, get_piece_at(g, "e5"), square("d6"), chess_color::white));
    // Not a piece that is not a pawn
    assert(!can_do_en_passant(g, get_piece_at(g, "e5"), square("f6"), chess_color::white));
  }
  // `R9.26`: Only a pawn can capture en passant
  {
    game g(
      {
        piece(chess_color::white, piece_type::king, square("a1")),
        piece(chess_color::black, piece_type::king, square("a8")),
        piece(chess_color::white, piece_type::bishop, square("e5")),
        piece(chess_color::black, piece_type::pawn, square("d7"))
      }
    );
    get_piece_at(g, "d7").add_action(
      piece_action(chess_color::black, piece_type::pawn, piece_action_type::move, square("d7"), square("d5"))
    );
    tick_until_idle(g);
    g.tick(delta_t(0.1));
    assert(!can_do_en_passant(g, get_piece_at(g, "e5"), square("d6"), chess_color::white));
  }
  // `R9.27`: Only a pawn can promote, and a pawn promotes only once
  {
    game_controller c{game(get_pieces_pawns_at_promotion())};
    do_select(c, "a8", side::lhs);
    move_cursor_to(c, "e4", side::lhs); // An empty square
    // Press promote to queen twice, before the promotion is done
    add_user_input(c, create_press_action_1(side::lhs));
    c.apply_user_inputs_to_game();
    assert(!can_promote(c, side::lhs));
    add_user_input(c, create_press_action_1(side::lhs));
    c.apply_user_inputs_to_game();
    c.tick(delta_t(0.1));
    c.tick(delta_t(0.1));
    assert(get_piece_at(c.get_game(), "a8").get_type() == piece_type::queen);
  }

  /// `F3.7.3.2` This capture is only legal on the move following
  ///  this advance and is called an ‘en passant' capture.
  ///
  /// In Conquer Chess, 'the move following' is the chess move
  /// after the pawn has advanced
  {
    game g(
      {
        piece(chess_color::white, piece_type::king, square("a1")),
        piece(chess_color::black, piece_type::king, square("a8")),
        piece(chess_color::white, piece_type::pawn, square("e5")),
        piece(chess_color::black, piece_type::pawn, square("d7")),
        piece(chess_color::black, piece_type::knight, square("f5"))
      }
    );
    // d7-d5
    get_piece_at(g, "d7").add_action(
      piece_action(chess_color::black, piece_type::pawn, piece_action_type::move, square("d7"), square("d5"))
    );
    tick_until_idle(g);
    g.tick(delta_t(0.1));
    assert(can_do_en_passant(g, get_piece_at(g, "e5"), square("d6"), chess_color::white));
    // More than one chess move later, the chance is gone
    g.tick(delta_t(1.0));
    g.tick(delta_t(0.5));
    assert(!can_do_en_passant(g, get_piece_at(g, "e5"), square("d6"), chess_color::white));
  }

  /// `F3.7.3.3` When a player, having the move, plays a pawn to
  ///  the rank furthest from its starting position,
  ///  he/she must exchange that pawn as part of the same move
  ///  for a new queen, rook, bishop or knight of the same colour
  ///  on the intended square of arrival.
  ///  This is called the square of ‘promotion'.
  {
    // `F4.6.1` In Conquer Chess, the pawn must first be moved to the square of arrival, before it can promote
    // `F4.6.1`: The act of promotion may be performed in various ways: the pawn does not have to be placed on the square of arrival
    assert(can_promote(piece(chess_color::white, piece_type::pawn, square("e8"))));
    assert(!can_promote(piece(chess_color::white, piece_type::pawn, square("e7"))));
    assert(can_promote(piece(chess_color::black, piece_type::pawn, square("e1"))));
    assert(!can_promote(piece(chess_color::black, piece_type::pawn, square("e2"))));

    // A pawn at the square of promotion can only become a queen, rook, bishop or knight
    game_controller c{game(get_pieces_pawns_at_promotion())};
    do_select(c, "a8", side::lhs);
    move_cursor_to(c, "e4", side::lhs); // An empty square
    const auto actions{get_piece_actions(c, side::lhs)};
    assert(actions.size() == 4);
    assert(actions[0] == piece_action_type::promote_to_queen);
    assert(actions[1] == piece_action_type::promote_to_rook);
    assert(actions[2] == piece_action_type::promote_to_bishop);
    assert(actions[3] == piece_action_type::promote_to_knight);
  }
  /// `F3.7.3.3` In Conquer Chess, when a player plays a pawn to the rank
  /// `F3.7.3.3`: When a player, having the move, plays a pawn to the rank furthest from its starting position, he/she must...
  /// furthest from its starting position, the pawn moves to the square of promotion.
  /// At the moment the pawn arrives, the pawn can instantaneously be exchanged
  /// for a queen, rook, bishop or knight of the same colour on that square.
  /// `F4.4.4` In Conquer Chess, the player must select the pawn,
  /// `F4.4.4`: If a player having the move: promotes a pawn, the choice of the piece is finalised when the piece has touched the square of promotion
  /// then select what to promote it to. The promotion is then instantaneous
  /// `F4.6` In Conquer Chess, there is only one way to promote:
  /// `F4.6`: The act of promotion may be performed in various ways
  /// select the pawn, then select what to promote the pawn to
  {
    game_controller c{game(get_pieces_pawns_at_promotion())};
    do_select(c, "a8", side::lhs);
    move_cursor_to(c, "e4", side::lhs); // An empty square
    add_user_input(c, create_press_action_1(side::lhs)); // Promote to queen
    c.apply_user_inputs_to_game();
    // Instantaneously: no time passes
    c.tick(delta_t(0.0));
    assert(get_piece_at(c.get_game(), "a8").get_type() == piece_type::queen);
  }

  /// `F3.7.3.4` The player's choice is not restricted to pieces
  ///  that have been captured previously.
  {
    game_controller c{
      game(
        {
          piece(chess_color::white, piece_type::king, square("e1")),
          piece(chess_color::white, piece_type::queen, square("d1")), // White still has its queen
          piece(chess_color::white, piece_type::pawn, square("a8")),
          piece(chess_color::black, piece_type::king, square("e8"))
        }
      )
    };
    do_select(c, "a8", side::lhs);
    move_cursor_to(c, "e4", side::lhs); // An empty square
    const auto actions{get_piece_actions(c, side::lhs)};
    assert(!actions.empty());
    assert(actions[0] == piece_action_type::promote_to_queen);
  }

  /// `F3.7.3.5` This exchange of a pawn for another piece is
  ///  called promotion, and the effect of the new piece is immediate.
  {
    game_controller c{
      game(
        {
          piece(chess_color::white, piece_type::king, square("e1")),
          piece(chess_color::white, piece_type::queen, square("d1")), // White still has its queen
          piece(chess_color::white, piece_type::pawn, square("a8")),
          piece(chess_color::black, piece_type::king, square("e8"))
        }
      )
    };
    do_select(c, "a8", side::lhs);
    move_cursor_to(c, "e4", side::lhs); // An empty square
    add_user_input(c, create_press_action_1(side::lhs)); // Promote to queen
    c.apply_user_inputs_to_game();
    const piece new_queen{get_piece_at(c.get_game(), square("a8"))};
    assert(new_queen.get_type() == piece_type::queen);
    assert(new_queen.get_color() == chess_color::white);
    // It can move as a queen at once
    assert(can_do_move(c.get_game(), new_queen, square("a2"), chess_color::white));
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}


/// Let a piece move from one square to another, and wait until it is done
void do_move_and_wait(game& g, const std::string& from, const std::string& to)
{
  const piece& p{get_piece_at(g, from)};
  get_piece_at(g, from).add_action(
    piece_action(p.get_color(), p.get_type(), piece_action_type::move, square(from), square(to))
  );
  tick_until_idle(g);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_8()
{
  const chess_color white{chess_color::white};
  /// `F3.8` There are two different ways of moving the king:
  /// `F3.8.1` by moving to an adjoining square
  {
    for (const std::string to: { "d3", "d4", "d5", "e3", "e5", "f3", "f4", "f5" })
    {
      assert(can_move_on_empty_board(white, piece_type::king, square("e4"), square(to)));
    }
    assert(!can_move_on_empty_board(white, piece_type::king, square("e4"), square("e6")));
    assert(!can_move_on_empty_board(white, piece_type::king, square("e4"), square("c4")));
  }
  /// `F3.8.2` by 'castling'.
  /// `F3.8.2`: There are two different ways of moving the king: by 'castling'
  {
    const game g(get_pieces_ready_to_castle());
    assert(can_do_castle_kingside(g, get_piece_at(g, "e1"), white));
    assert(can_do_castle_queenside(g, get_piece_at(g, "e1"), white));
  }
  /// `F3.8.2.1` The right to castle has been lost:
  /// `F3.8.2.1.1` If the king has already moved, or
  /// `F3.8.2.1.1`: The right to castle has been lost: 1) If the king has already moved, or
  {
    game g(get_pieces_ready_to_castle());
    do_move_and_wait(g, "e1", "f1");
    do_move_and_wait(g, "f1", "e1");
    assert(!can_do_castle_kingside(g, get_piece_at(g, "e1"), white));
    assert(!can_do_castle_queenside(g, get_piece_at(g, "e1"), white));
  }
  /// `F3.8.2.1.2` With a rook that has already moved.
  /// `F3.8.2.1.2`: The right to castle has been lost: 2) With a rook that has already moved
  {
    game g(get_pieces_ready_to_castle());
    do_move_and_wait(g, "h1", "h2");
    do_move_and_wait(g, "h2", "h1");
    assert(!can_do_castle_kingside(g, get_piece_at(g, "e1"), white));
    assert(can_do_castle_queenside(g, get_piece_at(g, "e1"), white));
  }
  /// `F3.8.2.2` Castling is prevented temporarily:
  /// `F3.8.2.2.3` If the square on which the king stands,
  /// or the square which it must cross, or the square which it is to occupy,
  /// is attacked by one or more of the opponent's pieces, or
  for (const std::string attacked_file: { "e", "f", "g" })
  {
    const game g(
      {
        piece(chess_color::white, piece_type::king, square("e1")),
        piece(chess_color::white, piece_type::rook, square("h1")),
        piece(chess_color::black, piece_type::king, square("a8")),
        piece(chess_color::black, piece_type::rook, square(attacked_file + "5"))
      }
    );
    assert(!can_do_castle_kingside(g, get_piece_at(g, "e1"), white));
  }
  /// `F3.8.2.2.4` If there is any piece between the king and the rook with
  /// `F3.8.2.2.4`: Castling is prevented temporarily: 4) If there is any piece between the king and the rook with which castling is to be effected
  /// which castling is to be effected.
  {
    const game g(
      {
        piece(chess_color::white, piece_type::king, square("e1")),
        piece(chess_color::white, piece_type::rook, square("a1")),
        piece(chess_color::white, piece_type::rook, square("h1")),
        piece(chess_color::white, piece_type::knight, square("g1")),
        piece(chess_color::black, piece_type::king, square("e8"))
      }
    );
    assert(!can_do_castle_kingside(g, get_piece_at(g, "e1"), white));
    assert(can_do_castle_queenside(g, get_piece_at(g, "e1"), white));
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_9()
{
  /// `F3.9` The king in check:
  /// `F3.9.1` The king is said to be 'in check'
  /// `F3.9.1`: The king is said to be 'in check' if it is attacked by one or more of the opponent's pieces, even if such...
  /// if it is attacked by one or more of the opponent's pieces,
  /// even if such pieces are constrained from moving to the square
  /// occupied by the king because they would then leave or expose
  /// their own king to check.
  {
    const std::vector<piece> in_check{
      piece(chess_color::white, piece_type::king, square("e1")),
      piece(chess_color::black, piece_type::king, square("a8")),
      piece(chess_color::black, piece_type::rook, square("e5"))
    };
    assert(is_king_under_attack(in_check, chess_color::white));
    const std::vector<piece> not_in_check{
      piece(chess_color::white, piece_type::king, square("e1")),
      piece(chess_color::black, piece_type::king, square("a8")),
      piece(chess_color::black, piece_type::rook, square("d5"))
    };
    assert(!is_king_under_attack(not_in_check, chess_color::white));
  }
  /// `F3.9.2` No piece can be moved that will either expose
  /// the king of the same colour to check or leave that king in check.
  {
    const std::vector<piece> pieces{
      piece(chess_color::white, piece_type::king, square("e1")),
      piece(chess_color::white, piece_type::bishop, square("e2")),
      piece(chess_color::white, piece_type::knight, square("b1")),
      piece(chess_color::black, piece_type::king, square("a8")),
      piece(chess_color::black, piece_type::rook, square("e8"))
    };
    // Expose the king
    assert(would_leave_king_under_attack(pieces, square("e2"), square("d3")));
    // A move by another piece is fine
    assert(!would_leave_king_under_attack(pieces, square("b1"), square("c3")));
  }
  {
    const std::vector<piece> pieces{
      piece(chess_color::white, piece_type::king, square("e1")),
      piece(chess_color::white, piece_type::knight, square("b1")),
      piece(chess_color::black, piece_type::king, square("a8")),
      piece(chess_color::black, piece_type::rook, square("e8"))
    };
    // Leave the king in check
    assert(would_leave_king_under_attack(pieces, square("b1"), square("c3")));
    // Moving out of check is fine
    assert(!would_leave_king_under_attack(pieces, square("e1"), square("d1")));
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_1_3()
{
  /// `F3.1.3` A piece is considered to attack a square even if this piece
  /// is constrained from moving to that square because it would then leave
  /// or place the king of its own colour under attack.
  const std::vector<piece> pieces{
    piece(chess_color::white, piece_type::king, square("e1")),
    piece(chess_color::black, piece_type::king, square("a8")),
    piece(chess_color::black, piece_type::rook, square("e8")),
    piece(chess_color::white, piece_type::bishop, square("e2"))
  };
  // The white bishop is pinned, so cannot move to d3
  assert(would_leave_king_under_attack(pieces, square("e2"), square("d3")));
  // Yet it attacks d3
  assert(is_square_attacked(pieces, square("d3"), chess_color::white));
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_8_cc()
{
  const chess_color white{chess_color::white};
  const chess_color black{chess_color::black};
  /// `F3.8.CC.3`: castling can fail while ongoing, in the first half chess move, such as:
  /// `F3.8.CC.3.2` Castling fails when the rook's destination square
  /// becomes occupied by another piece
  {
    game g(
      {
        piece(white, piece_type::king, square("e1")),
        piece(white, piece_type::rook, square("h1")),
        piece(white, piece_type::knight, square("g3")),
        piece(black, piece_type::king, square("e8"))
      }
    );
    // The knight jumps to f1, the destination square of the rook
    get_piece_at(g, "g3").add_action(
      piece_action(white, piece_type::knight, piece_action_type::move, square("g3"), square("f1"))
    );
    // Castling starts while the knight is on its way
    g.tick(delta_t(0.25));
    get_piece_at(g, "e1").add_action(
      piece_action(white, piece_type::king, piece_action_type::castle_kingside, square("e1"), square("g1"))
    );
    get_piece_at(g, "h1").add_action(
      piece_action(white, piece_type::rook, piece_action_type::castle_kingside, square("h1"), square("f1"))
    );
    tick_until_idle(g);
    assert(get_piece_at(g, "f1").get_type() == piece_type::knight);
    assert(get_piece_at(g, "e1").get_type() == piece_type::king);
    assert(get_piece_at(g, "h1").get_type() == piece_type::rook);
    assert(!is_piece_at(g, square("g1")));
  }
  /// `F3.8.CC.3.3` Castling fails when the king's destination square
  /// becomes attacked
  {
    game g(
      {
        piece(white, piece_type::king, square("e1")),
        piece(white, piece_type::rook, square("h1")),
        piece(black, piece_type::king, square("e8")),
        piece(black, piece_type::rook, square("a6"))
      }
    );
    // Wait for black to be allowed to move
    g.tick(delta_t(1.0));
    // The black rook moves to g6, from where it attacks g1
    get_piece_at(g, "a6").add_action(
      piece_action(black, piece_type::rook, piece_action_type::move, square("a6"), square("g6"))
    );
    // Castling starts while the rook is on its way
    g.tick(delta_t(0.25));
    get_piece_at(g, "e1").add_action(
      piece_action(white, piece_type::king, piece_action_type::castle_kingside, square("e1"), square("g1"))
    );
    get_piece_at(g, "h1").add_action(
      piece_action(white, piece_type::rook, piece_action_type::castle_kingside, square("h1"), square("f1"))
    );
    tick_until_idle(g);
    assert(get_piece_at(g, "e1").get_type() == piece_type::king);
    assert(get_piece_at(g, "h1").get_type() == piece_type::rook);
    assert(!is_piece_at(g, square("g1")));
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_3_10()
{
  /// `F3.10`: Legal and illegal moves, such as:
  /// `F3.10.1` A move is legal when all the relevant requirements of
  /// Articles `F3.1 - F3.9` have been fulfilled.
  /// `F3.1`: It is not permitted to move a piece to a square occupied by a piece of the same colour
  /// `F3.9`: The king in check
  /// `F3.10.2` A move is illegal when it fails to meet the relevant
  /// requirements of Articles `F3.1 - F3.9`.
  const game g;
  const chess_color white{chess_color::white};
  const piece pawn{get_piece_at(g, "e2")};
  assert(can_do_move(g, pawn, square("e3"), white));
  assert(can_do_move(g, pawn, square("e4"), white));
  assert(!can_do_move(g, pawn, square("e5"), white));
  assert(!can_do_move(g, pawn, square("d3"), white));
  const piece knight{get_piece_at(g, "g1")};
  assert(can_do_move(g, knight, square("f3"), white));
  assert(!can_do_move(g, knight, square("e2"), white)); // Occupied by own piece
  assert(!can_do_move(g, knight, square("g3"), white));
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}


namespace
{
/// Let the player at the left-hand side press action 1 at a square
void press_at(game_controller& c, const std::string& square_str)
{
  move_cursor_to(c, square_str, side::lhs);
  add_user_input(c, create_press_action_1(side::lhs));
  c.apply_user_inputs_to_game();
  c.tick(delta_t(0.0));
}
} // namespace

// Tests use literal values, assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_4_3()
{
  /// `F4.2.2` In Conquer Chess, if the option 'Selecting a piece means touching a piece'
  /// `F4.2.2`: Any other physical contact with a piece, except for clearly accidental contact, shall be considered to be...
  /// is 'Yes' (`R16.3`), selecting a piece is considered physical contact with a piece.
  /// `R16.3`: In the 'Laws' screen, there is an option 'Selecting a piece means touching a piece' with the values 'Yes'...
  /// `F4.3.1` In Conquer Chess, when selecting a piece means touching a piece,
  /// `F4.3.1`: Except as provided in Article 4.2.1, if the player having the move touches on the chessboard, with the: one or more of his/her own pieces, he/she must move the first piece touched that can be moved
  /// a player that has selected one of his/her pieces
  /// must give it an action before he/she can select another piece
  {
    game_controller c;
    c.set_touch_move(true);
    assert(c.get_touch_move());
    press_at(c, "e2");
    assert(is_selected(get_piece_at(c.get_game(), "e2"), c));
    // Cannot select another piece
    press_at(c, "d2");
    assert(is_selected(get_piece_at(c.get_game(), "e2"), c));
    assert(!is_selected(get_piece_at(c.get_game(), "d2"), c));
    // F4.3: Cannot unselect the piece
    // `F4.3`: Except as provided in Article 4.2.1, if the player having the move touches on the chessboard, with the...
    press_at(c, "e2");
    assert(is_selected(get_piece_at(c.get_game(), "e2"), c));
    // Give the selected piece an action, then select another piece
    press_at(c, "e4");
    press_at(c, "d2");
    assert(is_selected(get_piece_at(c.get_game(), "d2"), c));
  }
  /// `F4.2.2` By default, this option is 'No', to accommodate beginners (`R16.3`)
  /// `F4.2.2`: Any other physical contact with a piece, except for clearly accidental contact, shall be considered to be...
  /// `R16.3`: In the 'Laws' screen, there is an option 'Selecting a piece means touching a piece' with the values 'Yes'...
  {
    game_controller c;
    assert(!c.get_touch_move());
    press_at(c, "e2");
    press_at(c, "d2");
    assert(is_selected(get_piece_at(c.get_game(), "d2"), c));
  }
  /// `F4.5` In Conquer Chess, when selecting a piece means touching a piece,
  /// `F4.5`: If none of the pieces touched in accordance with Article 4.3 or Article 4.4 can be moved or captured, the...
  /// a player that has selected a piece that cannot move or capture, may select another piece
  {
    game_controller c;
    c.set_touch_move(true);
    press_at(c, "d1"); // The queen cannot move at the start
    press_at(c, "d2");
    assert(is_selected(get_piece_at(c.get_game(), "d2"), c));
  }
  /// `F4.3.3`: In Conquer Chess, when selecting a piece means touching a piece,
  /// only the first selected piece of his/her own must be moved
  /// `F4.4.1` and `F4.4.3`: In Conquer Chess, when selecting a piece means touching a piece,
  /// a player that has selected his/her king cannot select a rook:
  /// castling is done by giving the selected king the castling action
  {
    game_controller c{game(get_pieces_ready_to_castle())};
    c.set_touch_move(true);
    press_at(c, "e1");
    press_at(c, "h1");
    assert(is_selected(get_piece_at(c.get_game(), "e1"), c));
    assert(!is_selected(get_piece_at(c.get_game(), "h1"), c));
  }
  /// `F4.4.2`: In Conquer Chess, when selecting a piece means touching a piece,
  /// a player that has selected a rook cannot select his/her king,
  /// until he/she has given the rook an action
  {
    game_controller c{game(get_pieces_ready_to_castle())};
    c.set_touch_move(true);
    press_at(c, "h1");
    press_at(c, "e1");
    assert(is_selected(get_piece_at(c.get_game(), "h1"), c));
    assert(!is_selected(get_piece_at(c.get_game(), "e1"), c));
  }
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)


// Tests use literal values, assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rule_6()
{
  // A chess clock with 1 minute per player, where 1 chess move takes 1 second
  chess_clock_options options;
  options.set_use_clock(true);
  options.set_time(clock_time::one_minute);
  // `R15.8`: By default, no chess clock is used
  {
    const game_controller c;
    assert(!c.get_chess_clock().has_value());
  }
  // `F6.6`: At the time determined for the start of the game White's clock is started.
  // `F6.2.5`: In Conquer Chess, White always has its clock running
  // where Black always has its clock running when it is allowed to move
  {
    game_controller c;
    c.set_chess_clock(options, 1.0);
    assert(c.get_chess_clock().has_value());
    c.tick(delta_t(0.5));
    c.tick(delta_t(0.5));
    c.tick(delta_t(0.5));
    c.tick(delta_t(0.5));
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::white), 58.0));
    // Black has to wait one chess move, so its clock runs for one second only
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::black), 59.0));
  }
  // `F6.1`: In Conquer Chess, the chess clock can run for both sides at the same time
  {
    game_controller c;
    c.set_when_to_make_a_move_law(when_to_make_a_move_law::rts);
    c.set_chess_clock(options, 1.0);
    c.tick(delta_t(1.0));
    c.tick(delta_t(1.0));
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::white), 58.0));
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::black), 58.0));
  }
  // `F6.2.1`: with the `classic` law, only the clock of the player that has the move runs
  {
    game_controller c;
    c.set_when_to_make_a_move_law(when_to_make_a_move_law::classic);
    c.set_chess_clock(options, 1.0);
    c.tick(delta_t(0.5));
    c.tick(delta_t(0.5));
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::white), 59.0));
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::black), 60.0));
    c.tick(delta_t(0.5));
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::white), 59.0));
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::black), 59.5));
  }
  // `R15.7`: The increment per move is added to the clock of a player
  // each time he/she gives a piece an action
  {
    chess_clock_options with_increment{options};
    with_increment.set_increment(clock_increment::three_seconds);
    game_controller c;
    c.set_chess_clock(with_increment, 1.0);
    do_select(c, "e2", side::lhs);
    move_cursor_to(c, "e4", side::lhs);
    add_user_input(c, create_press_action_1(side::lhs));
    c.apply_user_inputs_to_game();
    assert(is_about_equal(c.get_chess_clock().value().get_time_left(chess_color::white), 63.0));
  }
  // `R20.7`: When the flag of a player falls, that player loses the game
  {
    game_controller c;
    c.set_chess_clock(options, 100.0); // 1 chess move takes 100 seconds
    c.tick(delta_t(1.0));
    assert(has_flag_fallen(c.get_chess_clock().value(), chess_color::white));
    assert(!has_flag_fallen(c.get_chess_clock().value(), chess_color::black));
    assert(get_winner(c).has_value());
    assert(get_winner(c).value() == chess_color::black);
    assert(!is_draw(c));
  }
  // `R20.7`: ... unless the opponent cannot checkmate (`F6.9`)
  {
    game_controller c{
      game(
        {
          piece(chess_color::white, piece_type::king, square("e1")),
          piece(chess_color::white, piece_type::queen, square("d1")),
          piece(chess_color::black, piece_type::king, square("e8"))
        }
      )
    };
    c.set_chess_clock(options, 100.0);
    c.tick(delta_t(1.0));
    assert(has_flag_fallen(c.get_chess_clock().value(), chess_color::white));
    assert(!get_winner(c).has_value());
    assert(is_draw(c));
  }
  // `R20.7`: ... where two minor pieces can checkmate (`F6.9`)
  {
    game_controller c{
      game(
        {
          piece(chess_color::white, piece_type::king, square("e1")),
          piece(chess_color::black, piece_type::bishop, square("c8")),
          piece(chess_color::black, piece_type::knight, square("b8")),
          piece(chess_color::black, piece_type::king, square("e8"))
        }
      )
    };
    c.set_chess_clock(options, 100.0);
    c.tick(delta_t(1.0));
    assert(get_winner(c).has_value());
    assert(get_winner(c).value() == chess_color::black);
  }
  // `R20.7`: When both flags fall at the same time, the game is a draw (`F6.1.1`)
  {
    game_controller c;
    c.set_when_to_make_a_move_law(when_to_make_a_move_law::rts);
    c.set_chess_clock(options, 100.0);
    c.tick(delta_t(1.0));
    assert(has_flag_fallen(c.get_chess_clock().value(), chess_color::white));
    assert(has_flag_fallen(c.get_chess_clock().value(), chess_color::black));
    assert(!get_winner(c).has_value());
    assert(is_draw(c));
  }
  // A chess clock that is not used
  {
    game_controller c;
    c.set_chess_clock(chess_clock_options(), 1.0);
    assert(!c.get_chess_clock().has_value());
  }
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_real_time()
{
  const chess_color white{chess_color::white};
  const chess_color black{chess_color::black};
  /// `R9.9` Moving a piece takes one chess move, as in regular chess:
  /// `R9.9`: In general, moving a piece takes one chess move, as in regular chess: moving a pawn one square forward...
  /// moving a pawn one square forward takes as long as moving a queen
  /// across the board
  {
    game g(
      {
        piece(white, piece_type::king, square("e1")),
        piece(white, piece_type::queen, square("a1")),
        piece(white, piece_type::pawn, square("h2")),
        piece(black, piece_type::king, square("e8"))
      }
    );
    get_piece_at(g, "a1").add_action(
      piece_action(white, piece_type::queen, piece_action_type::move, square("a1"), square("g7"))
    );
    get_piece_at(g, "h2").add_action(
      piece_action(white, piece_type::pawn, piece_action_type::move, square("h2"), square("h3"))
    );
    g.tick(delta_t(0.75));
    assert(!get_piece_at(g, "g7").get_actions().empty());
    assert(!get_piece_at(g, "h3").get_actions().empty());
    g.tick(delta_t(0.25));
    assert(get_piece_at(g, "g7").get_actions().empty());
    assert(get_piece_at(g, "h3").get_actions().empty());
  }
  /// `R9.12` If multiple pieces attack the same piece,
  /// the attacked piece loses health faster.
  {
    game g(
      {
        piece(white, piece_type::king, square("e1")),
        piece(white, piece_type::rook, square("a1")),
        piece(white, piece_type::rook, square("h7")),
        piece(black, piece_type::king, square("e8")),
        piece(black, piece_type::rook, square("a7"))
      }
    );
    get_piece_at(g, "a1").add_action(
      piece_action(white, piece_type::rook, piece_action_type::attack, square("a1"), square("a7"))
    );
    g.tick(delta_t(0.25));
    const double damage_by_one{1.0 - get_piece_at(g, "a7").get_health()};
    get_piece_at(g, "h7").add_action(
      piece_action(white, piece_type::rook, piece_action_type::attack, square("h7"), square("a7"))
    );
    const double health_before{get_piece_at(g, "a7").get_health()};
    g.tick(delta_t(0.25));
    const double damage_by_two{health_before - get_piece_at(g, "a7").get_health()};
    assert(damage_by_two > damage_by_one);
    /// The piece that started its attack first moves to the square
    tick_until_idle(g);
    assert(get_piece_at(g, "a7").get_color() == white);
    assert(!is_piece_at(g, square("a1")));
    assert(is_piece_at(g, square("h7")));
  }
  /// `R9.13` A move, once started, cannot be stopped or undone,
  /// as in regular chess
  {
    game g;
    piece& pawn{get_piece_at(g, "e2")};
    pawn.add_action(
      piece_action(white, piece_type::pawn, piece_action_type::move, square("e2"), square("e4"))
    );
    g.tick(delta_t(0.25));
    // A new action, like moving one square only, does not stop the move
    get_piece_at(g, "e2").add_action(
      piece_action(white, piece_type::pawn, piece_action_type::move, square("e2"), square("e3"))
    );
    // After one chess move, the first move is done
    g.tick(delta_t(0.75));
    assert(is_piece_at(g, square("e4")));
    assert(!is_piece_at(g, square("e2")));
  }
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

#endif // NDEBUG

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_rules()
{
#ifndef NDEBUG // no tests in release
  test_rule_1_2();
  test_rule_1_2_cc();
  test_rule_1_4_1();
  test_rule_1_5();
  test_rule_2_1();
  test_rule_2_2();
  test_rule_2_3();
  test_rule_3_1();
  test_rule_3_2();
  test_rule_3_3();
  test_rule_3_4();
  test_rule_3_5();
  test_rule_3_6();
  test_rule_3_7();
  test_rule_3_8();
  test_rule_3_8_cc();
  test_rule_3_9();
  test_rule_3_10();
  test_rule_4_3();
  test_rule_6();
  test_rule_3_1_3();
  test_real_time();
#endif // NDEBUG // no tests in release
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

