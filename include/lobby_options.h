#ifndef LOBBY_OPTIONS_H
#define LOBBY_OPTIONS_H

#include "chess_color.h"
#include "race.h"
#include "side.h"

#include <iosfwd>
#include <map>
#include <string>

/// The options that are set in the lobby.
///
/// This is where the players decide on their colors
/// and races.
/// The maximum length of the name of a player (R19.4)
constexpr std::size_t get_max_name_length() noexcept { return 16; }

/// Edit a name by typing a character (R19.4):
/// a printable character is added, a backspace removes the last character
std::string edit_name(const std::string& name, const char32_t c);

class lobby_options
{
public:
  lobby_options(
    const chess_color lhs_color = chess_color::white,
    const race lhs_race = race::classic,
    const race rhs_race = race::classic
  );

  /// Get the chess color of a player
  chess_color get_color(const side player_side) const noexcept;

  /// Get the race of a player color
  race get_race(const chess_color player_color) const noexcept;

  /// Get the race of a player side
  race get_race(const side player_side) const noexcept;

  /// Get the side of a player color
  side get_side(const chess_color player_color) const noexcept;

  /// Set the chess color of a player.
  void set_color(const chess_color color, const side player_side) noexcept;

  /// Get the chess color of a player
  void set_race(const race r, const side player_side) noexcept;

  /// The name of a player, such as 'Left player' (R19.4)
  const std::string& get_name(const side player_side) const;

  /// Set the name of a player (R19.4)
  void set_name(const std::string& name, const side player_side);

private:


  /// The selected colors.
  ///
  /// The LHS is given by the player, the RHS is concluded
  std::map<side, chess_color> m_color;

  /// The selected race, as given by the players
  std::map<side, race> m_race;

  /// The names of the players (R19.4)
  std::map<side, std::string> m_names;

  /// To use the constructor
  friend void test_lobby_options();
};

/// Test this class and its free functions
void test_lobby_options();

std::ostream& operator<<(std::ostream& os, const lobby_options& options) noexcept;

/// The lobby options when the game starts.
/// R19.18: the right player is 'AI', to allow for a quick game against an AI
lobby_options create_default_lobby_options();

/// The lobby options to playtest quicker, used when pressing F1 at the main menu (R12.8)
lobby_options create_playtest_lobby_options();

#endif // LOBBY_OPTIONS_H
