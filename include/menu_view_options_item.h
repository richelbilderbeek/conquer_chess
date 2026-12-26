#ifndef MENU_VIEW_OPTIONS_ITEM_H
#define MENU_VIEW_OPTIONS_ITEM_H

#include "program_state.h"

#include <string>
#include <vector>

/// The items of the 'Options' screen, as in requirement R14.1
enum class menu_view_options_item
{
  clock,
  laws,
  controls,
  audio_and_video,
  go_back
};

std::vector<menu_view_options_item> get_all_menu_view_options_items() noexcept;

menu_view_options_item get_next(const menu_view_options_item item);
menu_view_options_item get_previous(const menu_view_options_item& item);

void test_menu_view_options_item();

/// The screen activating the item goes to, e.g. the 'Controls' screen (R17.7)
program_state to_program_state(const menu_view_options_item item) noexcept;

/// The text on the button of an item, such as 'Audio and video'
std::string to_human_str(const menu_view_options_item item) noexcept;

#endif // MENU_VIEW_OPTIONS_ITEM_H
