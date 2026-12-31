#ifndef DRAW_BOARD_H
#define DRAW_BOARD_H

#ifndef LOGIC_ONLY

#include "ccfwd.h"

#include "piece.h"
#include "screen_rect.h"

#include <SFML/Graphics/Color.hpp>

#include <vector>

/// Draw the pieces
void draw_pieces(
  const game_controller& c,
  const board_layout& layout,
  const bool indicate_protectedness
);

/// Draw the squares of a chessboard at the window target rectangle's location
void draw_squares(
  const board_layout& layout,
  const bool semi_transparent = true
);

/// Show the pieces' health bars on-screen
void draw_unit_health_bars(
  const game& g,
  const board_layout& bl
);

/// Show the paths the units are taking on-screen
void draw_unit_paths(
  const std::vector<piece>& pieces,
  const board_layout& layout
);

/// The orange color of the symbol that shows a piece has an increased attack speed (R43.13)
sf::Color get_increased_attack_speed_color() noexcept;

/// Draw crossed swords, to show a piece has an increased attack speed (R43.13)
void draw_crossed_swords(const screen_rect& r, const sf::Color& c);

/// Draw a 'fast forward' symbol, to show a piece has an increased movement speed (R43.14)
void draw_fast_forward(const screen_rect& r, const sf::Color& c);

/// Draw a plus symbol, such as to show a piece regenerates its health (R43.11)
void draw_plus(const screen_rect& r, const sf::Color& c);

#endif // LOGIC_ONLY

#endif // DRAW_BOARD_H
