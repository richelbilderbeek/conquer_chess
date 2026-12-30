#ifndef STEAM_H
#define STEAM_H

#include "achievement.h"

#include <vector>

/// Start Steam (R44.2). Only does something in a build for Steam,
/// i.e. when CONQUER_CHESS_STEAM is defined.
/// Returns true if Steam has started
bool init_steam() noexcept;

/// Get the achievements unlocked in this session, also in builds without Steam
std::vector<achievement> get_unlocked_achievements() noexcept;

/// Is this a build for Steam (R44.2)?
bool is_steam_build() noexcept;

/// Let Steam process its events. Call this once per frame
void run_steam_callbacks() noexcept;

/// Stop Steam
void shutdown_steam() noexcept;

/// Test this module
void test_steam();

/// Unlock an achievement (R44.5 to R44.8).
/// In a build for Steam, this tells Steam, if Steam has started
void unlock_achievement(const achievement a);

#endif // STEAM_H
