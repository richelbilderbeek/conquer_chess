#include "square_layout.h"

#include "race.h"
#include "screen_coordinate.h"
#include "screen_rect.h"

#include <cassert>
#include <cmath>

square_layout::square_layout(const screen_rect& r)
  : m_square(r)
{
  const int square_width{get_width(r)};
  const int square_height{get_height(r)};

  // Health bar
  {
    const int x1 = r.get_tl().get_x() + static_cast<int>(0.1 * square_width);
    const int y1 = r.get_tl().get_y() + static_cast<int>(0.05 * square_height);
    const int x2 = r.get_br().get_x() - static_cast<int>(0.1 * square_width);
    const int y2 = r.get_tl().get_y() + static_cast<int>(0.15 * square_height);
    m_health_bar = screen_rect(
      screen_coordinate(x1, y1),
      screen_coordinate(x2, y2)
    );
  }
  // Piece
  {
    const int x1 = r.get_tl().get_x() + static_cast<int>(0.1 * square_width);
    const int y1 = r.get_tl().get_y() + static_cast<int>(0.2 * square_height);
    const int x2 = r.get_br().get_x() - static_cast<int>(0.1 * square_width);
    const int y2 = r.get_br().get_y() - static_cast<int>(0.0 * square_height);
    m_piece = screen_rect(
      screen_coordinate(x1, y1),
      screen_coordinate(x2, y2)
    );
  }
  // Is protected
  {
    const int x1 = m_piece.get_br().get_x() - 4 - 16;
    const int y1 = m_piece.get_br().get_y() - 4 - 16;
    const int x2 = m_piece.get_br().get_x() - 4;
    const int y2 = m_piece.get_br().get_y() - 4;
    m_is_protected = screen_rect(
      screen_coordinate(x1, y1),
      screen_coordinate(x2, y2)
    );
  }
  // R43.11 and R43.12: is regenerating health, is regenerating shield,
  // left of the symbol that shows if the piece is protected
  {
    const int icon_width{get_width(m_is_protected)};
    const int gap{4};
    m_is_regenerating_health = screen_rect(
      m_is_protected.get_tl() - screen_coordinate(icon_width + gap, 0),
      m_is_protected.get_br() - screen_coordinate(icon_width + gap, 0)
    );
    m_is_regenerating_shield = screen_rect(
      m_is_regenerating_health.get_tl() - screen_coordinate(icon_width + gap, 0),
      m_is_regenerating_health.get_br() - screen_coordinate(icon_width + gap, 0)
    );
    // R43.13 and R43.14: has an increased attack speed, has an increased movement speed,
    // in a row above the symbols for protectedness and regeneration
    const screen_coordinate up(0, get_height(m_is_protected) + gap);
    m_has_increased_attack_speed = screen_rect(
      m_is_protected.get_tl() - up,
      m_is_protected.get_br() - up
    );
    m_has_increased_movement_speed = screen_rect(
      m_has_increased_attack_speed.get_tl() - screen_coordinate(icon_width + gap, 0),
      m_has_increased_attack_speed.get_br() - screen_coordinate(icon_width + gap, 0)
    );
  }
}

screen_rect square_layout::get_health_bar_value(const double f, const race r) const
{
  assert(f >= 0.0);
  assert(f <= 1.0);
  auto health_bar{create_rect_inside(get_health_bar_outline())};
  if (r == race::rooxx)
  {
    health_bar = get_upper_half(health_bar);
  }
  return create_partial_rect_from_lhs(health_bar, f);
}

screen_rect square_layout::get_shield_bar_value(const double f) const
{
  assert(f >= 0.0);
  assert(f <= 1.0);
  auto shield_bar{create_rect_inside(get_health_bar_outline())};
  shield_bar = get_lower_half(shield_bar);
  return create_partial_rect_from_lhs(shield_bar, f);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_piece_layout()
{
#ifndef NDEBUG
  // Constructor
  {
    const screen_rect r(
      screen_coordinate(0, 0),
      screen_coordinate(100, 100)
    );
    const auto layout{square_layout(r)};
    assert(layout.get_health_bar_outline().get_tl().get_x() == 10);
    assert(layout.get_health_bar_outline().get_tl().get_y() == 5);
    assert(layout.get_health_bar_outline().get_br().get_x() == 90);
    assert(layout.get_health_bar_outline().get_br().get_y() == 15);

    assert(layout.get_piece().get_tl().get_x() == 10);
    assert(layout.get_piece().get_tl().get_y() == 20);
    assert(layout.get_piece().get_br().get_x() == 90);
    assert(layout.get_piece().get_br().get_y() == 100);

    assert(get_width(layout.get_is_protected()) < get_width(layout.get_piece()));
    assert(get_height(layout.get_is_protected()) < get_height(layout.get_piece()));

    assert(get_width(layout.get_health_bar_value(0.5)) > 35);

    // Health bars
    {
      const auto r_classic{layout.get_health_bar_value(0.5, race::classic)};
      const auto r_rooxx{layout.get_health_bar_value(0.5, race::rooxx)};
      const auto r_kingdom{layout.get_health_bar_value(0.5, race::kingdom)};
      const auto r_spawn{layout.get_health_bar_value(0.5, race::spawn)};
      assert(r_classic != r_rooxx);
      assert(r_classic == r_kingdom);
      assert(r_classic == r_spawn);
    }
    // Rooxx health and shield bar differ
    {
      const auto r_health{layout.get_health_bar_value(0.5, race::rooxx)};
      const auto r_shield{layout.get_shield_bar_value(0.5)};
      assert(r_health != r_shield);

    }
  }
#endif

  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
