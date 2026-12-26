#include "menu_view_item.h"

#include <algorithm>
#include <cassert>
#include <iterator>
#include <vector>

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

std::vector<menu_view_item> get_all_menu_view_items() noexcept
{
  const auto a{magic_enum::enum_values<menu_view_item>()};
  std::vector<menu_view_item> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

menu_view_item get_down(const menu_view_item there) noexcept
{
  switch (there)
  {
    case menu_view_item::start: return menu_view_item::options;
    case menu_view_item::options: return menu_view_item::about;
    case menu_view_item::about: return menu_view_item::quit;
    default:
    case menu_view_item::quit:
      assert(there == menu_view_item::quit);
      return menu_view_item::start;
  }
}

menu_view_item get_left(const menu_view_item there) noexcept
{
  return there;
}

menu_view_item get_right(const menu_view_item there) noexcept
{
  return there;
}

menu_view_item get_up(const menu_view_item there) noexcept
{
  switch (there)
  {
    case menu_view_item::options: return menu_view_item::start;
    case menu_view_item::about: return menu_view_item::options;
    case menu_view_item::quit: return menu_view_item::about;
    default:
    case menu_view_item::start:
      assert(there == menu_view_item::start);
      return menu_view_item::quit;
  }
}


menu_view_item get_next(const menu_view_item item)
{
  const auto v{get_all_menu_view_items()};
  auto there{std::find(std::begin(v), std::end(v), item)};
  assert(there != std::end(v));
  if (there == std::end(v) - 1)
  {
    assert(!v.empty());
    const auto t{v.front()};
    return t;
  }
  return *(++there);
}

menu_view_item get_previous(const menu_view_item& item)
{
  const auto v{get_all_menu_view_items()};
  auto there{std::find(std::begin(v), std::end(v), item)};
  assert(there != std::end(v));
  if (there == std::begin(v))
  {
    assert(!v.empty());
    const auto t{v.back()};
    return t;
  }
  return *(--there);
}


// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_menu_view_item()
{
  #ifndef NDEBUG
  // The main menu has the items 'Start', 'Options', 'About' and 'Quit' (`R12.3`),
  // `R12.3`: The main menu has the following items: 'Start', 'Options', 'About' and 'Quit'
  // where 'Options' takes the player to the 'Options' screen (`R12.5`),
  // `R12.5`: In the main menu, navigating to 'Options' takes the player to the 'Options' screen
  // so the main menu has no sub-menu to go to
  {
    assert(get_all_menu_view_items().size() == 5);
    assert(get_right(menu_view_item::options) == menu_view_item::options);
  }
  /// Tests R12.3: The main menu has the items 'Start', 'Replays', 'Options', 'About' and 'Quit'
  {
    const std::vector<menu_view_item> expected{
      menu_view_item::start, menu_view_item::replays, menu_view_item::options,
      menu_view_item::about, menu_view_item::quit
    };
    assert(get_all_menu_view_items() == expected);
    assert(get_down(menu_view_item::start) == menu_view_item::replays);
    assert(get_down(menu_view_item::replays) == menu_view_item::options);
    assert(get_up(menu_view_item::options) == menu_view_item::replays);
    assert(get_up(menu_view_item::replays) == menu_view_item::start);
  }
  // get_up for the options items
  {
    assert(get_up(menu_view_item::about) == menu_view_item::options);
    assert(get_up(menu_view_item::quit) == menu_view_item::about);
    assert(get_up(menu_view_item::start) == menu_view_item::quit);
  }
  // get_down
  {
    assert(get_down(menu_view_item::about) == menu_view_item::quit);
    assert(get_down(menu_view_item::options) == menu_view_item::about);
    assert(get_down(menu_view_item::quit) == menu_view_item::start);
  }
  // get_left
  {
    assert(get_left(menu_view_item::about) == menu_view_item::about);
    assert(get_left(menu_view_item::options) == menu_view_item::options);
    assert(get_left(menu_view_item::quit) == menu_view_item::quit);
    assert(get_left(menu_view_item::start) == menu_view_item::start);
  }
  // get_right
  {
    assert(get_right(menu_view_item::about) == menu_view_item::about);
    assert(get_right(menu_view_item::quit) == menu_view_item::quit);
    assert(get_right(menu_view_item::start) == menu_view_item::start);
  }
  // get_up
  {
    assert(get_down(menu_view_item::about) == menu_view_item::quit);
    assert(get_down(menu_view_item::options) == menu_view_item::about);
    assert(get_down(menu_view_item::quit) == menu_view_item::start);
    assert(get_down(menu_view_item::start) == menu_view_item::options);
  }
  // get_next and get_previous are symmetrical
  {
    for (const auto i: get_all_menu_view_items())
    {
      assert(i == get_next(get_previous(i)));
      assert(i == get_previous(get_next(i)));
    }
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
