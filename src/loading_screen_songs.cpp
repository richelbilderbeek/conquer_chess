#include "loading_screen_songs.h"

#include "songs.h"

#include <cassert>

loading_screen_songs::loading_screen_songs()
{
  load_song(m_heroes, "resources/songs/heroes.ogg");
  // The loading screen is short: no need to loop
  m_heroes.setLooping(false);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_loading_screen_songs()
{
#ifndef NDEBUG
  const loading_screen_songs s;
  assert(s.get_n_songs() == 1);
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
