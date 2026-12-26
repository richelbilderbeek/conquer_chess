#ifndef THEMBA_TEXTURES_H
#define THEMBA_TEXTURES_H

#ifndef LOGIC_ONLY

#include <SFML/Graphics.hpp>

#include <map>

/// Themba Textures
class themba_textures
{
public:
  themba_textures();

  static std::string get_filename(
    const int item
  ) noexcept;

  int get_n_textures() const
  {
    // R11.3: the number of images in this group
    return static_cast<int>(m_textures.size());
  }

  /// Get an icon that accompanies a game option,
  /// to be used in the Options screen
  sf::Texture& get_texture(
    const int item
  );

private:

  std::map<int, sf::Texture> m_textures;
};

#endif // LOGIC_ONLY

#endif // TEXTURES_H
