#include "checkmate_speed.h"

#include "check_checkmate_method.h"
#include "chess_color.h"
#include "fen_string.h"
#include "game.h"
#include "piece.h"
#include "pieces.h"

#include <cassert>
#include <chrono>
#include <sstream>
#include <string>
#include <vector>

namespace {

/// The positions on which the speed is measured:
/// openings, positions just before a checkmate and checkmates
std::vector<fen_string> get_checkmate_speed_positions()
{
  return {
    get_fen_string_wikipedia_0(),
    get_fen_string_wikipedia_1(),
    get_fen_string_wikipedia_2(),
    // Just before scholar's mate
    fen_string("r1bqkb1r/pppp1ppp/2n2n2/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR w KQkq - 4 4"),
    // Scholar's mate
    fen_string("r1bqkb1r/pppp1Qpp/2n2n2/4p3/2B1P3/8/PPPP1PPP/RNB1K1NR b KQkq - 0 4"),
    get_fen_string_game_over_white_checkmate(),
    get_fen_string_game_over_black_checkmate()
  };
}

} // namespace

checkmate_speed measure_checkmate_speed(
  const check_checkmate_method method,
  const int n_repeats
)
{
  assert(n_repeats > 0);
  std::vector<std::vector<piece>> positions;
  for (const auto& fen: get_checkmate_speed_positions())
  {
    positions.push_back(create_game_from_fen_string(fen).get_pieces());
  }
  checkmate_speed result;
  const auto start{std::chrono::steady_clock::now()};
  for (int i{0}; i != n_repeats; ++i)
  {
    int n_checkmates{0};
    for (const auto& pieces: positions)
    {
      for (const auto color: get_all_chess_colors())
      {
        // Call the algorithms directly, as 'is_checkmate'
        // calls both of them in debug mode (R9.22)
        const bool is_mate{
          method == check_checkmate_method::claude
          ? is_checkmate_claude(pieces, color)
          : is_checkmate_disservin(pieces, color)
        };
        if (is_mate)
        {
          ++n_checkmates;
        }
      }
    }
    result.n_checkmates = n_checkmates;
  }
  const auto end{std::chrono::steady_clock::now()};
  result.n_seconds = std::chrono::duration<double>(end - start).count();
  return result;
}

std::string summarize_checkmate_speeds(const int n_repeats)
{
  std::stringstream s;
  s << "Time to determine checkmate " << n_repeats << " times in "
    << get_checkmate_speed_positions().size() << " positions, for both colors:\n";
  for (const auto method: get_all_check_checkmate_methods())
  {
    const auto speed{measure_checkmate_speed(method, n_repeats)};
    s << "- " << to_str(method) << ": " << speed.n_seconds << " seconds\n";
  }
  return s.str();
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_checkmate_speed()
{
#ifndef NDEBUG
  // `R5.9`: The speed of the ways to determine checkmate is measured, so that the fastest can be the default
  {
    const auto disservin{measure_checkmate_speed(check_checkmate_method::disservin, 1)};
    const auto claude{measure_checkmate_speed(check_checkmate_method::claude, 1)};
    // Both ways find the same checkmates
    assert(disservin.n_checkmates > 0);
    assert(disservin.n_checkmates == claude.n_checkmates);
    // Both ways take time
    assert(disservin.n_seconds > 0.0);
    assert(claude.n_seconds > 0.0);
    // The summary names both ways
    const std::string s{summarize_checkmate_speeds(1)};
    assert(s.find("disservin") != std::string::npos);
    assert(s.find("claude") != std::string::npos);
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
