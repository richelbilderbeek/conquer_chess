#include "lobby_view_layout.h"

#include "lobby_view_item.h"
#include "screen_rect.h"
#include "side.h"
#include <cassert>
#include <cmath>
#include <vector>

lobby_view_layout::lobby_view_layout(
  const screen_rect& r,
  const int margin_width
) : m_background{r}
{
  const int w{get_width(r)};
  const int h{get_height(r)};

  // Central panel
  const int n_vertical_units{6};
  const int n_vertical_margins{n_vertical_units + 1}; // margins are above, below and between panels
  // The Controls Bar is at the bottom (R25)
  constexpr int controls_bar_height{64};
  const int panel_height{
    static_cast<int>(
      static_cast<double>(
        h - controls_bar_height - (n_vertical_margins * margin_width))
        / static_cast<double>(n_vertical_units)
    )
  };
  const int panel_width{
    300
  };
  const int x1{margin_width};
  const int x2{(w / 2) - panel_width - (6 * margin_width)};
  const int x3{x2 + margin_width + margin_width};
  const int x4{x3 + panel_width};
  const int x5{x4 + margin_width + margin_width};
  const int x6{x5 + panel_width};
  const int x7{x6 + margin_width + margin_width};
  const int x8{w - margin_width};

  const int title_height{200};
  const int y1{margin_width};
  const int y2{y1 + title_height};
  const int y3{y2 + margin_width + margin_width + margin_width};
  const int y4{y3 + panel_height};
  const int y5{y4 + margin_width};
  const int y6{y5 + panel_height};
  const int y7{y6 + margin_width};
  const int y8{y7 + panel_height};
  const int y9{y8 + margin_width};
  const int y10{y9 + panel_height};

  m_title = screen_rect(
    screen_coordinate(x3, y1),
    screen_coordinate(x6, y2)
  );
  for (const auto s: get_all_sides())
  {
    const int x_left{s == side::lhs ? x3 : x5};
    const int x_right{s == side::lhs ? x4 : x6};
    // R19.4: the name of the player
    m_name[s] = screen_rect(screen_coordinate(x_left, y3), screen_coordinate(x_right, y4));
    m_color[s] = screen_rect(screen_coordinate(x_left, y5), screen_coordinate(x_right, y6));
    m_race[s] = screen_rect(screen_coordinate(x_left, y7), screen_coordinate(x_right, y8));
    m_ready[s] = screen_rect(screen_coordinate(x_left, y9), screen_coordinate(x_right, y10));
  }

  // Portraits
  const int portrait_height{y1 + 400};
  m_king_portrait[side::lhs] = screen_rect(
    screen_coordinate(x1, y1),
    screen_coordinate(x2, portrait_height)
  );
  m_king_portrait[side::rhs] = screen_rect(
    screen_coordinate(x7, y1),
    screen_coordinate(x8, portrait_height)
  );

  // R19.3: what the players need to do, below the portraits
  m_instructions[side::lhs] = screen_rect(
    screen_coordinate(x1, portrait_height + margin_width),
    screen_coordinate(x2, y8)
  );
  m_instructions[side::rhs] = screen_rect(
    screen_coordinate(x7, portrait_height + margin_width),
    screen_coordinate(x8, y8)
  );
}


const screen_rect& lobby_view_layout::get_color(const side player_side) const noexcept
{
  return m_color.at(player_side);
}

const screen_rect& lobby_view_layout::get_king_portrait(const side player_side) const noexcept
{
  return m_king_portrait.at(player_side);
}

std::vector<screen_rect> get_panels(const lobby_view_layout& layout)
{
  return
  {
    // layout.get_title(), // Needs to show the background
    layout.get_name(side::lhs),
    layout.get_color(side::lhs),
    layout.get_race(side::lhs),
    layout.get_ready(side::lhs),
    layout.get_name(side::rhs),
    layout.get_color(side::rhs),
    layout.get_race(side::rhs),
    layout.get_ready(side::rhs),
  };
}

const screen_rect& lobby_view_layout::get_race(const side player_side) const noexcept
{
  return m_race.at(player_side);
}

const screen_rect& lobby_view_layout::get_ready(const side player_side) const noexcept
{
  return m_ready.at(player_side);
}

const screen_rect& get_cursor_rect(
  const lobby_view_layout& layout,
  const lobby_view_item item,
  const side player_side
) noexcept
{
  switch (item)
  {
    case lobby_view_item::name: return layout.get_name(player_side);
    case lobby_view_item::color: return layout.get_color(player_side);
    case lobby_view_item::race: return layout.get_race(player_side);
    default:
    case lobby_view_item::start:
      assert(item == lobby_view_item::start);
      return layout.get_ready(player_side);
  }
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_lobby_view_layout()
{
  #ifndef NDEBUG
  // `R19.3`: The 'Lobby' screen describes what the players need to do,
  // below the king portraits
  {
    const lobby_view_layout layout;
    for (const auto s: get_all_sides())
    {
      const auto& r{layout.get_instructions(s)};
      assert(get_width(r) > 0);
      assert(get_height(r) > 0);
      assert(is_in(r, layout.get_background()));
      assert(r.get_tl().get_y() >= layout.get_king_portrait(s).get_br().get_y());
    }
  }
  // get_cursor_rect
  {
    const lobby_view_layout layout;
    const auto r1{get_cursor_rect(layout, lobby_view_item::color, side::lhs)};
    const auto r2{get_cursor_rect(layout, lobby_view_item::race, side::lhs)};
    const auto r3{get_cursor_rect(layout, lobby_view_item::start, side::lhs)};
    const auto r4{get_cursor_rect(layout, lobby_view_item::color, side::rhs)};
    const auto r5{get_cursor_rect(layout, lobby_view_item::race, side::rhs)};
    const auto r6{get_cursor_rect(layout, lobby_view_item::start, side::rhs)};
    assert(r1 != r2);
    assert(r1 != r3);
    assert(r1 != r4);
    assert(r1 != r5);
    assert(r1 != r6);
    assert(get_cursor_rect(layout, lobby_view_item::name, side::lhs) == layout.get_name(side::lhs));
  }
  // get_color
  {
    const lobby_view_layout layout;
    assert(layout.get_color(side::lhs) != layout.get_color(side::rhs));
  }
  // get_king_portrait
  {
    const lobby_view_layout layout;
    assert(layout.get_king_portrait(side::lhs) != layout.get_king_portrait(side::rhs));
  }
  // get_panels
  {
    const lobby_view_layout layout;
    assert(!get_panels(layout).empty());
  }
  // get_race
  {
    const lobby_view_layout layout;
    assert(layout.get_race(side::lhs) != layout.get_race(side::rhs));
  }
  // get_ready
  {
    const lobby_view_layout layout;
    assert(layout.get_ready(side::lhs) != layout.get_ready(side::rhs));
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
