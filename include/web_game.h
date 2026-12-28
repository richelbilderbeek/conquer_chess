#ifndef WEB_GAME_H
#define WEB_GAME_H

#include "game_controller.h"

#include <random>
#include <string>

/// The game as played in the online version (R39):
/// the player plays white against the AI opponent (R39.4).
/// The web page talks to this class via 'web/web_api.cpp'
class web_game
{
public:
  /// @param g the game to start with, the standard starting position by default
  /// @param seed the seed of the AI opponent, random by default
  explicit web_game(const game& g = game(), unsigned int seed = std::random_device{}());

  /// Do an action of the player, such as a move or an attack (R39.4).
  /// @return true if the action is valid and started
  bool do_action(const std::string& from, const std::string& to);

  const auto& get_game_controller() const noexcept { return m_game_controller; }

  /// The state of the game as JSON, to draw it (R39.5)
  std::string get_state() const;

  /// The squares the piece of the player can go to, as a JSON array (R39.4)
  std::string get_targets(const std::string& from) const;

  /// Let time pass, in chess moves (R39.3)
  void tick(double dt);

private:
  game_controller m_game_controller;
  std::default_random_engine m_rng;
};

#endif // WEB_GAME_H
