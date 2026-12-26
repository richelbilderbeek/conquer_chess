#ifndef CONTROLS_VIEW_ITEM_H
#define CONTROLS_VIEW_ITEM_H

#include "physical_controller.h"

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <vector>

/// The items in the Controls dialog.
enum class controls_view_item
{
  type, up, right, down, left,
  action_1, action_2, action_3, action_4,
  do_action, next_action
};

std::vector<controls_view_item> get_all_controls_view_items() noexcept;

controls_view_item get_next(const controls_view_item item) noexcept;
controls_view_item get_previous(const controls_view_item item) noexcept;

/// Is the item a key of a keyboard, such as 'up' or 'action_1'?
/// Returns false for the controller type and the mouse buttons
bool is_keyboard_item(const controls_view_item item) noexcept;

/// Set the key of an item, such as 'up' or 'action_1' (R17.3)
void set_key(physical_controller& c, const controls_view_item item, const sf::Keyboard::Key key);

/// Set the mouse button of an item, 'do_action' or 'next_action' (R17.4)
void set_button(physical_controller& c, const controls_view_item item, const sf::Mouse::Button button);

void test_controls_view_item();

#endif // controls_VIEW_ITEM_H
