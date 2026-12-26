#ifndef LOADING_SCREEN_TEXTURES_H
#define LOADING_SCREEN_TEXTURES_H

#ifndef LOGIC_ONLY

#include <SFML/Graphics.hpp>

#include <map>

/// The textures used in the loading screen.
///
/// This must a seperate class,
/// so that the loading screen only loads the minimal amount of
/// resources at the start.
class loading_screen_textures
{
public:
  loading_screen_textures();

  static std::string get_filename(
    const int i
  ) noexcept;

  int get_n_textures() const noexcept
  {
    // R11.3: the number of images in this group
    return static_cast<int>(m_all_races.size());
  }

  /// Get texture of a artwork with all races
  sf::Texture& get_all_races(
    const int i
  );
private:

  std::map<int, sf::Texture> m_all_races;

  /// Load the i-th image with all races
  void load(int i);
};

#endif // LOGIC_ONLY

#endif // LOADING_SCREEN_TEXTURES_H
