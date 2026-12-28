#include "web_game.h"

#include "ai.h"
#include "chess_color.h"
#include "delta_t.h"
#include "game.h"
#include "game_controller.h"
#include "lobby_options.h"
#include "piece.h"
#include "piece_action.h"
#include "piece_action_type.h"
#include "piece_type.h"
#include "race.h"
#include "side.h"
#include "square.h"

#include <algorithm>
#include <iterator>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {

/// The lobby options of the online version (R39.4):
/// the player plays white, the AI opponent plays black
lobby_options create_web_lobby_options()
{
  lobby_options o;
  o.set_name("Player", side::lhs);
  o.set_color(chess_color::white, side::lhs);
  o.set_race(race::kingdom, side::lhs);
  o.set_name("AI", side::rhs);
  o.set_color(chess_color::black, side::rhs);
  o.set_race(race::spawn, side::rhs);
  return o;
}

/// Can the player do this kind of action by clicking two squares?
/// Promotions to other pieces than a queen are not offered, to keep the clicks simple
bool is_clickable(const piece_action_type t) noexcept
{
  return t != piece_action_type::select
    && t != piece_action_type::unselect
    && t != piece_action_type::promote_to_bishop
    && t != piece_action_type::promote_to_knight
    && t != piece_action_type::promote_to_rook;
}

/// The actions the player can do with the piece at a square, by clicking
std::vector<piece_action> collect_clickable_actions(const game_controller& c, const std::string& from)
{
  const chess_color player_color{c.get_lobby_options().get_color(side::lhs)};
  const square from_square(from);
  if (!is_piece_at(c.get_game(), from_square)
    || get_piece_at(c.get_game(), from_square).get_color() != player_color
  )
  {
    return {};
  }
  const auto all_actions{collect_all_piece_actions(c.get_game(), player_color)};
  std::vector<piece_action> actions;
  std::copy_if(
    std::begin(all_actions),
    std::end(all_actions),
    std::back_inserter(actions),
    [&from_square](const piece_action& a) { return a.get_from() == from_square && is_clickable(a.get_action_type()); }
  );
  return actions;
}

/// The winner as text: 'white', 'black', 'draw', or empty if the game is still going on
std::string get_winner_str(const game_controller& c)
{
  const auto winner{get_winner(c)};
  if (winner.has_value())
  {
    return to_str(winner.value());
  }
  return is_draw(c) ? "draw" : "";
}

} // namespace

web_game::web_game(const game& g, const unsigned int seed)
  : m_game_controller(g, create_web_lobby_options()),
    m_rng(seed)
{

}

bool web_game::do_action(const std::string& from, const std::string& to)
{
  // R39.4: the player clicks a piece, then the square to move or attack it to.
  // The player plays white, who can always move under the default law (white first)
  const auto actions{collect_clickable_actions(m_game_controller, from)};
  const square to_square(to);
  const auto action{
    std::find_if(
      std::begin(actions),
      std::end(actions),
      [&to_square](const piece_action& a) { return a.get_to() == to_square; }
    )
  };
  if (action == std::end(actions))
  {
    return false;
  }
  get_piece_at(m_game_controller, action->get_from()).add_action(*action);
  return true;
}

std::string web_game::get_state() const
{
  // R39.5: what the web page needs to draw the game
  std::stringstream s;
  s << R"({"time":)" << get_in_game_time(m_game_controller).get()
    << R"(,"winner":")" << get_winner_str(m_game_controller)
    << R"(","pieces":[)";
  bool is_first{true};
  for (const auto& p: m_game_controller.get_game().get_pieces())
  {
    s << (is_first ? "" : ",")
      << R"({"color":")" << to_str(p.get_color())
      << R"(","type":")" << to_str(p.get_type())
      << R"(","race":")" << to_str(p.get_race())
      << R"(","square":")" << to_str(p.get_current_square())
      << R"(","health":)" << (p.get_health() / p.get_max_health());
    if (!p.get_actions().empty())
    {
      const piece_action& a{p.get_actions()[0]};
      s << R"(,"action":")" << to_str(a.get_action_type())
        << R"(","to":")" << to_str(a.get_to())
        << R"(","progress":)" << p.get_current_action_progress().get();
    }
    s << '}';
    is_first = false;
  }
  s << "]}";
  return s.str();
}

std::string web_game::get_targets(const std::string& from) const
{
  // R39.4: the squares the piece can go to, to show these to the player
  std::stringstream s;
  s << '[';
  bool is_first{true};
  for (const auto& a: collect_clickable_actions(m_game_controller, from))
  {
    s << (is_first ? "" : ",") << '"' << to_str(a.get_to()) << '"';
    is_first = false;
  }
  s << ']';
  return s.str();
}

void web_game::tick(const double dt)
{
  // R39.3: the same game logic as the downloadable game,
  // in steps of at most a quarter of a chess move
  constexpr double max_step{0.25};
  double to_do{dt};
  while (to_do > 0.0 && get_winner_str(m_game_controller).empty())
  {
    const double step{std::min(to_do, max_step)};
    tick_ai(m_game_controller, m_rng); // R35.1
    m_game_controller.tick(delta_t(step));
    to_do -= step;
  }
}
