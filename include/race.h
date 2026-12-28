#ifndef RACE_H
#define RACE_H

#include <iosfwd>
#include <string>
#include <vector>

/// The chess race.
enum class race
{
  classic,
  rooxx,
  kingdom,
  spawn
};

std::vector<race> get_all_races() noexcept;

/// Get the attack speed of a race.
///
/// The value of 1.0 is the baseline.
double get_attack_speed(const race r) noexcept;

/// Get the health regeneration rate of a race,
/// in health units per chess move, as in rule `F1.2.CC.6`
double get_health_regeneration_rate(const race r) noexcept;

/// Get the maximum health for a piece
double get_max_health(const race r);

/// Get the maximum shield value for a piece
double get_max_shield(const race r);

/// Get the movement speed of a race.
///
/// The value of 1.0 is the baseline.
double get_movement_speed(const race r) noexcept;

race get_next(const race r) noexcept;

/// Get the factor by which the attack speed of a piece that is protected
/// increases, as in rule `F1.2.CC.10`
double get_protected_attack_speed_factor(const race r) noexcept;

/// Get the factor by which the movement speed of a piece that is protected
/// increases, as in rule `F1.2.CC.10`
double get_protected_movement_speed_factor(const race r) noexcept;

/// Get the health regeneration rate of a piece that is protected,
/// in health units per chess move, as in rule `F1.2.CC.10`
double get_protected_health_regeneration_rate(const race r) noexcept;

/// Get the shield regeneration rate of a race,
/// in shield units per chess move, as in rule `F1.2.CC.7`
double get_shield_regeneration_rate(const race r) noexcept;

race get_previous(const race r) noexcept;

/// Test the race functions
void test_race();

std::string to_human_str(const race c) noexcept;

std::string to_str(const race c) noexcept;

/// The filename of the logo of a race, as used in the 'Lobby' screen (R19.16)
std::string get_race_logo_filename(const race r);

std::ostream& operator<<(std::ostream& os, const race c) noexcept;

#endif // RACE_H
