#ifndef CHESS_CLOCK_H
#define CHESS_CLOCK_H

#include "chess_color.h"

#include <map>
#include <string>
#include <vector>

/// The time on the chess clock, as in requirement R15.3
enum class clock_time
{
  one_minute,
  three_minutes,
  five_minutes,
  ten_minutes,
  fifteen_minutes
};

/// The increment per move, as in requirement R15.4
enum class clock_increment
{
  none,
  one_second,
  three_seconds,
  ten_seconds
};

/// Get all the clock_time values
std::vector<clock_time> get_all_clock_times() noexcept;

/// Get all the clock_increment values
std::vector<clock_increment> get_all_clock_increments() noexcept;

/// Get the next value, going back to the first after the last
clock_time get_next(clock_time t) noexcept;

/// Get the next value, going back to the first after the last
clock_increment get_next(clock_increment i) noexcept;

/// Get the number of seconds
double to_seconds(clock_time t) noexcept;

/// Get the number of seconds
double to_seconds(clock_increment i) noexcept;

/// Convert to a text that can be shown, such as '5 minutes'
std::string to_human_str(clock_time t) noexcept;

/// Convert to a text that can be shown, such as '3 seconds'
std::string to_human_str(clock_increment i) noexcept;

/// The settings of the chess clock, as set in the 'Clock' screen (R15)
class chess_clock_options
{
public:
  /// Is a chess clock used? By default, it is not (R15.8)
  bool get_use_clock() const noexcept { return m_use_clock; }
  clock_time get_time() const noexcept { return m_time; }
  clock_increment get_increment() const noexcept { return m_increment; }

  void set_use_clock(const bool use_clock) noexcept { m_use_clock = use_clock; }
  void set_time(const clock_time t) noexcept { m_time = t; }
  void set_increment(const clock_increment i) noexcept { m_increment = i; }

private:
  bool m_use_clock{false};
  clock_time m_time{clock_time::five_minutes};
  clock_increment m_increment{clock_increment::none};
};

/// A chess clock, where the clocks of both players can run at the same time (F6.1)
class chess_clock
{
public:
  explicit chess_clock(const chess_clock_options& options);

  /// Add the increment per move to the clock of a player (R15.7)
  void add_increment(chess_color c);

  /// The number of seconds a player has left
  double get_time_left(chess_color c) const;

  /// Let the clock of a player run for a number of seconds
  void tick(chess_color c, double seconds);

private:
  double m_increment;
  std::map<chess_color, double> m_time_left;
};

/// Has the flag of the player fallen, i.e. is his/her time up (F6.1.1)?
bool has_flag_fallen(const chess_clock& c, chess_color color);

/// Convert the time left to a text, such as '4:59'
std::string to_clock_str(double seconds);

/// Test this class and its free functions
void test_chess_clock();

#endif // CHESS_CLOCK_H
