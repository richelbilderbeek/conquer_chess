#ifndef CLOCK_VIEW_ITEM_H
#define CLOCK_VIEW_ITEM_H

#include <string>
#include <vector>

/// The items of the 'Clock' screen, as in requirement R15
enum class clock_view_item
{
  use_clock,
  time,
  increment,
  go_back
};

/// Get all the clock_view_item values
std::vector<clock_view_item> get_all_clock_view_items() noexcept;

/// Get the item below, going back to the first after the last.
/// If no clock is used, the detailed options are skipped, as these are disabled (R15.2)
clock_view_item get_below(clock_view_item item, bool use_clock) noexcept;

/// Get the item above, going to the last before the first.
/// If no clock is used, the detailed options are skipped, as these are disabled (R15.2)
clock_view_item get_above(clock_view_item item, bool use_clock) noexcept;

/// Is the item enabled? If no clock is used, the detailed options are disabled (R15.2)
bool is_enabled(clock_view_item item, bool use_clock) noexcept;

/// The text on the label of an item, such as 'Use clock?'
std::string to_human_str(clock_view_item item) noexcept;

/// Test this class and its free functions
void test_clock_view_item();

#endif // CLOCK_VIEW_ITEM_H
