#ifndef LOBBY_VIEW_ITEM_H
#define LOBBY_VIEW_ITEM_H

#include <vector>

/// The items in the Lobby.
///
/// The thing that are set in the Lobby dialog.
enum class lobby_view_item
{
  name, color, race, start
};

std::vector<lobby_view_item> get_all_lobby_view_items() noexcept;

/// The item the cursor is on when the 'Lobby' screen starts.
/// R19.19: the 'Ready' button, to allow for a quick start
lobby_view_item get_initial_lobby_view_item() noexcept;

lobby_view_item get_next(const lobby_view_item item);
lobby_view_item get_previous(const lobby_view_item& item);

void test_lobby_view_item();

#endif // MENU_VIEW_ITEM_H
