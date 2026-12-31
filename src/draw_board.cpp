#include "draw_board.h"
#include "chess_color.h"
#include "piece.h"
#include "piece_action_type.h"
#include "pieces.h"
#include "race.h"
#include "screen_rect.h"
#include "square.h"
#include "square_layout.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <stdexcept>
#include <vector>

#ifndef LOGIC_ONLY

#include "board_layout.h"
#include "draw.h"
#include "game.h"
#include "helper.h"
#include "game_controller.h"
#include "game_resources.h"
#include "screen_coordinate.h"
#include "sfml_helper.h"
#include "render_window.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <functional>
#include <iterator>

namespace {

/// The fraction of the size of a square that a path or a circle is drawn with
constexpr double path_fraction{0.05};

/// The fraction of the size of a square of the diameter of a path's circle
constexpr double circle_fraction{0.25};

/// Draw a bar of a health or shield bar.
/// A bar that is too small to have a width cannot be created, and is not drawn
void draw_bar(const std::function<screen_rect()>& create_bar, const sf::Color& color)
{
  try
  {
    draw_rectangle(create_bar(), color);
  }
  catch (const std::logic_error&)
  {
    return;
  }
}

} // namespace

void draw_pieces(
  const game_controller& c,
  const board_layout& layout,
  const bool indicate_protectedness
)
{
  const auto& game{c.get_game()};

  const auto selected_piece_ids{collect_selected_piece_ids(c)};

  for (const auto& piece: game.get_pieces())
  {
    const int x{piece.get_current_square().get_x()};
    const int y{piece.get_current_square().get_y()};
    const square_layout& square_layout(layout.get_square(x, y));

    // Transparency effect when moving
    sf::Color fill_color = sf::Color::Transparent;
    if (!piece.get_actions().empty()
      && piece.get_actions()[0].get_action_type() == piece_action_type::move
    )
    {
      // A moving piece fades out in the first half of the move,
      // and fades in in the second half
      const double f{piece.get_current_action_progress().get()};
      constexpr double half{0.5};
      constexpr double max_alpha{255.0};
      const double f_alpha{f < half ? 1.0 - f : f};
      fill_color = sf::Color::White;
      fill_color.a = static_cast<std::uint8_t>(f_alpha * max_alpha);
    }

    const screen_rect sprite_rect(square_layout.get_piece());

    draw_texture(
      get_piece_texture(
        piece.get_race(),
        piece.get_color(),
        piece.get_type()
      ),
      sprite_rect,
      fill_color
    );

    if (is_present_in(piece.get_id(), selected_piece_ids))
    {
      constexpr int outline_thickness{5};
      draw_outline(sprite_rect, to_sfml_color(piece.get_color()), outline_thickness);
    }

    // Show the piece is proteced
    if (indicate_protectedness
      && is_square_protected(game.get_pieces(), piece.get_current_square(), piece.get_color())
    ) {
      draw_texture(
        game_resources::get().get_board_game_textures().get_shield(),
        square_layout.get_is_protected(),
        sf::Color::Blue
      );
    }
    // R43.11: show the piece is regenerating its health, with a green plus
    if (is_regenerating_health(piece, game.get_pieces()))
    {
      draw_plus(square_layout.get_is_regenerating_health(), sf::Color::Green);
    }
    // R43.12: show the piece is regenerating its shield, with a cyan plus
    if (piece.get_race() == race::rooxx && is_regenerating_shield(piece))
    {
      draw_plus(square_layout.get_is_regenerating_shield(), sf::Color::Cyan);
    }
    // R43.13: show the piece has an increased attack speed, with orange crossed swords
    if (has_increased_attack_speed(piece, game.get_pieces()))
    {
      draw_crossed_swords(square_layout.get_has_increased_attack_speed(), get_increased_attack_speed_color());
    }
    // R43.14: show the piece has an increased movement speed, with a yellow 'fast forward' symbol
    if (has_increased_movement_speed(piece, game.get_pieces()))
    {
      draw_fast_forward(square_layout.get_has_increased_movement_speed(), sf::Color::Yellow);
    }
  }
}

sf::Color get_increased_attack_speed_color() noexcept
{
  constexpr std::uint8_t full{255};
  constexpr std::uint8_t half{128};
  return {full, half, 0};
}

void draw_crossed_swords(const screen_rect& r, const sf::Color& c)
{
  constexpr float half{0.5F};
  constexpr float min_thickness{2.0F};
  // Two crossed swords, each a blade with a crossguard near its hilt,
  // with a black outline, so that they are visible on any square
  const auto w{static_cast<float>(get_width(r))};
  const auto h{static_cast<float>(get_height(r))};
  const float length{std::sqrt((w * w) + (h * h))};
  const float thickness{std::max(min_thickness, w / 6.0F)};
  const float guard_length{length / 3.0F};
  const float guard_offset{length / 4.0F};
  const sf::Vector2f center(
    static_cast<float>(r.get_tl().get_x()) + (w * half),
    static_cast<float>(r.get_tl().get_y()) + (h * half)
  );
  constexpr float angle{45.0F};
  constexpr float right_angle{90.0F};
  for (const float degrees: { angle, -angle })
  {
    sf::RectangleShape blade(sf::Vector2f(length, thickness));
    blade.setOrigin(sf::Vector2f(length * half, thickness * half));
    blade.setPosition(center);
    blade.setRotation(sf::degrees(degrees));
    // The crossguard is perpendicular to the blade, near the lower end of the blade
    const sf::Angle a{sf::degrees(degrees)};
    const float side{degrees > 0.0F ? -1.0F : 1.0F};
    const sf::Vector2f guard_center{
      center + sf::Vector2f(std::cos(a.asRadians()), std::sin(a.asRadians())) * (side * guard_offset)
    };
    sf::RectangleShape guard(sf::Vector2f(guard_length, thickness));
    guard.setOrigin(sf::Vector2f(guard_length * half, thickness * half));
    guard.setPosition(guard_center);
    guard.setRotation(sf::degrees(degrees + right_angle));
    for (auto* shape: { &blade, &guard })
    {
      shape->setFillColor(c);
      shape->setOutlineColor(sf::Color::Black);
      shape->setOutlineThickness(1.0F);
      get_render_window().draw(*shape);
    }
  }
}

void draw_fast_forward(const screen_rect& r, const sf::Color& c)
{
  constexpr float half{0.5F};
  // Two triangles pointing to the right, with a black outline,
  // so that they are visible on any square
  const auto x{static_cast<float>(r.get_tl().get_x())};
  const auto y{static_cast<float>(r.get_tl().get_y())};
  const auto w{static_cast<float>(get_width(r))};
  const auto h{static_cast<float>(get_height(r))};
  for (const float left: { x, x + (w * half) })
  {
    sf::ConvexShape triangle(3);
    triangle.setPoint(0, sf::Vector2f(left, y));
    triangle.setPoint(1, sf::Vector2f(left + (w * half), y + (h * half)));
    triangle.setPoint(2, sf::Vector2f(left, y + h));
    triangle.setFillColor(c);
    triangle.setOutlineColor(sf::Color::Black);
    triangle.setOutlineThickness(1.0F);
    get_render_window().draw(triangle);
  }
}

void draw_plus(const screen_rect& r, const sf::Color& c)
{
  // A plus with a black outline, so that it is visible on any square
  const int w{get_width(r)};
  const int h{get_height(r)};
  const int thickness{std::max(2, w / 4)};
  const screen_rect horizontal(
    screen_coordinate(r.get_tl().get_x(), r.get_tl().get_y() + ((h - thickness) / 2)),
    screen_coordinate(r.get_br().get_x(), r.get_tl().get_y() + ((h + thickness) / 2))
  );
  const screen_rect vertical(
    screen_coordinate(r.get_tl().get_x() + ((w - thickness) / 2), r.get_tl().get_y()),
    screen_coordinate(r.get_tl().get_x() + ((w + thickness) / 2), r.get_br().get_y())
  );
  for (const auto& part: { horizontal, vertical })
  {
    draw_outline(part, sf::Color::Black, 1);
  }
  for (const auto& part: { horizontal, vertical })
  {
    draw_rectangle(part, c);
  }
}

void draw_squares(
  const board_layout& layout,
  const bool semi_transparent
)
{
  for (int x = 0; x != board_size; ++x)
  {
    for (int y = 0; y != board_size; ++y)
    {
      const chess_color c{(x + y) % 2 == 0 ? chess_color::black : chess_color::white };
      const screen_rect square_rect{layout.get_square(x, y).get_square()};
      auto& t{game_resources::get().get_textures()};
      if (semi_transparent)
      {
        draw_texture(t.get_semitransparent_square(c), square_rect);
      }
      else
      {
        draw_texture(t.get_square(c), square_rect);
      }
    }
  }
}

void draw_unit_health_bars(
  const game& g,
  const board_layout& bl
)
{
  for (const auto& piece: g.get_pieces())
  {
    const auto& square_layout{
      bl.get_square(
        piece.get_current_square().get_x(),
        piece.get_current_square().get_y()
      )
    };
    const auto outline_rect{
      square_layout.get_health_bar_outline()
    };

    // Black background
    draw_rectangle(
      outline_rect,
      sf::Color::Black
    );

    // Will be lower for rooxx
    const double f_health{get_f_health(piece)};
    draw_bar(
      [&square_layout, f_health, &piece]() { return square_layout.get_health_bar_value(f_health, piece.get_race()); },
      f_health_to_color(f_health)
    );
    if (piece.get_race() == race::rooxx)
    {
      const double f_shield{get_f_shield(piece)};
      draw_bar(
        [&square_layout, f_shield]() { return square_layout.get_shield_bar_value(f_shield); },
        f_shield_to_color(f_shield)
      );
    }
  }
}

void draw_unit_paths(
  const std::vector<piece>& pieces,
  const board_layout& layout
)
{
  for (const auto& piece: pieces)
  {
    if (is_idle(piece))
    {
      continue;
    }

    const auto square_piece{
      layout.get_square(
        piece.get_current_square().get_x(),
        piece.get_current_square().get_y()
      ).get_square()
    };
    const auto piece_pixel{get_center(square_piece)};

    const auto& actions{piece.get_actions()};
    for (const auto& action: actions)
    {

      const auto square_from{
        layout.get_square(action.get_from().get_x(), action.get_from().get_y()).get_square()
      };
      const auto square_to{
        layout.get_square(action.get_to().get_x(), action.get_to().get_y()).get_square()
      };
      const auto from_pixel{get_center(square_from)};
      const auto to_pixel{get_center(square_to)};
      const auto center_pixel{(to_pixel + from_pixel) / 2.0};
      const auto length{static_cast<float>(calc_distance(from_pixel, to_pixel))};
      const auto angle_degrees{static_cast<float>(calc_angle_degrees(center_pixel, to_pixel))};
      sf::RectangleShape rect;
      assert(get_width(square_from) == get_width(square_to));
      const double max_square_height{static_cast<double>(get_width(square_piece))};
      const auto height{static_cast<float>(std::max(2.0, max_square_height * path_fraction))};
      rect.setSize(sf::Vector2f(length, height));
      rect.setOrigin(sf::Vector2f(length / 2, height / 2));
      rect.setPosition(to_sfml_vector(center_pixel));
      rect.rotate(sf::degrees(-angle_degrees));
      rect.setOutlineColor(to_sfml_color(get_other_color(piece.get_color())));
      rect.setOutlineThickness(2);
      rect.setFillColor(to_sfml_color(piece.get_color()));
      get_render_window().draw(rect);
    }



    // Collect all the coordinats for the path
    std::vector<screen_coordinate> coordinats;
    coordinats.reserve(piece.get_actions().size() + 1); // +1 for current position


    coordinats.push_back(piece_pixel);
    /*
    coordinats.push_back(
      convert_to_screen_coordinate(
        to_coordinat(piece.get_current_square()),
        layout
      )
    );
    */
    std::transform(
      std::begin(actions),
      std::end(actions),
      std::back_inserter(coordinats),
      [layout](const auto& user_input)
      {
        const auto square_to{
          layout.get_square(user_input.get_to().get_x(), user_input.get_to().get_y()).get_square()
        };
        const auto to_pixel{get_center(square_to)};
        return to_pixel;
        /*
        return convert_to_screen_coordinate(
          to_coordinat(user_input.get_to()),
          layout
        );
        */
      }
    );

    // Draw circles at the subgoals
    sf::CircleShape circle;
    for (const auto coordinat: coordinats)
    {
      const auto full_diameter{static_cast<float>(get_width(square_piece))};
      const auto diameter{static_cast<float>(circle_fraction) * full_diameter};
      const float radius{diameter / 2};
      const float half_radius{radius / 2};
      circle.setPosition(to_sfml_vector(coordinat) - sf::Vector2f(half_radius, half_radius));
      circle.setFillColor(to_sfml_color(piece.get_color()));
      circle.setRadius(radius);
      circle.setOrigin(sf::Vector2f(half_radius, half_radius));
      get_render_window().draw(circle);
    }

    // Draw circle at current in-progress movement
    assert(!actions.empty());
    const auto& first_action{actions[0]};
    if (first_action.get_action_type() == piece_action_type::move
      || first_action.get_action_type() == piece_action_type::castle_kingside
      || first_action.get_action_type() == piece_action_type::castle_queenside
    )
    {
      const auto square_from{
        layout.get_square(first_action.get_from().get_x(), first_action.get_from().get_y()).get_square()
      };
      const auto square_to{
        layout.get_square(first_action.get_to().get_x(), first_action.get_to().get_y()).get_square()
      };
      const auto from_pixel{get_center(square_from)};
      const auto to_pixel{get_center(square_to)};
      /*
      const auto from_pixel{
        convert_to_screen_coordinate(
          to_coordinat(first_action.get_from()),
          layout
        )
      };
      const auto to_pixel{
        convert_to_screen_coordinate(
          to_coordinat(first_action.get_to()),
          layout
        )
      };
      */
      const auto f{piece.get_current_action_progress().get()};
      assert(f >= 0.0);
      assert(f <= 1.0);
      const auto delta_pixel{to_pixel - from_pixel};
      const auto now_pixel{from_pixel + (delta_pixel * f)};

      const auto full_diameter{static_cast<float>(get_width(square_piece))};
      const auto diameter{static_cast<float>(circle_fraction) * full_diameter};
      const float radius{diameter / 2};
      const float half_radius{radius / 2};
      circle.setPosition(to_sfml_vector(now_pixel) - sf::Vector2f(half_radius, half_radius));
      circle.setOutlineColor(to_sfml_color(get_other_color(piece.get_color())));
      constexpr float outline_fraction{0.1F};
      circle.setOutlineThickness(std::max(static_cast<float>(2), radius * outline_fraction));
      circle.setFillColor(to_sfml_color(piece.get_color()));
      circle.setRadius(radius);
      circle.setOrigin(sf::Vector2f(half_radius, half_radius));
      get_render_window().draw(circle);
    }
  }
}

#endif // LOGIC_ONLY
