#include "chess_color.h"
#include "test_game.h"

#include "game.h"
#include "fen_string.h"

#include <cassert>

#ifdef GAME_CONTROLLER_H
#error 'game' must know nothing about 'game_controller'
#endif

/// Test scenarios expressed in chess notation
// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_game_scenarios()
{
#ifndef NDEBUG // no tests in release
  // Game without a white king is won by black (`R9.6`)
  // `R9.6`: The goal of the game is to checkmate the king of the opponent, as in regular chess, or to kill the king of...
  {
    const game g = create_game_from_fen_string(get_fen_string_game_over_white_no_king());
    assert(g.get_winner().has_value());
    assert(g.get_winner().value() == chess_color::black);
  }
  // Game without a black king is won by white (`R9.6`)
  // `R9.6`: The goal of the game is to checkmate the king of the opponent, as in regular chess, or to kill the king of...
  {
    const game g = create_game_from_fen_string(get_fen_string_game_over_black_no_king());
    assert(g.get_winner().has_value());
    assert(g.get_winner().value() == chess_color::white);
  }
  // Game where white is checkmated is won by black (`F1.4.1`, `F5.1.1`, `R9.6`)
  // `F1.4.1`: The player who achieves this goal is said to have 'checkmated' the opponent's king and to have won the...
  // `F5.1.1`: The game is won by the player who has checkmated his/her opponent's king
  // `R9.6`: The goal of the game is to checkmate the king of the opponent, as in regular chess, or to kill the king of...
  {
    const game g = create_game_from_fen_string(get_fen_string_game_over_white_checkmate());
    assert(g.get_winner().has_value());
    assert(g.get_winner().value() == chess_color::black);
  }
  // Game where black is checkmated is won by white (`F1.4.1`, `F5.1.1`, `R9.6`)
  // `F1.4.1`: The player who achieves this goal is said to have 'checkmated' the opponent's king and to have won the...
  // `F5.1.1`: The game is won by the player who has checkmated his/her opponent's king
  // `R9.6`: The goal of the game is to checkmate the king of the opponent, as in regular chess, or to kill the king of...
  {
    const game g = create_game_from_fen_string(get_fen_string_game_over_black_checkmate());
    assert(g.get_winner().has_value());
    assert(g.get_winner().value() == chess_color::white);
  }
#endif // NDEBUG // no tests in release
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
