#include "resource_loader.h"
#include <string>

#ifndef LOGIC_ONLY

#include "game_resources.h"
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

resource_loader::resource_loader()
  : m_index{0}
{

}

double get_progress(const resource_loader& loader) noexcept
{
  assert(loader.get_n_items() > 0);
  const double f{
    static_cast<double>(loader.get_index())
    / static_cast<double>(loader.get_n_items())
  };
  assert(f >= 0.0);
  assert(f <= 1.0);
  return f;
}

bool resource_loader::are_input_prompt_textures_loaded() const noexcept
{
  // Start loading, loading screen fonts, songs, textures, then input prompts
  constexpr int index_after_input_prompts{5};
  return m_index >= index_after_input_prompts;
}

bool resource_loader::is_done() const noexcept
{
  assert(m_index <= get_n_items());
  if (m_is_done)
  {
    // Ensure all items are loaded
    assert(m_index == get_n_items());
  }
  else {
    // Ensure all items are loaded
    assert(m_index < get_n_items() && "Increase the value in resource_load::get_n_items");
  }
  return m_is_done;
}

void resource_loader::process_next()
{
  if (is_done())
  {
    return;
  }
  // The loading takes place when the number of resources in that
  // group is calculated
  using count_function = int (*)(game_resources&);
  const std::vector<std::pair<count_function, std::string>> groups{
    {[](game_resources& r) { return r.get_n_loading_screen_fonts(); }, "loading screen fonts"},
    {[](game_resources& r) { return r.get_n_loading_screen_songs(); }, "loading screen songs"},
    {[](game_resources& r) { return r.get_n_loading_screen_textures(); }, "loading screen textures"},
    // R10.3: the input prompt textures are loaded early,
    // so that the 'Loading' screen can show the Controls Bar
    {[](game_resources& r) { return r.get_n_input_prompt_textures(); }, "input prompt textures"},
    {[](game_resources& r) { return r.get_n_fonts(); }, "fonts"},
    {[](game_resources& r) { return r.get_n_songs(); }, "songs"},
    {[](game_resources& r) { return r.get_n_sound_effects(); }, "sound effects"},
    {[](game_resources& r) { return r.get_n_options_controls_textures(); }, "game options controls menu textures"},
    {[](game_resources& r) { return r.get_n_options_laws_textures(); }, "game options laws menu textures"},
    {[](game_resources& r) { return r.get_n_options_video_and_audio_textures(); }, "game options video and audio menu textures"},
    {[](game_resources& r) { return r.get_n_map_textures(); }, "maps"},
    {[](game_resources& r) { return r.get_n_physical_controller_type_textures(); }, "physical controller textures"},
    {[](game_resources& r) { return r.get_n_piece_textures(); }, "piece textures"},
    {[](game_resources& r) { return r.get_n_piece_action_textures(); }, "piece actions"},
    {[](game_resources& r) { return r.get_n_piece_portrait_textures(); }, "piece portraits"},
    {[](game_resources& r) { return r.get_n_lobby_menu_textures(); }, "lobby menu textures"},
    {[](game_resources& r) { return r.get_n_themba_textures(); }, "Themba textures"},
    {[](game_resources& r) { return r.get_n_artwork_textures(); }, "artwork textures"},
    {[](game_resources& r) { return r.get_n_board_game_textures(); }, "board game textures"},
    {[](game_resources& r) { return r.get_n_misc_textures(); }, "miscellaneous textures"},
    {[](game_resources& r) { return r.get_n_textures(); }, "textures"}
  };
  assert(static_cast<int>(groups.size()) + 1 == get_n_items() && "Change the value in resource_load::get_n_items");
  if (m_index == 0)
  {
    m_descriptor = "Start loading";
  }
  else
  {
    const auto& group{groups.at(static_cast<std::size_t>(m_index - 1))};
    m_descriptor = "Loaded " + std::to_string(group.first(game_resources::get())) + " " + group.second;
    m_is_done = m_index + 1 == get_n_items();
  }
  ++m_index;
  assert(m_index <= get_n_items());
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_resource_loader()
{
  resource_loader r;
  assert(get_progress(r) == 0.0);
  assert(r.get_index() == 0);
  assert(!r.is_done());
  assert(!r.are_input_prompt_textures_loaded());
  for (int i{0}; i != r.get_n_items(); ++i)
  {
    assert(r.get_index() == i);
    r.process_next();
  }
  assert(get_progress(r) == 1.0);
  assert(r.are_input_prompt_textures_loaded());
  assert(r.get_index() == r.get_n_items());
  assert(r.is_done());
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}


#endif // LOGIC_ONLY
