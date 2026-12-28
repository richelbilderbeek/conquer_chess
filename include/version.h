#ifndef VERSION_H
#define VERSION_H

/// The version of the game, such as '0.24.0'.
/// It must be the same as in CMakeLists.txt and vcpkg.json (R6.2)
constexpr const char* get_game_version() noexcept { return "0.24.0"; }

#endif // VERSION_H
