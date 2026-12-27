#include "ai.h"

bool is_ai(const lobby_options&, const side) { return false; }
bool do_random_ai_action(game_controller&, const chess_color, std::default_random_engine&) { return false; }
void tick_ai(game_controller&, std::default_random_engine&) {}
void test_ai() {}
