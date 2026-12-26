#ifndef OPTIONS_LAWS_VIEW_H
#define OPTIONS_LAWS_VIEW_H

#ifndef LOGIC_ONLY

#include "settings_view.h"

/// The 'Laws' screen, where the player sets the laws of the game (R16)
///
/// The 'Laws' screen (R26.5):
///
/// \image html laws.jpg
class options_laws_view : public settings_view
{
public:
  options_laws_view();
};

#endif // LOGIC_ONLY

#endif // OPTIONS_LAWS_VIEW_H
