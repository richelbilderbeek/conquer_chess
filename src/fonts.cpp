#include "fonts.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/System/Err.hpp>

#include <cassert>
#include <filesystem>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

void load_font(sf::Font& font, const std::string& filename)
{
  if (!font.openFromFile(filename))
  {
    throw std::runtime_error(
      "Cannot find font file '" + filename + "'. "
      "Tip: check if the executable is at the project root"
    );
  }
}

fonts::fonts()
{
  const std::vector<std::pair<std::reference_wrapper<sf::Font>, std::string>> v = {
    std::make_pair(std::ref(m_arial_font), "arial.ttf"),
    std::make_pair(std::ref(m_code_squared_font), "CodeSquaredRegular-AYRg.ttf"),
    std::make_pair(std::ref(m_futuristic_font), "16114_FuturistFixed-width.ttf")
  };
  for (const auto& p: v)
  {
    load_font(p.first.get(), "resources/fonts/" + p.second);
  }
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_fonts()
{
#ifndef NDEBUG
  // Can load the fonts
  {
    fonts f;
    assert(f.get_n_fonts() == 3);
    assert(!f.get_arial_font().getInfo().family.empty());
    assert(!f.get_code_squared_font().getInfo().family.empty());
    assert(!f.get_futuristic_font().getInfo().family.empty());
  }
  // `R30.2`: Cannot load a font that is absent: this results in an error
  {
    sf::Font font;
    bool has_thrown{false};
    // SFML writes an error: hide it, as the game runs without warnings (R2.6)
    // `R2.6`: The game compiles without warnings in debug mode, and runs without warnings
    const std::stringstream sfml_error;
    auto * const old_buf{sf::err().rdbuf(sfml_error.rdbuf())};
    try
    {
      load_font(font, "absent.ttf");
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
