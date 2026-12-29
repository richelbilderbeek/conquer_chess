#include "replay_view.h"

#include "draw.h"
#include "sfml_helper.h"
#include "SFGraphing/PlotDataSet.h"
#include "board_layout.h"
#include "chess_color.h"
#include "controls_bar.h"
#include "delta_t.h"
#include "game_statistic_type.h"
#include "message_type.h"
#include "piece_type.h"
#include "program_state.h"
#include "replay.h"
#include "screen_coordinate.h"
#include "screen_rect.h"
#include "side.h"
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <vector>

#ifndef LOGIC_ONLY

#include "game_statistics_widget.h"
#include "render_window.h"
#include "game_resources.h"
#include "draw_board.h"
#include "game.h"
#include <cassert>
#include <cmath>
#include <fstream>

// From https://github.com/jerr-it/SFGraphing
#include "SFGraphing/SFPlot.h"

replay_view::replay_view()
{
  m_controls_bar.set_draw_player_controls(false);
}

bool replay_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    set_next_state(program_state::replay_overview); // R28.2
    return false;
  }
  if (event.is<sf::Event::KeyPressed>())
  {
    const sf::Keyboard::Key key_pressed = event.getIf<sf::Event::KeyPressed>()->code;
    if (key_pressed == sf::Keyboard::Key::Escape)
    {
      set_next_state(program_state::replay_overview); // R28.2
      return false;
    }
    if (key_pressed == sf::Keyboard::Key::F2)
    {
      std::ofstream file("replay.pgn");
      file << to_pgn(m_replay.get_game()) << '\n';
      play_sound_effect(message(message_type::done, chess_color::white, piece_type::king));
    }
  }
  return false; // Do not close the window :-)
}

void replay_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_coordinate br{to_screen_coordinate(event.getIf<sf::Event::Resized>()->size)};

  const screen_rect window_rect(screen_coordinate(0,0), br);
  m_layout = replay_view_layout(window_rect);
  // R25.3: the Controls Bar is at the same height on all screens
  m_controls_bar.set_screen_rect(screen_rect(screen_coordinate(0, 0), br));
}


void replay_view::draw_impl()
{
  draw_board(*this);
  draw_statistics(*this);
  // R21.4, R21.5: who played and when
  constexpr int info_character_size{24};
  draw_texts(
    std::vector<sf::String>(std::begin(m_info_lines), std::end(m_info_lines)),
    m_layout.get_info(),
    info_character_size,
    sf::Color::White
  );
  draw_game_statistics_widget(
    this->m_layout.get_statistics_widget(),
    this->m_replay.get_game_controller()
  );
  m_controls_bar.draw();
}

void replay_view::set_replay(const replay& r)
{
  m_replay = r;
  constexpr double statistics_interval{0.02}; // in chess moves
  m_statistics = extract_game_statistics_in_time(m_replay, delta_t(statistics_interval));
  m_replay.reset();
}

void replay_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
  // R21.8: a replay always starts from the starting position
  m_replay.reset();
}

void replay_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

void replay_view::tick_impl(const delta_t dt)
{
  assert(dt.get() > 0.0);

  // Replay the game :-)
  m_replay.do_move(dt);
}

void draw_board(replay_view& v)
{
  const auto& g{v.get_game()};
  const board_layout& layout{v.get_layout().get_board()};
  const bool semi_transparent{false};
  draw_squares(layout, semi_transparent);
  draw_unit_paths(g.get_pieces(), layout);
  const bool indicate_protectedness{true};
  draw_pieces(
    v.get_replayer().get_game_controller(),
    layout,
    indicate_protectedness
  );
  draw_unit_health_bars(g, layout);
}

void draw_statistics(replay_view& v)
{
  // An empty replay
  if (v.get_statistics().get().empty())
  {
    return;
  }

  const auto screen_rect{v.get_layout().get_statistics()};


  std::vector<float> times;
  std::vector<float> lhs_piece_values;
  std::vector<float> rhs_piece_values;
  std::vector<float> lhs_activity;
  std::vector<float> rhs_activity;
  std::vector<float> lhs_protectedness;
  std::vector<float> rhs_protectedness;
  for (const auto& s: v.get_statistics().get())
  {
    const auto get = [&s](const game_statistic_type t, const side player)
    {
      return static_cast<float>(s.get(t, player));
    };
    times.push_back(get(game_statistic_type::time, side::lhs));
    lhs_piece_values.push_back(get(game_statistic_type::value, side::lhs));
    rhs_piece_values.push_back(get(game_statistic_type::value, side::rhs));
    lhs_activity.push_back(get(game_statistic_type::activity, side::lhs));
    rhs_activity.push_back(get(game_statistic_type::activity, side::rhs));
    lhs_protectedness.push_back(get(game_statistic_type::protectedness, side::lhs));
    rhs_protectedness.push_back(get(game_statistic_type::protectedness, side::rhs));
  }

  const csrc::PlotDataSet lhs_piece_values_in_time(times, lhs_piece_values, sf::Color(255, 128, 128), "", csrc::PlottingType::LINE);
  const csrc::PlotDataSet rhs_piece_values_in_time(times, rhs_piece_values, sf::Color(255, 0, 0), "", csrc::PlottingType::LINE);
  const csrc::PlotDataSet lhs_activity_in_time(times, lhs_activity, sf::Color(128, 255, 128), "", csrc::PlottingType::LINE);
  const csrc::PlotDataSet rhs_activity_in_time(times, rhs_activity, sf::Color(0, 255, 0), "", csrc::PlottingType::LINE);
  const csrc::PlotDataSet lhs_protectedness_in_time(times, lhs_protectedness, sf::Color(128, 128, 255), "", csrc::PlottingType::LINE);
  const csrc::PlotDataSet rhs_protectedness_in_time(times, rhs_protectedness, sf::Color(0, 0, 255), "", csrc::PlottingType::LINE);

  const auto t{static_cast<float>(v.get_replayer().get_game_controller().get_game().get_in_game_time().get())};
  const std::vector<float> vertical_bar_xs{ t, t };
  const std::vector<float> vertical_bar_ys{ 0.0, 1.0};

  const csrc::PlotDataSet vertical_bar_at_current_time(vertical_bar_xs, vertical_bar_ys, sf::Color(255, 255, 255), "", csrc::PlottingType::LINE);

  //Position, dimension, margin, font
  constexpr float plot_margin{32.0F};
  csrc::SFPlot plot(
    to_sfml_vector(screen_rect.get_tl()),
    sf::Vector2f(static_cast<float>(get_width(screen_rect)), static_cast<float>(get_height(screen_rect))),
    plot_margin,
    get_arial_font(),
    "Time (chess moves)",
    "Fraction"
  );
  plot.AddDataSet(lhs_piece_values_in_time);
  plot.AddDataSet(rhs_piece_values_in_time);
  plot.AddDataSet(lhs_activity_in_time);
  plot.AddDataSet(rhs_activity_in_time);
  plot.AddDataSet(lhs_protectedness_in_time);
  plot.AddDataSet(rhs_protectedness_in_time);
  plot.AddDataSet(vertical_bar_at_current_time);

  //x-minimum, x-maximum, y-minimum, y-maximum, x-step-size, y-step-size, Color of axes
  assert(!times.empty());
  const float xmin{0.0F};
  const float xmax{times.back()};
  const float ymin{0.0F};
  const float ymax{1.0F};
  const float tick_x{1.0F};
  const float tick_y{0.1F};
  plot.SetupAxes(xmin, xmax, ymin, ymax, tick_x, tick_y, sf::Color::White);
  plot.GenerateVertices();
  get_render_window().draw(plot);
}

#endif // LOGIC_ONLY
