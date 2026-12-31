#include "test_requirements.h"
#include "balance.h"

#include "line_edit.h"
#include "action_number.h"
#include "chess_color.h"
#include "game_speed.h"
#include "piece_action.h"
#include "replay_view_layout.h"
#include "controls_view_layout.h"
#include "end_of_game.h"
#include "error_screen.h"
#include "version.h"
#include "piece_filename.h"
#include "crash_report.h"
#include "map_filenames.h"
#include "screen_coordinate.h"
#include "sfml_helper.h"
#include "check_checkmate_method.h"
#include "replay_file.h"
#include "replay_overview.h"
#include "save_game.h"
#include "ai.h"
#include "square_layout.h"
#include "lobby_view_item.h"
#include "controls_view_item.h"
#include "physical_controller.h"
#include "physical_controllers.h"
#include "physical_controller_type.h"
#include "menu_view_options_item.h"
#include "program_state.h"
#include "screen_rect.h"
#include "piece_action_type.h"
#include "replay.h"
#include "pgn_move_string.h"
#include "pgn_game_string.h"
#include "chess_move.h"
#include "castling_type.h"
#include "action_history.h"
#include "user_input_type.h"
#include "user_inputs.h"
#include "user_input.h"
#include "game_controller.h"
#include "starting_position_type.h"
#include "side.h"
#include "lobby_options.h"
#include "game_options.h"
#include "chess_clock.h"
#include "game_view_layout.h"
#include "lobby_view_layout.h"
#include "game_statistic_type.h"
#include "game_statistics.h"
#include "game_log.h"
#include "layout.h"
#include "game.h"
#include "fen_string.h"
#include "delta_t.h"
#include "in_game_time.h"
#include "key_bindings.h"
#include "message.h"
#include "message_type.h"
#include "mouse_bindings.h"
#include "piece.h"
#include "piece_type.h"
#include "pieces.h"
#include "race.h"
#include "theme.h"
#include "achievement.h"
#include "steam.h"
#include "fit_text.h"
#include "menu_view_layout.h"
#include "square.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <utility>
#include <algorithm>
#include <SFML/Window/Event.hpp>

#include <cctype>
#include <set>
#include <tuple>
#include <ios>
#include <csignal>
#include <cstdio>
#include <cstddef>
#include <random>
#include <filesystem>
#include <type_traits>
#include <fstream>
#include <iterator>

#include <SFML/Window/Joystick.hpp>

#include <cassert>
#include <string>
#include <vector>

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
namespace {

/// Tests the layout of the 'Game' screen (R20.10 to R20.15)
void test_game_screen_layout()
{
#ifndef NDEBUG
  // The layout of the 'Game' screen, at 1600x900 pixels (R20.10 to R20.15)
  {
    constexpr int w{1600};
    constexpr int h{900};
    const game_view_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(w, h)));
    constexpr int controls_bar_height{64};
    const auto& stats{layout.get_game_info().get_background()};
    const auto& board{layout.get_board().get_board()};
    /// Tests R20.10: The 'Game' screen, like most screens, shows the Controls Bar at the bottom
    {
      for (const auto& r: collect_screen_rects(layout))
      {
        if (r == layout.get_background())
        {
          continue;
        }
        assert(r.get_br().get_y() <= h - controls_bar_height);
      }
    }
    /// Tests R20.11: The 'Game' screen displays the in-game statistics above the Controls Bar,
    /// for the full width of the screen
    {
      assert(stats.get_br().get_y() <= h - controls_bar_height);
      assert(get_width(stats) >= w - (4 * get_default_margin_width()));
    }
    /// Tests R20.12: The 'Game' screen above the in-game statistics has three horizontal parts,
    /// from left to right: (1) the left player side, (2) the board, (3) the right player side
    {
      assert(layout.get_controls(side::lhs).get_background().get_br().get_x() <= board.get_tl().get_x());
      assert(board.get_br().get_x() <= layout.get_controls(side::rhs).get_background().get_tl().get_x());
      assert(board.get_br().get_y() <= stats.get_tl().get_y());
      for (const auto s: get_all_sides())
      {
        assert(layout.get_log(s).get_br().get_y() <= stats.get_tl().get_y());
      }
    }
    /// Tests R20.13: The board is square. It is the most important graphical element of this screen
    {
      assert(get_width(board) == get_height(board));
      for (const auto s: get_all_sides())
      {
        assert(get_width(board) > get_width(layout.get_controls(s).get_background()));
      }
    }
    /// Tests R20.14: The left player side shows vertically, from top to bottom: (1) the portrait of the selected piece,
    /// (2) the player-specific controls of that player, (3) the player log. The right player side does the same
    {
      for (const auto s: get_all_sides())
      {
        assert(layout.get_unit_info(s).get_br().get_y() <= layout.get_controls(s).get_background().get_tl().get_y());
        assert(layout.get_controls(s).get_background().get_br().get_y() <= layout.get_log(s).get_tl().get_y());
        assert(layout.get_log(s).get_tl().get_x() == layout.get_controls(s).get_background().get_tl().get_x());
      }
    }
    /// Tests R20.15: The player-specific controls of each player must show which action a player can do.
    /// This screen element is the most important of the three vertical elements
    {
      for (const auto s: get_all_sides())
      {
        const int controls_height{get_height(layout.get_controls(s).get_background())};
        assert(controls_height > get_height(layout.get_unit_info(s)));
        assert(controls_height > get_height(layout.get_log(s)));
      }
    }
  }
#endif // NDEBUG
}

/// Tests the layout of the 'Lobby' screen (R19.7 to R19.10)
void test_lobby_screen_layout()
{
#ifndef NDEBUG
  constexpr int w{1600};
  constexpr int h{900};
  const lobby_view_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(w, h)));
  constexpr int controls_bar_height{64};
  /// Tests R19.7: The 'Lobby' screen, like most screens, shows the Controls Bar at the bottom
  {
    for (const auto& r: get_panels(layout))
    {
      assert(r.get_br().get_y() <= h - controls_bar_height);
    }
  }
  /// Tests R19.8: Above the Controls Bar, there are three horizontal sections, from left to right:
  /// (1) the left player's portrait, (2) the title and the Lobby menu, (3) the right player's portrait
  {
    assert(layout.get_king_portrait(side::lhs).get_br().get_x() <= layout.get_title().get_tl().get_x());
    assert(layout.get_title().get_br().get_x() <= layout.get_king_portrait(side::rhs).get_tl().get_x());
    assert(layout.get_king_portrait(side::lhs).get_br().get_x() <= layout.get_color(side::lhs).get_tl().get_x());
    assert(layout.get_color(side::rhs).get_br().get_x() <= layout.get_king_portrait(side::rhs).get_tl().get_x());
  }
  /// Tests R19.9: Each vertical half of the Lobby menu shows vertically (1) a player's color,
  /// (2) a player's race, (3) if the player is ready to play. Above these, the name of the player
  /// Tests R19.10: The left vertical half of the Lobby menu is associated with the left player
  {
    for (const auto s: get_all_sides())
    {
      assert(layout.get_name(s).get_br().get_y() <= layout.get_color(s).get_tl().get_y());
      assert(layout.get_color(s).get_br().get_y() <= layout.get_race(s).get_tl().get_y());
      assert(layout.get_race(s).get_br().get_y() <= layout.get_ready(s).get_tl().get_y());
    }
    assert(layout.get_color(side::lhs).get_br().get_x() <= layout.get_color(side::rhs).get_tl().get_x());
  }
#endif // NDEBUG
}

void test_replay_with_captures()
{
#ifndef NDEBUG
  /// Tests R21.7: A replay contains all actions of the game, including the actions of pieces
  /// that are captured later, so that viewing any replay does not crash the game
  {
    game g;
    get_piece_at(g, square("e2")).add_action(piece_action(chess_color::white, piece_type::pawn, piece_action_type::move, square("e2"), square("e4")));
    get_piece_at(g, square("d7")).add_action(piece_action(chess_color::black, piece_type::pawn, piece_action_type::move, square("d7"), square("d5")));
    for (int i{0}; i != 30; ++i) { g.tick(delta_t(0.1)); }
    get_piece_at(g, square("e4")).add_action(piece_action(chess_color::white, piece_type::pawn, piece_action_type::attack, square("e4"), square("d5")));
    for (int i{0}; i != 300 && is_piece_at(g, square("d5")) && get_piece_at(g, square("d5")).get_color() == chess_color::black; ++i) { g.tick(delta_t(0.1)); }
    // The black pawn is captured
    assert(get_piece_at(g, square("d5")).get_color() == chess_color::white);
    const action_history h{collect_action_history(g)};
    const auto& actions{h.get()};
    // The move of the captured black pawn is part of the history
    assert(std::any_of(std::begin(actions), std::end(actions), [](const auto& p) { return p.second.get_from() == square("d7"); }));
    // Also when creating the history to save the game
    assert(create_action_history_from_game(g).get().size() == actions.size());
    // Replaying the history does not crash and gives the same end position
    replay r(h, game_controller());
    while (!r.is_done()) { r.do_move(delta_t(0.1)); }
    for (int i{0}; i != 100; ++i) { r.do_move(delta_t(0.1)); }
    assert(get_piece_at(r.get_game(), square("d5")).get_color() == chess_color::white);
    /// Tests R21.8: A replay starts at the start of the replay,
    /// i.e. the match is always replayed from the starting position
    r.reset();
    assert(r.get_index() == 0);
    assert(r.get_game().get_in_game_time() == in_game_time(0.0));
    assert(get_piece_at(r.get_game(), square("e2")).get_color() == chess_color::white);
    assert(get_piece_at(r.get_game(), square("d7")).get_color() == chess_color::black);
    assert(!is_piece_at(r.get_game(), square("d5")));
  }
  // R21.7: a replay may differ a bit from the original game, as these use different time steps.
  // Actions that do not fit the replay, such as an action by a piece that is not there, are skipped
  {
    action_history h;
    h.add_action(in_game_time(0.0), piece_action(chess_color::white, piece_type::knight, piece_action_type::move, square("e4"), square("f6")));
    h.add_action(in_game_time(0.1), piece_action(chess_color::white, piece_type::rook, piece_action_type::move, square("b1"), square("b3")));
    h.add_action(in_game_time(0.2), piece_action(chess_color::black, piece_type::knight, piece_action_type::move, square("g1"), square("f3")));
    h.add_action(in_game_time(0.3), piece_action(chess_color::white, piece_type::pawn, piece_action_type::move, square("d2"), square("d4")));
    replay r(h, game_controller());
    while (!r.is_done()) { r.do_move(delta_t(0.1)); }
    for (int i{0}; i != 20; ++i) { r.do_move(delta_t(0.1)); }
    // Only the last action fits the game
    assert(is_piece_at(r.get_game(), square("d4")));
    assert(get_piece_at(r.get_game(), square("b1")).get_type() == piece_type::knight);
    assert(get_piece_at(r.get_game(), square("g1")).get_color() == chess_color::white);
  }
#endif // NDEBUG
}

void test_checkmate_with_three_checks()
{
#ifndef NDEBUG
  /// Tests R9.31: In debug mode, the in-game check of R9.22 is skipped for positions that cannot occur
  /// in regular chess and that the disservin algorithm cannot handle: a king that is in check by more than 2 pieces
  {
    const std::vector<piece> pieces{
      piece(chess_color::white, piece_type::king, "h1"),
      piece(chess_color::white, piece_type::rook, "e1"),
      piece(chess_color::white, piece_type::rook, "a8"),
      piece(chess_color::white, piece_type::bishop, "b5"),
      piece(chess_color::black, piece_type::king, "e8")
    };
    assert(count_checks(pieces, chess_color::black) == 3);
    assert(count_checks(pieces, chess_color::white) == 0);
    assert(count_checks(std::vector<piece>(), chess_color::white) == 0);
    // Does not crash in debug mode. It is no checkmate, as the king can go to f7
    assert(!is_checkmate(pieces, chess_color::black, check_checkmate_method::claude));
  }
  /// Tests R9.33: In debug mode, the in-game check of R9.22 is also skipped when the king is in check
  /// by two pieces along diagonals, or by two pieces along files or ranks:
  /// the disservin algorithm counts these as one check.
  /// This checkmate was found in a game of Chess960:
  /// the black king is in check by the bishop on d3 and the queen on g6
  {
    const std::vector<piece> pieces{
      piece(chess_color::white, piece_type::pawn, "a2"), piece(chess_color::black, piece_type::pawn, "a7"),
      piece(chess_color::white, piece_type::knight, "b1"), piece(chess_color::white, piece_type::pawn, "a4"),
      piece(chess_color::black, piece_type::pawn, "b5"), piece(chess_color::white, piece_type::queen, "g6"),
      piece(chess_color::white, piece_type::pawn, "c3"), piece(chess_color::black, piece_type::pawn, "c5"),
      piece(chess_color::white, piece_type::bishop, "d3"), piece(chess_color::white, piece_type::pawn, "d2"),
      piece(chess_color::black, piece_type::bishop, "f4"), piece(chess_color::white, piece_type::rook, "e1"),
      piece(chess_color::black, piece_type::rook, "f8"), piece(chess_color::black, piece_type::pawn, "e5"),
      piece(chess_color::white, piece_type::king, "f2"), piece(chess_color::black, piece_type::king, "f5"),
      piece(chess_color::black, piece_type::pawn, "f7"), piece(chess_color::black, piece_type::bishop, "g8"),
      piece(chess_color::black, piece_type::pawn, "g5"), piece(chess_color::white, piece_type::rook, "g1"),
      piece(chess_color::white, piece_type::pawn, "h4"), piece(chess_color::black, piece_type::rook, "h7")
    };
    assert(has_two_checks_along_the_same_kind_of_line(pieces, chess_color::black));
    assert(!has_two_checks_along_the_same_kind_of_line(pieces, chess_color::white));
    assert(is_checkmate_claude(pieces, chess_color::black));
    // Does not crash in debug mode
    assert(is_checkmate(pieces, chess_color::black, check_checkmate_method::claude));
    // Two rooks along a file and a rank
    const std::vector<piece> rooks{
      piece(chess_color::white, piece_type::king, "a1"),
      piece(chess_color::white, piece_type::rook, "e1"),
      piece(chess_color::white, piece_type::rook, "a5"),
      piece(chess_color::black, piece_type::king, "e5")
    };
    assert(has_two_checks_along_the_same_kind_of_line(rooks, chess_color::black));
    // A rook and a bishop are along different kinds of lines
    const std::vector<piece> rook_and_bishop{
      piece(chess_color::white, piece_type::king, "a1"),
      piece(chess_color::white, piece_type::rook, "e1"),
      piece(chess_color::white, piece_type::bishop, "b2"),
      piece(chess_color::black, piece_type::king, "e5")
    };
    assert(!has_two_checks_along_the_same_kind_of_line(rook_and_bishop, chess_color::black));
    // A knight checks along no line
    const std::vector<piece> knight_and_bishop{
      piece(chess_color::white, piece_type::king, "a1"),
      piece(chess_color::white, piece_type::knight, "f3"),
      piece(chess_color::white, piece_type::bishop, "b2"),
      piece(chess_color::black, piece_type::king, "e5")
    };
    assert(!has_two_checks_along_the_same_kind_of_line(knight_and_bishop, chess_color::black));
    // Without kings
    assert(!has_two_checks_along_the_same_kind_of_line(std::vector<piece>(), chess_color::black));
    assert(!are_kings_adjacent(std::vector<piece>()));
  }
  /// Tests R9.32: In debug mode, the in-game check of R9.22 is also skipped
  /// when the two kings are next to each other
  {
    const std::vector<piece> pieces{
      piece(chess_color::white, piece_type::king, "d5"),
      piece(chess_color::white, piece_type::queen, "e8"),
      piece(chess_color::black, piece_type::king, "d6"),
      piece(chess_color::black, piece_type::queen, "h4")
    };
    assert(are_kings_adjacent(pieces));
    assert(!are_kings_adjacent(get_standard_starting_pieces()));
    // Does not crash in debug mode
    static_cast<void>(is_checkmate(pieces, chess_color::white, check_checkmate_method::claude));
  }
#endif // NDEBUG
}

void test_overlapping_controls()
{
#ifndef NDEBUG
  /// Tests R17.9: The controls are allowed to overlap, i.e. if both players use the same key,
  /// this is considered a feature and not a bug. This is even true for using a mouse
  {
    const game_view_layout layout;
    const physical_controller k{create_left_keyboard_controller()};
    const physical_controllers keyboards({k, k});
    const sf::Event key_event{create_key_pressed_event(sf::Keyboard::Key::W)};
    assert(!is_empty(keyboards.get_controller(side::lhs).process_input(key_event, side::lhs, layout)));
    assert(!is_empty(keyboards.get_controller(side::rhs).process_input(key_event, side::rhs, layout)));
    const physical_controller m{create_default_mouse_controller()};
    const physical_controllers mice({m, m});
    const sf::Event mouse_event{create_mouse_button_pressed_event(screen_coordinate(), sf::Mouse::Button::Left)};
    assert(!is_empty(mice.get_controller(side::lhs).process_input(mouse_event, side::lhs, layout)));
    assert(!is_empty(mice.get_controller(side::rhs).process_input(mouse_event, side::rhs, layout)));
  }
  /// Tests R17.10: When controls overlap, the 'Controls' screen shows a warning,
  /// which shows which control is used by both players
  {
    assert(get_overlapping_controls_warning(create_two_keyboard_controllers()).empty());
    assert(get_overlapping_controls_warning(create_keyboard_mouse_controllers()).empty());
    const physical_controller k{create_left_keyboard_controller()};
    assert(get_overlapping_controls_warning(physical_controllers({k, k})) == "Warning: both players use W, D, S, A, Q, E, Z and C");
    physical_controller r{create_right_keyboard_controller()};
    key_bindings b{r.get_key_bindings()};
    b.set_key_for_move_up(sf::Keyboard::Key::W);
    r.set_key_bindings(b);
    assert(get_overlapping_controls_warning(physical_controllers({k, r})) == "Warning: both players use W");
    const physical_controller m{create_default_mouse_controller()};
    assert(get_overlapping_controls_warning(physical_controllers({m, m})) == "Warning: both players use the mouse");
  }
#endif // NDEBUG
}

void test_race_logo_in_lobby()
{
#ifndef NDEBUG
  /// Tests R19.16: The player's currently selected race is shown by showing the logo of its race,
  /// as well as the name of the race in a big font in the lower third of the image
  {
    for (const auto r: get_all_races())
    {
      const std::string filename{get_race_logo_filename(r)};
      assert(filename.find(to_str(r)) != std::string::npos);
      assert(std::ifstream(filename).good());
    }
    const screen_rect r(screen_coordinate(0, 0), screen_coordinate(300, 90));
    assert(get_lower_third(r) == screen_rect(screen_coordinate(0, 60), screen_coordinate(300, 90)));
  }
#endif // NDEBUG
}

void test_maps()
{
#ifndef NDEBUG
  /// Tests R36.4: Each race has two maps
  {
    for (const auto r: get_all_races())
    {
      const auto filenames{get_map_filenames(r)};
      assert(filenames.size() == 2);
      for (const auto& filename: filenames)
      {
        assert(filename.find(to_str(r)) != std::string::npos);
        assert(std::ifstream(filename).good());
      }
    }
  }
  /// Tests R36.6: At the start of a game, one of the maps of the race of the white player
  /// is picked at random, as the background of the 'Game' screen
  {
    std::default_random_engine rng(42);
    std::vector<int> n_picked(2, 0);
    for (int i{0}; i != 100; ++i)
    {
      const int index{pick_map_index(race::kingdom, rng)};
      assert(index >= 0 && index < 2);
      ++n_picked[static_cast<std::size_t>(index)];
    }
    assert(n_picked[0] > 0 && n_picked[1] > 0);
  }
#endif // NDEBUG
}

void test_crash_reports()
{
#ifndef NDEBUG
  /// Tests R30.5: When the game crashes, such as by a segmentation fault or a failed assert,
  /// it writes a crash report to conquer_chess_crash.txt, with the kind of crash and the version of the game
  {
    assert(get_crash_report_filename() == "conquer_chess_crash.txt");
    const std::string text{create_crash_report_text(SIGSEGV)};
    assert(text.find("segmentation fault") != std::string::npos);
    assert(text.find(get_game_version()) != std::string::npos);
    assert(create_crash_report_text(SIGABRT).find("failed assert") != std::string::npos);
    assert(create_crash_report_text(SIGFPE).find("arithmetic") != std::string::npos);
    assert(create_crash_report_text(SIGILL).find("illegal instruction") != std::string::npos);
    assert(create_crash_report_text(SIGTERM).find("signal") != std::string::npos);
  }
  /// Tests R30.6: When the game starts and finds a crash report, it shows the crash report
  /// at the 'Error' screen, after which the crash report is removed
  {
    static_cast<void>(std::remove(get_crash_report_filename().c_str()));
    assert(!read_and_remove_crash_report().has_value());
    write_crash_report(SIGSEGV);
    const auto report{read_and_remove_crash_report()};
    assert(report.has_value());
    assert(report.value() == create_crash_report_text(SIGSEGV));
    // Removed after reading
    assert(!read_and_remove_crash_report().has_value());
  }
#endif // NDEBUG
}

void test_transparent_pieces()
{
#ifndef NDEBUG
  /// Tests R37.4: Pieces have a transparent background
  {
    for (const auto r: get_all_races())
    {
      for (const auto c: get_all_chess_colors())
      {
        for (const auto t: get_all_piece_types())
        {
          const std::string filename{get_piece_filename(r, c, t)};
          // A PNG, with an alpha channel: the color type of a PNG is at byte 25,
          // where 4 is grayscale with alpha, and 6 is color with alpha
          assert(filename.size() > 4 && filename.substr(filename.size() - 4) == ".png");
          std::ifstream f(filename, std::ios::binary);
          assert(f.good());
          std::string header(26, '\0');
          f.read(header.data(), 26);
          const int color_type{static_cast<unsigned char>(header[25])};
          assert(color_type == 4 || color_type == 6);
        }
      }
    }
  }
#endif // NDEBUG
}

/// The back rank of white, as text, such as 'RNBQKBNR'
std::string get_white_back_rank(const std::vector<piece>& pieces)
{
  std::string s;
  for (const char file: std::string("abcdefgh"))
  {
    const square sq(std::string(1, file) + "1");
    const auto p{std::find_if(std::begin(pieces), std::end(pieces), [&sq](const piece& q) { return q.get_current_square() == sq; })};
    assert(p != std::end(pieces));
    assert(p->get_color() == chess_color::white);
    s += static_cast<char>(std::toupper(to_fen_char(*p)));
  }
  return s;
}

void test_races()
{
#ifndef NDEBUG
  /// Tests R41.3 and R41.7: The Classic race has no special features, as to match a classic chess piece set
  {
    const race r{race::classic};
    assert(get_attack_speed(r) == 1.0);
    assert(get_movement_speed(r) == 1.0);
    assert(get_max_health(r) == 1.0);
    assert(get_max_shield(r) == 0.0);
    assert(get_health_regeneration_rate(r) == 0.0);
    assert(get_shield_regeneration_rate(r) == 0.0);
    assert(get_protected_attack_speed_factor(r) == 1.0);
    assert(get_protected_movement_speed_factor(r) == 1.0);
    assert(get_protected_health_regeneration_rate(r) == 0.0);
  }
#endif // NDEBUG
}

void test_quick_lobby()
{
#ifndef NDEBUG
  /// Tests R19.17: Player names are always shown to fit within the edit box, following regular edit box behavior
  {
    const auto get_width{[](const sf::String& s) { return 10.0F * static_cast<float>(s.getSize()); }};
    assert(fit_text_end("Alice", get_width, 100.0F) == "Alice");
    // While editing, the end with the cursor is shown
    assert(fit_text_end("Bartholomew_", get_width, 50.0F) == "omew_");
    // Else, the start is shown
    assert(fit_text_start("Bartholomew", get_width, 50.0F) == "Barth");
  }
  /// Tests R35.5: By default, the right player name is 'AI', to allow for a quick game against an AI
  {
    const auto o{create_default_lobby_options()};
    assert(o.get_name(side::rhs) == "AI");
    assert(is_ai(o, side::rhs));
    assert(!is_ai(o, side::lhs));
  }
  /// Tests R19.19: When the Lobby screen starts, the cursor is on the 'Ready' button, to allow for a quick start
  {
    assert(get_initial_lobby_view_item() == lobby_view_item::start);
  }
#endif // NDEBUG
}

void test_ai_rules()
{
#ifndef NDEBUG
  /// Tests R35.6: The current AI opponent will always use a piece of low value to attack a piece of higher value
  {
    // The white pawn on e4 can attack the black queen on d5 or the black rook on f5.
    // Both have a higher value than the pawn: the AI attacks the queen, the piece with the highest value
    const game g{create_game_from_fen_string(fen_string("4k3/8/8/3q1r2/4P3/8/8/4K3 w - - 0 1"))};
    for (int seed{0}; seed != 10; ++seed)
    {
      game_controller c(g, lobby_options());
      std::default_random_engine rng(seed);
      assert(do_ai_action(c, chess_color::white, rng));
      const auto actions{get_piece_at(c.get_game(), square("e4")).get_actions()};
      assert(actions.size() == 1);
      assert(actions[0].get_action_type() == piece_action_type::attack);
      assert(actions[0].get_to() == square("d5"));
    }
  }
#endif // NDEBUG
}

void test_game_controllers()
{
#ifndef NDEBUG
  const game_view_layout layout;
  /// Tests R17.11: A player that uses a keyboard can also use a game controller, such as a gamepad, in a game
  /// Tests R17.12: With a game controller, the D-pad or left stick moves the cursor one square each time
  /// it is pushed in a direction, and buttons 0 to 3 (A, B, X and Y on many game controllers) do actions 1 to 4
  {
    const physical_controller c{create_left_keyboard_controller()};
    for (unsigned int button{0}; button != 4; ++button)
    {
      const auto inputs{c.process_input(create_joystick_button_pressed_event(0, button), side::lhs, layout)};
      assert(count_user_inputs(inputs) == 1);
    }
    assert(to_user_input_type_from_joystick_button(0) == user_input_type::press_action_1);
    assert(to_user_input_type_from_joystick_button(3) == user_input_type::press_action_4);
    assert(!to_user_input_type_from_joystick_button(4).has_value());
    assert(is_empty(c.process_input(create_joystick_button_pressed_event(0, 4), side::lhs, layout)));
    // Pushing the stick right moves the cursor right once, also when held
    const auto right{c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::X, 100.0F), side::lhs, layout)};
    assert(count_user_inputs(right) == 1);
    assert(right.get_user_inputs()[0].get_user_input_type() == user_input_type::press_right);
    assert(is_empty(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::X, 90.0F), side::lhs, layout)));
    // Between the thresholds, nothing happens
    assert(is_empty(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::X, 40.0F), side::lhs, layout)));
    // After releasing the stick, it can be pushed again
    assert(is_empty(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::X, 0.0F), side::lhs, layout)));
    assert(count_user_inputs(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::X, 100.0F), side::lhs, layout)) == 1);
    // The D-pad: left, up and down
    assert(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::PovX, -100.0F), side::lhs, layout).get_user_inputs()[0].get_user_input_type() == user_input_type::press_left);
    assert(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::PovY, -100.0F), side::lhs, layout).get_user_inputs()[0].get_user_input_type() == user_input_type::press_up);
    assert(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::Y, 100.0F), side::lhs, layout).get_user_inputs()[0].get_user_input_type() == user_input_type::press_down);
    // Other axes, such as the right stick, do nothing
    assert(is_empty(c.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::U, 100.0F), side::lhs, layout)));
  }
  /// Tests R17.13: The left player uses the first game controller, the right player the second
  {
    assert(get_joystick_id(side::lhs) == 0);
    assert(get_joystick_id(side::rhs) == 1);
    const physical_controller lhs{create_left_keyboard_controller()};
    const physical_controller rhs{create_right_keyboard_controller()};
    assert(is_empty(lhs.process_input(create_joystick_button_pressed_event(1, 0), side::lhs, layout)));
    assert(!is_empty(rhs.process_input(create_joystick_button_pressed_event(1, 0), side::rhs, layout)));
    assert(is_empty(rhs.process_input(create_joystick_moved_event(0, sf::Joystick::Axis::X, 100.0F), side::rhs, layout)));
    // A mouse player does not use a game controller
    const physical_controller mouse{create_default_mouse_controller()};
    assert(is_empty(mouse.process_input(create_joystick_button_pressed_event(0, 0), side::lhs, layout)));
  }
#endif // NDEBUG
}

/// Play a game in which white wins, by capturing the black king
game_controller play_game_won_by_white(const lobby_options& o);

void test_replay_after_match()
{
#ifndef NDEBUG
  /// Tests R21.9: Directly after a match, when a player watches the replay of the game
  /// that has just been played, the replay starts at the start of the match
  /// and ends at the moment the match ended
  {
    // The white rook on a8 captures the black king on e8
    game_controller c(create_game_from_fen_string(fen_string("R3k3/8/8/8/8/8/8/4K3 w - - 0 1")), lobby_options());
    get_piece_at(c.get_game(), square("a8")).add_action(
      piece_action(chess_color::white, piece_type::rook, piece_action_type::attack, square("a8"), square("e8"))
    );
    for (int i{0}; i != 100 && !c.get_game().get_winner().has_value(); ++i)
    {
      c.tick(delta_t(0.1));
    }
    assert(c.get_game().get_winner() == chess_color::white);
    assert(c.get_game().get_in_game_time() > in_game_time(0.0));
    replay r{create_replay_of_game(c)};
    // The replay starts at the start of the match
    assert(r.get_game().get_in_game_time() == in_game_time(0.0));
    assert(get_piece_at(r.get_game(), square("a8")).get_type() == piece_type::rook);
    assert(get_piece_at(r.get_game(), square("e8")).get_type() == piece_type::king);
    // The replay ends at the moment the match ended
    for (int i{0}; i != 100; ++i)
    {
      r.do_move(delta_t(0.1));
    }
    assert(r.get_game().get_winner() == chess_color::white);
    const auto end_time{r.get_game().get_in_game_time()};
    assert(end_time <= c.get_game().get_in_game_time());
    r.do_move(delta_t(0.1));
    assert(r.get_game().get_in_game_time() == end_time);
  }
  /// Tests R21.9: a replay of a game of Chess960 starts from its starting position
  {
    const game g(get_chess960_pieces(0));
    const game_controller c(g, lobby_options());
    const replay r{create_replay_of_game(c)};
    assert(get_white_back_rank(r.get_game().get_pieces()) == get_white_back_rank(g.get_pieces()));
  }
  /// Tests R27.11: At the 'End of game' screen, starting the replay by pressing 'R'
  /// does not crash nor freeze the game
  {
    // The replay of a game that ended by capturing a king is done in a finite time,
    // so that extracting its statistics (as the 'Replay' screen does) does not freeze
    // A game in which the white queen on d7 captures the black king on e8,
    // after which black still started an action, as can happen in a real-time game.
    // The replay stops at the winner (R21.9), so it never reaches that last action
    action_history h;
    h.add_action(in_game_time(0.0), piece_action(chess_color::white, piece_type::queen, piece_action_type::attack, square("d7"), square("e8")));
    h.add_action(in_game_time(10.0), piece_action(chess_color::black, piece_type::pawn, piece_action_type::move, square("h7"), square("h6")));
    const replay r(h, game_controller(create_game_from_fen_string(fen_string("4k3/3Q3p/8/8/8/8/8/4K3 w - - 0 1")), lobby_options()));
    replay copy{r};
    for (int i{0}; i != 1000 && !copy.is_done(); ++i)
    {
      copy.do_move(delta_t(0.02));
    }
    assert(copy.is_done());
    assert(!extract_game_statistics_in_time(r, delta_t(0.02)).get().empty());
  }
#endif // NDEBUG
}

/// Play a game in which white wins, by capturing the black king
game_controller play_game_won_by_white(const lobby_options& o)
{
  // The white rook on a8 captures the black king on e8
  game_controller c(create_game_from_fen_string(fen_string("R3k3/8/8/8/8/8/8/4K3 w - - 0 1")), o);
  get_piece_at(c.get_game(), square("a8")).add_action(
    piece_action(chess_color::white, piece_type::rook, piece_action_type::attack, square("a8"), square("e8"))
  );
  for (int i{0}; i != 100 && !c.get_game().get_winner().has_value(); ++i)
  {
    c.tick(delta_t(0.1));
  }
  assert(c.get_game().get_winner() == chess_color::white);
  return c;
}

bool has_achievement(const std::vector<achievement>& v, const achievement a)
{
  return std::find(std::begin(v), std::end(v), a) != std::end(v);
}

void test_steam_achievements()
{
#ifndef NDEBUG
  /// Tests R44.2: The game uses the Steamworks SDK only in the build for Steam:
  /// the builds for itch.io and GitHub work without Steam
  {
#ifndef CONQUER_CHESS_STEAM
    assert(!is_steam_build());
#endif // CONQUER_CHESS_STEAM
    unlock_achievement(achievement::win_game); // Works without Steam
  }
  /// Tests R44.5: A player gets an achievement when winning a game
  {
    const auto c{play_game_won_by_white(lobby_options())};
    const auto v{collect_earned_achievements(c, starting_position_type::standard)};
    assert(has_achievement(v, achievement::win_game));
    assert(!has_achievement(v, achievement::win_chess960));
    // Capturing the king is no checkmate
    assert(!has_achievement(v, achievement::fast_checkmate));
    // An AI earns no achievements
    lobby_options o;
    o.set_name("AI", o.get_side(chess_color::white));
    assert(collect_earned_achievements(play_game_won_by_white(o), starting_position_type::standard).empty());
  }
  /// Tests R44.6: A player gets an achievement when winning a game with each race:
  /// Classic, Rooxx, Kingdom and Spawn, i.e. 4 achievements
  {
    const std::vector<std::pair<race, achievement>> v{
      { race::classic, achievement::win_with_classic },
      { race::rooxx, achievement::win_with_rooxx },
      { race::kingdom, achievement::win_with_kingdom },
      { race::spawn, achievement::win_with_spawn }
    };
    for (const auto& [r, a]: v)
    {
      lobby_options o;
      o.set_race(r, o.get_side(chess_color::white));
      const auto earned{collect_earned_achievements(play_game_won_by_white(o), starting_position_type::standard)};
      assert(has_achievement(earned, a));
      assert(std::count_if(std::begin(earned), std::end(earned), [](const achievement e) { return e == achievement::win_with_classic || e == achievement::win_with_rooxx || e == achievement::win_with_kingdom || e == achievement::win_with_spawn; }) == 1);
    }
  }
  /// Tests R44.7: A player gets an achievement when winning a game of Chess960
  {
    const auto c{play_game_won_by_white(lobby_options())};
    assert(has_achievement(collect_earned_achievements(c, starting_position_type::chess960), achievement::win_chess960));
  }
  /// Tests R44.8: A player gets an achievement when checkmating the opponent within 2 minutes of in-game time
  {
    // Back-rank mate: the white rook moves from a1 to a8
    game_controller c(create_game_from_fen_string(fen_string("6k1/5ppp/8/8/8/8/8/R5K1 w - - 0 1")), lobby_options());
    get_piece_at(c.get_game(), square("a1")).add_action(
      piece_action(chess_color::white, piece_type::rook, piece_action_type::move, square("a1"), square("a8"))
    );
    for (int i{0}; i != 100 && !c.get_game().get_winner().has_value(); ++i)
    {
      c.tick(delta_t(0.1));
    }
    assert(c.get_game().get_winner() == chess_color::white);
    assert(c.get_game().get_in_game_time().get() <= get_fast_checkmate_max_time());
    assert(has_achievement(collect_earned_achievements(c, starting_position_type::standard), achievement::fast_checkmate));
  }
  /// Tests R45.1: The game has the achievements in the table above, with these API names and names
  {
    assert(get_all_achievements().size() == 7);
    assert(to_steam_api_name(achievement::win_game) == "ACH_WIN_GAME");
    assert(to_human_str(achievement::win_game) == "Conqueror");
    assert(to_steam_api_name(achievement::win_with_classic) == "ACH_WIN_CLASSIC");
    assert(to_human_str(achievement::win_with_classic) == "Classic conqueror");
    assert(to_steam_api_name(achievement::win_with_rooxx) == "ACH_WIN_ROOXX");
    assert(to_human_str(achievement::win_with_rooxx) == "Rooxx conqueror");
    assert(to_steam_api_name(achievement::win_with_kingdom) == "ACH_WIN_KINGDOM");
    assert(to_human_str(achievement::win_with_kingdom) == "Kingdom conqueror");
    assert(to_steam_api_name(achievement::win_with_spawn) == "ACH_WIN_SPAWN");
    assert(to_human_str(achievement::win_with_spawn) == "Spawn conqueror");
    assert(to_steam_api_name(achievement::win_chess960) == "ACH_WIN_CHESS960");
    assert(to_human_str(achievement::win_chess960) == "Chess960 conqueror");
    assert(to_steam_api_name(achievement::fast_checkmate) == "ACH_FAST_CHECKMATE");
    assert(to_human_str(achievement::fast_checkmate) == "Blitz");
  }
  /// Tests R45.2: Only a human player earns achievements, an AI earns none
  {
    assert(!collect_earned_achievements(play_game_won_by_white(lobby_options()), starting_position_type::standard).empty());
    lobby_options o;
    o.set_name("AI", o.get_side(chess_color::white));
    assert(collect_earned_achievements(play_game_won_by_white(o), starting_position_type::standard).empty());
  }
#endif // NDEBUG
}

void test_themes()
{
#ifndef NDEBUG
  /// Tests R42.1: The game has the same four themes as the website: Classic, Kingdom, Rooxx and Spawn
  {
    const auto themes{get_all_themes()};
    assert(themes.size() == 4);
    assert(to_human_str(themes[0]) == "Classic");
    assert(to_human_str(themes[1]) == "Kingdom");
    assert(to_human_str(themes[2]) == "Rooxx");
    assert(to_human_str(themes[3]) == "Spawn");
    // The colors of the website, see zensical.toml
    assert(get_primary_color(theme::classic) == sf::Color(0x00, 0x00, 0x00));
    assert(get_primary_color(theme::kingdom) == sf::Color(0x3F, 0x51, 0xB5));
    assert(get_primary_color(theme::rooxx) == sf::Color(0x60, 0x7D, 0x8B));
    assert(get_primary_color(theme::spawn) == sf::Color(0x67, 0x3A, 0xB7));
    assert(get_accent_color(theme::classic) == sf::Color(0x53, 0x6D, 0xFE));
    assert(get_accent_color(theme::kingdom) == sf::Color(0xFF, 0xD7, 0x40));
    assert(get_accent_color(theme::rooxx) == sf::Color(0x18, 0xFF, 0xFF));
    assert(get_accent_color(theme::spawn) == sf::Color(0xEE, 0xFF, 0x41));
    assert(!is_dark(theme::classic));
    assert(!is_dark(theme::kingdom));
    assert(is_dark(theme::rooxx));
    assert(is_dark(theme::spawn));
  }
  /// Tests R42.2: The player can set the theme in the main menu, in a similar way as the website,
  /// i.e. by clicking a subtle icon
  {
    const screen_rect screen(screen_coordinate(0, 0), screen_coordinate(1600, 900));
    const menu_view_layout layout(screen);
    const auto& icon{layout.get_theme_icon()};
    // Subtle: small and at the top-right corner, away from the menu
    assert(is_in(icon, screen));
    assert(get_width(icon) < get_height(layout.get_start()));
    assert(get_center(icon).get_x() > get_width(screen) * 3 / 4);
    assert(get_center(icon).get_y() < get_height(screen) / 4);
    assert(!is_in(get_center(icon), layout.get_menu_panel()));
    // Clicking it shows the next theme, cycling through all of them
    const auto before{get_current_theme()};
    std::set<theme> seen;
    for (int i{0}; i != 4; ++i)
    {
      seen.insert(get_current_theme());
      set_current_theme(get_next(get_current_theme()));
    }
    assert(seen.size() == 4);
    assert(get_current_theme() == before);
  }
  /// Tests R42.3: A theme only changes the colors of the user interface
  {
    std::set<std::tuple<int, int, int>> accents;
    for (const auto t: get_all_themes())
    {
      const auto c{get_accent_color(t)};
      accents.insert(std::make_tuple(c.r, c.g, c.b));
    }
    assert(accents.size() == 4);
  }
#endif // NDEBUG
}

/// Castle in a position, following the Chess960 castling rules,
/// return the position after castling
game castle_chess960(const std::string& fen, const castling_type ct)
{
  game_controller c(create_game_from_fen_string(fen_string(fen)), lobby_options());
  game& g{c.get_game()};
  const auto& pieces{g.get_pieces()};
  const square king_square{
    std::find_if(std::begin(pieces), std::end(pieces), [](const piece& p) { return p.get_type() == piece_type::king && p.get_color() == chess_color::white; })->get_current_square()
  };
  start_castling(g, king_square, ct);
  for (int i{0}; i != 20; ++i)
  {
    c.tick(delta_t(0.1));
  }
  return c.get_game();
}

void test_chess960_castling()
{
#ifndef NDEBUG
  // The Chess960 castling rules: `FII.3`, `FII.3.1`, `FII.3.2`.
  // `FII.3.2.5` and `FII.3.2.6`: after castling, the king and rook are on the
  // same squares as in regular chess.
  // `FII.3.2.7`: in some starting positions, the king or rook does not move
  // during castling, see `FII.3.2.3` and `FII.3.2.4`.
  // The tests below also test `FII.3.2.1`, `FII.3.2.2`, `FII.3.2.3` and `FII.3.2.4`
  /// Tests R40.4: Castling in Chess960 follows FII.3
  /// Tests FII.3.1: the king and rook end on the same squares as in regular chess:
  /// the king on g1 and the rook on f1 when castling kingside,
  /// the king on c1 and the rook on d1 when castling queenside
  /// Tests FII.3.2.1: double-move castling, here: king b1 and rook a1, queenside
  {
    const auto g{castle_chess960("4k3/8/8/8/8/8/8/RK6 w - - 0 1", castling_type::queen_side)};
    assert(get_piece_at(g, square("c1")).get_type() == piece_type::king);
    assert(get_piece_at(g, square("d1")).get_type() == piece_type::rook);
    // A king that has castled cannot castle again
    assert(!can_castle(get_piece_at(g, square("c1")), g, castling_type::queen_side));
    assert(!can_castle(get_piece_at(g, square("c1")), g, castling_type::king_side));
  }
  /// Tests FII.3.2.2: transposition castling, here: king f1 and rook g1, kingside
  {
    const auto g{castle_chess960("4k3/8/8/8/8/8/8/5KR1 w - - 0 1", castling_type::king_side)};
    assert(get_piece_at(g, square("g1")).get_type() == piece_type::king);
    assert(get_piece_at(g, square("f1")).get_type() == piece_type::rook);
  }
  /// Tests FII.3.2.3: king-move-only castling, here: king e1 and rook f1, kingside
  {
    const auto g{castle_chess960("4k3/8/8/8/8/8/8/4KR2 w - - 0 1", castling_type::king_side)};
    assert(get_piece_at(g, square("g1")).get_type() == piece_type::king);
    assert(get_piece_at(g, square("f1")).get_type() == piece_type::rook);
  }
  /// Tests FII.3.2.4: rook-move-only castling, here: king g1 and rook h1, kingside
  {
    const auto g{castle_chess960("4k3/8/8/8/8/8/8/6KR w - - 0 1", castling_type::king_side)};
    assert(get_piece_at(g, square("g1")).get_type() == piece_type::king);
    assert(get_piece_at(g, square("f1")).get_type() == piece_type::rook);
    assert(!is_piece_at(g, square("h1")));
  }
  /// Tests R40.4: with two unmoved rooks at one side, the king castles with the outer one,
  /// as in the starting position, where the other rook is in the way
  {
    const auto g{create_game_from_fen_string(fen_string("4k3/8/8/8/8/8/8/4KR1R w - - 0 1"))};
    assert(get_castling_rook_square(g, get_piece_at(g, square("e1")), castling_type::king_side) == square("h1"));
    assert(!can_castle(get_piece_at(g, square("e1")), g, castling_type::king_side));
    assert(!get_castling_rook_square(g, get_piece_at(g, square("e1")), castling_type::queen_side).has_value());
  }
  /// Tests R40.4: when the AI castles, the rook castles too
  {
    game_controller c(create_game_from_fen_string(fen_string("4k3/8/8/8/8/8/8/RK6 w - - 0 1")), lobby_options());
    add_ai_action(c, piece_action(chess_color::white, piece_type::king, piece_action_type::castle_queenside, square("b1"), square("c1")));
    for (int i{0}; i != 20; ++i)
    {
      c.tick(delta_t(0.1));
    }
    assert(get_piece_at(c.get_game(), square("c1")).get_type() == piece_type::king);
    assert(get_piece_at(c.get_game(), square("d1")).get_type() == piece_type::rook);
  }
  /// Tests FII.3.3: all squares between the king's and rook's initial and final
  /// squares must be vacant, except for the king and castling rook
  {
    const auto g{create_game_from_fen_string(fen_string("4k3/8/8/8/8/8/8/RK1N4 w - - 0 1"))};
    assert(!can_castle(get_piece_at(g, square("b1")), g, castling_type::queen_side));
  }
  /// Tests FII.3.3: the king may not pass over or land on an attacked square
  {
    const auto g{create_game_from_fen_string(fen_string("2r1k3/8/8/8/8/8/8/RK6 w - - 0 1"))};
    assert(!can_castle(get_piece_at(g, square("b1")), g, castling_type::queen_side));
  }
  /// Tests FII.3: castling is possible to both sides in each of the 960 starting positions,
  /// once all pieces between the king and the castling rook are gone,
  /// which includes the other rook
  {
    for (int index{0}; index != 960; ++index)
    {
      for (const auto ct: { castling_type::king_side, castling_type::queen_side })
      {
        auto pieces{get_chess960_pieces(index, race::classic, race::classic)};
        const auto king_y{
          std::find_if(std::begin(pieces), std::end(pieces), [](const piece& p) { return p.get_type() == piece_type::king; })->get_current_square().get_y()
        };
        // Keep the kings, the pawns and the rooks at the side to castle to
        pieces.erase(
          std::remove_if(
            std::begin(pieces),
            std::end(pieces),
            [ct, king_y](const piece& p)
            {
              if (p.get_type() == piece_type::rook)
              {
                const int y{p.get_current_square().get_y()};
                return ct == castling_type::king_side ? y < king_y : y > king_y;
              }
              return p.get_type() != piece_type::king && p.get_type() != piece_type::pawn;
            }
          ),
          std::end(pieces)
        );
        const game g(pieces);
        for (const auto& p: pieces)
        {
          if (p.get_type() == piece_type::king)
          {
            assert(can_castle(p, g, ct));
          }
        }
      }
    }
  }
#endif // NDEBUG
}

void test_chess960()
{
#ifndef NDEBUG
  /// Tests R40.1: Chess960 can be chosen as the starting position, like the other starting positions
  {
    const auto types{get_all_starting_position_types()};
    assert(std::find(std::begin(types), std::end(types), starting_position_type::chess960) != std::end(types));
    assert(to_human_str(starting_position_type::chess960) == "Chess960");
    assert(get_starting_pieces(starting_position_type::chess960).size() == 32);
  }
  /// Tests R40.3: The 960 starting positions are numbered from 0 to 959 as in the Scharnagl numbering,
  /// in which number 518 is the starting position of regular chess
  {
    assert(get_white_back_rank(get_chess960_pieces(518)) == "RNBQKBNR");
    assert(get_white_back_rank(get_chess960_pieces(0)) == "BBQNNRKR");
    assert(get_white_back_rank(get_chess960_pieces(959)) == "RKRNNQBB");
  }
  /// Tests `FII.2`: the starting position of Chess960:
  /// `FII.2.1`: the king is placed somewhere between the two rooks,
  /// `FII.2.2`: the bishops are placed on opposite-coloured squares,
  /// `FII.2.3`: the black pieces are placed opposite the white pieces.
  /// White pawns are placed on the second rank as in regular chess
  {
    std::set<std::string> back_ranks;
    for (int i{0}; i != 960; ++i)
    {
      const auto pieces{get_chess960_pieces(i)};
      assert(pieces.size() == 32);
      const std::string r{get_white_back_rank(pieces)};
      back_ranks.insert(r);
      // FII.2.1
      const auto k{r.find('K')};
      assert(r.find('R') < k && r.rfind('R') > k);
      // FII.2.2
      const auto b1{r.find('B')};
      const auto b2{r.rfind('B')};
      assert(b1 != b2 && (b1 % 2) != (b2 % 2));
      // FII.2.3 and the pawns
      for (const auto& p: pieces)
      {
        const int x{p.get_current_square().get_x()};
        const int y{p.get_current_square().get_y()};
        if (p.get_type() == piece_type::pawn)
        {
          assert(x == (p.get_color() == chess_color::white ? 1 : 6));
          continue;
        }
        assert(x == (p.get_color() == chess_color::white ? 0 : 7));
        assert(static_cast<char>(std::toupper(to_fen_char(p))) == r[static_cast<std::size_t>(y)]);
      }
    }
    // All 960 are different
    assert(back_ranks.size() == 960);
  }
  /// Tests R40.2 and `FII.1`: in a game of Chess960, the starting position is one of the 960 starting positions,
  /// picked at random
  {
    std::set<std::string> back_ranks;
    for (int i{0}; i != 10; ++i)
    {
      back_ranks.insert(get_white_back_rank(get_starting_pieces(starting_position_type::chess960)));
    }
    assert(back_ranks.size() > 1);
  }
  /// Tests R16.4: When the starting position is Chess960, each new game starts with a random Chess960 starting position
  {
    std::set<std::string> back_ranks;
    for (int i{0}; i != 10; ++i)
    {
      const auto g{create_game_with_starting_position(starting_position_type::chess960)};
      back_ranks.insert(get_white_back_rank(g.get_pieces()));
    }
    assert(back_ranks.size() > 1);
  }
#endif // NDEBUG
}

} // namespace

/// Tests R43.13, R43.14 and R43.15
void test_race_indicators()
{
#ifndef NDEBUG
  /// Tests R43.13: An important internal state that must be displayed is
  /// if the piece has an increased attack rate (this happens to Spawn, when protected)
  {
    const std::vector<piece> pieces{
      piece(chess_color::white, piece_type::pawn, square("d2"), race::spawn),
      piece(chess_color::white, piece_type::bishop, square("c1"), race::spawn),
      piece(chess_color::white, piece_type::pawn, square("h4"), race::spawn),
      piece(chess_color::white, piece_type::pawn, square("b2"), race::kingdom),
      piece(chess_color::white, piece_type::bishop, square("a1"), race::kingdom)
    };
    assert(has_increased_attack_speed(pieces[0], pieces)); // Spawn, protected by the bishop
    assert(!has_increased_attack_speed(pieces[2], pieces)); // Spawn, not protected
    assert(!has_increased_attack_speed(pieces[3], pieces)); // Kingdom, protected
    const square_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(100, 100)));
    assert(is_in(layout.get_has_increased_attack_speed(), layout.get_square()));
    // It does not overlap with the other symbols, that are below it
    assert(layout.get_has_increased_attack_speed().get_br().get_y() <= layout.get_is_protected().get_tl().get_y());
  }
  /// Tests R43.14: An important internal state that must be displayed is
  /// if the piece has an increased movement speed (this happens to Rooxx, when protected)
  {
    const std::vector<piece> pieces{
      piece(chess_color::white, piece_type::pawn, square("d2"), race::rooxx),
      piece(chess_color::white, piece_type::bishop, square("c1"), race::rooxx),
      piece(chess_color::white, piece_type::pawn, square("h4"), race::rooxx),
      piece(chess_color::white, piece_type::pawn, square("b2"), race::spawn),
      piece(chess_color::white, piece_type::bishop, square("a1"), race::spawn)
    };
    assert(has_increased_movement_speed(pieces[0], pieces)); // Rooxx, protected by the bishop
    assert(!has_increased_movement_speed(pieces[2], pieces)); // Rooxx, not protected
    assert(!has_increased_movement_speed(pieces[3], pieces)); // Spawn, protected
    const square_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(100, 100)));
    assert(is_in(layout.get_has_increased_movement_speed(), layout.get_square()));
    assert(layout.get_has_increased_movement_speed().get_br().get_x() <= layout.get_has_increased_attack_speed().get_tl().get_x());
    assert(layout.get_has_increased_movement_speed().get_br().get_y() <= layout.get_is_regenerating_health().get_tl().get_y());
  }
  /// Tests R43.15: An important internal state that must be displayed is
  /// if the piece is healing (this happens to Kingdom, when protected)
  {
    std::vector<piece> pieces{
      piece(chess_color::white, piece_type::pawn, square("d2"), race::kingdom),
      piece(chess_color::white, piece_type::bishop, square("c1"), race::kingdom),
      piece(chess_color::white, piece_type::pawn, square("h4"), race::kingdom)
    };
    for (auto& p: pieces) { p.receive_damage(0.1); }
    assert(is_regenerating_health(pieces[0], pieces)); // Protected by the bishop: healing
    assert(!is_regenerating_health(pieces[2], pieces)); // Not protected: not healing
  }
#endif // NDEBUG
}

void test_requirements()
{
#ifndef NDEBUG
  /// Tests R9.4: There are four races: Classic, Kingdom, Rooxx and Spawn
  /// Tests R41.1: The game has 4 races: Classic, Rooxx, Kingdom and Spawn
  /// Tests `F1.2.CC.3`: Races are: Classic, Kingdom, Rooxx and Spawn
  {
    const auto races{get_all_races()};
    assert(races.size() == 4);
    assert(std::count(std::begin(races), std::end(races), race::classic) == 1);
    assert(std::count(std::begin(races), std::end(races), race::kingdom) == 1);
    assert(std::count(std::begin(races), std::end(races), race::rooxx) == 1);
    assert(std::count(std::begin(races), std::end(races), race::spawn) == 1);
  }
  /// Tests `F1.2.CC.1`: The pieces of one color are from a race
  {
    const auto pieces{get_standard_starting_pieces()};
    for (const auto color: get_all_chess_colors())
    {
      const auto first{std::find_if(std::begin(pieces), std::end(pieces), [color](const piece& p) { return p.get_color() == color; })};
      assert(first != std::end(pieces));
      for (const auto& p: pieces)
      {
        assert(p.get_color() != color || p.get_race() == first->get_race());
      }
    }
  }
  /// Tests `F1.1`: The game of chess is played between two opponents
  /// who move their pieces on a square board called a 'chessboard'
  {
    assert(get_all_chess_colors().size() == 2);
    static_assert(board_size == 8);
  }
  /// Tests `F2.4`: The eight vertical columns of squares are called 'files'.
  /// The eight horizontal rows of squares are called 'ranks'
  {
    assert(get_file(square("a1")) == 'a');
    assert(get_file(square("h1")) == 'h');
    assert(get_rank(square("a1")) == 1);
    assert(get_rank(square("a8")) == 8);
  }
  /// Tests `FC.7`: each of the sixty-four squares is invariably indicated
  /// by a unique combination of a letter and a number
  {
    std::vector<std::string> names;
    for (const char file: get_all_files())
    {
      for (const int rank: get_all_ranks())
      {
        names.push_back(std::string(1, file) + std::to_string(rank));
      }
    }
    std::sort(std::begin(names), std::end(names));
    assert(std::unique(std::begin(names), std::end(names)) == std::end(names));
    assert(names.size() == 64);
  }
  /// Tests R9.15: The game speed is set as the time a chess move takes
  {
    assert(get_speed_multiplier(game_speed::normal) == 1.0);
    assert(get_speed_multiplier(game_speed::fast) > get_speed_multiplier(game_speed::normal));
    assert(get_speed_multiplier(game_speed::slow) < get_speed_multiplier(game_speed::normal));
  }
  /// Tests R22.2: A keyboard player has 4 action keys
  {
    const auto k{create_left_keyboard_key_bindings()};
    assert(k.get_key_for_action(action_number(1)) == sf::Keyboard::Key::Q);
    assert(k.get_key_for_action(action_number(2)) == sf::Keyboard::Key::E);
    assert(k.get_key_for_action(action_number(3)) == sf::Keyboard::Key::Z);
    assert(k.get_key_for_action(action_number(4)) == sf::Keyboard::Key::C);
  }
  /// Tests R22.3: A mouse player has 2 action buttons
  {
    const mouse_bindings m;
    assert(m.get_button_for_action(action_number(1)) == sf::Mouse::Button::Left);
    assert(m.get_button_for_action(action_number(2)) == sf::Mouse::Button::Right);
  }
  /// Tests `FC.2`: Each piece is indicated by an abbreviation,
  /// such as N for a knight
  /// Tests `FC.8`: Each move of a piece is indicated by the abbreviation
  /// of the name of the piece in question and the square of arrival
  {
    message m(message_type::start_move, chess_color::white, piece_type::knight);
    m.set_move(square("g1"), square("f3"), in_game_time(1.0));
    assert(to_chess_notation(m) == "1.0 Nf3");
  }
  /// Tests `FC.4`: Pawns are not indicated by their first letter,
  /// but are recognised by the absence of such a letter
  {
    message m(message_type::start_move, chess_color::white, piece_type::pawn);
    m.set_move(square("e2"), square("e4"), in_game_time(1.0));
    assert(to_chess_notation(m) == "1.0 e4");
  }
  /// Tests `FC.13.6`: `e.p.` = captures 'en passant'
  {
    message m(message_type::start_en_passant_attack, chess_color::white, piece_type::pawn);
    m.set_move(square("e5"), square("d6"), in_game_time(3.0));
    assert(to_chess_notation(m) == "3.0 exd6 e.p.");
  }
  /// Tests R9.7: The game is timed in chess moves
  /// Tests `F1.1.CC.0`: The time unit used in the game is a chess move
  {
    game g;
    g.tick(delta_t(1.0));
    assert(g.get_in_game_time() == in_game_time(1.0));
  }
  /// Tests `F1.4.2`: The opponent whose king has been checkmated has lost the game
  {
    const auto g{create_game_from_fen_string(get_fen_string_game_over_black_checkmate())};
    assert(is_checkmate(g.get_pieces(), chess_color::black));
    assert(!is_checkmate(g.get_pieces(), chess_color::white));
  }
  /// Tests `F5.2.2`: The game is drawn when a position has arisen in which
  /// neither player can checkmate the opponent's king
  {
    const std::vector<piece> two_kings{
      piece(chess_color::white, piece_type::king, square("e1")),
      piece(chess_color::black, piece_type::king, square("e8"))
    };
    assert(is_draw(two_kings));
  }
  /// Tests `F2.3.CC.1`: The board is rotated as if the White player
  /// is at the left-hand side of the screen
  {
    const game_view_layout layout;
    const auto white_side{convert_to_screen_coordinate(to_coordinat(square("e1")), layout)};
    const auto black_side{convert_to_screen_coordinate(to_coordinat(square("e8")), layout)};
    assert(white_side.get_x() < black_side.get_x());
  }
  /// Tests `FC.9.3`: When a pawn makes a capture, the file of departure must be indicated,
  /// then an `x` may be inserted, then the square of arrival
  /// Tests `FC.13.3`: `x` = captures
  {
    message m(message_type::start_attack, chess_color::white, piece_type::pawn);
    m.set_move(square("e4"), square("d5"), in_game_time(2.0));
    assert(to_chess_notation(m) == "2.0 exd5");
  }
  /// Tests R19.1: In the lobby, the two players pick which side and which race they play with
  {
    lobby_options options;
    options.set_color(chess_color::black, side::lhs);
    options.set_race(race::rooxx, side::lhs);
    assert(options.get_color(side::lhs) == chess_color::black);
    assert(options.get_color(side::rhs) == chess_color::white);
    assert(options.get_race(side::lhs) == race::rooxx);
  }
  /// Tests R15.1: In the 'Clock' screen, the player sets up the settings of the chess clock
  {
    chess_clock_options options;
    options.set_use_clock(true);
    options.set_time(clock_time::three_minutes);
    options.set_increment(clock_increment::one_second);
    assert(options.get_use_clock());
    assert(options.get_time() == clock_time::three_minutes);
    assert(options.get_increment() == clock_increment::one_second);
  }
  /// Tests R16.2: In the 'Laws' screen, the player can pick a starting position
  {
    assert(get_all_starting_position_types().size() > 1);
    game_options options;
    const auto before{options.get_starting_position()};
    increase_starting_position(options);
    assert(options.get_starting_position() != before);
  }
  /// Tests `F6.4`: when the time of a player is up, his/her flag falls
  {
    chess_clock_options options;
    options.set_use_clock(true);
    options.set_time(clock_time::one_minute);
    chess_clock c(options);
    c.tick(chess_color::white, 59.0);
    assert(!has_flag_fallen(c, chess_color::white));
    c.tick(chess_color::white, 2.0);
    assert(has_flag_fallen(c, chess_color::white));
    assert(!has_flag_fallen(c, chess_color::black));
  }
  /// Tests `F3.8.CC.2`: As per regular chess, castling is only possible
  /// when the king is not in check
  {
    const auto can_castle{create_game_from_fen_string(fen_string("4k3/8/8/8/8/8/8/4K2R w K - 0 1"))};
    assert(can_castle_kingside(get_piece_at(can_castle, square("e1")), can_castle));
    const auto in_check{create_game_from_fen_string(fen_string("4r1k1/8/8/8/8/8/8/4K2R w K - 0 1"))};
    assert(!can_castle_kingside(get_piece_at(in_check, square("e1")), in_check));
  }
  /// Tests `F3.8.CC.1`: Castling is the only chess move in which two pieces
  /// are moved at the same time: the king moves two squares towards the rook,
  /// and the rook moves to the square the king crossed
  {
    game_controller c{game(get_pieces_ready_to_castle())};
    do_select(c, "e1", side::lhs);
    move_cursor_to(c, "g1", side::lhs);
    add_user_input(c, create_press_action_1(side::lhs));
    c.apply_user_inputs_to_game();
    for (int i{0}; i != 20; ++i)
    {
      c.tick(delta_t(0.1));
    }
    assert(is_piece_at(c.get_game(), square("g1")));
    assert(get_piece_at(c.get_game(), square("g1")).get_type() == piece_type::king);
    assert(is_piece_at(c.get_game(), square("f1")));
    assert(get_piece_at(c.get_game(), square("f1")).get_type() == piece_type::rook);
  }
  /// Tests R21.3: Any valid replay can be displayed at the 'Replay' screen
  /// Tests R21.1: The 'Replay' screen displays the replay of a match in time
  {
    replay r(create_action_history_from_pgn(get_scholars_mate_as_pgn_str()));
    assert(!r.is_done());
    for (int i{0}; i != 100 && !r.is_done(); ++i)
    {
      r.do_move();
    }
    assert(r.is_done());
  }
  /// Tests `FC.11`: In the case of the promotion of a pawn, the actual pawn move is indicated,
  /// followed immediately by the abbreviation of the new piece
  {
    const chess_move m(pgn_move_string("e8=Q"), fen_string("8/4P3/8/8/8/8/8/k1K5 w - - 0 1"));
    assert(m.get_promotion_type() == piece_type::queen);
  }
  /// Tests `FC.13.1`: `0-0` = castling with rook h1 or rook h8 (kingside castling)
  /// Tests `FC.13.2`: `0-0-0` = castling with rook a1 or rook a8 (queenside castling)
  {
    const chess_move kingside(pgn_move_string("O-O"), fen_string("4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1"));
    assert(kingside.get_castling_type() == castling_type::king_side);
    const chess_move queenside(pgn_move_string("O-O-O"), fen_string("4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1"));
    assert(queenside.get_castling_type() == castling_type::queen_side);
  }
  /// Tests `FC.10.3.1`: There are two knights, on the squares g1 and e1,
  /// and one of them moves to the square f3: either Ngf3 or Nef3
  {
    const chess_move m(pgn_move_string("Ngf3"), fen_string("4k3/8/8/8/8/8/8/4NKN1 w - - 0 1"));
    assert(m.get_piece_type() == piece_type::knight);
    assert(m.get_to() == square("f3"));
  }
  /// Tests R9.8: The pieces move exactly the same as in regular chess, such as a knight jumping
  {
    assert(chess_move(pgn_move_string("Nc3")).get_from() == square("b1"));
  }
  /// Tests `FC.10`: If two identical pieces can move to the same square,
  /// the piece that is moved is indicated as follows:
  /// Tests `FC.10.1`, `FC.10.1.1` and `FC.10.1.2`: If both pieces are on the same rank:
  /// the abbreviation of the name of the piece, the file of departure and the square of arrival
  /// Tests `FC.10.3`: If the pieces are on different ranks and files, method 1 is preferred
  /// Tests `FC.10.3.3`: There are two knights, on the squares h2 and d4,
  /// and one of them moves to the square f3: either Nhf3 or Ndf3
  {
    const fen_string fen("4k3/8/8/8/3N4/8/7N/4K3 w - - 0 1");
    assert(chess_move(pgn_move_string("Nhf3"), fen).get_from() == square("h2"));
    assert(chess_move(pgn_move_string("Ndf3"), fen).get_from() == square("d4"));
  }
  /// Tests `FC.10.2`, `FC.10.2.1`, `FC.10.2.2` and `FC.10.2.3`: If both pieces are on the same file:
  /// the abbreviation of the name of the piece, the rank of the square of departure and the square of arrival
  /// Tests `FC.10.3.2`: There are two knights, on the squares g5 and g1,
  /// and one of them moves to the square f3: either N5f3 or N1f3
  {
    const fen_string fen("4k3/8/8/6N1/8/8/8/4K1N1 w - - 0 1");
    assert(chess_move(pgn_move_string("N5f3"), fen).get_from() == square("g5"));
    assert(chess_move(pgn_move_string("N1f3"), fen).get_from() == square("g1"));
  }
  /// Tests `FC.10.3.4`: If a capture takes place on the square f3,
  /// the notation of the previous examples is still applicable, but an x may be inserted
  /// Tests `FC.9` and `FC.9.1`: When a piece makes a capture, an x may be inserted between
  /// the abbreviation of the name of the piece in question and the square of arrival
  /// Tests `FC.13`: Abbreviations, such as `x` for a capture
  {
    const fen_string fen("4k3/8/8/8/3N4/5p2/7N/4K3 w - - 0 1");
    const chess_move m(pgn_move_string("Nhxf3"), fen);
    assert(m.get_action_type() == piece_action_type::attack);
    assert(chess_move(pgn_move_string("Nhxf3"), fen).get_from() == square("h2"));
  }
  /// Tests `FC.13.4`: `+` = check, as read from a PGN game
  {
    const chess_move m(pgn_move_string("Qh5+"), fen_string("4k3/8/8/8/8/8/8/3QK3 w - - 0 1"));
    assert(m.get_piece_type() == piece_type::queen);
    assert(m.get_to() == square("h5"));
  }
  /// Tests `FC.1`: 'piece' means a piece other than a pawn
  /// Tests `FC.3`: For the abbreviation of the name of the pieces, each player is free
  /// to use the name which is commonly used in his/her country: Conquer Chess uses English
  {
    const auto notation{[](const piece_type t)
      {
        message m(message_type::start_move, chess_color::white, t);
        m.set_move(square("d1"), square("d2"), in_game_time(1.0));
        return to_chess_notation(m);
      }
    };
    assert(notation(piece_type::king) == "1.0 Kd2");
    assert(notation(piece_type::queen) == "1.0 Qd2");
    assert(notation(piece_type::rook) == "1.0 Rd2");
    assert(notation(piece_type::bishop) == "1.0 Bd2");
    assert(notation(piece_type::knight) == "1.0 Nd2");
    assert(notation(piece_type::pawn) == "1.0 d2");
  }
  /// Tests `FC.5`: The eight files are indicated by the small letters a to h
  /// Tests `FC.6`: The eight ranks are numbered 1 to 8
  {
    const std::vector<char> files{'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    assert(get_all_files() == files);
    const std::vector<int> ranks{1, 2, 3, 4, 5, 6, 7, 8};
    assert(get_all_ranks() == ranks);
  }
  /// Tests `F6.2`, `F6.3`, `F6.3.1`, `F6.7` and `F6.10`:
  /// the players have the option to use a chess clock, with an allotted time per player
  {
    chess_clock_options options;
    options.set_use_clock(true);
    options.set_time(clock_time::five_minutes);
    const chess_clock c(options);
    assert(c.get_time_left(chess_color::white) == 300.0);
    assert(c.get_time_left(chess_color::black) == 300.0);
  }
  /// Tests `F6.2.1`, `F6.2.1.1`, `F6.2.1.2` and `F6.3.2`: the clock of a player
  /// runs while it is his/her turn, and the increment is added when he/she moves
  {
    chess_clock_options options;
    options.set_use_clock(true);
    options.set_time(clock_time::one_minute);
    options.set_increment(clock_increment::three_seconds);
    chess_clock c(options);
    c.tick(chess_color::white, 10.0);
    assert(c.get_time_left(chess_color::white) == 50.0);
    assert(c.get_time_left(chess_color::black) == 60.0);
    c.add_increment(chess_color::white);
    assert(c.get_time_left(chess_color::white) == 53.0);
  }
  /// Tests `F4.6.3`: If an opponent's piece stands on the square of promotion, it must be captured.
  /// In Conquer Chess, the regular capturing rules apply here: a pawn cannot move forward onto it
  {
    const auto g{create_game_from_fen_string(fen_string("3nr2k/4P3/8/8/8/8/8/K7 w - - 0 1"))};
    const auto actions{collect_all_pawn_actions(g, get_piece_at(g, square("e7")))};
    for (const auto& a: actions)
    {
      assert(a.get_action_type() != piece_action_type::move || a.get_to() != square("e8"));
    }
    assert(std::any_of(std::begin(actions), std::end(actions),
      [](const auto& a) { return a.get_action_type() == piece_action_type::attack && a.get_to() == square("d8"); }
    ));
  }
  /// Tests R21.2: The 'Replay' screen displays the chess board at the left half
  /// and a plot with statistics at the right
  {
    const replay_view_layout layout;
    assert(layout.get_board().get_board().get_br().get_x() <= layout.get_statistics().get_tl().get_x());
  }
  /// Tests `F5.2.1`: The game is drawn when the player to move has no legal move
  /// and his/her king is not in check. The game is said to end in 'stalemate'
  {
    const auto g{create_game_from_fen_string(fen_string("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"))};
    assert(is_stalemate(g.get_pieces(), chess_color::black));
    assert(!is_stalemate(g.get_pieces(), chess_color::white));
    assert(is_draw(g.get_pieces()));
    // Not a stalemate: in check without a legal move is checkmate
    const auto mate{create_game_from_fen_string(get_fen_string_game_over_black_checkmate())};
    assert(!is_stalemate(mate.get_pieces(), chess_color::black));
    // Not a stalemate: the standard starting position
    assert(!is_stalemate(get_standard_starting_pieces(), chess_color::white));
    assert(!is_stalemate(get_standard_starting_pieces(), chess_color::black));
  }
  /// Tests `F5.1.2`: The game is lost by the player who declares he/she resigns
  /// (this immediately ends the game)
  {
    game_controller c;
    assert(!get_winner(c).has_value());
    c.resign(chess_color::white);
    assert(get_winner(c) == chess_color::black);
  }
  /// Tests `F5.1.2`: ... unless the position is such that the opponent cannot checkmate
  /// the player's king by any possible series of legal moves: then it is a draw
  {
    game_controller c{game(std::vector<piece>{
      piece(chess_color::white, piece_type::king, square("e1")),
      piece(chess_color::white, piece_type::queen, square("d1")),
      piece(chess_color::black, piece_type::king, square("e8"))
    })};
    c.resign(chess_color::white);
    assert(!get_winner(c).has_value());
    assert(is_draw(c));
  }
  /// Tests `F5.2.3`: The game is drawn upon agreement between the two players during the game
  {
    game_controller c;
    c.offer_draw(chess_color::white);
    assert(!is_draw(c));
    c.offer_draw(chess_color::black);
    assert(is_draw(c));
  }
  /// Tests `F10.1`: a player who wins scores one point (`1`), a player who loses scores no points (`0`),
  /// and a player who draws scores a half point (`½`)
  /// Tests `F10.2`: The total score of any game can never exceed the maximum score normally given for that game
  {
    game_controller c;
    assert(to_result_str(c).empty());
    c.resign(chess_color::black);
    assert(to_result_str(c) == "1-0");
    game_controller d;
    d.resign(chess_color::white);
    assert(to_result_str(d) == "0-1");
    game_controller e;
    e.offer_draw(chess_color::white);
    e.offer_draw(chess_color::black);
    assert(to_result_str(e) == "1/2-1/2");
  }
  /// Tests R17.1: The 'Controls' screen shows the controls of both players:
  /// the left player at the left half of the screen, the right player at the right half,
  /// each labeled, such as 'Left player'
  {
    const screen_rect window(screen_coordinate(0, 0), screen_coordinate(1600, 900));
    const auto lhs{create_controls_view_layout(window, side::lhs)};
    const auto rhs{create_controls_view_layout(window, side::rhs)};
    assert(get_center(lhs.get_title()).get_x() < 800);
    assert(get_center(rhs.get_title()).get_x() > 800);
    assert(to_human_str(side::lhs) == "Left player");
    assert(to_human_str(side::rhs) == "Right player");
  }
  /// Tests R17.6: The 'Controls' screen does not display the game speed, music volume,
  /// sound effects volume, nor starting position
  {
    // The controller type, 4 directions, 4 action keys, and 2 mouse buttons
    assert(get_all_controls_view_items().size() == 11);
  }
  /// Tests R17.7: There is one 'Controls' screen for both players: on the 'Options' screen,
  /// activating 'Controls' takes the user to the 'Controls' screen directly
  {
    assert(to_program_state(menu_view_options_item::controls) == program_state::controls);
  }
  /// Tests R17.8: The 'Controls' screen shows which controller each player uses,
  /// a keyboard or a mouse, and which key or button does which action
  {
    const screen_rect window(screen_coordinate(0, 0), screen_coordinate(1600, 900));
    const screen_rect left_half(screen_coordinate(0, 0), screen_coordinate(800, 900));
    const screen_rect right_half(screen_coordinate(800, 0), screen_coordinate(1600, 900));
    for (const auto& [s, half]: { std::make_pair(side::lhs, left_half), std::make_pair(side::rhs, right_half) })
    {
      const auto layout{create_controls_view_layout(window, s)};
      for (const auto& r: get_panels(layout))
      {
        assert(is_in(r, half));
      }
      assert(is_in(layout.get_controller_type_value(), half));
      assert(is_in(layout.get_action_4_value(), half));
      assert(is_in(layout.get_next_value(), half));
    }
  }
  /// Tests R27.3: The 'End of game' screen must show who has won. If the game ended in a draw,
  /// this must be displayed instead. If the game was aborted, this must be displayed instead
  {
    game_controller c;
    assert(get_end_of_game_result_text(c, true) == "The game was aborted");
    c.resign(chess_color::black);
    assert(get_end_of_game_result_text(c, false) == "White has won (1-0)");
    game_controller d;
    d.resign(chess_color::white);
    assert(get_end_of_game_result_text(d, false) == "Black has won (0-1)");
    game_controller e;
    e.offer_draw(chess_color::white);
    e.offer_draw(chess_color::black);
    assert(get_end_of_game_result_text(e, false) == "The game ended in a draw (1/2-1/2)");
  }
  /// Tests R27.7: The 'End of game' screen must allow a player to go back to the main menu
  /// if the game has been aborted
  {
    const auto next_states{get_end_of_game_next_states(true)};
    assert(next_states.at(sf::Keyboard::Key::Escape) == program_state::main_menu);
    assert(next_states.count(sf::Keyboard::Key::Enter) == 0);
  }
  /// Tests R27.8: The 'End of game' screen must allow a player to go back to the Lobby
  /// if the game has been finished properly
  {
    const auto next_states{get_end_of_game_next_states(false)};
    assert(next_states.at(sf::Keyboard::Key::Enter) == program_state::lobby);
    assert(next_states.count(sf::Keyboard::Key::Escape) == 0);
  }
  /// Tests R17.3: The 'Controls' screen allows a user that wants to use the keyboard to set all 8 buttons needed:
  /// the 4 arrow directions and the 4 action buttons
  {
    physical_controller c;
    set_key(c, controls_view_item::up, sf::Keyboard::Key::Y);
    set_key(c, controls_view_item::right, sf::Keyboard::Key::J);
    set_key(c, controls_view_item::down, sf::Keyboard::Key::H);
    set_key(c, controls_view_item::left, sf::Keyboard::Key::G);
    set_key(c, controls_view_item::action_1, sf::Keyboard::Key::Num1);
    set_key(c, controls_view_item::action_2, sf::Keyboard::Key::Num2);
    set_key(c, controls_view_item::action_3, sf::Keyboard::Key::Num3);
    set_key(c, controls_view_item::action_4, sf::Keyboard::Key::Num4);
    const auto& k{c.get_key_bindings()};
    assert(k.get_key_for_move_up() == sf::Keyboard::Key::Y);
    assert(k.get_key_for_move_right() == sf::Keyboard::Key::J);
    assert(k.get_key_for_move_down() == sf::Keyboard::Key::H);
    assert(k.get_key_for_move_left() == sf::Keyboard::Key::G);
    assert(k.get_key_for_action(action_number(1)) == sf::Keyboard::Key::Num1);
    assert(k.get_key_for_action(action_number(2)) == sf::Keyboard::Key::Num2);
    assert(k.get_key_for_action(action_number(3)) == sf::Keyboard::Key::Num3);
    assert(k.get_key_for_action(action_number(4)) == sf::Keyboard::Key::Num4);
  }
  /// Tests R17.4: The 'Controls' screen allows a user that wants to use the mouse to set all 2 buttons needed:
  /// 'do' and 'next'
  {
    physical_controller c;
    c.set_type(physical_controller_type::mouse);
    set_button(c, controls_view_item::do_action, sf::Mouse::Button::Middle);
    set_button(c, controls_view_item::next_action, sf::Mouse::Button::Extra1);
    assert(c.get_mouse_bindings().get_button_for_action(action_number(1)) == sf::Mouse::Button::Middle);
    assert(c.get_mouse_bindings().get_button_for_action(action_number(2)) == sf::Mouse::Button::Extra1);
  }
  /// Tests R27.10: A replay is saved as a save game file in the `replays` folder
  /// Tests R27.5: The 'End of game' screen must allow a player to save the replay
  /// Tests R28.1: The 'Replay overview' screen allows a player to see all his/her replays
  /// Tests R28.2: The 'Replay overview' screen allows the player to select a replay
  /// and display it at the 'Replay' screen
  {
    assert(get_replays_folder() == "replays");
    const std::string folder{"test_replays_folder"};
    std::filesystem::remove_all(folder);
    assert(get_replay_filenames(folder).empty());
    const save_game g("Alice", "Bob", "2026-12-27T19:30:00", get_played_scholars_mate().get_action_history().get_value());
    const std::string filename{save_replay(g, folder)};
    assert(std::filesystem::exists(filename));
    assert(get_replay_filenames(folder) == std::vector<std::string>{filename});
    assert(load_replay(filename).get_action_history().get_value() == g.get_action_history());
    std::filesystem::remove_all(folder);
  }
  /// Tests R27.4: The 'End of game' screen must show the statistics of the game,
  /// so that the player can evaluate his/her performance
  {
    const game_controller c;
    const std::vector<std::string> expected{
      "Value: White 100%, Black 100%",
      "Activity: White 0%, Black 0%",
      "Protectedness: White 88%, Black 88%"
    };
    assert(get_end_of_game_statistics_lines(c) == expected);
  }
  /// Tests R17.5: The 'Controls' screen allows both players to set their controls at the same time
  {
    // Each keyboard player navigates his/her own controls with his/her own keys
    const auto pc{create_two_keyboard_controllers()};
    const auto lhs_keys{pc.get_controller(side::lhs).get_key_bindings()};
    const auto rhs_keys{pc.get_controller(side::rhs).get_key_bindings()};
    assert(to_controls_navigation(pc, lhs_keys.get_key_for_move_up()).value() == std::make_pair(side::lhs, controls_navigation::up));
    assert(to_controls_navigation(pc, lhs_keys.get_key_for_move_down()).value() == std::make_pair(side::lhs, controls_navigation::down));
    assert(to_controls_navigation(pc, lhs_keys.get_key_for_action(action_number(1))).value() == std::make_pair(side::lhs, controls_navigation::select));
    assert(to_controls_navigation(pc, rhs_keys.get_key_for_move_up()).value() == std::make_pair(side::rhs, controls_navigation::up));
    assert(to_controls_navigation(pc, rhs_keys.get_key_for_move_down()).value() == std::make_pair(side::rhs, controls_navigation::down));
    assert(to_controls_navigation(pc, rhs_keys.get_key_for_action(action_number(1))).value() == std::make_pair(side::rhs, controls_navigation::select));
    assert(!to_controls_navigation(pc, sf::Keyboard::Key::F12).has_value());
  }
  /// Tests `FC.13.1`: `0-0` = castling with rook h1 or rook h8 (kingside castling), in the game log
  /// Tests `FC.13.2`: `0-0-0` = castling with rook a1 or rook a8 (queenside castling), in the game log
  {
    message k(message_type::start_castling_kingside, chess_color::white, piece_type::king);
    k.set_move(square("e1"), square("g1"), in_game_time(3.5));
    assert(to_chess_notation(k) == "3.5 0-0");
    message q(message_type::start_castling_queenside, chess_color::black, piece_type::king);
    q.set_move(square("e8"), square("c8"), in_game_time(4.0));
    assert(to_chess_notation(q) == "4.0 0-0-0");
  }
  /// Tests `FC.13.4`: `+` = check, in the game log
  {
    // The queen moving to e2 will give check to the black king at e8
    const std::vector<piece> pieces{create_pieces_from_fen_string(fen_string("4k3/8/8/8/8/8/8/3QK3 w - - 0 1"))};
    assert(would_give_check(pieces, square("d1"), square("e2")));
    assert(!would_give_check(pieces, square("d1"), square("d2")));
    message m(message_type::start_move, chess_color::white, piece_type::queen);
    m.set_move(square("d1"), square("e2"), in_game_time(1.0));
    m.set_check_type(check_type::check);
    assert(to_chess_notation(m) == "1.0 Qe2+");
  }
  /// Tests `FC.13.5`: `++` or `#` = checkmate, in the game log
  {
    // Qxf7# in the scholar's mate
    const std::vector<piece> pieces{create_pieces_from_fen_string(fen_string("r1bqkb1r/pppp1ppp/2n2n2/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR w KQkq - 0 1"))};
    assert(would_give_checkmate(pieces, square("h5"), square("f7")));
    assert(!would_give_checkmate(pieces, square("h5"), square("h7")));
    message m(message_type::start_attack, chess_color::white, piece_type::queen);
    m.set_move(square("h5"), square("f7"), in_game_time(5.0));
    m.set_check_type(check_type::checkmate);
    assert(to_chess_notation(m) == "5.0 Qxf7#");
  }
  /// Tests `FC.12`: The offer of a draw shall be marked as (=)
  {
    const message m(message_type::offer_draw, chess_color::white, piece_type::king);
    assert(to_str(m) == "white offers a draw (=)");
  }
  /// Tests `F4.6.2`: removing the pawn and putting the new piece on the square of promotion may occur in any order.
  /// In Conquer Chess, it is possible to promote the pawn already after the pawn has traveled halfway
  {
    game g(create_pieces_from_fen_string(fen_string("k7/4P3/8/8/8/8/8/4K3 w - - 0 1")));
    get_piece_at(g, square("e7")).add_action(
      piece_action(chess_color::white, piece_type::pawn, piece_action_type::move, square("e7"), square("e8"))
    );
    for (int i{0}; i != 6; ++i)
    {
      g.tick(delta_t(0.1));
    }
    // The pawn is over halfway: it occupies the square of promotion, yet still moves
    assert(is_piece_at(g, square("e8")));
    assert(!get_piece_at(g, square("e8")).get_actions().empty());
    get_piece_at(g, square("e8")).add_action(
      piece_action(chess_color::white, piece_type::queen, piece_action_type::promote_to_queen, square("e8"), square("e8"))
    );
    g.tick(delta_t(0.01));
    assert(get_piece_at(g, square("e8")).get_type() == piece_type::queen);
    // The move is not finished yet
    assert(!get_piece_at(g, square("e8")).get_actions().empty());
    // The action history has the move once, then the promotion
    assert(get_piece_at(g, square("e8")).get_action_history().get().size() == 2);
    // The move finishes
    for (int i{0}; i != 10; ++i)
    {
      g.tick(delta_t(0.1));
    }
    assert(get_piece_at(g, square("e8")).get_actions().empty());
    assert(get_piece_at(g, square("e8")).get_action_history().get().size() == 2);
  }
  /// Tests R22.5: When there are more actions than action keys or buttons,
  /// the actions that do not fit cannot be chosen.
  /// For example, a mouse player with a selected king that can castle both ways cannot castle queenside
  {
    game_controller c(create_game_from_fen_string(fen_string("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1")));
    do_select(c, "e1", side::lhs);
    const auto actions{get_piece_actions(c, side::lhs)};
    assert(actions.size() == 3); // Unselect, castle kingside, castle queenside
    const auto keyboard_actions{get_choosable_actions(actions, physical_controller_type::keyboard)};
    assert(std::find(std::begin(keyboard_actions), std::end(keyboard_actions), piece_action_type::castle_queenside) != std::end(keyboard_actions));
    const auto mouse_actions{get_choosable_actions(actions, physical_controller_type::mouse)};
    assert(mouse_actions.size() == 2);
    assert(std::find(std::begin(mouse_actions), std::end(mouse_actions), piece_action_type::castle_queenside) == std::end(mouse_actions));
  }
  /// Tests R2.12: The tests replay a few of the public games in the PGN files
  /// in the `tests/pgn` folder, such as the games of Hans Berliner
  {
    const auto games{read_pgn_games("tests/pgn/Berliner.pgn")};
    assert(games.size() == 64);
    // The first game, a game with castling queenside,
    // and a game with a promotion
    for (const int i: {0, 5, 31})
    {
      replay r(create_action_history_from_pgn(games[i]), game_controller());
      const int n_moves{get_n_moves(r)};
      for (int j{0}; j != n_moves; ++j)
      {
        r.do_move();
      }
    }
  }
  /// Tests R9.16: The example games are taken from the Lichess database:
  /// the earliest games, played in January 2013
  {
    // The example replay is the game from the Lichess database
    const replay r{get_example_replay()};
    assert(r.get_action_history().get_value() == create_action_history_from_pgn(get_replay_1_as_pgn_str()));
  }
  /// Tests R20.9: The log of the 'Game' screen is visible at a window height of 900 pixels:
  /// it is at least 64 pixels high and is not covered by the Controls Bar
  {
    const game_view_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(1600, 900)));
    constexpr int controls_bar_height{64};
    for (const auto s: get_all_sides())
    {
      assert(get_height(layout.get_log(s)) >= 64);
      assert(layout.get_log(s).get_br().get_y() <= 900 - controls_bar_height);
    }
  }
  test_game_screen_layout(); // R20.10 to R20.15
  test_lobby_screen_layout(); // R19.7 to R19.10
  /// Tests R20.16: The game log shows the last action a player has done
  {
    game_log log(10.0);
    message m(message_type::start_move, chess_color::white, piece_type::pawn);
    m.set_move(square("e2"), square("e4"), in_game_time(0.1));
    log.add_message(m);
    assert(log.get_last_messages(chess_color::white).find("e4") != std::string::npos);
    assert(log.get_last_messages(chess_color::black).empty());
  }
  // The save game file (R32)
  {
    const action_history h{get_played_scholars_mate().get_action_history().get_value()};
    const save_game g("Alice", "Bob", "2026-12-27T19:30:00", h);
    const std::string text{to_ccr_str(g)};
    /// Tests R32.1: A Conquer Chess save game file is a file that contains the information about a game that has been played
    /// Tests R32.3: The goal of a Conquer Chess save game is to be able to know who and when played which moves
    /// Tests R32.4: A Conquer Chess save game file contains (1) the names of the players,
    /// (2) the date and time of the start of the match, (3) the action history
    {
      assert(text.find("Alice") != std::string::npos);
      assert(text.find("Bob") != std::string::npos);
      assert(text.find("2026-12-27T19:30:00") != std::string::npos);
      const save_game loaded{create_save_game_from_ccr_str(text)};
      assert(loaded.get_white_name() == "Alice");
      assert(loaded.get_black_name() == "Bob");
      assert(loaded.get_start_date_time() == "2026-12-27T19:30:00");
    }
    /// Tests R32.2: A Conquer Chess save game file is a plain-text file and has the `.ccr`
    /// (for 'Conquer Chess Replay') file extension
    {
      assert(get_save_game_file_extension() == ".ccr");
      assert(std::all_of(std::begin(text), std::end(text), [](const char c) { return std::isprint(static_cast<unsigned char>(c)) || c == '\n'; }));
    }
    /// Tests R32.5: The action history is a collection of timed actions done by the players
    /// Tests R32.6: The purpose of the action history is to be able to perfectly replay a game
    {
      assert(create_save_game_from_ccr_str(text).get_action_history() == h);
    }
    /// Tests R32.7: The action history does not store which keys the players used,
    /// as this is unnecessary to replay a game
    {
      assert(text.find("Key") == std::string::npos);
    }
    /// Tests R32.8: The action history is stored in the `action_history` class
    {
      static_assert(std::is_same_v<std::decay_t<decltype(g.get_action_history())>, action_history>);
    }
    /// Tests R32.9: A Conquer Chess save game file does not yet protect against manipulation of its content
    {
      std::string manipulated{text};
      manipulated.replace(manipulated.find("Alice"), 5, "Carol");
      assert(create_save_game_from_ccr_str(manipulated).get_white_name() == "Carol");
    }
  }
  /// Tests R19.4: In the lobby, each player can enter his/her name, which is stored in the save game file
  {
    lobby_options o;
    assert(o.get_name(side::lhs) == "Left player");
    assert(o.get_name(side::rhs) == "Right player");
    o.set_name("Alice", side::lhs);
    assert(o.get_name(side::lhs) == "Alice");
    // Typing a name, character by character
    assert(edit_name("Bo", U'b') == "Bob");
    assert(edit_name("Bob", U'\b') == "Bo"); // Backspace
    assert(edit_name("", U'\b').empty());
    assert(edit_name("Bob", U'\n') == "Bob"); // Not printable
    assert(edit_name(std::string(get_max_name_length(), 'a'), U'b').size() == get_max_name_length());
    // The lobby has an item to enter the name
    const auto items{get_all_lobby_view_items()};
    assert(std::find(std::begin(items), std::end(items), lobby_view_item::name) != std::end(items));
    // The names are stored in the save game file
    const save_game g(o.get_name(o.get_side(chess_color::white)), o.get_name(o.get_side(chess_color::black)), "", action_history());
    assert(to_ccr_str(g).find("White: Alice") != std::string::npos);
  }
  // The in-game statistics at the start of a game (R33)
  {
    const game_controller c;
    const game_statistics statistics(c);
    /// Tests R33.2: The in-game time is shown, in chess moves
    {
      assert(statistics.get(game_statistic_type::time, side::lhs) == 0.0);
    }
    /// Tests R33.3: The value of a player is the total value of his/her pieces,
    /// as a fraction of the value at the start of the game
    {
      assert(statistics.get(game_statistic_type::value, side::lhs) == 1.0);
      assert(statistics.get(game_statistic_type::value, side::rhs) == 1.0);
    }
    /// Tests R33.4: The activity of a player is the fraction of his/her pieces that are doing something
    {
      assert(statistics.get(game_statistic_type::activity, side::lhs) == 0.0);
    }
    /// Tests R33.5: The protectedness of a player is the fraction of his/her pieces
    /// that are protected by another piece of the same player.
    /// At the start, all pieces but the two rooks are protected: 14 of 16
    {
      assert(statistics.get(game_statistic_type::protectedness, side::lhs) == 14.0 / 16.0);
    }
    /// Tests R33.6: the top bar compares the two players: at the start, they are equal
    {
      assert(statistics.calc_relative(game_statistic_type::value) == 0.5);
    }
  }
  /// Tests R30.3: The 'Error' screen, when it appears, has a button to copy the full message to the clipboard
  {
    const std::string message{"Cannot find image file 'title.png'"};
    assert(get_copy_button_text() == "Copy the message to the clipboard (C)");
    // The full message
    const std::string clipboard_text{create_error_clipboard_text(message)};
    assert(clipboard_text.find(message) != std::string::npos);
    assert(clipboard_text.find("https://github.com/richelbilderbeek/conquer_chess/issues") != std::string::npos);
  }
  /// Tests R21.4: The 'Replay' screen shows the names of the two players
  /// Tests R21.5: The 'Replay' screen shows the date and time the match was played
  {
    const save_game g("Alice", "Bob", "2026-12-27T19:30:00", action_history());
    const std::vector<std::string> expected{
      "White: Alice",
      "Black: Bob",
      "Played: 2026-12-27 19:30:00"
    };
    assert(get_replay_info_lines(g) == expected);
  }
  /// Tests R28.4: The goal of the 'Replay overview' screen is to (1) see all replays, (2) select a replay file to be replayed
  /// Tests R28.5: The 'Replay overview' screen shows a list of all replay files present on the local computer
  /// Tests R28.6: When a player has selected a replay, there is an option to view the replay in the 'Replay' screen
  {
    std::vector<std::string> filenames;
    for (int i{0}; i != 12; ++i)
    {
      filenames.push_back("replays/2026122" + std::to_string(i / 10) + "_" + std::to_string(i % 10) + ".ccr");
    }
    replay_overview o(filenames);
    // All replays, the newest first
    assert(o.get_filenames().size() == 12);
    assert(o.get_selected_filename().value() == filenames.back());
    // Select the next replay
    o.select_next();
    assert(o.get_selected_filename().value() == filenames[10]);
    o.select_previous();
    o.select_previous(); // Wraps around to the oldest
    assert(o.get_selected_filename().value() == filenames.front());
    // The lines shown, with the selected one marked
    const auto lines{o.get_lines(5)};
    assert(lines.size() == 5);
    assert(std::count_if(std::begin(lines), std::end(lines), [](const std::string& line) { return line.substr(0, 2) == "> "; }) == 1);
    // Without replays
    const replay_overview empty({});
    assert(!empty.get_selected_filename().has_value());
    assert(empty.get_lines(5).size() == 1);
  }
  /// Tests R21.6: The 'Replay' screen fits in a window of 1600 x 900 pixels:
  /// the board, the statistics and the in-game statistics are not covered by the Controls Bar
  {
    constexpr int h{900};
    constexpr int controls_bar_height{64};
    const replay_view_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(1600, h)));
    assert(layout.get_board().get_board().get_br().get_y() <= h - controls_bar_height);
    assert(layout.get_statistics().get_br().get_y() <= h - controls_bar_height);
    assert(layout.get_statistics_widget().get_background().get_br().get_y() <= h - controls_bar_height);
    assert(get_width(layout.get_board().get_board()) == get_height(layout.get_board().get_board()));
  }
  // The Board (R34)
  {
    const square_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(100, 100)));
    /// Tests R43.1: The piece and its added features combined fit in a square
    {
      assert(is_in(layout.get_piece(), layout.get_square()));
      assert(is_in(layout.get_health_bar_outline(), layout.get_square()));
      assert(is_in(layout.get_is_protected(), layout.get_square()));
    }
    /// Tests R43.2: A piece always shows its health above it, indicated by a horizontal bar.
    /// Rooxx pieces additionally always show its shield charge, as a horizontal bar below the health bar
    {
      assert(layout.get_health_bar_outline().get_br().get_y() <= layout.get_piece().get_tl().get_y());
      assert(get_width(layout.get_health_bar_outline()) > get_height(layout.get_health_bar_outline()));
      // Rooxx pieces additionally always show its shield charge, as a horizontal bar below the health bar
      const auto health_bar{layout.get_health_bar_value(1.0, race::rooxx)};
      const auto shield_bar{layout.get_shield_bar_value(1.0)};
      assert(shield_bar.get_tl().get_y() >= health_bar.get_br().get_y());
      assert(get_width(shield_bar) > get_height(shield_bar));
      assert(is_in(shield_bar, layout.get_health_bar_outline()));
    }
    /// Tests R43.3: A piece shows its active status effects as a small icon at its bottom-right corner
    {
      assert(get_width(layout.get_is_protected()) < get_width(layout.get_piece()) / 2);
      assert(get_center(layout.get_is_protected()).get_x() > get_center(layout.get_piece()).get_x());
      assert(get_center(layout.get_is_protected()).get_y() > get_center(layout.get_piece()).get_y());
    }
  }
  /// Tests R43.4: One active status effect is if a piece is protected,
  /// i.e. if there is another friendly piece looking at it
  {
    const auto pieces{get_standard_starting_pieces()};
    assert(is_square_protected(pieces, square("b2"), chess_color::white)); // Protected by the bishop on c1
    assert(!is_square_protected(pieces, square("a1"), chess_color::white)); // The rook is not protected
  }
  test_balance();
  /// Tests R43.11: An important internal state that must be displayed is
  /// if the piece is regenerating its health (for Spawn, and for Kingdom when protected)
  {
    std::vector<piece> pieces{
      piece(chess_color::white, piece_type::pawn, square("b2"), race::spawn),
      piece(chess_color::white, piece_type::pawn, square("d2"), race::kingdom),
      piece(chess_color::white, piece_type::bishop, square("c1"), race::kingdom),
      piece(chess_color::white, piece_type::pawn, square("h4"), race::kingdom),
      piece(chess_color::white, piece_type::pawn, square("a4"), race::classic)
    };
    // With full health, no piece regenerates its health
    for (const auto& p: pieces) { assert(!is_regenerating_health(p, pieces)); }
    for (auto& p: pieces) { p.receive_damage(0.1); }
    assert(is_regenerating_health(pieces[0], pieces)); // Spawn
    assert(is_regenerating_health(pieces[1], pieces)); // Kingdom, protected by the bishop
    assert(!is_regenerating_health(pieces[3], pieces)); // Kingdom, not protected
    assert(!is_regenerating_health(pieces[4], pieces)); // Classic
    // The layout has a place for this symbol, in the square, left of the symbol for protectedness
    const square_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(100, 100)));
    assert(is_in(layout.get_is_regenerating_health(), layout.get_square()));
    assert(layout.get_is_regenerating_health().get_br().get_x() <= layout.get_is_protected().get_tl().get_x());
  }
  /// Tests R43.12: An important internal state that must be displayed is
  /// if the piece is regenerating its shield (for Rooxx)
  {
    piece p(chess_color::white, piece_type::pawn, square("b2"), race::rooxx);
    assert(!is_regenerating_shield(p)); // Full shield
    p.receive_damage(0.1);
    assert(is_regenerating_shield(p));
    const square_layout layout(screen_rect(screen_coordinate(0, 0), screen_coordinate(100, 100)));
    assert(is_in(layout.get_is_regenerating_shield(), layout.get_square()));
    assert(layout.get_is_regenerating_shield().get_br().get_x() <= layout.get_is_regenerating_health().get_tl().get_x());
  }
  test_race_indicators();
  /// Tests R35.4: If a player uses the name 'AI', this means that in the game that player is controlled by an AI opponent
  {
    lobby_options o;
    assert(!is_ai(o, side::lhs));
    o.set_name("AI", side::lhs);
    assert(is_ai(o, side::lhs));
    assert(!is_ai(o, side::rhs));
  }
  /// Tests R35.2: The current AI opponent has some simple rules,
  /// and plays a random move when none of these apply, which is good enough for now
  {
    game_controller c;
    std::default_random_engine rng(42);
    assert(do_ai_action(c, chess_color::white, rng));
    const auto& pieces{c.get_game().get_pieces()};
    assert(std::any_of(std::begin(pieces), std::end(pieces), [](const piece& p) { return p.get_color() == chess_color::white && !p.get_actions().empty(); }));
    assert(std::none_of(std::begin(pieces), std::end(pieces), [](const piece& p) { return p.get_color() == chess_color::black && !p.get_actions().empty(); }));
  }
  /// Tests R35.1: The game allows to play against 1 AI opponent, or to let 2 AI opponents play against each other
  {
    lobby_options o;
    o.set_name("AI", side::lhs);
    o.set_name("AI", side::rhs);
    game_controller c(game(), o);
    std::default_random_engine rng(42);
    for (int i{0}; i != 20; ++i)
    {
      tick_ai(c, rng);
      c.tick(delta_t(0.25));
    }
    const auto& pieces{c.get_game().get_pieces()};
    for (const auto color: get_all_chess_colors())
    {
      assert(std::any_of(std::begin(pieces), std::end(pieces), [color](const piece& p) { return p.get_color() == color && has_actions(p.get_action_history()); }));
    }
  }
  // R35.1: against 1 AI opponent, only the pieces of the AI move
  {
    lobby_options o;
    o.set_name("AI", side::rhs);
    game_controller c(game(), o);
    std::default_random_engine rng(42);
    for (int i{0}; i != 20; ++i)
    {
      tick_ai(c, rng);
      c.tick(delta_t(0.25));
    }
    const chess_color human_color{o.get_color(side::lhs)};
    const chess_color ai_color{o.get_color(side::rhs)};
    const auto& pieces{c.get_game().get_pieces()};
    assert(std::none_of(std::begin(pieces), std::end(pieces), [human_color](const piece& p) { return p.get_color() == human_color && p.has_moved(); }));
    assert(std::any_of(std::begin(pieces), std::end(pieces), [ai_color](const piece& p) { return p.get_color() == ai_color && p.has_moved(); }));
  }
  /// Tests R30.4: The 'Error' screen has a button to report the error. It opens a 'new issue' page
  /// of the GitHub repository, with the title and the description already filled in
  /// with the error message and the version of the game
  {
    assert(url_encode("a b&c") == "a%20b%26c");
    assert(get_report_button_text() == "Report the error on GitHub (R)");
    const std::string url{create_error_report_url("Cannot find 'x.png'")};
    assert(url.find("https://github.com/richelbilderbeek/conquer_chess/issues/new?title=") == 0);
    assert(url.find(url_encode("Cannot find 'x.png'")) != std::string::npos);
    assert(url.find(url_encode(get_game_version())) != std::string::npos);
    // Safe to give to the shell: no quotes, spaces or other special characters
    assert(url.find_first_of(" \"'`$;|<>") == std::string::npos);
    // The version is the same as in CMakeLists.txt
    std::ifstream f("CMakeLists.txt");
    const std::string cmake_lists{std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>()};
    assert(cmake_lists.find(std::string("VERSION ") + get_game_version()) != std::string::npos);
  }
  /// Tests R12.8: If at the main menu screen, the F1 key is pressed, the game starts a game with
  /// (1) a left player with the name Richèl, color white and race Kingdom,
  /// (2) a right player with the name AI, color black and race Spawn
  {
    const lobby_options o{create_playtest_lobby_options()};
    assert(o.get_name(side::lhs) == "Richèl");
    assert(o.get_color(side::lhs) == chess_color::white);
    assert(o.get_race(side::lhs) == race::kingdom);
    assert(o.get_name(side::rhs) == "AI");
    assert(o.get_color(side::rhs) == chess_color::black);
    assert(o.get_race(side::rhs) == race::spawn);
    assert(is_ai(o, side::rhs));
  }
  /// Tests R12.9: The icon to pick the UI theme is clearly visible.
  /// To do so, in a similar fashion as a selected button, it has a thick outline around it
  {
    const screen_rect screen(screen_coordinate(0, 0), screen_coordinate(1600, 900));
    const menu_view_layout layout(screen);
    const auto& icon{layout.get_theme_icon()};
    const auto& outline{layout.get_theme_icon_outline()};
    // The outline is around the icon, so it does not cover the icon
    assert(outline.get_tl().get_x() < icon.get_tl().get_x());
    assert(outline.get_tl().get_y() < icon.get_tl().get_y());
    assert(outline.get_br().get_x() > icon.get_br().get_x());
    assert(outline.get_br().get_y() > icon.get_br().get_y());
    assert(is_in(outline, screen));
  }
  /// Tests R19.21: The line edit where the player names are set uses a simple font to optimize readability
  {
    assert(get_line_edit_font_name() == "arial");
  }
  /// Tests R19.22: The line edit where the player names are set looks similar to a standard line edit,
  /// to make it recognizable
  {
    // A thin, light border
    assert(get_line_edit_border_thickness() > 0);
    assert(get_line_edit_border_thickness() <= 2);
    assert(get_line_edit_border_color().r > 128);
    // A text cursor at the end while editing, and none otherwise
    assert(get_line_edit_text("AI", true) == "AI|");
    assert(get_line_edit_text("AI", false) == "AI");
  }
  /// Tests R19.23: The line edit where the player names are set has a plain black background
  {
    assert(get_line_edit_background_color() == sf::Color::Black);
    assert(get_line_edit_text_color() == sf::Color::White);
  }
  /// Tests R19.26: The lobby title is displayed with cool artwork as its background, and
  /// Tests R19.27: The race logos in the third row fill the full rectangle:
  /// the part of the image that fills a rectangle, keeping the image's proportions
  {
    // A square image in a wide rectangle: its middle rows
    const sf::IntRect r{get_cover_rect(sf::Vector2u(400, 400), 200, 100)};
    assert(r.size.x == 400);
    assert(r.size.y == 200);
    assert(r.position.x == 0);
    assert(r.position.y == 100);
    // A wide image in a square rectangle: its middle columns
    const sf::IntRect s{get_cover_rect(sf::Vector2u(400, 200), 100, 100)};
    assert(s.size.x == 200);
    assert(s.size.y == 200);
    assert(s.position.x == 100);
    assert(s.position.y == 0);
  }
  /// Tests R19.25: When the name of a player is set to 'AI', the bottom button of that player is set to 'Ready'
  {
    lobby_options o;
    o.set_name("AI", side::rhs);
    o.set_name("Richel", side::lhs);
    assert(is_ready_after_change(o, side::rhs));
    assert(!is_ready_after_change(o, side::lhs));
  }
  test_replay_with_captures();
  test_chess960();
  test_chess960_castling();
  test_races();
  test_themes();
  test_steam_achievements();
  test_replay_after_match();
  test_game_controllers();
  test_ai_rules();
  test_quick_lobby();
  test_transparent_pieces();
  test_crash_reports();
  test_maps();
  test_race_logo_in_lobby();
  test_overlapping_controls();
  test_checkmate_with_three_checks();
  /// Tests R38.3: The color of the Selector of the left-side player is red,
  /// the color of the Selector of the right-side player is blue
  {
    assert(get_selector_color(side::lhs) == sf::Color::Red);
    assert(get_selector_color(side::rhs) == sf::Color::Blue);
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
