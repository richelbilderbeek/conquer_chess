#ifndef CHECK_CHECKMATE_METHOD_H
#define CHECK_CHECKMATE_METHOD_H

#include <string>
#include <vector>

/// The algorithm to determine if the game is checkmate,
/// as in requirement R9.18
enum class check_checkmate_method
{
  /// Use the chess library by Disservin (R9.19)
  disservin,

  /// Use the hand-coded algorithm in this repository (R9.21)
  claude
};

/// Get all the check_checkmate_method values
std::vector<check_checkmate_method> get_all_check_checkmate_methods() noexcept;

/// Get the algorithm that is used by default (R9.20)
check_checkmate_method get_default_check_checkmate_method() noexcept;

/// Test this class and its free functions
void test_check_checkmate_method();

/// Convert the type to a string that spelled identical to the C++ value
std::string to_str(check_checkmate_method m) noexcept;

#endif // CHECK_CHECKMATE_METHOD_H
