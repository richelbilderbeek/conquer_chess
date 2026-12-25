#include "loading_screen_fonts.h"

#include "fonts.h"

#include <cassert>

loading_screen_fonts::loading_screen_fonts()
{
  load_font(m_arial_font, "resources/fonts/arial.ttf");
}

void test_loading_screen_fonts()
{
#ifndef NDEBUG
  loading_screen_fonts f;
  assert(!f.get_arial_font().getInfo().family.empty());
#endif // NDEBUG
}
