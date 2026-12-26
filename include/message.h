#ifndef MESSAGE_H
#define MESSAGE_H

#include "message_type.h"
#include "chess_color.h"
#include "piece_type.h"
#include "square.h"
#include "in_game_time.h"

#include <iosfwd>
#include <vector>

/// A message.
///
/// A message, such as 'a white pawn has been captured'.
class message
{
public:
  explicit message(
    const message_type set,
    const chess_color c,
    const piece_type pc
  );
  auto get_message_type() const noexcept { return m_message_type; }
  auto get_color() const noexcept { return m_chess_color; }
  auto get_piece_type() const noexcept { return m_piece_type; }

  /// Set the squares and the time of the move this message is about (R20.6)
  void set_move(const square& /* from */, const square& /* to */, const in_game_time& /* t */) { }
  private:

  message_type m_message_type;
  chess_color m_chess_color;
  piece_type m_piece_type;
};

/// Create all possible messages
std::vector<message> get_all_messages() noexcept;

/// Test this class and its free functions
void test_message();

std::string to_str(const message& m) noexcept;

std::ostream& operator<<(std::ostream& os, const message& m) noexcept;

#endif // MESSAGE_H
