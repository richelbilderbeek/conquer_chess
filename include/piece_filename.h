#ifndef PIECE_FILENAME_H
#define PIECE_FILENAME_H

#include "chess_color.h"
#include "piece_type.h"
#include "race.h"

#include <string>

/// The filename of the image of a piece, as used in the game (R37.4)
std::string get_piece_filename(race r, chess_color color, piece_type type);

#endif // PIECE_FILENAME_H
