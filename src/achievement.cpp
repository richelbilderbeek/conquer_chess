#include "achievement.h"

#include "ai.h"
#include "chess_color.h"
#include "game.h"
#include "game_controller.h"
#include "lobby_options.h"
#include "pieces.h"
#include "race.h"
#include "side.h"
#include "starting_position_type.h"

#include <cassert>
#include <cstddef>
#include <string>
#include <vector>

std::vector<achievement> collect_earned_achievements(
  const game_controller& c,
  const starting_position_type t
)
{
  const auto winner{get_winner(c)};
  if (!winner.has_value())
  {
    return {};
  }
  const lobby_options& o{c.get_lobby_options()};
  const side winner_side{o.get_side(winner.value())};
  // Only a human player earns achievements
  if (is_ai(o, winner_side))
  {
    return {};
  }
  // R44.5: win a game
  std::vector<achievement> v{achievement::win_game};
  // R44.6: win a game with each race
  switch (o.get_race(winner.value()))
  {
    case race::classic: v.push_back(achievement::win_with_classic); break;
    case race::rooxx: v.push_back(achievement::win_with_rooxx); break;
    case race::kingdom: v.push_back(achievement::win_with_kingdom); break;
    default:
    case race::spawn:
      assert(o.get_race(winner.value()) == race::spawn);
      v.push_back(achievement::win_with_spawn);
      break;
  }
  // R44.7: win a game of Chess960
  if (t == starting_position_type::chess960)
  {
    v.push_back(achievement::win_chess960);
  }
  // R44.8: checkmate the opponent within 2 minutes of in-game time.
  // A checkmate leaves the king on the board, unlike capturing the king
  const game& g{c.get_game()};
  if (has_king(g.get_pieces(), get_other_color(winner.value()))
    && g.get_in_game_time().get() <= get_fast_checkmate_max_time()
  )
  {
    v.push_back(achievement::fast_checkmate);
  }
  return v;
}

std::vector<achievement> get_all_achievements() noexcept
{
  return {
    achievement::win_game,
    achievement::win_with_classic,
    achievement::win_with_rooxx,
    achievement::win_with_kingdom,
    achievement::win_with_spawn,
    achievement::win_chess960,
    achievement::fast_checkmate
  };
}

std::string get_description(const achievement a) noexcept
{
  switch (a)
  {
    case achievement::win_game: return "Win a game";
    case achievement::win_with_classic: return "Win a game with the Classic race";
    case achievement::win_with_rooxx: return "Win a game with the Rooxx race";
    case achievement::win_with_kingdom: return "Win a game with the Kingdom race";
    case achievement::win_with_spawn: return "Win a game with the Spawn race";
    case achievement::win_chess960: return "Win a game of Chess960";
    default:
    case achievement::fast_checkmate:
      assert(a == achievement::fast_checkmate);
      return "Checkmate the opponent within 2 minutes";
  }
}

double get_fast_checkmate_max_time() noexcept
{
  // One unit of in-game time is one second at normal game speed
  constexpr double two_minutes{120.0};
  return two_minutes;
}

void test_achievement()
{
#ifndef NDEBUG
  // Each achievement has a unique API name, human name and description
  {
    const auto all{get_all_achievements()};
    for (std::size_t i{0}; i != all.size(); ++i)
    {
      assert(!get_description(all[i]).empty());
      for (std::size_t j{i + 1}; j != all.size(); ++j)
      {
        assert(to_steam_api_name(all[i]) != to_steam_api_name(all[j]));
        assert(to_human_str(all[i]) != to_human_str(all[j]));
        assert(get_description(all[i]) != get_description(all[j]));
      }
    }
  }
  // No winner, no achievements
  {
    const game_controller c;
    assert(collect_earned_achievements(c, starting_position_type::standard).empty());
  }
#endif // NDEBUG
}

std::string to_human_str(const achievement a) noexcept
{
  switch (a)
  {
    case achievement::win_game: return "Conqueror";
    case achievement::win_with_classic: return "Classic conqueror";
    case achievement::win_with_rooxx: return "Rooxx conqueror";
    case achievement::win_with_kingdom: return "Kingdom conqueror";
    case achievement::win_with_spawn: return "Spawn conqueror";
    case achievement::win_chess960: return "Chess960 conqueror";
    default:
    case achievement::fast_checkmate:
      assert(a == achievement::fast_checkmate);
      return "Blitz";
  }
}

std::string to_steam_api_name(const achievement a) noexcept
{
  switch (a)
  {
    case achievement::win_game: return "ACH_WIN_GAME";
    case achievement::win_with_classic: return "ACH_WIN_CLASSIC";
    case achievement::win_with_rooxx: return "ACH_WIN_ROOXX";
    case achievement::win_with_kingdom: return "ACH_WIN_KINGDOM";
    case achievement::win_with_spawn: return "ACH_WIN_SPAWN";
    case achievement::win_chess960: return "ACH_WIN_CHESS960";
    default:
    case achievement::fast_checkmate:
      assert(a == achievement::fast_checkmate);
      return "ACH_FAST_CHECKMATE";
  }
}
