#include "options_controls_view.h"

#ifndef LOGIC_ONLY

#include "settings.h"
#include "settings_view.h"

#include <SFML/System/String.hpp>

options_controls_view::options_controls_view()
  : settings_view(sf::String("Controls"), get_controls_settings())
{
}

#endif // LOGIC_ONLY
