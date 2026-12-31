#include "balance.h"

#include "chess_color.h"
#include "delta_t.h"
#include "game.h"
#include "piece.h"
#include "piece_action.h"
#include "piece_action_type.h"
#include "piece_type.h"
#include "race.h"
#include "square.h"

#include <algorithm>
#include <cassert>
#include <vector>

fight_result simulate_pawn_fight(const race white_race, const race black_race)
{
  game g(
    std::vector<piece>{
      piece(chess_color::white, piece_type::king, square("a1"), white_race),
      piece(chess_color::white, piece_type::pawn, square("e4"), white_race),
      piece(chess_color::black, piece_type::pawn, square("d5"), black_race),
      piece(chess_color::black, piece_type::king, square("h8"), black_race)
    }
  );
  get_piece_at(g, square("e4")).add_action(
    piece_action(chess_color::white, piece_type::pawn, piece_action_type::attack, square("e4"), square("d5"))
  );
  get_piece_at(g, square("d5")).add_action(
    piece_action(chess_color::black, piece_type::pawn, piece_action_type::attack, square("d5"), square("e4"))
  );
  const auto is_pawn_of{
    [&g](const chess_color c)
    {
      const auto& pieces{g.get_pieces()};
      return std::find_if(
        std::begin(pieces), std::end(pieces),
        [c](const piece& p) { return p.get_color() == c && p.get_type() == piece_type::pawn; }
      );
    }
  };
  const delta_t dt(0.01);
  // The fight ends when at least one pawn is captured
  while (is_pawn_of(chess_color::white) != std::end(g.get_pieces())
    && is_pawn_of(chess_color::black) != std::end(g.get_pieces())
  )
  {
    g.tick(dt);
  }
  fight_result r;
  for (const auto c: { chess_color::white, chess_color::black })
  {
    const auto survivor{is_pawn_of(c)};
    if (survivor != std::end(g.get_pieces()))
    {
      const piece& p{*survivor};
      r.m_winner = c;
      const double max{get_max_health(p.get_race()) + get_max_shield(p.get_race())};
      const double shield{p.get_race() == race::rooxx ? p.get_shield() : 0.0};
      r.m_f_left = (p.get_health() + shield) / max;
    }
  }
  return r;
}

void test_balance()
{
#ifndef NDEBUG
  // Two pawns of the same race kill each other at the same moment
  {
    const auto r{simulate_pawn_fight(race::classic, race::classic)};
    assert(!r.m_winner.has_value());
  }
  constexpr double max_f_left{0.01};
  for (const auto a: get_all_races())
  {
    for (const auto b: get_all_races())
    {
      // R41.8: When two unprotected fresh pawns of two races encounter each other,
      // a mutual 1-on-1 fight between the two pawns must be close,
      // i.e. the one pawn that survives only does so barely: with at most 1% left
      const auto r{simulate_pawn_fight(a, b)};
      assert(r.m_f_left <= max_f_left);
    }
  }
#endif // NDEBUG
}
