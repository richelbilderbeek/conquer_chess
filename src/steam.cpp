#include "steam.h"

#include "achievement.h"

#ifdef CONQUER_CHESS_STEAM
#include "steam/steam_api.h"
#endif // CONQUER_CHESS_STEAM

#include <algorithm>
#include <cassert>
#include <vector>

namespace {

/// The achievements unlocked in this session
std::vector<achievement>& get_unlocked() noexcept
{
  static std::vector<achievement> unlocked;
  return unlocked;
}

/// Has Steam started?
bool& get_is_steam_started() noexcept
{
  static bool is_started{false};
  return is_started;
}

} // namespace

bool init_steam() noexcept
{
#ifdef CONQUER_CHESS_STEAM
  get_is_steam_started() = SteamAPI_Init();
#endif // CONQUER_CHESS_STEAM
  return get_is_steam_started();
}

std::vector<achievement> get_unlocked_achievements() noexcept
{
  return get_unlocked();
}

bool is_steam_build() noexcept
{
#ifdef CONQUER_CHESS_STEAM
  return true;
#else
  return false;
#endif // CONQUER_CHESS_STEAM
}

void run_steam_callbacks() noexcept
{
#ifdef CONQUER_CHESS_STEAM
  if (get_is_steam_started())
  {
    SteamAPI_RunCallbacks();
  }
#endif // CONQUER_CHESS_STEAM
}

void shutdown_steam() noexcept
{
#ifdef CONQUER_CHESS_STEAM
  if (get_is_steam_started())
  {
    SteamAPI_Shutdown();
  }
#endif // CONQUER_CHESS_STEAM
  get_is_steam_started() = false;
}

void test_steam()
{
#ifndef NDEBUG
  // Unlocking an achievement works, also without Steam
  {
    unlock_achievement(achievement::win_game);
    const auto unlocked{get_unlocked_achievements()};
    assert(std::count(std::begin(unlocked), std::end(unlocked), achievement::win_game) == 1);
    // Unlocking twice is fine
    unlock_achievement(achievement::win_game);
    assert(get_unlocked_achievements().size() == unlocked.size());
  }
  // Without Steam started, callbacks and shutdown do nothing
  {
    run_steam_callbacks();
    shutdown_steam();
    assert(!get_is_steam_started());
  }
#ifndef CONQUER_CHESS_STEAM
  // Without Steam, Steam cannot start
  {
    assert(!is_steam_build());
    assert(!init_steam());
  }
#endif // CONQUER_CHESS_STEAM
#endif // NDEBUG
}

void unlock_achievement(const achievement a)
{
  auto& unlocked{get_unlocked()};
  if (std::find(std::begin(unlocked), std::end(unlocked), a) != std::end(unlocked))
  {
    return;
  }
  unlocked.push_back(a);
#ifdef CONQUER_CHESS_STEAM
  if (get_is_steam_started() && SteamUserStats() != nullptr)
  {
    // R44.5 to R44.8: tell Steam, then store it
    SteamUserStats()->SetAchievement(to_steam_api_name(a).c_str());
    SteamUserStats()->StoreStats();
  }
#endif // CONQUER_CHESS_STEAM
}
