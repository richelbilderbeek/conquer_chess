#ifndef MESSAGE_TYPE_H
#define MESSAGE_TYPE_H

#include <iosfwd>
#include <string>
#include <vector>

/// The type of a message.
enum class message_type
{
  cannot,
  done,
  offer_draw,
  select,
  start_attack,
  start_en_passant_attack,
  start_castling_kingside,
  start_castling_queenside,
  start_move,
  unselect
};

/// Get all the message_type values
std::vector<message_type> get_all_message_types() noexcept;

/// Test this class and its free functions
void test_message_type();

std::string to_str(const message_type t) noexcept;

std::string to_str(const std::vector<message_type>& message_types) noexcept;

std::ostream& operator<<(std::ostream& os, const message_type t) noexcept;

#endif // MESSAGE_TYPE_H
