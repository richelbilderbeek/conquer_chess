#include "test_requirements.h"

#include "action_number.h"
#include "chess_color.h"
#include "game_speed.h"
#include "in_game_time.h"
#include "key_bindings.h"
#include "message.h"
#include "message_type.h"
#include "mouse_bindings.h"
#include "piece.h"
#include "piece_type.h"
#include "pieces.h"
#include "race.h"
#include "square.h"

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <algorithm>
#include <cassert>
#include <iterator>
#include <string>
#include <vector>

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_requirements()
{
#ifndef NDEBUG
  /// Tests R9.4: There are four races: Classic, Kingdom, Rooxx and Spawn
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
    assert(board_size == 8);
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
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
