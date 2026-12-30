#include "game_view.h"

#include "achievement.h"
#include "steam.h"

#include "map_filenames.h"
#include "chess_clock.h"
#include "game_speed.h"
#include "action_number.h"
#include "chess_color.h"
#include "delta_t.h"
#include "game_controller.h"
#include "when_to_make_a_move_law.h"
#include "game_coordinate.h"
#include "game_log.h"
#include "message.h"
#include "message_type.h"
#include "save_game.h"
#include "ai.h"
#include "physical_controller_type.h"
#include "piece.h"
#include "piece_type.h"
#include "program_state.h"
#include "side.h"
#include "square.h"
#include "user_inputs.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <vector>

#ifndef LOGIC_ONLY

#include "board_layout.h"
#include "draw.h"
#include "draw_board.h"
#include "game.h"
#include "game_options.h"
#include "game_rect.h"
#include "game_resources.h"
#include "game_statistics_widget.h"
#include "game_view_layout.h"
#include "lobby_options.h"
#include "physical_controller.h"
#include "physical_controllers.h"
#include "render_window.h"
#include "replay.h"
#include "screen_coordinate.h"
#include "screen_rect.h"
#include "sfml_helper.h"

#include <SFML/Graphics/Text.hpp>
#include <algorithm>

#include <cassert>
#include <cmath>
#include <iterator>
#include <string>
#include <sstream>

game_view::game_view(
) : 
    m_log{get_default_message_display_time_secs()},
    m_statistics_output_file("tmp.txt")
{
  m_controls_bar.set_draw_up_down(false);
  m_controls_bar.set_draw_select(false);
  m_controls_bar.set_draw_player_controls(false);
}


void game_view::tick_impl(delta_t dt)
{
  assert(is_active());

  // R20.4: while paused, time does not pass
  if (m_is_paused)
  {
    return;
  }

  //const game& g{m_game_controller.get_game()};

  const int n_logs_per_time_unit{8};
  if (static_cast<int>(get_in_game_time(m_game_controller).get() * n_logs_per_time_unit)
    < static_cast<int>((get_in_game_time(m_game_controller) + dt).get() * n_logs_per_time_unit))
  {
    m_statistics_output_file.add_to_file(m_game_controller);
    m_statistics_in_time.add(m_game_controller);
  }

  // Disard old messages
  m_log.tick();

  // R20.5: a draw ends the game
  if (!get_winner(m_game_controller).has_value() && !is_draw(m_game_controller))
  {

    // R35.1: the AI opponents, if any, do their moves
    tick_ai(m_game_controller, m_rng);

    // Do a tick, so that one delta_t equals one second under normal game speed
    m_game_controller.tick(dt);

    // Read the pieces' messages and play their sounds
    process_piece_messages();
  }
  else if (!m_cli_options.get_is_vbf_mode())
  {
    // R27.1: when the game is completed, go to the 'End of game' screen,
    // after showing the result for a moment (R20.5)
    constexpr float seconds_to_show_result{3.0F};
    if (!m_game_over_clock.has_value())
    {
      m_game_over_clock = sf::Clock();
      // R44.5 to R44.8: a human player that wins earns achievements
      for (const auto a: collect_earned_achievements(m_game_controller, m_game_options.get_starting_position()))
      {
        unlock_achievement(a);
      }
    }
    if (m_game_over_clock.value().getElapsedTime().asSeconds() > seconds_to_show_result)
    {
      m_game_over_clock.reset();
      set_next_state(program_state::end_of_game);
    }
  }

  // Show the new state
  draw_impl();
}

const physical_controller& get_physical_controller(const game_view& view, const side player_side)
{
  return view.get_physical_controllers().get_controller(player_side);
}

physical_controller_type get_physical_controller_type(const game_view& view, const side player_side)
{
  return get_physical_controller(view, player_side).get_type();
}

double game_view::get_elapsed_time_secs() const noexcept
{
  return m_clock.getElapsedTime().asSeconds();
}


std::string get_last_log_messages(
  const game_view& view,
  const side player
) noexcept
{
  return get_last_log_messages(
    view.get_log(),
    view.get_game_controller().get_lobby_options().get_color(player)
  );
}

const game_view_layout& get_layout(const game_view& v) noexcept
{
  return v.get_layout();
}

const std::vector<piece>& get_pieces(const game_view& v) noexcept
{
  return get_pieces(v.get_game_controller().get_game());
}

replay game_view::get_replay() const
{
  // R21.9: the replay starts at the start of the match
  return create_replay_of_game(m_game_controller);
}

void game_view::play_pieces_sound_effects()
{
  for (const auto& sound_effect: collect_messages(m_game_controller.get_game()))
  {
    game_resources::get().get_sound_effects().play(sound_effect);
  }
}

const game_coordinate& get_cursor_pos(const game_view& view, const side player) noexcept
{
  return get_cursor_pos(view.get_game_controller(), player);
}

std::vector<std::string> get_controls_texts(
  const game_controller& c,
  const side player_side
)
{
  const auto actions{get_piece_actions(c, player_side)};
  std::vector<std::string> texts;
  texts.reserve(actions.size());
  std::transform(
    std::begin(actions),
    std::end(actions),
    std::back_inserter(texts),
    [](const auto& a) { return to_human_str(a); }
  );
  assert(actions.size() == texts.size());
  return texts;
}


const in_game_time& get_time(const game_view& v) noexcept
{
  return get_time(v.get_game());
}

bool game_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
      set_next_state(program_state::lobby);
      return false;
  }
  if (event.is<sf::Event::KeyPressed>())
  {
    const sf::Keyboard::Key key_pressed = event.getIf<sf::Event::KeyPressed>()->code;
    if (key_pressed == sf::Keyboard::Key::Escape)
    {
      // R27.3: an aborted game goes to the 'End of game' screen too
      m_is_aborted = true;
      set_next_state(program_state::end_of_game);
      return false;
    }
    // F5.1.2: a player resigns, F5.2.3: a player offers a draw
    const chess_color lhs_color{m_lobby_options.get_color(side::lhs)};
    const chess_color rhs_color{m_lobby_options.get_color(side::rhs)};
    switch (key_pressed)
    {
      case sf::Keyboard::Key::F9: m_game_controller.resign(lhs_color); return false;
      case sf::Keyboard::Key::F10: m_game_controller.resign(rhs_color); return false;
      case sf::Keyboard::Key::F11: offer_draw(lhs_color); return false;
      case sf::Keyboard::Key::F12: offer_draw(rhs_color); return false;
      default: break;
    }
    if (key_pressed == sf::Keyboard::Key::F7)
    {
      // Use a lower resolution
      constexpr int low_resolution_width{1600};
      constexpr int low_resolution_height{900};
      m_layout = game_view_layout(
        screen_rect(
          screen_coordinate(0,0),
          screen_coordinate(low_resolution_width, low_resolution_height)
        )
      );
    }
    if (key_pressed == sf::Keyboard::Key::F8)
    {
      reset();
    }
    if (key_pressed == sf::Keyboard::Key::Pause)
    {
      // R20.4: pause or resume the game
      m_is_paused = !m_is_paused;
      return false;
    }
  }

  // R20.4: while paused, the players cannot give actions
  if (m_is_paused)
  {
    return false;
  }

  // Become unresponsive when there is a winner or a draw (R20.5)
  if (!get_winner(m_game_controller).has_value() && !is_draw(m_game_controller))
  {
    ::process_event(m_game_controller, m_pc, event, m_layout);
    m_game_controller.apply_user_inputs_to_game();
  }
  return false;
}

void game_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_rect w(
    screen_coordinate(0, 0),
    screen_coordinate(
      static_cast<int>(event.getIf<sf::Event::Resized>()->size.x),
      static_cast<int>(event.getIf<sf::Event::Resized>()->size.y)
    )
  );
  m_layout = game_view_layout(w);
  m_controls_bar.set_screen_rect(w);
}

void process_event(
  game_controller& c,
  const physical_controllers& pc,
  const sf::Event& event,
  const game_view_layout& layout
)
{
  for (const auto s: get_all_sides())
  {
    const physical_controller& p{pc.get_controller(s)};
    const user_inputs& inputs{p.process_input(event, s, layout)};
    for (const auto& a: inputs.get_user_inputs())
    {
      add_user_input(c, a);
    }
  }
}

void game_view::offer_draw(const chess_color color)
{
  m_game_controller.offer_draw(color);
  // FC.12: the offer of a draw is shown in the log, marked as (=)
  m_log.add_message(message(message_type::offer_draw, color, piece_type::king));
}

void game_view::process_piece_messages()
{
  for (const auto& piece_message: collect_messages(m_game_controller.get_game()))
  {
    m_log.add_message(piece_message);
  }

  // Play the new sounds to be played
  play_pieces_sound_effects();

  clear_piece_messages(m_game_controller.get_game());
}

void game_view::draw_impl()
{
  // Show the layout of the screen: board and sidebars
  draw_background(*this);

  // Show the board: squares, unit paths, pieces, health bars
  draw_board(*this, m_game_options.get_show_occupied());

  // In-game statistics widget
  draw_game_statistics_widget(*this);

  // Show the sidebars: controls (with log), units, debug
  for (const side s: get_all_sides())
  {
    // Unit portrait, name, health, etc
    draw_unit_info(*this, s);

    // Navigational controls and action keys
    draw_controls(*this, s);

    // Show the messages
    draw_log(*this, s);

    if (m_game_options.get_show_debug_info())
    {
      show_debug(*this, s);
    }
  }

  // Draw winner
  if (const auto winner{get_winner(m_game_controller)}; winner.has_value())
  {
    constexpr int winner_font_size{200};
    draw_text(
      "Winner: " + to_human_str(winner.value()) + "\n" + to_result_str(m_game_controller), // F10.1
      m_layout.get_background(),
      winner_font_size
    );

    if (m_cli_options.get_is_vbf_mode())
    {
      reset();
      assert(!get_winner(m_game_controller).has_value());
    }
  }
  // R20.3: the chess clock at the top-center
  const auto& maybe_clock{m_game_controller.get_chess_clock()};
  if (maybe_clock.has_value())
  {
    const auto& clock{maybe_clock.value()};
    const auto& r{m_layout.get_clock()};
    draw_texture(get_strip_texture(chess_color::white), r);
    constexpr int clock_font_size{20};
    draw_text(
      "White " + to_clock_str(clock.get_time_left(chess_color::white))
        + "   Black " + to_clock_str(clock.get_time_left(chess_color::black)),
      r,
      clock_font_size
    );
  }
  // R20.5: show that the game is a draw
  if (!get_winner(m_game_controller).has_value() && is_draw(m_game_controller))
  {
    constexpr int draw_font_size{200};
    draw_text("Draw\n" + to_result_str(m_game_controller), m_layout.get_background(), draw_font_size); // F10.1
  }
  // R20.4: show that the game is paused
  if (m_is_paused)
  {
    constexpr int paused_font_size{200};
    draw_text("Paused", m_layout.get_background(), paused_font_size);
  }
  // General controls bar
  m_controls_bar.draw();
}

void draw_board(
  game_view& view,
  const bool show_occupied
)
{
  draw_squares(view);
  if (show_occupied)
  {
    show_occupied_squares(view);
  }
  draw_possible_moves(view);
  draw_unit_paths(view);
  draw_pieces(view);

  // Cursor goes over the pieces, under the health bar
  draw_cursor(view, side::lhs);
  draw_cursor(view, side::rhs);

  draw_unit_health_bars(view);


}

void draw_controls(
  game_view& view,
  const side player_side
)
{
  // Stub for keyboard only
  const auto& c{ view.get_physical_controllers().get_controller(player_side)};

  const auto& layout{view.get_layout().get_controls(player_side)};

  // Blur the entire background here
  draw_rectangle(
    layout.get_background(),
    semi_transparent_grey
  );


  draw_navigation_controls(
    view.get_physical_controllers(),
    layout.get_navigation_controls(),
    player_side
  );

  const std::vector<std::string> texts{
      get_controls_texts(view.get_game_controller(), player_side)
  };

  for (const auto n: get_all_action_numbers())
  {
    const screen_rect symbol_rect{layout.get_action_key_symbol(n)};
    if (c.get_type() == physical_controller_type::keyboard)
    {
      draw_input_prompt_symbol(
        view.get_physical_controllers().get_controller(player_side).get_key_bindings().get_key_for_action(n),
        symbol_rect
      );
    }
    else
    {
      if (n.get_number() < 3)
      {
        draw_input_prompt_symbol(
          view.get_physical_controllers().get_controller(player_side).get_mouse_bindings().get_button_for_action(n),
          symbol_rect
        );
      }
    }
    // With the white_first law, Black can do nothing for one chess move (F1.2)
    if (view.get_game_controller().get_when_to_make_a_move_law() == when_to_make_a_move_law::white_first
      && view.get_game_controller().get_lobby_options().get_color(player_side) == chess_color::black
      && view.get_game().get_in_game_time() < in_game_time(1.0)
    )
    {
      continue;
    }

    const int i{n.get_number() - 1};
    assert(i >= 0);
    if (i < static_cast<int>(texts.size()))
    {
      constexpr int action_font_size{26};
      draw_text(
        texts[i],
        layout.get_action_key_text(n),
        action_font_size
      );
    }
  }
}

void draw_game_statistics_widget(game_view& view)
{
  draw_game_statistics_widget(
    view.get_layout().get_game_info(),
    view.get_game_controller()
  );
}

void draw_navigation_controls(game_view& view)
{
  for (const auto s: get_all_sides())
  {
    draw_navigation_controls(
      view.get_physical_controllers(),
      view.get_layout().get_navigation_controls(s),
      s
    );
  }

}

void show_debug(game_view& view, const side player_side)
{
  const auto& g{view.get_game()};
  const auto& c{view.get_game_controller()};
  const auto& layout{view.get_layout()};
  const sf::Text text(game_resources::get().get_fonts().get_arial_font());
  const piece& closest_piece{
    get_closest_piece_to(g, get_cursor_pos(c, player_side))
  };

  const std::vector<sf::String> texts =
  {
    "Game position: " + to_notation(get_cursor_pos(c, player_side)),
    "Screen position: " + to_str(convert_to_screen_coordinate(get_cursor_pos(c, player_side), layout)),
    "Cursor position: " + to_str(get_cursor_pos(c, player_side)),
    "Closest piece: " + to_str(closest_piece.get_type()) + ": " + to_str(to_coordinat(closest_piece.get_current_square()))
  };
  constexpr int debug_font_size{20};
  draw_texts(
    texts,
    layout.get_debug(player_side),
    debug_font_size,
    sf::Color::White
  );
}

void game_view::show_mouse_cursor()
{
  const auto& layout = m_layout;

  constexpr float cursor_radius{16.0F};
  sf::CircleShape cursor;
  cursor.setRadius(cursor_radius);
  cursor.setFillColor(sf::Color::Transparent);
  cursor.setOutlineColor(sf::Color::Black);
  cursor.setOutlineThickness(2);
  cursor.setScale(sf::Vector2f(1.0, 1.0));
  cursor.setOrigin(sf::Vector2f(cursor_radius, cursor_radius));
  const screen_coordinate cursor_pos{
    convert_to_screen_coordinate(
      get_cursor_pos(m_game_controller, side::rhs),
      layout
    )
  };
  cursor.setPosition(to_sfml_vector(cursor_pos));
  get_render_window().draw(cursor);
}

void draw_log(game_view& view, const side player)
{
  const auto& layout = view.get_layout();
  sf::Text text(game_resources::get().get_fonts().get_arial_font());
  std::stringstream s;
  s << get_last_log_messages(view, player);
  text.setString(s.str().c_str());
  constexpr unsigned int log_font_size{20};
  text.setCharacterSize(log_font_size);
  text.setPosition(to_sfml_vector(layout.get_log(player).get_tl()));
  get_render_window().draw(text);
}

void draw_background(game_view& view)
{
  const auto& layout{view.get_layout()};
  draw_texture(
    get_map_texture(view.get_game_controller().get_lobby_options().get_race(chess_color::white), view.get_map_index()),
    screen_rect(layout.get_background())
  );
}


void show_occupied_squares(game_view& view)
{
  assert(view.get_game_options().get_show_occupied());
  const auto& pieces{get_pieces(view)};
  for (const auto& piece: pieces)
  {
    const auto& square{get_occupied_square(piece)};
    const screen_rect square_rect{
      convert_to_screen_rect(
        game_rect{to_game_rect(square)},
        get_layout(view)
      )
    };
    sf::RectangleShape s;
    set_rect(s, square_rect);
    s.setTexture(
      &game_resources::get().get_textures().get_occupied_square(
        to_color(square),
        piece.get_color()
      )
    );
    get_render_window().draw(s);
  }
}

void draw_pieces(game_view& view)
{
  const bool indicate_protectedness{true};
  draw_pieces(
    view.get_game_controller(),
    view.get_layout().get_board(),
    indicate_protectedness
  );

}

void draw_possible_moves(game_view& view)
{
  const auto& g{view.get_game()};
  const auto& c{view.get_game_controller()};
  const auto& layout{view.get_layout()};
  const auto actions{collect_all_piece_actions(g)};
  for (const auto& action: actions)
  {
    if (!is_selected(get_piece_at(g, action.get_from()), c))
    {
      continue;
    }
    sf::RectangleShape rectangle;
    set_rect(
      rectangle,
      convert_to_screen_rect(action.get_to(), layout)
    );
    rectangle.setOutlineColor(
      to_sfml_color(
        action.get_color(),
        action.get_action_type()
      )
    );
    // The outline is a tenth of a square, the rectangle is half a square,
    // and is rotated, so that it looks like a diamond
    constexpr double outline_fraction{0.1};
    constexpr float half{0.5F};
    constexpr float rotation_degrees{30.0F};
    rectangle.setOutlineThickness(static_cast<float>(get_square_width(layout) * outline_fraction));
    rectangle.setFillColor(sf::Color::Transparent);
    rectangle.setScale(sf::Vector2f(half, half));
    rectangle.setRotation(sf::degrees(action.get_color() == chess_color::white ? rotation_degrees : -rotation_degrees));
    get_render_window().draw(rectangle);
  }
}


void draw_squares(game_view& view)
{
  draw_squares(view.get_layout().get_board().get_board());
}

void draw_cursor(
  game_view& view,
  const side player
)
{
  const auto& c{view.get_game_controller()};
  const auto& layout{view.get_layout()};
  const int x{
    static_cast<int>(std::trunc(get_cursor_pos(c, player).get_x()))
  };
  if (x < 0 || x >= board_size)
  {
    return;
  }
  const int y{
    static_cast<int>(std::trunc(get_cursor_pos(c, player).get_y()))
  };
  if (y < 0 || y >= board_size)
  {
    return;
  }

  assert(x >= 0 && x < 8 && y >= 0 && y < 8);
  sf::RectangleShape s;
  const double square_width{get_square_width(layout)};
  const double square_height{get_square_height(layout)};
  s.setSize(sf::Vector2f(static_cast<float>(square_width + 1), static_cast<float>(square_height + 1)));
  s.setOrigin(sf::Vector2f(static_cast<float>(square_width / 2), static_cast<float>(square_height / 2)));
  const screen_coordinate square_pos{
    convert_to_screen_coordinate(
      game_coordinate(x + 0.5, y + 0.5),
      layout
    )
  };
  s.setPosition(to_sfml_vector(square_pos));
  const auto old_fill_color = s.getFillColor();
  const auto old_outline_color = s.getOutlineColor();
  const auto old_thickness = s.getOutlineThickness();
  const auto player_color{view.get_game_controller().get_lobby_options().get_color(player)};
  s.setOutlineColor(get_selector_color(player)); // R38.3
  s.setFillColor(sf::Color::Transparent);
  const bool valid{would_be_valid(view, player_color)};
  if (valid)
  {
    // A thick outline: at least 4 pixels, else a tenth of a square
    constexpr double thick_fraction{0.1};
    constexpr double min_thick_outline{4.0};
    s.setOutlineThickness(static_cast<float>(std::max(min_thick_outline, square_height * thick_fraction)));
  }
  else
  {
    // A thin outline: at least 2 pixels, else a twentieth of a square
    constexpr double thin_fraction{0.05};
    constexpr double min_thin_outline{2.0};
    s.setOutlineThickness(static_cast<float>(std::max(min_thin_outline, square_height * thin_fraction)));
  }
  get_render_window().draw(s);
  s.setFillColor(old_fill_color);
  s.setOutlineColor(old_outline_color);
  s.setOutlineThickness(old_thickness);
}

void draw_unit_health_bars(game_view& view)
{
  draw_unit_health_bars(
    view.get_game(),
    view.get_layout().get_board()
  );
}


void draw_unit_paths(game_view& view)
{
  draw_unit_paths(
    view.get_game().get_pieces(),
    view.get_layout().get_board()
  );
}

void draw_unit_info(game_view& view, const side player_side)
{
  const auto& layout{view.get_layout()};
  const auto& r{layout.get_unit_info(player_side)};
  const auto& c{view.get_game_controller()};
  const auto player_color{view.get_game_controller().get_lobby_options().get_color(player_side)};

  const auto selected_pieces{get_selected_pieces(c, player_color)};
  if (selected_pieces.empty())
  {
    return;
  }
  assert(selected_pieces.size() == 1);
  const auto& piece{selected_pieces[0]};

  // sprite of the piece
  draw_texture(get_piece_portrait_texture(
      piece.get_race(),
      piece.get_color(),
      piece.get_type()
    ),
    r
  );
  // text
  std::stringstream s;
  s << piece.get_type() << ": "
    << piece.get_health() << "/"
    << piece.get_max_health() << ", "
    << piece.get_current_square() << ", "
    << describe_actions(piece)
  ;
  const auto text_rect{
    screen_rect(
      screen_coordinate(r.get_tl().get_x(), r.get_br().get_y() - 32),
      screen_coordinate(r.get_br())
    )
  };
  draw_rectangle(text_rect, semi_transparent_grey);
  constexpr int text_font_size{20};
  draw_text(s.str(), text_rect, text_font_size);
}

void game_view::reset()
{
  m_clock.restart();
  m_is_paused = false;
  game_resources::get().get_songs().get_wonderful_time().setVolume(
    static_cast<float>(get_music_volume_as_percentage(m_game_options))
  );
  game_resources::get().get_sound_effects().set_master_volume(
    get_sound_effects_volume(m_game_options)
  );
  m_game_controller = game_controller(
    create_game_with_starting_position(
      m_game_options.get_starting_position(),
      m_lobby_options.get_race(side::lhs),
      m_lobby_options.get_race(side::rhs)
    ),
    m_lobby_options
  );
  // R16.3: does selecting a piece mean touching a piece?
  m_game_controller.set_touch_move(m_game_options.get_touch_move());
  // R16.1: the law when to make a move
  m_game_controller.set_when_to_make_a_move_law(m_game_options.get_when_to_make_a_move_law());
  // R15: the chess clock, where a chess move takes 1 / speed multiplier seconds
  m_game_controller.set_chess_clock(
    m_game_options.get_chess_clock_options(),
    1.0 / get_speed_multiplier(m_game_options.get_game_speed())
  );
}

void game_view::set_lobby_options(const lobby_options& lo) noexcept
{
  m_lobby_options = lo;
}

void game_view::start_impl()
{
  reset();
  m_is_aborted = false;
  m_start_date_time = get_current_date_time_str(); // R32.4
  // R36.6: one of the maps of the race of the white player, at random
  m_map_index = pick_map_index(m_game_controller.get_lobby_options().get_race(chess_color::white), m_rng);
  assert(!is_active());
  set_is_active(true);

}

void game_view::stop_impl()
{
  assert(is_active());
  m_clock.restart();
  game_resources::get().get_songs().get_wonderful_time().stop();
  clear_next_state();
  set_is_active(false);
}

// Tests use literal values, assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_game_view() //!OCLINT tests may be many
{
  #ifndef NDEBUG // no tests in release
  #endif //NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

bool would_be_valid(
  const game_view& view,
  chess_color player_color
)
{
  const auto& c{view.get_game_controller()};
  return can_player_select_piece_at_cursor_pos(c, player_color);
}

#endif // LOGIC_ONLY
