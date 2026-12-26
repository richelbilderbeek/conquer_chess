#include "checkmate_speed.h"

#include <cassert>
#include <string>

checkmate_speed measure_checkmate_speed(
  const check_checkmate_method /* method */,
  const int /* n_repeats */
)
{
  return {};
}

std::string summarize_checkmate_speeds(const int /* n_repeats */)
{
  return "";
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
