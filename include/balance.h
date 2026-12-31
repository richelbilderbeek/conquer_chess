#ifndef BALANCE_H
#define BALANCE_H

#include "chess_color.h"
#include "race.h"

#include <optional>

/// The result of a fight between two pieces
struct fight_result
{
  /// The color of the piece that survived, if any
  std::optional<chess_color> m_winner;

  /// The fraction of health (and shield, for Rooxx) the survivor has left,
  /// from 0.0 (none) to 1.0 (all)
  double m_f_left{0.0};
};

/// Let two fresh, unprotected pawns fight each other 1-on-1:
/// a white pawn of race `white_race` on e4
/// and a black pawn of race `black_race` on d5,
/// that start attacking each other at the same time (R41.8)
fight_result simulate_pawn_fight(const race white_race, const race black_race);

/// Test the balance functions
void test_balance();

#endif // BALANCE_H
