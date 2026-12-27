#ifndef PIECE_ACTION_TYPE_H
#define PIECE_ACTION_TYPE_H

#include <iosfwd>
#include <vector>
#include "piece_type.h"

#include <string>

/// The type of actions a piece can do.
enum class piece_action_type
{
  attack, // a regular attack, not en-passant
  attack_en_passant, // a special type of attack
  castle_kingside,
  castle_queenside,
  move,
  promote_to_bishop,
  promote_to_knight,
  promote_to_queen,
  promote_to_rook,
  select,   // select and unselect are valid piece action,
  unselect  // as the GUI can suggest these as the default (piece) action
};

/// Get all the \link{piece_action_type}s
std::vector<piece_action_type> get_all_piece_action_types() noexcept;

/// Test the piece_action_type functions
/// Get the filename of the image of a piece action type.
/// Piece action types that look the same share an image,
/// so that no image is stored twice (R4.9)
std::string get_image_filename(const piece_action_type t) noexcept;

/// The action to promote to a piece type, such as 'promote_to_queen' for a queen
piece_action_type to_promotion_action_type(const piece_type t);

/// Is the action a promotion, such as 'promote_to_queen'?
bool is_promotion(const piece_action_type t) noexcept;

void test_piece_action_type();

/// Convert to short, human-readable, string
std::string to_human_str(const piece_action_type t) noexcept;

/// Convert to string
std::string to_str(const piece_action_type t) noexcept;

std::ostream& operator<<(std::ostream& os, const piece_action_type& p) noexcept;


#endif // PIECE_ACTION_TYPE_H
