#include "options_laws_view.h"

#ifndef LOGIC_ONLY

#include "settings.h"
#include "settings_view.h"

#include <SFML/System/String.hpp>

options_laws_view::options_laws_view()
  : settings_view(sf::String("Laws"), get_laws_settings())
{
}

#endif // LOGIC_ONLY
