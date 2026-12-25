#include "loading_screen_fonts.h"

#include "fonts.h"

#include <cassert>

loading_screen_fonts::loading_screen_fonts()
{
  load_font(m_arial_font, "resources/fonts/arial.ttf");
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_loading_screen_fonts()
{
#ifndef NDEBUG
  loading_screen_fonts f;
  assert(!f.get_arial_font().getInfo().family.empty());
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
