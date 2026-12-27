#ifndef MESSAGE_H
#define MESSAGE_H

#include "message_type.h"
#include "chess_color.h"
#include "piece_type.h"
#include "square.h"
#include "in_game_time.h"

#include <iosfwd>
#include <optional>
#include <vector>

/// A message.
///
/// A message, such as 'a white pawn has been captured'.
/// Does a move give check or checkmate, as shown in the game log (FC.13.4, FC.13.5)
enum class check_type { none, check, checkmate };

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
  void set_move(const square& from, const square& to, const in_game_time& t);

  /// The square the piece moves from, if known
  const auto& get_from() const noexcept { return m_from; }

  /// The square the piece moves to, if known
  const auto& get_to() const noexcept { return m_to; }

  /// The time the move starts, if known
  const auto& get_time() const noexcept { return m_time; }

  /// Does the move give check or checkmate? (FC.13.4, FC.13.5)
  auto get_check_type() const noexcept { return m_check_type; }

  /// Set if the move gives check or checkmate (FC.13.4, FC.13.5)
  void set_check_type(const check_type t) noexcept { m_check_type = t; }
  private:

  message_type m_message_type;
  chess_color m_chess_color;
  piece_type m_piece_type;
  std::optional<square> m_from;
  std::optional<square> m_to;
  std::optional<in_game_time> m_time;
  check_type m_check_type{check_type::none};
};

/// Create all possible messages
std::vector<message> get_all_messages() noexcept;

/// Test this class and its free functions
void test_message();

std::string to_str(const message& m) noexcept;

/// Convert a message about a move that starts to chess notation,
/// after the time in chess moves, such as '0.1 e4' (R20.6).
/// Returns an empty string if the message is not about a move that starts,
/// or if the squares and time of the move are unknown
std::string to_chess_notation(const message& m);

std::ostream& operator<<(std::ostream& os, const message& m) noexcept;

#endif // MESSAGE_H
