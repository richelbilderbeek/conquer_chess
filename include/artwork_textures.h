#ifndef ARTWORK_TEXTURES_H
#define ARTWORK_TEXTURES_H

#ifndef LOGIC_ONLY

#include <SFML/Graphics.hpp>

/// The textures for the game maps.
class artwork_textures
{
public:
  artwork_textures();

  /// R11.3: the number of images in this group,
  /// which are the images that the 'Loading' screen has not loaded yet
  int get_n_textures() const noexcept { return n_images - 1; }

  /// The number of images with all races
  static constexpr int n_images{4};

  /// Get texture of a artwork with all races
  ///
  /// This uses \link{loading_screen_textures}.
  static sf::Texture& get_all_races(
    const int i
  );

private:


};

#endif // LOGIC_ONLY

#endif // TEXTURES_H
