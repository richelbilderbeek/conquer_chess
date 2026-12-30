#include "action_history.h"

#include "castling_type.h"
#include "chess_color.h"
#include "chess_move.h"
#include "delta_t.h"
#include "fen_string.h"
#include "game_controller.h"
#include "in_game_time.h"
#include "pgn_game_string.h"
//#include "pieces.h"
#include "game.h"
#include "piece_action.h"
#include "piece_action_type.h"
#include "piece_type.h"
#include "square.h"


#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <optional>
#include <regex>
#include <sstream>
#include <utility>
#include <vector>

action_history::action_history(
  const std::vector<std::pair<in_game_time, piece_action>>& timed_actions
) : m_timed_actions{timed_actions}
{
  assert(
    std::is_sorted(
      std::begin(m_timed_actions),
      std::end(m_timed_actions),
      [](const auto& lhs, const auto& rhs)
      {
        return lhs.first < rhs.first;
      }
    )
  );
}

void action_history::add_action(const in_game_time& in_game_time, const piece_action& action) noexcept
{
  m_timed_actions.emplace_back(in_game_time, action);
}

action_history create_action_history_from_game(const game& g)
{
  // R21.7: also the actions of the pieces that have been captured
  return collect_action_history(g);
}

action_history create_action_history_from_pgn(const pgn_game_string& s)
{
  action_history h;

  const auto move_strs{split_pgn_str(s)};
  const int n_moves = static_cast<int>(move_strs.size());
  game_controller c;
  for (int i{0}; i!=n_moves; ++i)
  {
    const in_game_time t(i);
    const fen_string fen_str{to_fen_string(c.get_game())};
    const chess_move m(move_strs[i], fen_str);
    const chess_color piece_color{m.get_color()};
    const std::optional<piece_type> pt{m.get_piece_type()};
    const std::optional<piece_action_type> at{m.get_action_type()};
    const std::optional<square> maybe_from{m.get_from()};
    const std::optional<square> maybe_to{m.get_to()};
    if (pt.has_value() && at.has_value()) // A win is not a piece action
    {
      assert(maybe_from.has_value());
      assert(maybe_to.has_value());
      const square& from{maybe_from.value()};
      const square& to{maybe_to.value()};
      const piece_action pa(
        piece_color,
        pt.value(),
        at.value(),
        from,
        to
      );
      h.add_action(t, pa);
      get_piece_at(c.get_game(), from).add_action(pa);
      if (is_castling(m))
      {
        // The rook castles too
        const auto maybe_castling_type{m.get_castling_type()};
        assert(maybe_castling_type.has_value());
        const castling_type ct{maybe_castling_type.value()};
        // R40.4: in Chess960, the rook may start on any square at that side of the king
        const auto maybe_rook_from{get_castling_rook_square(c.get_game(), get_piece_at(c.get_game(), from), ct)};
        assert(maybe_rook_from.has_value());
        const square rook_from{maybe_rook_from.value()};
        const piece_action rook_action(
          piece_color,
          piece_type::rook,
          at.value(),
          rook_from,
          get_rook_target_square(piece_color, at.value())
        );
        h.add_action(t, rook_action);
        get_piece_at(c.get_game(), rook_from).add_action(rook_action);
      }
    }
    c.tick();
    // A promotion, such as 'c8=Q', is done after the pawn has moved (R2.12)
    if (const auto promotion_type{m.get_promotion_type()}; promotion_type.has_value() && maybe_to.has_value())
    {
      const piece_action promotion(
        piece_color,
        promotion_type.value(),
        to_promotion_action_type(promotion_type.value()),
        maybe_to.value(),
        maybe_to.value()
      );
      constexpr double three_quarters_of_a_move{0.75};
      h.add_action(in_game_time(i + three_quarters_of_a_move), promotion);
      get_piece_at(c.get_game(), maybe_to.value()).add_action(promotion);
      c.tick(delta_t(0.0));
    }
  }
  return h;
}

#ifdef REALLY_NEED_ISSUE_153
void create_r_script_from_pgn(const pgn_game_string& s, const std::string& r_filename)
{
  std::vector<std::string> cmds; // For the R script

  const auto move_strs{split_pgn_str(s)};
  const int n_moves = static_cast<int>(move_strs.size());
  game_controller c;
  for (int i{0}; i!=n_moves; ++i)
  {
    const in_game_time t(i);
    const fen_string fen_str{to_fen_string(c.get_game())};
    const chess_move m(move_strs[i], fen_str);
    const chess_color piece_color{m.get_color()};
    const std::optional<piece_type> pt{m.get_piece_type()};
    const std::optional<piece_action_type> at{m.get_action_type()};
    const std::optional<square> maybe_from{m.get_from()};
    const std::optional<square> maybe_to{m.get_to()};
    if (pt.has_value() && at.has_value()) // A win is not a piece action
    {
      assert(maybe_from.has_value());
      assert(maybe_to.has_value());
      const square& from{maybe_from.value()};
      const square& to{maybe_to.value()};

      /*
      const piece_action pa(
        piece_color,
        pt.value(),
        at.value(),
        from,
        to
      );
      h.add_action(t, pa);
      get_piece_at(c.get_game(), from).add_action(pa);
      */
    }
    c.tick();
  }
  return h;
}
#endif // REALLY_NEED_ISSUE_153


std::vector<piece_action> collect_actions_in_timespan(
  const action_history& history,
  const in_game_time from,
  const in_game_time to
)
{
  assert(from < to);
  std::vector<piece_action> actions;
  for (const auto& p: history.get())
  {
    const in_game_time& t{p.first};
    if (t >= from && t <= to)
    {
      actions.push_back(p.second);
    }
  }
  return actions;
}

const piece_action& get_last_action(const action_history& history)
{
  assert(has_actions(history));
  return history.get().back().second;
}

int get_n_piece_actions(const action_history& r) noexcept
{
  return static_cast<int>(r.get().size());
}

bool has_actions(const action_history& history) noexcept
{
  return !history.get().empty();
}

bool has_just_double_moved(
  const action_history& history,
  const in_game_time when
)
{
  // It takes 1 time unit to do a move
  const in_game_time start_earliest{
    when - delta_t(1.0) - delta_t(1.0)};
  const in_game_time start_latest{when - delta_t(1.0)};
  const std::vector<piece_action> actions{
    collect_actions_in_timespan(
      history,
      start_earliest,
      start_latest
    )
  };
  return std::any_of(
    std::begin(actions),
    std::end(actions),
    [](const piece_action& a) { return is_double_move(a); }
  );
}

bool is_enpassantable(
  const action_history& action_history,
  const in_game_time when
)
{
  return has_just_double_moved(action_history, when);
}

bool is_piece_selected(const action_history& h)
{
  bool is_selected{false};
  for (const auto& a: h.get())
  {
    if (a.second.get_action_type() == piece_action_type::select)
    {
      assert(!is_selected);
      is_selected = true;
    }
    else if (a.second.get_action_type() == piece_action_type::unselect)
    {
      assert(is_selected);
      is_selected = false;
    }
  }
  return is_selected;
}

action_history merge_action_histories(const std::vector<action_history>& histories)
{
  std::vector<std::pair<in_game_time, piece_action>> timed_actions;
  for (const auto& history: histories)
  {
    const auto& tas{history.get()};
    std::copy(std::begin(tas), std::end(tas), std::back_inserter(timed_actions));
  }
  std::sort(
    std::begin(timed_actions),
    std::end(timed_actions),
    [](const auto& lhs, const auto& rhs)
    {
      return lhs.first < rhs.first;
    }
  );
  return {timed_actions};
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_action_history()
{
#ifndef NDEBUG
  // upon construction there are timed actions
  {
    const action_history h;
    assert(h.get().empty());
  }
  // create_action_history_from_game
  {
    const action_history r(create_action_history_from_game(game()));
    assert(get_n_piece_actions(r) == 0);
  }
  // create_action_history_from_pgn from empty string is OK
  {
    const action_history r(create_action_history_from_pgn(pgn_game_string("")));
    assert(get_n_piece_actions(r) == 0);
  }
  // create_action_history_from_pgn from one action
  {
    const action_history r(create_action_history_from_pgn(pgn_game_string("1. e4")));
    assert(get_n_piece_actions(r) == 1);
  }
  // create_action_history_from_pgn from two actions
  {
    const action_history r(create_action_history_from_pgn(pgn_game_string("1. e4 e5")));
    assert(get_n_piece_actions(r) == 2);
  }
  // create_action_history_from_pgn from get_scholars_mate_as_pgn_str
  {
    const action_history r(create_action_history_from_pgn(get_scholars_mate_as_pgn_str()));
    const int n_piece_actions{get_n_piece_actions(r)};
    assert(n_piece_actions == 7); // Winning is not a piece action
  }
  // create_action_history_from_pgn from get_replay_1_as_pgn_str
  {
    // It is a complex PGN
    const action_history r(create_action_history_from_pgn(get_replay_1_as_pgn_str()));
    assert(get_n_piece_actions(r) > 8);
  }
  // `R9.30`: create_action_history_from_pgn handles move numbers without a space,
  // castling written with zeros (which moves the rook too) and annotations
  {
    const action_history r(create_action_history_from_pgn(pgn_game_string("1.e4 e5 2.Nf3 Nc6 3.Bc4!? Nf6 4.0-0")));
    assert(get_n_piece_actions(r) == 8);
  }
  // create_action_history_from_pgn handles pawn captures
  {
    const action_history r(create_action_history_from_pgn(pgn_game_string("1. e4 d5 2. exd5")));
    assert(get_n_piece_actions(r) == 3);
  }
  #ifdef REALLY_NEED_ISSUE_153
  // create_r_scrip_from_pgn
  {
    const std::string filename{"tmp_create_r_scrip_from_pgn.R"};
    if (std::filesystem::exists(filename))
    {
      std::filesystem::remove(filename);
    }
    const pgn_game_string s("1. e4 e5 2. Qh5 Nc6 3. Bc4 Nf6 Qxf7# 1-0");
    create_r_scrip_from_pgn(s, "play_scholars_mate.R");
    assert(std::filesystem::exists(filename));
  }
  #endif // REALLY_NEED_ISSUE_153

  // merge_action_histories
  {
    const action_history a{
      {
        std::make_pair(in_game_time(0.1), get_test_piece_action()),
        std::make_pair(in_game_time(0.3), get_test_piece_action())
      }
    };

    const action_history b{
      {
        std::make_pair(in_game_time(0.2), get_test_piece_action()),
        std::make_pair(in_game_time(0.4), get_test_piece_action())
      }
    };
    const auto c{merge_action_histories( { a, b } ) };
    assert(
      a.get().size() + b.get().size()
      == c.get().size()
    );
  }
  // operator==
  {
    const action_history a(create_action_history_from_pgn(pgn_game_string("1. e4")));
    const action_history b(create_action_history_from_pgn(pgn_game_string("1. e4")));
    const action_history c(create_action_history_from_pgn(pgn_game_string("1. e4 e5")));
    assert(a == b);
    assert(!(a == c));
  }
  // operator<<
  {
    std::stringstream s;
    action_history h;
    s << h; // Still empty
    assert(s.str().empty());
    h.add_action(
      in_game_time(1.0),
      get_test_piece_action()
    );
    s << h;
    assert(!s.str().empty());
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::string to_str(const action_history& history) noexcept
{
  std::stringstream s;
  for (const auto& timed_action: history.get())
  {
    s << to_human_str(timed_action.first) << ": " << timed_action.second << '\n';
  }
  std::string t{s.str()};
  if (!t.empty())
  {
    t.pop_back();
  }
  return t;
}

bool operator==(const action_history& lhs, const action_history& rhs) noexcept
{
  return lhs.get() == rhs.get();
}

std::ostream& operator<<(std::ostream& os, const action_history& history) noexcept
{
  os << to_str(history);
  return os;
}
