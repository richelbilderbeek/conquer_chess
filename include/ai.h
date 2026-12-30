#ifndef AI_H
#define AI_H

#include "chess_color.h"
#include "game_controller.h"
#include "lobby_options.h"
#include "piece_action.h"
#include "side.h"

#include <random>

/// Is a player an AI opponent, because his/her name is 'AI'? (R35.4)
bool is_ai(const lobby_options& o, const side s);

/// Is a player ready in the lobby, after a change in the lobby?
/// An AI opponent always is (R19.25), a human player is not (R19.14)
bool is_ready_after_change(const lobby_options& o, const side s);

/// Let the AI of a color do one random action, if it can (R35.2).
/// Returns true if an action is done
/// Let the AI add an action to a piece.
/// When castling, the rook gets an action too (R40.4)
void add_ai_action(game_controller& c, const piece_action& action);

/// Let the AI do an action, following its simple rules (R35.2):
/// a piece of low value attacks a piece of higher value (R35.6),
/// else it does a random action.
/// Returns true if an action was added
bool do_ai_action(game_controller& c, const chess_color color, std::default_random_engine& rng);

bool do_random_ai_action(game_controller& c, const chess_color color, std::default_random_engine& rng);

/// Let each AI opponent do a random action, if none of its pieces is busy (R35.1)
void tick_ai(game_controller& c, std::default_random_engine& rng);

/// Test the functions in this file
void test_ai();

#endif // AI_H
