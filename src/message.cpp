#include "message.h"
#include "chess_color.h"
#include "message_type.h"
#include "piece_type.h"

#include <cassert>
#include <iostream>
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
    assert(to_str(k) == "3.5 O-O");
    message q(message_type::start_castling_queenside, chess_color::black, piece_type::king);
    q.set_move(square("e8"), square("c8"), in_game_time(4.0));
    assert(to_str(q) == "4.0 O-O-O");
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

std::string to_str(const message& m) noexcept
{
  std::stringstream s;
  switch (m.get_message_type())
  {
    case message_type::cannot:
      s << m.get_color() << " " << m.get_piece_type() << " cannot do that";
      break;
    case message_type::done:
      s << m.get_color() << " " << m.get_piece_type() << " is done";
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
