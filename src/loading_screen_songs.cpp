#include "loading_screen_songs.h"

#include "songs.h"

#include <cassert>

loading_screen_songs::loading_screen_songs()
{
  load_song(m_heroes, "resources/songs/heroes.ogg");
  // The loading screen is short: no need to loop
  m_heroes.setLooping(false);
}

void test_loading_screen_songs()
{
#ifndef NDEBUG
  const loading_screen_songs s;
  assert(s.get_n_songs() == 1);
#endif // NDEBUG
}
