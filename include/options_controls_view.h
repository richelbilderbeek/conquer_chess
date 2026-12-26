#ifndef OPTIONS_CONTROLS_VIEW_H
#define OPTIONS_CONTROLS_VIEW_H

#ifndef LOGIC_ONLY

#include "settings_view.h"

/// The 'Controls' screen, where the players go to their controls (R17)
///
/// The 'Controls' screen (R26.5):
///
/// \image html controls.jpg
class options_controls_view : public settings_view
{
public:
  options_controls_view();
};

#endif // LOGIC_ONLY

#endif // OPTIONS_CONTROLS_VIEW_H
