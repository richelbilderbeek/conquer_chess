#include "songs.h"

#include <SFML/Audio/Music.hpp>
#include <SFML/System/Err.hpp>

#include <cassert>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

void load_song(sf::Music& music, const std::string& filename)
{
  if (!music.openFromFile(filename))
  {
    throw std::runtime_error(
      "Cannot find song file '" + filename + "'. "
      "Tip 1: check if the executable is at the project root. "
      "Tip 2: do not load resources in static initialization time"
    );
  }
  music.setLooping(true);
}

songs::songs()
{
  const std::vector<std::pair<std::reference_wrapper<sf::Music>, std::string>> v = {
    std::make_pair(std::ref(m_aura), "aura.ogg"),
    std::make_pair(std::ref(m_bliss), "bliss.ogg"),
    std::make_pair(std::ref(m_heroes), "heroes.ogg"),
    std::make_pair(std::ref(m_silence), "silence.ogg"),
    std::make_pair(std::ref(m_soothing), "soothing.ogg"),
    std::make_pair(std::ref(m_wonderful_time), "wonderful_time.ogg")
  };
  for (const auto& p: v)
  {
    load_song(p.first.get(), "resources/songs/" + p.second);
  }
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_songs()
{
#ifndef NDEBUG
  // Can load the songs.
  // Whether these loop cannot be tested, as there may be no audio device
  {
    const songs s;
    assert(s.get_n_songs() == 6);
  }
  // Cannot load a song that is absent
  {
    sf::Music music;
    bool has_thrown{false};
    // SFML writes an error: hide it, as the game runs without warnings (R2.6)
    // `R2.6`: The game compiles without warnings in debug mode, and runs without warnings
    const std::stringstream sfml_error;
    auto * const old_buf{sf::err().rdbuf(sfml_error.rdbuf())};
    try
    {
      load_song(music, "absent.ogg");
    }
    catch (const std::runtime_error&)
    {
      has_thrown = true;
    }
    sf::err().rdbuf(old_buf);
    assert(has_thrown);
    assert(!sfml_error.str().empty());
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
