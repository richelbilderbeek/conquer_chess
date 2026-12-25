#include "game_log.h"

#include "chess_color.h"
#include "message.h"
#include "message_type.h"
#include "piece_type.h"

#include <SFML/System/Sleep.hpp>
#include <SFML/System/Time.hpp>
#include <algorithm>
#include <cassert>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>

game_log::game_log(const double display_time_secs)
  : m_display_time_secs{display_time_secs}
{
  assert(m_display_time_secs >= 0.0);
}

void game_log::add_message(
  const message& m
) noexcept
{
  const std::pair<elapsed_time_secs, message> p{
    0.001 * m_clock.getElapsedTime().asMilliseconds(),
    m
  };
  m_timed_messages.push_back(p);
}

std::string get_last_log_messages(
  const game_log& l,
  const chess_color color
) noexcept
{
  return l.get_last_messages(color);
}

std::string game_log::get_last_messages(const chess_color color) const
{
  std::stringstream s;
  for (const auto& m: m_timed_messages)
  {
    if (m.second.get_color() != color)
    {
      continue;
    }
    s << m.second << '\n';
  }
  std::string t{s.str()};
  if (t.empty())
  {
    return t;
  }
  t.pop_back(); // Remove newline
  return t;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_log()
{
#ifndef NDEBUG
  // log::log
  {
    const game_log l(0.00001);
    assert(l.get_last_messages(chess_color::black).empty());
    assert(l.get_last_messages(chess_color::white).empty());
  }
  // log::add_message
  {
    game_log l(0.001);
    l.add_message(message(message_type::select, chess_color::white, piece_type::pawn));
    assert(l.get_last_messages(chess_color::black).empty());
    assert(!l.get_last_messages(chess_color::white).empty());
  }
  // log::get_last_messages: messages expire
  {
    game_log l(0.001);
    l.add_message(message(message_type::select, chess_color::white, piece_type::pawn));
    assert(l.get_last_messages(chess_color::black).empty());
    assert(!l.get_last_messages(chess_color::white).empty());
    sf::sleep(sf::milliseconds(3));
    l.tick();
    assert(l.get_last_messages(chess_color::white).empty());
  }
  // get_last_log_messages
  {
    const game_log l(0.001);
    assert(get_last_log_messages(l, chess_color::black).empty());
    assert(get_last_log_messages(l, chess_color::white).empty());
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

void game_log::tick()
{
  const double now_secs{
    0.001 * m_clock.getElapsedTime().asMilliseconds()
  };
  m_timed_messages.erase(
    std::remove_if(
      std::begin(m_timed_messages),
      std::end(m_timed_messages),
      [this, now_secs](const auto& p)
      {
        return now_secs - p.first > m_display_time_secs;
      }
    ),
    std::end(m_timed_messages)
  );
}
