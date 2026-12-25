#include "board_to_text_options.h"

#include <cassert>

board_to_text_options::board_to_text_options(
  const bool shows_coordinats,
  const bool shows_legend
) noexcept
  : m_show_coordinats{shows_coordinats},
    m_show_legend{shows_legend}
{

}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_board_to_text_options()
{
#ifndef NDEBUG
  {
    const board_to_text_options h;
    assert(!h.get_show_coordinats());
    assert(!h.get_show_legend());
  }
#endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
