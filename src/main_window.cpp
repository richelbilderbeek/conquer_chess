#include "main_window.h"
#include "steam.h"
#include "sfml_helper.h"
#include "cc_cli_options.h"
#include "delta_t.h"
#include "game_speed.h"
#include "program_state.h"
#include "race.h"
#include "replay.h"
#include "side.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <algorithm>
#include <iterator>
#include <memory>
#include <string>

#ifndef LOGIC_ONLY

#include "about_view.h"
#include "controls_view.h"
#include "end_of_game.h"
#include "replay_file.h"
#include "replay_overview.h"
#include "save_game.h"
#include "chess_color.h"

#include <functional>
#include <map>
#include <vector>
#include "diagnostics_file.h"
#include "draw.h"
#include "game_options.h"
#include "game_resources.h"
#include "game_view.h"
#include "loading_view.h"
#include "lobby_options.h"
#include "lobby_view.h"
#include "menu_view.h"
//#include "options_view.h"
#include "clock_view.h"
#include "options_laws_view.h"
#include "options_menu_view.h"
#include "options_video_and_audio_view.h"
#include "render_window.h"
#include "replay_view.h"
#include "stub_view.h"
#include "screen_rect.h"

#include <cassert>
#include <cmath>
#include <optional>
#include <utility>

namespace {

/// The character size of the debug text
constexpr int debug_character_size{16};

} // namespace

main_window::main_window(cc_cli_options  options)
  : m_cli_options{std::move(options)}
{
  // The music in the 'Loading' screen is soft
  constexpr float loading_music_volume_percentage{10.0F};
  game_resources::get().get_loading_screen_songs().get_heroes().setVolume(
    loading_music_volume_percentage
  );
  game_resources::get().get_loading_screen_songs().get_heroes().play();


  m_views[program_state::about] = std::make_unique<about_view>();
  m_views[program_state::game] = std::make_unique<game_view>();
  m_views[program_state::controls] = std::make_unique<controls_view>();
  m_views[program_state::loading] = std::make_unique<loading_view>();
  m_views[program_state::lobby] = std::make_unique<lobby_view>();
  m_views[program_state::main_menu] = std::make_unique<menu_view>();
  m_views[program_state::option_laws] = std::make_unique<options_laws_view>();
  m_views[program_state::option_video_and_audio] = std::make_unique<option_video_and_audio_view>();
  m_views[program_state::options] = std::make_unique<options_menu_view>();
  m_views[program_state::option_clock] = std::make_unique<clock_view>();
  m_views[program_state::replay] = std::make_unique<replay_view>();
  m_views[program_state::replay_overview] = std::make_unique<stub_view>(create_replay_overview_view());
  m_views[program_state::end_of_game] = std::make_unique<stub_view>(create_end_of_game_view());

  // R9.16: the example game is from the Lichess database
  m_replay = get_example_replay();
  // R21.4, R21.5: the example game is from the Lichess database, of January 2013
  m_replay_info_lines = get_replay_info_lines(save_game("Unknown", "Unknown", "2013-01, on Lichess", action_history()));

  // All programs states have a view
  for (const auto s: get_all_program_states())
  {
    // If this fails, add the view corresponding to the game to 'm_views'
    assert(m_views.find(s) != std::end(m_views));
  }
  // All programs states are inactive and have no suggested next start
  for (const auto s: get_all_program_states())
  {
    assert(!m_views[s]->is_active());
    assert(!m_views[s]->get_next_state().has_value());
  }
  // Start and stop
  for (const auto s: get_all_program_states())
  {
    assert(!m_views[s]->is_active());
    m_views[s]->start();
    assert(m_views[s]->is_active());
    const delta_t short_tick(0.01);
    m_views[s]->tick(short_tick);
    m_views[s]->draw();
    m_views[s]->stop();
    assert(!m_views[s]->is_active());
  }

  // Setup the game options
  m_game_options.reset(); // All default
  m_game_options.set_show_debug_info(
    m_cli_options.get_do_show_debug_info()
  );
}

void main_window::exec()
{
  m_views[program_state::loading]->start();

  while (get_render_window().isOpen())
  {
    run_steam_callbacks(); // R44.2
    // Process user input and play game until instructed to exit
    const bool must_quit{process_events()};
    if (must_quit)
    {
      return;
    }

    // Go to the next state
    tick();

    // Show the new state
    show();
  }
  get_render_window().close();
}

bool main_window::process_events()
{
  while (std::optional<sf::Event> event = get_render_window().pollEvent())
  {
    const bool stop_program{process_event(*event)};
    if (stop_program)
    {
      return true;
    }
  }
  return false; // Do not close the window :-)
}

bool main_window::process_event(sf::Event& event)
{
  // General events
  if (event.is<sf::Event::Resized>())
  {
    process_resize_event(event);
    return false; // Do not close the program
  }
  if (event.is<sf::Event::KeyPressed>())
  {
    const sf::Keyboard::Key key_pressed = event.getIf<sf::Event::KeyPressed>()->code;
    if (key_pressed == sf::Keyboard::Key::F3)
    {
      m_game_options.set_show_debug_info(
        !m_game_options.get_show_debug_info()
      );
      return false; // Done. Do not close the program
    }
  }

  // Specific
  return m_views[m_program_state]->process_event(event);
}
void main_window::process_resize_event(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());

  // Add screen size to diagnostics file
  diagnostics_file().add_screen_size(
    static_cast<int>(event.getIf<sf::Event::Resized>()->size.x),
    static_cast<int>(event.getIf<sf::Event::Resized>()->size.y)
  );

  // From https://www.sfml-dev.org/tutorials/2.2/graphics-view.php#showing-more-when-the-window-is-resized
  const sf::FloatRect visible_area(
    {0.0F, 0.0F},
    sf::Vector2f(event.getIf<sf::Event::Resized>()->size)
  );
  get_render_window().setView(sf::View(visible_area));

  // Resize all windows
  for (const auto s: get_all_program_states())
  {
    m_views[s]->process_resize_event(event);
  }

}

void main_window::collect_from_view()
{
  // Get the replay of a played game
  if (m_program_state == program_state::game)
  {
    auto *const p{dynamic_cast<game_view*>(m_views[program_state::game].get())};
    assert(p);
    m_replay = p->get_replay();
    // R27.3: remember the result, to show at the 'End of game' screen
    m_is_last_game_aborted = p->is_aborted();
    m_last_game_result_text = get_end_of_game_result_text(p->get_game_controller(), m_is_last_game_aborted);
    // R27.4: remember the statistics, to show at the 'End of game' screen
    m_last_game_statistics_lines = get_end_of_game_statistics_lines(p->get_game_controller());
    // R20.17: the game that has been played so far is always saved
    const auto& lobby{p->get_game_controller().get_lobby_options()};
    const save_game g(
      lobby.get_name(lobby.get_side(chess_color::white)), // R19.4
      lobby.get_name(lobby.get_side(chess_color::black)),
      p->get_start_date_time(),
      m_replay.get_action_history().get_value()
    );
    m_last_replay_filename = save_replay(g);
    m_replay_info_lines = get_replay_info_lines(g); // R21.4, R21.5
  }
  // Get the lobby options
  else if (m_program_state == program_state::lobby)
  {
    auto *const p{dynamic_cast<lobby_view*>(m_views[program_state::lobby].get())};
    assert(p);
    if (p->has_accepted())
    {
      m_lobby_options = p->get_lobby_options();
    }
    else
    {

    }
  }
  else if (m_program_state == program_state::main_menu)
  {
    // R12.8: F1 starts a game to playtest quicker
    const auto *const p{dynamic_cast<menu_view*>(m_views[program_state::main_menu].get())};
    assert(p);
    if (p->is_playtest())
    {
      m_lobby_options = create_playtest_lobby_options();
    }
  }
  else if (m_program_state == program_state::controls)
  {
    // R22.7, R25.4: keep the controls the players set up
    auto *const p{dynamic_cast<controls_view*>(m_views[m_program_state].get())};
    assert(p);
    m_physical_controllers = p->get_physical_controllers();
  }
  else if (m_program_state == program_state::option_clock)
  {
    // R15: the settings of the chess clock are used at once
    auto *const p{dynamic_cast<clock_view*>(m_views[program_state::option_clock].get())};
    assert(p);
    m_game_options = p->get_game_options();
  }
  else if (m_program_state == program_state::option_laws)
  {
    auto *const p{dynamic_cast<options_laws_view*>(m_views[program_state::option_laws].get())};
    assert(p);
    if (p->has_accepted())
    {
        m_game_options = p->get_game_options();
    }
  }
  else if (m_program_state == program_state::option_video_and_audio)
  {
    auto *const p{dynamic_cast<option_video_and_audio_view*>(m_views[program_state::option_video_and_audio].get())};
    assert(p);
    if (p->has_accepted())
    {
        m_game_options = p->get_game_options();
    }
  }
}

void main_window::pass_to_view(const program_state s)
{
  // Re-/set the game options
  if (s == program_state::game)
  {
    auto *const p{dynamic_cast<game_view*>(m_views[program_state::game].get())};
    assert(p);
    p->set_game_options(m_game_options);
    p->set_lobby_options(m_lobby_options);
    p->set_cli_options(m_cli_options);
    p->set_physical_controllers(m_physical_controllers);
  }
  else if (s == program_state::end_of_game)
  {
    auto *const p{dynamic_cast<stub_view*>(m_views[program_state::end_of_game].get())};
    assert(p);
    set_end_of_game(*p, m_last_game_result_text, m_is_last_game_aborted);
    std::vector<sf::String> lines{p->get_lines()};
    // R27.4: show the statistics below the result
    lines.insert(std::next(std::begin(lines)), std::begin(m_last_game_statistics_lines), std::end(m_last_game_statistics_lines));
    // R27.5, R20.17: the replay has been saved
    lines.emplace_back("Saved as " + m_last_replay_filename);
    p->set_lines(lines);
  }
  else if (s == program_state::replay_overview)
  {
    // R28.1, R28.5: show all replays, R28.2, R28.6: select one and view it
    auto *const p{dynamic_cast<stub_view*>(m_views[program_state::replay_overview].get())};
    assert(p);
    m_replay_overview = replay_overview(get_replay_filenames());
    const auto update_lines{
      [this, p]()
      {
        constexpr int max_n_lines{9};
        std::vector<sf::String> lines;
        for (const auto& line: m_replay_overview.get_lines(max_n_lines))
        {
          lines.emplace_back(line);
        }
        lines.emplace_back("");
        lines.emplace_back("Up/Down: select, Enter: view, Esc: back");
        p->set_lines(lines);
      }
    };
    update_lines();
    std::map<sf::Keyboard::Key, std::function<void()>> actions;
    actions[sf::Keyboard::Key::Up] = [this, update_lines]() { m_replay_overview.select_previous(); update_lines(); };
    actions[sf::Keyboard::Key::Down] = [this, update_lines]() { m_replay_overview.select_next(); update_lines(); };
    std::map<sf::Keyboard::Key, program_state> next_states{{sf::Keyboard::Key::Escape, program_state::main_menu}};
    if (m_replay_overview.get_selected_filename().has_value())
    {
      actions[sf::Keyboard::Key::Enter] = [this]()
      {
        const save_game g{load_save_game(m_replay_overview.get_selected_filename().value())};
        m_replay = replay(g.get_action_history(), game_controller());
        m_replay_info_lines = get_replay_info_lines(g); // R21.4, R21.5
      };
      next_states[sf::Keyboard::Key::Enter] = program_state::replay;
    }
    p->set_actions(actions);
    p->set_next_states(next_states);
  }
  else if (s == program_state::lobby)
  {
    auto *const p{dynamic_cast<lobby_view*>(m_views[program_state::lobby].get())};
    assert(p);
    p->set_physical_controllers(m_physical_controllers);
  }
  else if (s == program_state::controls)
  {
    auto *const p{dynamic_cast<controls_view*>(m_views[s].get())};
    assert(p);
    p->set_physical_controllers(m_physical_controllers);
  }
  else if (s == program_state::option_clock)
  {
    auto *const p{dynamic_cast<clock_view*>(m_views[program_state::option_clock].get())};
    assert(p);
    p->set_game_options(m_game_options);
  }
  else if (s == program_state::option_laws)
  {
    auto *const p{dynamic_cast<options_laws_view*>(m_views[program_state::option_laws].get())};
    assert(p);
    p->set_game_options(m_game_options);
  }
  else if (s == program_state::option_video_and_audio)
  {
    auto *const p{dynamic_cast<option_video_and_audio_view*>(m_views[program_state::option_video_and_audio].get())};
    assert(p);
    p->set_game_options(m_game_options);
  }
  // Set the replay of the last game
  else if (s == program_state::replay)
  {
    auto *const p{dynamic_cast<replay_view*>(m_views[program_state::replay].get())};
    assert(p);
    p->set_replay(m_replay);
    p->set_info_lines(m_replay_info_lines); // R21.4, R21.5
  }
}

void main_window::set_new_state(const program_state s)
{
  // Respond to the old state closing
  collect_from_view();

  assert(m_program_state != s);

  assert(m_views[m_program_state]->is_active());
  assert(m_views[m_program_state]->get_next_state().has_value());
  m_views[m_program_state]->stop();
  assert(!m_views[m_program_state]->is_active());
  assert(!m_views[m_program_state]->get_next_state().has_value());

  // Respond to the new state starting
  pass_to_view(s);

  // Start the new state
  m_program_state = s;

  assert(!m_views[m_program_state]->is_active());
  assert(!m_views[m_program_state]->get_next_state().has_value());
  m_views[m_program_state]->start();
  assert(m_views[m_program_state]->is_active());
  assert(!m_views[m_program_state]->get_next_state().has_value());
}

void main_window::show()
{
  // Start drawing the new frame, by clearing the screen
  get_render_window().clear();

  m_views[m_program_state]->draw();

  if (m_game_options.get_show_debug_info()) {
    show_debug_info();
  }

  // Display all shapes
  get_render_window().display();

  m_sleep_scheduler.tick();
}

void main_window::show_debug_info()
{
  const auto debug_rect = screen_rect(
    screen_coordinate(4, 4),
    screen_coordinate(400, 30)
  );
  const int fps{
    static_cast<int>(std::round(m_sleep_scheduler.get_fps()))
  };
  draw_rectangle(debug_rect, semi_transparent_grey);
  draw_text(
    std::to_string(fps) + std::string(" FPS, ")
    + to_str(m_program_state) + ", "
    + to_str(m_lobby_options.get_race(side::lhs))
    + std::string(" vs ")
    + to_str(m_lobby_options.get_race(side::rhs)),
    debug_rect,
    debug_character_size
  );
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_main_window()
{
  #ifndef NDEBUG
  {
    const cc_cli_options options;
    const main_window w(options);
    assert(w.get_program_state() == program_state::loading);
  }

  #endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

void main_window::tick()
{
  const double dt_raw{
    get_speed_multiplier(m_game_options.get_game_speed())
      / m_sleep_scheduler.get_fps()
  };
  // For the first frames, dt_raw may be too big
  const delta_t dt{std::min(dt_raw, 1.0)};

  m_views[m_program_state]->tick(dt);

  const auto next_state{m_views[m_program_state]->get_next_state()};
  if (next_state.has_value()) {
    set_new_state(next_state.value());
  }
}

#endif // LOGIC_ONLY

