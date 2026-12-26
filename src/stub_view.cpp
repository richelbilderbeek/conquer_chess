#include "stub_view.h"

#include "end_of_game.h"

#include <string>

#ifndef LOGIC_ONLY

#include "artwork_textures.h"
#include "chess_color.h"
#include "controls_bar.h"
#include "delta_t.h"
#include "draw.h"
#include "game_resources.h"
#include "program_state.h"
#include "screen_coordinate.h"
#include "screen_rect.h"
#include "sfml_helper.h"

#include <SFML/System/String.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <algorithm>
#include <cassert>
#include <map>
#include <utility>
#include <vector>

namespace {

/// The width of the panel with the title and the text
constexpr int panel_width{800};

/// The height of the title
constexpr int title_height{100};

/// The height of a line of text
constexpr int line_height{50};

/// The distance between the panels and the top of the window
constexpr int top_margin{32};

/// The rectangle of the title, at the top-center of the window (R10.2)
screen_rect get_title_rect(const screen_rect& window)
{
  const int x1{(get_width(window) - panel_width) / 2};
  return screen_rect(
    screen_coordinate(x1, top_margin),
    screen_coordinate(x1 + panel_width, top_margin + title_height)
  );
}

/// The rectangle of the text, below the title
screen_rect get_text_rect(const screen_rect& window, const int n_lines)
{
  const auto title{get_title_rect(window)};
  const int y1{title.get_br().get_y() + top_margin};
  return screen_rect(
    screen_coordinate(title.get_tl().get_x(), y1),
    screen_coordinate(title.get_br().get_x(), y1 + (std::max(1, n_lines) * line_height))
  );
}

} // namespace

stub_view::stub_view(
  sf::String title,
  std::vector<sf::String> lines,
  std::map<sf::Keyboard::Key, program_state> next_states
) : m_lines{std::move(lines)},
    m_next_states{std::move(next_states)},
    m_title{std::move(title)}
{
  m_controls_bar.set_draw_player_controls(false);
}

void stub_view::draw_impl()
{
  draw_texture(artwork_textures::get_all_races(1), m_window);
  // R10.2: the name of the screen at the top-center, on the lighter chess square background
  const auto title{get_title_rect(m_window)};
  draw_texture(get_strip_texture(chess_color::white), title);
  draw_big_text(m_title, title);
  const auto text{get_text_rect(m_window, static_cast<int>(m_lines.size()))};
  draw_texture(get_strip_texture(chess_color::white), text);
  draw_normal_texts(m_lines, text);
  m_controls_bar.draw();
}

bool stub_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    return true; // Close the program
  }
  if (const auto* const key{event.getIf<sf::Event::KeyPressed>()})
  {
    const auto there{m_next_states.find(key->code)};
    if (there != std::end(m_next_states))
    {
      set_next_state(there->second);
    }
  }
  return false;
}

void stub_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_coordinate br{to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)};
  m_window = screen_rect(screen_coordinate(0, 0), br);
  // R25.3: the Controls Bar is at the same height on all screens
  m_controls_bar.set_screen_rect(screen_rect(screen_coordinate(0, 0), br));
}

void stub_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
}

void stub_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

void stub_view::tick_impl(const delta_t /* dt */)
{
  assert(is_active());
}

stub_view create_end_of_game_view()
{
  // The lines and keys are set after each game, see 'set_end_of_game'
  return {sf::String("End of game"), {}, {}};
}

void set_end_of_game(stub_view& v, const std::string& result_text, const bool is_aborted)
{
  // R27.3: show who has won, or that the game ended in a draw or was aborted
  std::vector<sf::String> lines{
    sf::String(result_text),
    sf::String("")
  };
  const auto next_states{get_end_of_game_next_states(is_aborted)};
  for (const auto& [key, state]: next_states)
  {
    lines.emplace_back(get_end_of_game_key_text(key, state));
  }
  v.set_lines(lines);
  v.set_next_states(next_states);
}

stub_view create_replay_overview_view()
{
  return stub_view(
    sf::String("Replays"),
    {
      sf::String("This screen is not finished yet (R28)."),
      sf::String("It will show all your replays."),
      sf::String(""),
      sf::String("Press 'Enter' to view the example replay (R28.2)"),
      sf::String("Press 'Escape' to go back to the main menu (R28.3)")
    },
    {
      {sf::Keyboard::Key::Enter, program_state::replay},
      {sf::Keyboard::Key::Escape, program_state::main_menu}
    }
  );
}

#endif // LOGIC_ONLY
