#include "fps_clock.h"

#include <SFML/System/Sleep.hpp>
#include <SFML/System/Time.hpp>
#include <cassert>

fps_clock::fps_clock()
  : m_fps{0.0}
{

}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_fps_clock()
{
#ifndef NDEBUG
  {
    fps_clock c;
    c.tick();
    assert(c.get_fps() >= 0.0);
    sf::sleep(sf::milliseconds(1));
    c.tick();
    assert(c.get_fps() > 0.0);
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

void fps_clock::tick() noexcept
{
  const double dt{m_clock.getElapsedTime().asSeconds()};
  if (dt == 0.0) { m_fps = 0.0;
  } else
  {
    m_fps = 1.0 / dt;
  }
  m_clock.restart();
}

