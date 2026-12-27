#include "message.h"
#include "in_game_time.h"
#include "square.h"
#include "chess_color.h"
#include "message_type.h"
#include "piece_type.h"

#include <cassert>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>

message::message(
  const message_type set,
  const chess_color c,
  const piece_type pc
) : m_message_type{set},
    m_chess_color{c},
    m_piece_type{pc}
{

}

std::vector<message> get_all_messages() noexcept
{
  std::vector<message> v;

  const auto mts{get_all_message_types()};
  const std::vector<chess_color> cs{get_all_chess_colors()};
  const std::vector<piece_type> pts{get_all_piece_types()};
  v.reserve(mts.size() * cs.size() * pts.size());
  for (const auto mt: mts)
  {
    for (const auto c: cs)
    {
      for (const auto pt: pts)
      {
        v.emplace_back(mt, c, pt);
      }
    }
  }
  return v;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_message()
{
#ifndef NDEBUG
  // message::message and message::get_x
  {
    const message_type mt{message_type::start_attack};
    const chess_color c{chess_color::black};
    const piece_type pt{piece_type::bishop};
    const message m(mt, c, pt);
    assert(m.get_color() == c);
    assert(m.get_piece_type() == pt);
    assert(m.get_message_type() == mt);
  }
  // `R20.6`: In the log of the 'Game' screen, a move that starts is shown in chess notation,
  // after the time in chess moves
  {
    message m(message_type::start_move, chess_color::white, piece_type::pawn);
    m.set_move(square("e2"), square("e4"), in_game_time(0.1));
    assert(to_str(m) == "0.1 e4");
    message n(message_type::start_move, chess_color::white, piece_type::knight);
    n.set_move(square("g1"), square("f3"), in_game_time(1.2));
    assert(to_str(n) == "1.2 Nf3");
    message a(message_type::start_attack, chess_color::white, piece_type::pawn);
    a.set_move(square("e4"), square("d5"), in_game_time(2.0));
    assert(to_str(a) == "2.0 exd5");
    message b(message_type::start_attack, chess_color::black, piece_type::bishop);
    b.set_move(square("c5"), square("f2"), in_game_time(2.5));
    assert(to_str(b) == "2.5 Bxf2");
    message e(message_type::start_en_passant_attack, chess_color::white, piece_type::pawn);
    e.set_move(square("e5"), square("d6"), in_game_time(3.0));
    assert(to_str(e) == "3.0 exd6 e.p.");
    message k(message_type::start_castling_kingside, chess_color::white, piece_type::king);
    k.set_move(square("e1"), square("g1"), in_game_time(3.5));
    assert(to_str(k) == "3.5 0-0");
    message q(message_type::start_castling_queenside, chess_color::black, piece_type::king);
    q.set_move(square("e8"), square("c8"), in_game_time(4.0));
    assert(to_str(q) == "4.0 0-0-0");
    message queen(message_type::start_move, chess_color::white, piece_type::queen);
    queen.set_move(square("d1"), square("h5"), in_game_time(0.5));
    assert(to_str(queen) == "0.5 Qh5");
    message rook(message_type::start_attack, chess_color::black, piece_type::rook);
    rook.set_move(square("a8"), square("a2"), in_game_time(5.0));
    assert(to_str(rook) == "5.0 Rxa2");
    // A message that is not about a move that starts is not shown in chess notation
    message done(message_type::done, chess_color::white, piece_type::pawn);
    done.set_move(square("e2"), square("e4"), in_game_time(1.0));
    assert(to_chess_notation(done).empty());
  }
  // to_str
  {
    assert(!to_str(message(message_type::cannot, chess_color::white, piece_type::king)).empty());
    assert(!to_str(message(message_type::select, chess_color::white, piece_type::king)).empty());
    assert(!to_str(message(message_type::unselect, chess_color::white, piece_type::king)).empty());
    assert(!to_str(message(message_type::start_move, chess_color::white, piece_type::king)).empty());
    assert(!to_str(message(message_type::start_attack, chess_color::white, piece_type::king)).empty());
  }
  // to_str, all
  {
    for (const auto& message: get_all_messages())
    {
      assert(!to_str(message).empty());
    }
  }
  // operator<<
  {
    std::stringstream s;
    s << message(message_type::cannot, chess_color::white, piece_type::king);
    assert(!s.str().empty());
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

void message::set_move(const square& from, const square& to, const in_game_time& t)
{
  m_from = from;
  m_to = to;
  m_time = t;
}

namespace
{
/// The letter of a piece in chess notation, such as 'N' for a knight,
/// which is empty for a pawn
std::string to_notation_str(const piece_type t) noexcept
{
  switch (t)
  {
    case piece_type::king: return "K";
    case piece_type::queen: return "Q";
    case piece_type::rook: return "R";
    case piece_type::bishop: return "B";
    case piece_type::knight: return "N";
    default:
    case piece_type::pawn:
      assert(t == piece_type::pawn);
      return "";
  }
}
} // namespace

std::string to_chess_notation(const message& m)
{
  const auto maybe_from{m.get_from()};
  const auto maybe_to{m.get_to()};
  const auto maybe_time{m.get_time()};
  if (!maybe_from.has_value() || !maybe_to.has_value() || !maybe_time.has_value())
  {
    return "";
  }
  std::stringstream s;
  s << std::fixed << std::setprecision(1) << maybe_time.value().get() << ' ';
  const std::string from{to_str(maybe_from.value())};
  const std::string to{to_str(maybe_to.value())};
  const std::string piece{to_notation_str(m.get_piece_type())};
  switch (m.get_message_type())
  {
    case message_type::start_move: s << piece << to; break;
    case message_type::start_attack:
      s << (m.get_piece_type() == piece_type::pawn ? from.substr(0, 1) : piece) << 'x' << to;
      break;
    case message_type::start_en_passant_attack: s << from.substr(0, 1) << 'x' << to << " e.p."; break;
    case message_type::start_castling_kingside: s << "0-0"; break; // FC.13.1
    case message_type::start_castling_queenside: s << "0-0-0"; break; // FC.13.2
    case message_type::cannot:
    case message_type::done:
    case message_type::offer_draw:
    case message_type::select:
    case message_type::unselect:
      return "";
  }
  // FC.13.4: '+' for check, FC.13.5: '#' for checkmate
  if (m.get_check_type() == check_type::check)
  {
    s << '+';
  }
  else if (m.get_check_type() == check_type::checkmate)
  {
    s << '#';
  }
  return s.str();
}

std::string to_str(const message& m) noexcept
{
  // R20.6: a move that starts is shown in chess notation
  if (const std::string notation{to_chess_notation(m)}; !notation.empty())
  {
    return notation;
  }
  std::stringstream s;
  switch (m.get_message_type())
  {
    case message_type::cannot:
      s << m.get_color() << " " << m.get_piece_type() << " cannot do that";
      break;
    case message_type::done:
      s << m.get_color() << " " << m.get_piece_type() << " is done";
      break;
    case message_type::offer_draw:
      // FC.12: the offer of a draw is marked as (=)
      s << m.get_color() << " offers a draw (=)";
      break;
    case message_type::select:
      s << m.get_color() << " " << m.get_piece_type() << " selected";
      break;
    case message_type::start_castling_kingside:
      s << m.get_color() << " " << m.get_piece_type() << " starts castling kingside";
      break;
    case message_type::start_castling_queenside:
      s << m.get_color() << " " << m.get_piece_type() << " starts castling queenside";
      break;
    case message_type::start_move:
      s << m.get_color() << " " << m.get_piece_type() << " starts moving";
      break;
    case message_type::start_attack:
      s << m.get_color() << " " << m.get_piece_type() << " starts attacking";
      break;
    case message_type::start_en_passant_attack:
      s << m.get_color() << " " << m.get_piece_type() << " starts attacking en passant";
      break;
    default:
    case message_type::unselect:
      assert(m.get_message_type() == message_type::unselect);
      s << m.get_color() << " " << m.get_piece_type() << " unselected";
      break;
  }
  return s.str();
}

std::ostream& operator<<(std::ostream& os, const message& m) noexcept
{
  os << to_str(m);
  return os;
}
