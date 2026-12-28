#include "web_game.h"

#include <string>

web_game::web_game() {}

bool web_game::do_action(const std::string&, const std::string&) { return false; }

std::string web_game::get_state() const { return ""; }

std::string web_game::get_targets(const std::string&) const { return ""; }

void web_game::tick(double) {}
