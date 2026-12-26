#include "menu_view_options_item.h"

#include "program_state.h"

#include <algorithm>
#include <cassert>
#include <iterator>
#include <string>
#include <vector>

#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum

std::vector<menu_view_options_item> get_all_menu_view_options_items() noexcept
{
  const auto a{magic_enum::enum_values<menu_view_options_item>()};
  std::vector<menu_view_options_item> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

menu_view_options_item get_next(const menu_view_options_item item)
{
  const auto v{get_all_menu_view_options_items()};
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

menu_view_options_item get_previous(const menu_view_options_item& item)
{
  const auto v{get_all_menu_view_options_items()};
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

std::string to_human_str(const menu_view_options_item item) noexcept
{
  switch (item)
  {
    case menu_view_options_item::clock: return "Clock";
    case menu_view_options_item::laws: return "Laws";
    case menu_view_options_item::controls: return "Controls";
    case menu_view_options_item::audio_and_video: return "Audio and video";
    default:
    case menu_view_options_item::go_back:
      assert(item == menu_view_options_item::go_back);
      return "Go back";
  }
}

program_state to_program_state(const menu_view_options_item item) noexcept
{
  switch (item)
  {
    case menu_view_options_item::clock: return program_state::option_clock; // R15.6
    case menu_view_options_item::laws: return program_state::option_laws;
    case menu_view_options_item::controls: return program_state::controls; // R17.7
    case menu_view_options_item::audio_and_video: return program_state::option_video_and_audio;
    default:
    case menu_view_options_item::go_back:
      assert(item == menu_view_options_item::go_back);
      return program_state::main_menu;
  }
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_menu_view_options_item()
{
  #ifndef NDEBUG
  // to_program_state
  {
    assert(to_program_state(menu_view_options_item::clock) == program_state::option_clock);
    assert(to_program_state(menu_view_options_item::laws) == program_state::option_laws);
    assert(to_program_state(menu_view_options_item::audio_and_video) == program_state::option_video_and_audio);
    assert(to_program_state(menu_view_options_item::go_back) == program_state::main_menu);
  }
  // The 'Options' screen has the buttons 'Clock', 'Laws', 'Controls', 'Audio and video' and 'Go back' (`R14.1`)
  // `R14.1`: The 'Options' screen has the following buttons: 'Clock', 'Laws', 'Controls', 'Audio and video' and 'Go back'
  {
    assert(get_all_menu_view_options_items().size() == 5);
    assert(get_next(menu_view_options_item::clock) == menu_view_options_item::laws);
    assert(get_next(menu_view_options_item::laws) == menu_view_options_item::controls);
    assert(get_next(menu_view_options_item::controls) == menu_view_options_item::audio_and_video);
    assert(get_next(menu_view_options_item::audio_and_video) == menu_view_options_item::go_back);
    assert(get_next(menu_view_options_item::go_back) == menu_view_options_item::clock);
  }
  // Get previous
  {
    assert(get_previous(menu_view_options_item::clock) == menu_view_options_item::go_back);
    assert(get_previous(menu_view_options_item::laws) == menu_view_options_item::clock);
  }
  // to_human_str gives the text on the buttons (`R14.1`)
  // `R14.1`: The 'Options' screen has the following buttons: 'Clock', 'Laws', 'Controls', 'Audio and video' and 'Go back'
  {
    assert(to_human_str(menu_view_options_item::clock) == "Clock");
    assert(to_human_str(menu_view_options_item::laws) == "Laws");
    assert(to_human_str(menu_view_options_item::controls) == "Controls");
    assert(to_human_str(menu_view_options_item::audio_and_video) == "Audio and video");
    assert(to_human_str(menu_view_options_item::go_back) == "Go back");
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
