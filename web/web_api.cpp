// The functions that the web page of the online version calls (R39).
// This file is compiled to WebAssembly by a CI script, together with
// the game logic in src: the repository holds no WebAssembly code (R39.2)
#include "web_game.h"

#include <memory>
#include <string>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

namespace {

/// The game being played
std::unique_ptr<web_game> the_game{std::make_unique<web_game>()};

/// The last text returned, which must outlive the call
std::string last_text;

} // namespace

extern "C" {

/// Start a new game
EMSCRIPTEN_KEEPALIVE void cc_new_game()
{
  the_game = std::make_unique<web_game>();
}

/// Let time pass, in chess moves
EMSCRIPTEN_KEEPALIVE void cc_tick(double dt)
{
  the_game->tick(dt);
}

/// Do an action of the player, such as 'e2' to 'e4'. Returns 1 if valid
EMSCRIPTEN_KEEPALIVE int cc_do_action(const char* from, const char* to)
{
  return the_game->do_action(from, to) ? 1 : 0;
}

/// The state of the game, as JSON
EMSCRIPTEN_KEEPALIVE const char* cc_get_state()
{
  last_text = the_game->get_state();
  return last_text.c_str();
}

/// The squares the piece of the player at a square can go to, as JSON
EMSCRIPTEN_KEEPALIVE const char* cc_get_targets(const char* from)
{
  last_text = the_game->get_targets(from);
  return last_text.c_str();
}

} // extern "C"
