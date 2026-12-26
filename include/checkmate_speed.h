#ifndef CHECKMATE_SPEED_H
#define CHECKMATE_SPEED_H

#include "check_checkmate_method.h"

#include <string>

/// The result of measuring the speed of a way to determine checkmate (R5.9)
struct checkmate_speed
{
  /// The number of positions that are checkmate
  int n_checkmates{0};

  /// The number of seconds it took
  double n_seconds{0.0};
};

/// Measure how long a way to determine checkmate takes
/// on a set of positions, repeated a number of times (R5.9)
checkmate_speed measure_checkmate_speed(
  check_checkmate_method method,
  int n_repeats
);

/// Measure how long the ways to determine checkmate take,
/// as text, so that the fastest can be the default way (R5.9)
std::string summarize_checkmate_speeds(int n_repeats);

/// Test this file
void test_checkmate_speed();

#endif // CHECKMATE_SPEED_H
