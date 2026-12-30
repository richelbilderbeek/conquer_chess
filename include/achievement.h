#ifndef ACHIEVEMENT_H
#define ACHIEVEMENT_H

#include "ccfwd.h"
#include "starting_position_type.h"

#include <string>
#include <vector>

/// A Steam achievement (R44)
enum class achievement
{
  win_game,         // R44.5
  win_with_classic, // R44.6
  win_with_rooxx,   // R44.6
  win_with_kingdom, // R44.6
  win_with_spawn,   // R44.6
  win_chess960,     // R44.7
  fast_checkmate    // R44.8
};

/// Collect the achievements earned in a game that has a winner (R44.5 to R44.8).
/// Only a human player earns achievements, not an AI
std::vector<achievement> collect_earned_achievements(
  const game_controller& c,
  const starting_position_type t
);

/// Get all achievements
std::vector<achievement> get_all_achievements() noexcept;

/// Get the description of an achievement, as entered in Steamworks (R44.9)
std::string get_description(const achievement a) noexcept;

/// The maximum in-game time for a fast checkmate (R44.8): 2 minutes
double get_fast_checkmate_max_time() noexcept;

/// Test this module
void test_achievement();

/// Get the name of an achievement, as shown to the player and entered in Steamworks (R44.9)
std::string to_human_str(const achievement a) noexcept;

/// Get the API name of an achievement, as entered in Steamworks (R44.9),
/// e.g. 'ACH_WIN_GAME'
std::string to_steam_api_name(const achievement a) noexcept;

#endif // ACHIEVEMENT_H
