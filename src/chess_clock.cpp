#include "chess_clock.h"

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

#include <algorithm>
#include <cassert>
#include <iterator>
#include <string>
#include <vector>

std::vector<clock_time> get_all_clock_times() noexcept { return {}; }
std::vector<clock_increment> get_all_clock_increments() noexcept { return {}; }
clock_time get_next(const clock_time t) noexcept { return t; }
clock_increment get_next(const clock_increment i) noexcept { return i; }
double to_seconds(const clock_time /* t */) noexcept { return 0.0; }
double to_seconds(const clock_increment /* i */) noexcept { return 0.0; }
std::string to_human_str(const clock_time /* t */) noexcept { return ""; }
std::string to_human_str(const clock_increment /* i */) noexcept { return ""; }

chess_clock::chess_clock(const chess_clock_options& /* options */)
  : m_increment{0.0}
{
  // Stub, to be implemented
}

void chess_clock::add_increment(const chess_color /* c */) { }

double chess_clock::get_time_left(const chess_color /* c */) const { return 0.0; }

void chess_clock::tick(const chess_color /* c */, const double /* seconds */) { }

bool has_flag_fallen(const chess_clock& /* c */, const chess_color /* color */) { return false; }

std::string to_clock_str(const double /* seconds */) { return ""; }

// Tests use literal values: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
void test_chess_clock()
{
#ifndef NDEBUG
  // `R15.3`: In the 'Clock' screen, there is an option called 'Time on the clock'.
  // Possible times are '1 minute', '3 minutes', '5 minutes', '10 minutes' and '15 minutes'
  {
    assert(get_all_clock_times().size() == 5);
    assert(to_human_str(clock_time::one_minute) == "1 minute");
    assert(to_human_str(clock_time::three_minutes) == "3 minutes");
    assert(to_human_str(clock_time::five_minutes) == "5 minutes");
    assert(to_human_str(clock_time::ten_minutes) == "10 minutes");
    assert(to_human_str(clock_time::fifteen_minutes) == "15 minutes");
    assert(to_seconds(clock_time::one_minute) == 60.0);
    assert(to_seconds(clock_time::fifteen_minutes) == 900.0);
    assert(get_next(clock_time::one_minute) == clock_time::three_minutes);
    assert(get_next(clock_time::fifteen_minutes) == clock_time::one_minute);
  }
  // `R15.4`: In the 'Clock' screen, there is an option called 'Increment per move'.
  // Possible times are 'None', '1 second', '3 seconds' and '10 seconds'
  {
    assert(get_all_clock_increments().size() == 4);
    assert(to_human_str(clock_increment::none) == "None");
    assert(to_human_str(clock_increment::one_second) == "1 second");
    assert(to_human_str(clock_increment::three_seconds) == "3 seconds");
    assert(to_human_str(clock_increment::ten_seconds) == "10 seconds");
    assert(to_seconds(clock_increment::none) == 0.0);
    assert(to_seconds(clock_increment::ten_seconds) == 10.0);
    assert(get_next(clock_increment::none) == clock_increment::one_second);
    assert(get_next(clock_increment::ten_seconds) == clock_increment::none);
  }
  // `R15.8`: By default, no chess clock is used
  {
    assert(!chess_clock_options().get_use_clock());
  }
  // `F6.1`: In Conquer Chess, the chess clock can run for both sides at the same time
  {
    chess_clock_options options;
    options.set_time(clock_time::one_minute);
    chess_clock c(options);
    assert(c.get_time_left(chess_color::white) == 60.0);
    assert(c.get_time_left(chess_color::black) == 60.0);
    c.tick(chess_color::white, 10.0);
    c.tick(chess_color::black, 10.0);
    assert(c.get_time_left(chess_color::white) == 50.0);
    assert(c.get_time_left(chess_color::black) == 50.0);
    assert(!has_flag_fallen(c, chess_color::white));
  }
  // `F6.1.1`: In Conquer Chess, the flag can fall for both players at the same time
  {
    chess_clock_options options;
    options.set_time(clock_time::one_minute);
    chess_clock c(options);
    c.tick(chess_color::white, 61.0);
    c.tick(chess_color::black, 61.0);
    assert(has_flag_fallen(c, chess_color::white));
    assert(has_flag_fallen(c, chess_color::black));
    // The time left does not go below zero
    assert(c.get_time_left(chess_color::white) == 0.0);
  }
  // `R15.7`: The increment per move is added to the clock of a player
  // each time he/she gives a piece an action
  {
    chess_clock_options options;
    options.set_time(clock_time::one_minute);
    options.set_increment(clock_increment::three_seconds);
    chess_clock c(options);
    c.add_increment(chess_color::black);
    assert(c.get_time_left(chess_color::black) == 63.0);
    assert(c.get_time_left(chess_color::white) == 60.0);
  }
  // to_clock_str
  {
    assert(to_clock_str(300.0) == "5:00");
    assert(to_clock_str(59.9) == "0:59");
    assert(to_clock_str(0.0) == "0:00");
  }
#endif // NDEBUG
}
// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
