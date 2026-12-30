#include "ai.h"
#include "castling_type.h"

#include "chess_color.h"
#include "game.h"
#include "game_controller.h"
#include "lobby_options.h"
#include "piece.h"
#include "piece_action.h"
#include "piece_type.h"
#include "piece_action_type.h"
#include "side.h"
#include "when_to_make_a_move_law.h"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iterator>
#include <random>
#include <vector>

bool is_ai(const lobby_options& o, const side s)
{
  // R35.4: the name 'AI' means an AI opponent
  return o.get_name(s) == "AI";
}

bool is_ready_after_change(const lobby_options& o, const side s)
{
  // R19.25: when the name of a player is set to 'AI', that player is ready
  return is_ai(o, s);
}

void add_ai_action(game_controller& c, const piece_action& action)
{
  if (action.get_action_type() == piece_action_type::castle_kingside
    || action.get_action_type() == piece_action_type::castle_queenside
  )
  {
    // R40.4: the rook castles too
    start_castling(
      c.get_game(),
      action.get_from(),
      action.get_action_type() == piece_action_type::castle_kingside ? castling_type::king_side : castling_type::queen_side
    );
    return;
  }
  get_piece_at(c.get_game(), action.get_from()).add_action(action);
}

bool do_random_ai_action(game_controller& c, const chess_color color, std::default_random_engine& rng)
{
  // R35.2: a random move, by a piece that is not busy
  if (!can_move_now(c, color))
  {
    return false;
  }
  const auto all_actions{collect_all_piece_actions(c.get_game(), color)};
  std::vector<piece_action> actions;
  std::copy_if(
    std::begin(all_actions),
    std::end(all_actions),
    std::back_inserter(actions),
    [&c](const piece_action& a) { return get_piece_at(c.get_game(), a.get_from()).get_actions().empty(); }
  );
  if (actions.empty())
  {
    return false;
  }
  std::uniform_int_distribution<std::size_t> distribution(0, actions.size() - 1);
  const piece_action& action{actions[distribution(rng)]};
  add_ai_action(c, action);
  return true;
}

bool do_ai_action(game_controller& c, const chess_color color, std::default_random_engine& rng)
{
  // R35.2: the current AI opponent has some simple rules,
  // and does a random move when no rule applies
  if (!can_move_now(c, color))
  {
    return false;
  }
  // R35.6: always use a piece of low value to attack a piece of higher value
  const auto all_actions{collect_all_piece_actions(c.get_game(), color)};
  std::vector<piece_action> attacks;
  std::copy_if(
    std::begin(all_actions),
    std::end(all_actions),
    std::back_inserter(attacks),
    [&c](const piece_action& a)
    {
      return a.get_action_type() == piece_action_type::attack
        && get_piece_at(c.get_game(), a.get_from()).get_actions().empty()
        && is_piece_at(c.get_game(), a.get_to())
        && get_piece_value(a.get_piece_type()) < get_piece_value(get_piece_at(c.get_game(), a.get_to()).get_type())
      ;
    }
  );
  if (!attacks.empty())
  {
    // Attack the piece of the highest value
    const auto best{
      std::max_element(
        std::begin(attacks),
        std::end(attacks),
        [&c](const piece_action& lhs, const piece_action& rhs)
        {
          return get_piece_value(get_piece_at(c.get_game(), lhs.get_to()).get_type())
            < get_piece_value(get_piece_at(c.get_game(), rhs.get_to()).get_type())
          ;
        }
      )
    };
    add_ai_action(c, *best);
    return true;
  }
  return do_random_ai_action(c, color, rng);
}

void tick_ai(game_controller& c, std::default_random_engine& rng)
{
  // R35.1: each AI opponent moves when none of its pieces is busy
  for (const auto s: get_all_sides())
  {
    if (!is_ai(c.get_lobby_options(), s))
    {
      continue;
    }
    const chess_color color{c.get_lobby_options().get_color(s)};
    const auto& pieces{c.get_game().get_pieces()};
    const bool is_busy{
      std::any_of(
        std::begin(pieces),
        std::end(pieces),
        [color](const piece& p) { return p.get_color() == color && !p.get_actions().empty(); }
      )
    };
    if (!is_busy)
    {
      do_ai_action(c, color, rng);
    }
  }
}

// Tests use literal values, and fixed seeds to be reproducible: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,cert-msc32-c,cert-msc51-cpp)
void test_ai()
{
#ifndef NDEBUG
  // Under the 'classic' law, black cannot move at the start
  {
    game_controller c;
    c.set_when_to_make_a_move_law(when_to_make_a_move_law::classic);
    std::default_random_engine rng(42);
    assert(!do_random_ai_action(c, chess_color::black, rng));
  }
  // When all pieces that can move are busy, the AI does nothing
  {
    game_controller c;
    std::default_random_engine rng(42);
    int n_actions{0};
    while (do_random_ai_action(c, chess_color::white, rng))
    {
      ++n_actions;
      assert(n_actions < 100);
    }
    assert(n_actions > 0);
  }
#endif // NDEBUG
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,cert-msc32-c,cert-msc51-cpp)
