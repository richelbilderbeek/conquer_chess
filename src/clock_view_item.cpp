#include "clock_view_item.h"

#include <cassert>
#include <string>
#include <vector>

std::vector<clock_view_item> get_all_clock_view_items() noexcept { return {}; }
clock_view_item get_below(const clock_view_item item, const bool /* use_clock */) noexcept { return item; }
clock_view_item get_above(const clock_view_item item, const bool /* use_clock */) noexcept { return item; }
bool is_enabled(const clock_view_item /* item */, const bool /* use_clock */) noexcept { return false; }
std::string to_human_str(const clock_view_item /* item */) noexcept { return ""; }

void test_clock_view_item()
{
#ifndef NDEBUG
  // `R15.2`, `R15.3`, `R15.4`, `R15.5`: the 'Clock' screen has the options
  // 'Use clock?', 'Time on the clock', 'Increment per move' and a 'Go back' button
  {
    assert(get_all_clock_view_items().size() == 4);
    assert(to_human_str(clock_view_item::use_clock) == "Use clock?");
    assert(to_human_str(clock_view_item::time) == "Time on the clock");
    assert(to_human_str(clock_view_item::increment) == "Increment per move");
    assert(to_human_str(clock_view_item::go_back) == "Go back");
  }
  // `R15.2`: In case of 'No', the more detailed chess clock options are disabled
  {
    assert(is_enabled(clock_view_item::use_clock, false));
    assert(!is_enabled(clock_view_item::time, false));
    assert(!is_enabled(clock_view_item::increment, false));
    assert(is_enabled(clock_view_item::go_back, false));
    assert(is_enabled(clock_view_item::time, true));
    assert(is_enabled(clock_view_item::increment, true));
    // Disabled items are skipped
    assert(get_below(clock_view_item::use_clock, false) == clock_view_item::go_back);
    assert(get_above(clock_view_item::go_back, false) == clock_view_item::use_clock);
    assert(get_below(clock_view_item::go_back, false) == clock_view_item::use_clock);
    assert(get_above(clock_view_item::use_clock, false) == clock_view_item::go_back);
    // Enabled items are not skipped
    assert(get_below(clock_view_item::use_clock, true) == clock_view_item::time);
    assert(get_below(clock_view_item::time, true) == clock_view_item::increment);
    assert(get_below(clock_view_item::increment, true) == clock_view_item::go_back);
    assert(get_above(clock_view_item::use_clock, true) == clock_view_item::go_back);
    assert(get_above(clock_view_item::increment, true) == clock_view_item::time);
  }
#endif // NDEBUG
}
