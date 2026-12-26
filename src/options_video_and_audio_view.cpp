#include "options_video_and_audio_view.h"

#ifndef LOGIC_ONLY

#include "settings.h"
#include "settings_view.h"

#include <SFML/System/String.hpp>

option_video_and_audio_view::option_video_and_audio_view()
  : settings_view(sf::String("Audio and video"), get_audio_and_video_settings())
{
}

#endif // LOGIC_ONLY
