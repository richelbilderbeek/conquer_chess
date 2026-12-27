#include "pgn_game_string.h"

#include "helper.h"

#include <algorithm>
#include <cassert>
#include <fstream>
#include <sstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>


pgn_game_string::pgn_game_string(std::string  pgn_str)
  : m_pgn_str{std::move(pgn_str)}
{

}

pgn_game_string get_kasparov_vs_topalov_as_pgn_str() noexcept
{
  return {"1.e4 d6 2.d4 Nf6 3.Nc3 g6 4.Be3 Bg7 5.Qd2 c6 6.f3 b5 7.Nge2 Nbd7 8.Bh6 Bxh6 9.Qxh6 Bb7 10.a3 e5 11.0-0-0 Qe7 12.Kb1 a6 13.Nc1 0-0-0 14.Nb3 exd4 15.Rxd4 c5 16.Rd1 Nb6 17.g3 Kb8 18.Na5 Ba8 19.Bh3 d5 20.Qf4+ Ka7 21.Rhe1 d4 22.Nd5 Nbxd5 23.exd5 Qd6 24.Rxd4!! cxd4 25.Re7+ Kb6 26.Qxd4+ Kxa5 27.b4+ Ka4 28.Qc3 Qxd5 29.Ra7 Bb7 30.Rxb7 Qc4 31.Qxf6 Kxa3 32.Qxa6+ Kxb4 33.c3+ Kxc3 34.Qa1+ Kd2 35.Qb2+ Kd1 36.Bf1! Rd2 37.Rd7!! Rxd7 38.Bxc4 bxc4 39.Qxh8 Rd3 40.Qa8 c3 41.Qa4+ Ke1 42.f4 f5 43.Kc1 Rd2 44.Qa7 1-0"};
}

pgn_game_string get_replay_1_as_pgn_str() noexcept
{
  // R9.16: a game from the Lichess database
  return {"1. e4 e6 2. d4 b6 3. a3 Bb7 4. Nc3 Nh6 5. Bxh6 gxh6 6. Be2 Qg5 7. Bg4 h5 8. Nf3 Qg6 9. Nh4 Qg5 10. Bxh5 Qxh4 11. Qf3 Kd8 12. Qxf7 Nc6 13. Qe8# 1-0"};
}

pgn_game_string get_scholars_mate_as_pgn_str() noexcept
{
  return {"1. e4 e5 2. Qh5 Nc6 3. Bc4 Nf6?? 4. Qxf7# 1-0"};
}



std::vector<pgn_game_string> read_pgn_games(const std::string& filename)
{
  // R2.12: read the games, keep only the moves
  std::ifstream f(filename);
  assert(f.is_open());
  std::vector<pgn_game_string> games;
  std::string moves;
  std::string line;
  const auto add_game{
    [&games, &moves]()
    {
      std::stringstream words(moves);
      std::string word;
      std::string game;
      while (words >> word)
      {
        if (word == "1-0" || word == "0-1" || word == "1/2-1/2" || word == "*")
        {
          continue;
        }
        game += (game.empty() ? "" : " ") + word;
      }
      if (!game.empty())
      {
        games.emplace_back(game);
      }
      moves.clear();
    }
  };
  while (std::getline(f, line))
  {
    // Files may have Windows line endings
    line.erase(std::remove(std::begin(line), std::end(line), '\r'), std::end(line));
    if (!line.empty() && line.front() == '[')
    {
      add_game();
      continue;
    }
    moves += line + ' ';
  }
  add_game();
  return games;
}

std::vector<std::string> split_pgn_str(const pgn_game_string& pgn_str)
{
  std::vector<std::string> strings{
    split_str(pgn_str.get(), ' ')
  };
  std::vector<std::string> move_strings;
  move_strings.reserve(1 + (2 * strings.size() / 3));
  std::copy_if(
    std::begin(strings),
    std::end(strings),
    std::back_inserter(move_strings),
    [](const std::string& s)
    {
      assert(!s.empty());
      return s.back() != '.';
    }
  );
  return move_strings;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_pgn_game_string()
{
  #ifndef NDEBUG
  {
    const pgn_game_string s;
  }
  {
    const std::string s{"1. e4"};
    const pgn_game_string t(s);
    assert(t.get() == s);
  }
  // get_replay_1_as_pgn_str
  {
    const pgn_game_string s{get_kasparov_vs_topalov_as_pgn_str()};
    assert(!s.get().empty());
  }
  // get_replay_1_as_pgn_str
  {
    const pgn_game_string s{get_replay_1_as_pgn_str()};
    assert(!s.get().empty());
  }
  // get_scholars_mate_as_pgn_str
  {
    const pgn_game_string s{get_scholars_mate_as_pgn_str()};
    assert(!s.get().empty());
  }
  // split_pgn_str
  {
    assert(split_pgn_str(pgn_game_string("1. e4")).size() == 1);
    assert(split_pgn_str(pgn_game_string("1. e4 e5")).size() == 2);
  }
  // operator==
  {
    const auto a{get_scholars_mate_as_pgn_str()};
    const auto b{get_scholars_mate_as_pgn_str()};
    const auto c{get_replay_1_as_pgn_str()};
    assert(a == b);
    assert(!(a == c));

  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

bool operator==(const pgn_game_string& lhs, const pgn_game_string& rhs) noexcept
{
  return lhs.get() == rhs.get();
}
