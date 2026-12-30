/// @mainpage Conquer Chess
///
/// Welcome to Conquer Chess
///
/// - [Conquer Chess homepage](https://richelbilderbeek.github.io/conquer_chess/)
///
/// The main window is called \link{main_window}.
///
/// The class for the game logic is called \link{game}.
///
/// This game has some singletons:
///
/// - \link{get_render_window}: to get the one-and-only SFML render window
/// - \link{game_resources::get}: to get the one-and-only \link{game_resources}
/// - \link{game_options::get}: to get the one-and-only \link{game options}
/// - \link{physical_controllers::get}: to get the one-and-only \link{physical_controllers}
/// - \link{lobby_options::get}: to get the one-and-only \link{lobby_options}

// Use LOGIC_ONLY to be able to run on GitHub Actions

#include "about.h"
#include "about_view_layout.h"
#include "action_history.h"
#include "action_number.h"
#include "board_layout.h"
#include "board_to_text_options.h"
#include "castling_type.h"
#include "check_checkmate_method.h"
#include "checkmate_speed.h"
#include "test_requirements.h"
#include "settings.h"
#include "settings_view_layout.h"
#include "chess_clock.h"
#include "clock_view_item.h"
#include "clock_view_layout.h"
#include "cc_cli_options.h"
#include "chess_color.h"
#include "chess_move.h"
#include "controls_view_item.h"
#include "end_of_game.h"
#include "replay_file.h"
#include "save_game.h"
#include "replay_overview.h"
#include "ai.h"
#include "controls_view_layout.h"
#include "crash_report.h"
#include "delta_t.h"
#include "diagnostics_file.h"
#include "error_screen.h"
#include "fen_string.h"
#include "fonts.h"
#include "fps_clock.h"
#include "game.h"
#include "game_controller.h"
#include "game_coordinate.h"
#include "game_log.h"
#include "game_options.h"
#include "game_rect.h"
#include "game_speed.h"
#include "game_statistic_type.h"
#include "game_statistics.h"
#include "game_statistics_in_time.h"
#include "game_statistics_output_file.h"
#include "game_statistics_view_layout.h"
#include "game_statistics_widget_layout.h"
#include "game_view_layout.h"
#include "helper.h"
#include "in_game_controls_layout.h"
#include "in_game_time.h"
#include "key_bindings.h"
#include "laws.h"
#include "loading_screen_fonts.h"
#include "loading_screen_songs.h"
#include "lobby_options.h"
#include "lobby_view_item.h"
#include "lobby_view_layout.h"
#include "menu_view_item.h"
#include "menu_view_layout.h"
#include "theme.h"
#include "achievement.h"
#include "steam.h"
#include "fit_text.h"
#include "menu_view_options_item.h"
#include "options_menu_view_layout.h"
#include "message.h"
#include "message_type.h"
#include "mouse_bindings.h"
#include "navigation_controls_layout.h"
#include "options_controls_item.h"
#include "options_laws_item.h"
#include "options_video_and_audio_item.h"
#include "pgn_game_string.h"
#include "pgn_move_string.h"
#include "physical_controller.h"
#include "physical_controller_type.h"
#include "physical_controllers.h"
#include "piece.h"
#include "piece_action.h"
#include "piece_action_type.h"
#include "piece_actions.h"
#include "piece_id.h"
#include "piece_type.h"
#include "pieces.h"
#include "program_state.h"
#include "race.h"
#include "read_only.h"
#include "replay.h"
#include "replay_view_layout.h"
#include "resource_loader.h"
#include "screen_coordinate.h"
#include "screen_rect.h"
#include "sfml_helper.h"
#include "side.h"
#include "sleep_scheduler.h"
#include "songs.h"
#include "square.h"
#include "square_layout.h"
#include "starting_position_type.h"
#include "test_game.h"
#include "test_rules.h"
#include "user_input.h"
#include "user_input_type.h"
#include "user_inputs.h"
#include "volume.h"
#include "when_to_make_a_move_law.h"
#include <exception>
#include <string>
#ifndef LOGIC_ONLY
#include "loading_view.h"
#include "main_window.h"
#endif // LOGIC_ONLY



#include <cassert>
#include <csignal>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include <sstream>

void handle_abort_signal(int /* signal */);

#ifndef LOGIC_ONLY
/// Handle a crash, such as a segmentation fault:
/// write a crash report and let the crash happen (R30.5)
extern "C" void handle_crash_signal(int signal_number);
#endif // LOGIC_ONLY

/// Summarize the durations of frames, in milliseconds,
/// as used by the run-time speed profile (R5.3)
std::string summarize_frame_durations(std::vector<double> durations)
{
  assert(!durations.empty());
  std::sort(std::begin(durations), std::end(durations));
  const double sum{std::accumulate(std::begin(durations), std::end(durations), 0.0)};
  std::stringstream s;
  s << "Average frame (ms): " << sum / static_cast<double>(durations.size()) << '\n'
    << "Median frame (ms): " << durations[durations.size() / 2] << '\n'
    << "Slowest frame (ms): " << durations.back() << '\n'
  ;
  return s.str();
}

/// Get the winner of a game as text, which is 'None' if there is no winner
std::string to_winner_str(const game& g)
{
  const auto winner{g.get_winner()};
  return winner.has_value() ? to_str(winner.value()) : "None";
}

/// All tests are called from here, only in debug mode
void test()
{
#ifndef NDEBUG
  //test_rules();
  //test_game_controller();
  //assert(1 == 2);

  test_about();
  test_about_view_layout();
  test_action_history();
  test_action_number();
  test_board_layout();
  test_board_to_text_options();
  test_castling_type();
  test_check_checkmate_method();
  test_checkmate_speed();
  test_requirements();
  test_settings();
  test_settings_view_layout();
  test_chess_clock();
  test_clock_view_item();
  test_clock_view_layout();
  test_chess_color();
  test_chess_move();
  test_control_action_type();
  test_controller();
  test_controls_view_item();
  test_end_of_game();
  test_replay_file();
  test_save_game();
  test_replay_overview();
  test_ai();
  test_controls_view_layout();
  test_cli_options();
  test_delta_t();
  test_diagnostics_file();
  test_error_screen();
  test_fen_string();
  test_fonts();
  test_fps_clock();
  test_game();
  test_game_controller();
  test_game_coordinate();
  test_game_info_layout();
  test_game_options();
  test_game_rect();
  test_game_speed();
  test_game_statistic_type();
  test_game_statistics();
  test_game_statistics_in_time();
  test_game_statistics_output_file();
  test_game_statistics_view_layout();
  test_game_view_layout();
  test_helper();
  test_id();
  test_in_game_controls_layout();
  test_in_game_time();
  test_key_bindings();
  test_laws();
  test_lobby_options();
  test_lobby_view_item();
  test_lobby_view_layout();
  test_loading_screen_fonts();
  test_loading_screen_songs();
  test_log();
  test_menu_view_item();
  test_menu_view_layout();
  test_theme();
  test_fit_text();
  test_achievement();
  test_steam();
  test_message();
  test_message_type();
  test_mouse_bindings();
  test_navigation_controls_layout();
  test_menu_view_options_item();
  test_options_menu_view_layout();
  test_options_controls_item();
  test_options_laws_item();
  test_options_video_and_audio_item();
  //test_options_view_item();
  //test_options_view_layout();
  test_pgn_game_string();
  test_pgn_move_string();
  test_physical_controller_type();
  test_physical_controllers();
  test_piece();
  test_piece_action();
  test_piece_action_type();
  test_piece_actions();
  test_piece_layout();
  test_piece_type();
  test_pieces();
  test_replay_view_layout();
  test_program_state();
  test_race();
  test_read_only();
  test_replay();
  test_rules();
  test_screen_coordinate();
  test_screen_rect();
  test_sfml_helper();
  test_side();
  test_sleep_scheduler();
  test_songs();
  test_square();
  test_starting_position_type();
  test_user_input();
  test_user_inputs();
  test_volume();
  test_when_to_make_a_move_law();

  // summarize_frame_durations (`R5.3`)
  {
    const std::string s{summarize_frame_durations({1.0, 2.0, 6.0})};
    assert(s == "Average frame (ms): 3\nMedian frame (ms): 2\nSlowest frame (ms): 6\n");
  }
  // to_winner_str
  {
    assert(to_winner_str(game()) == "None");
    assert(to_winner_str(get_played_scholars_mate().get_game()) == "white");
  }
  // handle_abort_signal, used to write an error log when the game crashes (`R23.6`)
  {
    const std::stringstream out;
    auto * const old_buf{std::cout.rdbuf(out.rdbuf())};
    handle_abort_signal(SIGABRT);
    std::cout.rdbuf(old_buf);
    assert(out.str().find("ERROR!") != std::string::npos);
  }

#ifndef LOGIC_ONLY
  test_loading_view();
  test_resource_loader();
#endif // LOGIC_ONLY

#endif // NDEBUG
}

/// Handle the abort signal, as triggered by a failing assert.
/// Note that, for now, this is mostly cosmetic:
/// in main, the stderr is redirected
/// to a file.
/// @note From \url{https://www.geeksforgeeks.org/cpp/how-to-handle-sigabrt-signal-in-cpp/}
void handle_abort_signal(int /* signal */)
{
    std::cout
      << "ERROR!\n"
      << "\n"
      << "I am sorry. This should never have happened. \n"
      << "\n"
      << "Error is written to '"
        << std::filesystem::current_path() << "/conquer_chess_error.txt"
        << "'. \n"
      << "\n"
      << "It would be helpful to share this file with me. \n"
      << "You will be added as a contributor \n"
      << "if you create a proper bug report :-) \n"
      << "\n"
      << "Sorry, the Conquer Chess developer\n"
      << "\n"
    ;
}


#ifndef LOGIC_ONLY
extern "C" void handle_crash_signal(int signal_number)
{
  // R30.5: write a crash report.
  // Writing a file in a signal handler is not guaranteed to work,
  // yet the game is about to crash anyway
  write_crash_report(signal_number); // NOLINT(bugprone-signal-handler,cert-msc54-cpp)
  if (signal_number == SIGABRT)
  {
    handle_abort_signal(signal_number); // NOLINT(bugprone-signal-handler,cert-msc54-cpp)
  }
  // Let the crash happen as it would have without this handler
  static_cast<void>(std::signal(signal_number, SIG_DFL));
  static_cast<void>(std::raise(signal_number));
}
#endif // LOGIC_ONLY

void play_standard_random_game()
{
  const int n_turns{8123};
  const auto g = play_random_game(n_turns, 42);
  std::clog
    << "Final board:\n"
    << to_board_str(g.get_pieces()) << '\n'
    << "As FEN:\n"
    << to_fen_string(g).get() << '\n'
  ;
  std::clog << "Winner:\n" << to_winner_str(g) << '\n';
}

void get_runtime_speed_profile()
{
  #ifdef NDEBUG
  // Do the profile here
  std::cout << summarize_frame_durations(measure_frame_durations(8123, 42));
  // Which way to determine checkmate is the fastest (R5.9)
  std::cout << summarize_checkmate_speeds(1000);
  #else
  std::cerr << "Do not profile in debug mode\n";
  #endif
}

int main(int argc, char **argv) //!OCLINT tests may be long
{

  const auto options{cc_cli_options(collect_args(argc, argv))};

  if (options.get_do_show_help())
  {
    show_help(std::cout);
    return 0;
  }

  // Find the resources, wherever the game is started from (R2.4)
  std::filesystem::current_path(find_game_folder(std::filesystem::current_path()));

  // R23.14: to help users submit bug reports, show where the crash log and replays are stored
  std::cout << get_file_paths_text(std::filesystem::current_path());

  diagnostics_file file;

  // Compile date, current time
  file.add_header();

  file.add_cli_options(options);

  if (options.get_do_assert_to_log())
  {
    // Redirect errors to the error log filename:
    // errors will be appended
    // stderr is owned by the C library, not by this program
    static_cast<void>(std::freopen(get_default_diagnostics_filename().c_str(), "a", stderr)); // NOLINT(cppcoreguidelines-owning-memory)
  }


  if (options.get_do_profile())
  {
    std::clog << "Start profiling\n";
    get_runtime_speed_profile();
  }
  if (options.get_do_play_standard_random_game())
  {
    std::clog << "Start playing a standard random game\n";
    play_standard_random_game();
  }
  if (options.get_do_test())
  {
    std::clog << "Start tests\n";
    test();
    std::clog << "All tests passed. Testing done!\n";
  }

  #ifndef LOGIC_ONLY
  // R30.5: write a crash report when the game crashes
  for (const int signal_number: { SIGSEGV, SIGABRT, SIGFPE, SIGILL })
  {
    static_cast<void>(std::signal(signal_number, handle_crash_signal));
  }
  // R30.6: show the crash report of the previous run, if any, so it can be reported
  if (const auto crash_report{read_and_remove_crash_report()}; crash_report.has_value())
  {
    show_error_screen(crash_report.value());
  }
  std::clog << "Starting game\n";
  try
  {
    // R44.2: start Steam, which only does something in a build for Steam
    init_steam();
    main_window v(options);
    v.exec();
    shutdown_steam();
  }
  catch (const std::exception& e)
  {
    // R23.8: show the error in the terminal, the error log and the error screen
    std::cerr << "Conquer Chess has an error: " << e.what() << '\n';
    {
      std::ofstream log(get_default_diagnostics_filename(), std::ios::app);
      log << "Error: " << e.what() << '\n';
    }
    show_error_screen(e.what());
    return 1;
  }
  #endif // LOGIC_ONLY

  // Game ended successfully
  file.add_footer();

}
