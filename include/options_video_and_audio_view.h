#ifndef OPTIONS_VIDEO_AND_AUDIO_VIEW_H
#define OPTIONS_VIDEO_AND_AUDIO_VIEW_H

#ifndef LOGIC_ONLY

#include "settings_view.h"

/// The 'Audio and video' screen, where the player sets the volumes (R18)
///
/// The 'Audio and video' screen (R26.5):
///
/// \image html audio_and_video.jpg
class option_video_and_audio_view : public settings_view
{
public:
  option_video_and_audio_view();
};

#endif // LOGIC_ONLY

#endif // OPTIONS_VIDEO_AND_AUDIO_VIEW_H
