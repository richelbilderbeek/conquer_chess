#include "game_view_layout.h"

#include "action_number.h"
#include "board_layout.h"
#include "game_coordinate.h"
#include "game_rect.h"
#include "game_statistics_widget_layout.h"
#include "helper.h"
#include "in_game_controls_layout.h"
#include "layout.h"
#include "navigation_controls_layout.h"
#include "screen_rect.h"
#include "side.h"
#include "square.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

namespace {

/// The width and height of the board, in squares
constexpr double board_width{static_cast<double>(board_size)};

} // namespace

game_view_layout::game_view_layout(
  const screen_rect& r
) : m_background{r}
{
  assert(r.get_tl().get_x() == 0);
  assert(r.get_tl().get_y() == 0);

  // R20.10 to R20.15: from bottom to top, the Controls Bar, the in-game statistics,
  // then three horizontal parts: the left player side, the board and the right player side.
  // A player side shows, from top to bottom, the unit info, the controls and the log
  const int margin{get_default_margin_width()};
  const int top_bar_height{24}; // The clock and the F3 info oneliners
  const int controls_bar_height{64};
  const int game_info_height{80};
  const int unit_info_height{200};
  // 2 rows for the ASDW, then 1 row per action key.
  // R20.9: the rows are 48 pixels high, to make room for the log
  constexpr int controls_row_height{48};
  const int controls_height{(2 + 4) * controls_row_height};
  const int panel_width{300};
  const int w{get_width(r)};
  const int h{get_height(r)};

  // Vertical
  const int y_game_info_bottom{h - controls_bar_height - margin};
  const int y_game_info_top{y_game_info_bottom - game_info_height};
  const int y_top{top_bar_height + margin};
  const int y_bottom{y_game_info_top - margin};
  const int y_unit_info_bottom{y_top + unit_info_height};
  const int y_controls_top{y_unit_info_bottom + margin};
  const int y_controls_bottom{y_controls_top + controls_height};
  const int y_log_top{y_controls_bottom + margin};
  assert(y_log_top < y_bottom);

  // Horizontal
  const int x1{margin};
  const int x2{x1 + panel_width};
  const int x4{w - margin};
  const int x3{x4 - panel_width};

  // Board: square, as big as possible (R20.13)
  const int board_size_too_big{std::min(x3 - x2 - (2 * margin), y_bottom - y_top)};
  assert(board_size_too_big > 0);
  const int board_width{board_size_too_big - (board_size_too_big % 8)};
  assert(board_width % 8 == 0 && "All squares must be of equal size");
  const int x_board{(w / 2) - (board_width / 2)};

  // Player sides
  for (const side s: get_all_sides())
  {
    const int x_left{s == side::lhs ? x1 : x3};
    const int x_right{s == side::lhs ? x2 : x4};
    m_unit_info[s] = screen_rect(
      screen_coordinate(x_left, y_top),
      screen_coordinate(x_right, y_unit_info_bottom)
    );
    m_controls[s] = in_game_controls_layout(
      screen_rect(
        screen_coordinate(x_left, y_controls_top),
        screen_coordinate(x_right, y_controls_bottom)
      )
    );
    m_log[s] = screen_rect(
      screen_coordinate(x_left, y_log_top),
      screen_coordinate(x_right, y_bottom)
    );
    // The debug info, shown with F3, replaces the log
    m_debug[s] = m_log[s];
  }

  // R20.3: the chess clock at the top-center, above the board
  m_clock = screen_rect(
    screen_coordinate(x_board, 0),
    screen_coordinate(x_board + board_width, top_bar_height)
  );
  m_board = board_layout(
    screen_rect(
      screen_coordinate(x_board, y_top),
      screen_coordinate(x_board + board_width, y_top + board_width)
    )
  );

  // R20.11: the in-game statistics, for the full width of the screen
  m_game_statistics = screen_rect(
    screen_coordinate(x1, y_game_info_top),
    screen_coordinate(x4, y_game_info_bottom)
  );

  // Must be square
  assert(get_width(m_board.get_board()) == get_height(m_board.get_board()));
  assert(get_board_width(*this) == get_board_height(*this));
  assert(get_square_width(*this) == get_square_height(*this));

}


std::vector<screen_rect> collect_screen_rects(const game_view_layout& layout)
{
  std::vector<screen_rect> v;
  v.push_back(layout.get_background());
  v.push_back(layout.get_board().get_board());
  v.push_back(layout.get_game_info().get_background());
  for (const auto s: get_all_sides())
  {
    v.push_back(layout.get_controls(s).get_background());
    v.push_back(layout.get_debug(s));
    v.push_back(layout.get_log(s));
    v.push_back(layout.get_unit_info(s));
  }
  return v;
}

game_coordinate convert_to_game_coordinate(
  const screen_coordinate& coordinat,
  const game_view_layout& layout
)
{
  // How many pixels on the board
  const int screen_on_board_x{
    coordinat.get_x() - layout.get_board().get_board().get_tl().get_x()
  };
  const int screen_on_board_y{
    coordinat.get_y() - layout.get_board().get_board().get_tl().get_y()
  };
  // Fraction of the board
  const double f_x{
    static_cast<double>(screen_on_board_x) / static_cast<double>(get_board_width(layout))
  };
  const double f_y{
    static_cast<double>(screen_on_board_y) / static_cast<double>(get_board_height(layout))
  };
  return game_coordinate(
    board_width * f_x,
    board_width * f_y
  );
}

screen_coordinate convert_to_screen_coordinate(
  const game_coordinate& c,
  const game_view_layout& layout
)
{
  const screen_rect r{layout.get_board().get_board()};
  const double square_width{static_cast<double>(get_width(r)) / board_width};
  const double square_height{static_cast<double>(get_height(r)) / board_width};
  assert(square_width > 1.0);
  assert(square_height > 1.0);

  const double n_squares_up{c.get_x()}; // This is what it means
  const double n_squares_down{c.get_y()};
  const int pixel_x = r.get_tl().get_x() + static_cast<int>(n_squares_up * square_width);
  const int pixel_y = r.get_tl().get_y() + static_cast<int>(n_squares_down * square_height);
  const screen_coordinate pixel(pixel_x, pixel_y);
  return pixel;
}

screen_rect convert_to_screen_rect(
  const game_rect& r,
  const game_view_layout& layout
)
{
  const auto& tl{convert_to_screen_coordinate(r.get_tl(), layout)};
  const auto& br{convert_to_screen_coordinate(r.get_br(), layout)};
  return screen_rect(tl, br);
}

screen_rect convert_to_screen_rect(
  const square& s,
  const game_view_layout& layout
)
{
  const game_coordinate tl(s.get_x(), s.get_y());
  const game_coordinate br(s.get_x() + 1, s.get_y() + 1);
  const game_rect rect(tl, br);
  return convert_to_screen_rect(rect, layout);
}

int get_board_height(const game_view_layout& layout) noexcept
{
  return get_height(layout.get_board());
}

int get_board_width(const game_view_layout& layout) noexcept
{
  return get_width(layout.get_board());
}


const in_game_controls_layout& game_view_layout::get_controls(const side player) const noexcept
{
  return m_controls.at(player);
}

const screen_rect& game_view_layout::get_debug(const side player) const noexcept
{
  return m_debug.at(player);
}

const screen_rect& game_view_layout::get_log(const side player) const noexcept
{
  return m_log.at(player);
}

const navigation_controls_layout& game_view_layout::get_navigation_controls(const side player) const noexcept
{

  return m_controls.at(player).get_navigation_controls();
}

double get_square_height(const game_view_layout& layout) noexcept
{
  return static_cast<double>(get_board_height(layout)) / board_width;
}

double get_square_width(const game_view_layout& layout) noexcept
{
  return static_cast<double>(get_board_width(layout)) / board_width;
}

const screen_rect& game_view_layout::get_unit_info(const side player) const noexcept
{
  return m_unit_info.at(player);
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_game_view_layout()
{
  #ifndef NDEBUG
  // `R20.3`: If the time on the clock is not infinite,
  // a chess clock is displayed at the top-center of the screen
  {
    const game_view_layout layout;
    assert(get_height(layout.get_clock()) > 0);
    assert(layout.get_clock().get_br().get_y() <= layout.get_board().get_board().get_tl().get_y());
    assert(get_center(layout.get_clock()).get_x() == get_center(layout.get_board().get_board()).get_x());
  }
  {
    const game_view_layout layout;
    assert(layout.get_board().get_board().get_br().get_x() > 0.0);
    assert(layout.get_board().get_board().get_br().get_y() > 0.0);
    assert(layout.get_board().get_board().get_tl().get_x() > 0.0);
    assert(layout.get_board().get_board().get_tl().get_y() > 0.0);

    assert(get_height(layout.get_game_info()) > 20);
    assert(get_width(layout.get_game_info()) > 20);


    assert(layout.get_debug(side::lhs).get_br().get_x() > 0.0);
    assert(layout.get_debug(side::lhs).get_br().get_y() > 0.0);
    assert(layout.get_unit_info(side::lhs).get_tl().get_x() > 0.0);
    assert(layout.get_unit_info(side::lhs).get_tl().get_y() > 0.0);
    assert(get_board_width(layout) > 0.0);
    assert(get_board_height(layout) > 0.0);
    assert(get_square_width(layout) > 0.0);
    assert(get_square_height(layout) > 0.0);
    assert(get_board_width(layout) == get_board_height(layout));

    assert(get_square_width(layout) == get_square_height(layout));

    // Monitor is wider than high, #138
    assert(get_width(layout.get_background()) > get_height(layout.get_background()));

    // Debug is in screen, #138
    assert(is_in(layout.get_debug(side::lhs), layout.get_background()));

    // All rects within background
    for (const auto r: collect_screen_rects(layout))
    {
      const auto background{layout.get_background()};
      if (r == background)
      {
        continue;
      }
      assert(is_in(r, background));
    }
  }
  // collect_screen_rects
  {
    const game_view_layout layout;
    const auto v{collect_screen_rects(layout)};
    assert(v.size() == 11);
  }
  // get_controls_key
  {
    const game_view_layout layout;
    for (const auto player: get_all_sides())
    {
      for (const auto& key: get_all_action_numbers())
      {
        assert(layout.get_controls(player).get_action_key_text(key).get_br().get_x() >= 0);
      }
    }
  }
  //--------------------------------------------------------------------------
  // game -> screen
  //--------------------------------------------------------------------------
  // in-game (0,0) must be top-left of screen board
  {
    const game_view_layout layout;
    const auto tl_board = convert_to_screen_coordinate(
      game_coordinate(0.0, 0.0),
      layout
    );

    assert(tl_board.get_x() == layout.get_board().get_board().get_tl().get_x());
    assert(tl_board.get_y() == layout.get_board().get_board().get_tl().get_y());
  }
  // convert_to_screen_rect
  {
    const game_view_layout layout;
    const auto board_rect = convert_to_screen_rect(
      game_rect(
        game_coordinate(0.0, 0.0),
        game_coordinate(8.0, 8.0)
      ),
      layout
    );
    const auto& expected{layout.get_board()};
    assert(board_rect == expected.get_board());
  }
  // in-game (8,8) must be bottom-right of screen board
  // (no piece can ever have its top-right at the bottom-right of the board)
  {
    const game_view_layout layout;
    const auto br_board = convert_to_screen_coordinate(
      game_coordinate(8.0, 8.0),
      layout
    );
    assert(br_board.get_x() == layout.get_board().get_board().get_br().get_x());
    assert(br_board.get_y() == layout.get_board().get_board().get_br().get_y());
  }
  //--------------------------------------------------------------------------
  // screen -> game
  //--------------------------------------------------------------------------
  // top-left of screen board must be in-game (0,0)
  // bottom-right of screen board must be in-game (8,8)
  {
    const game_view_layout layout;
    const auto br_board = convert_to_game_coordinate(
      layout.get_board().get_board().get_br(),
      layout
    );
    const auto tl_board = convert_to_game_coordinate(
      layout.get_board().get_board().get_tl(),
      layout
    );
    assert(tl_board.get_x() == 0.0);
    assert(tl_board.get_y() == 0.0);
    assert(br_board.get_x() == 8.0);
    assert(is_close(br_board.get_y(), 8.0, 0.03));
  }
  // convert_to_screen_rect
  {
    const game_view_layout layout;
    const square a1("a1");
    const square h8("h8");
    const screen_rect a1_rect{convert_to_screen_rect(a1, layout)};
    const screen_rect h8_rect{convert_to_screen_rect(h8, layout)};
    assert(a1_rect.get_tl() == layout.get_board().get_board().get_tl());
    assert(h8_rect.get_br() == layout.get_board().get_board().get_br());
  }
  // 39: operator<<
  {
    const game_view_layout layout;
    std::stringstream s;
    s << layout;
    assert(!s.str().empty());
  }
  // get_controls_key_input
  {
    const game_view_layout layout;
    for (const auto& n: get_all_action_numbers())
    {
      for (const auto& s: get_all_sides())
      {
        assert(
          is_in(
            get_center(layout.get_controls(s).get_action_key_symbol(n)),
            layout.get_controls(s).get_background()
          )
        );
        assert(
          is_in(
            get_center(layout.get_controls(s).get_action_key_text(n)),
            layout.get_controls(s).get_background()
          )
        );
      }
    }
  }
  // get_navigation_controls
  {
    const game_view_layout layout;
    assert(layout.get_navigation_controls(side::lhs) != layout.get_navigation_controls(side::rhs));
  }
  // to_wkt
  {
    const game_view_layout layout;
    const std::string wkt{to_wkt(layout)};
    assert(!wkt.empty());
  }
  // to_wkt_file
  {
    const game_view_layout layout;
    assert(get_width(layout.get_background()) == 1920);
    assert(get_height(layout.get_background()) == 1080);
    const std::string filename{"tmp_game_view_layout_1920_x_1080.wkt"};

    std::filesystem::remove(filename); // Does nothing if absent
    assert(!std::filesystem::exists(filename));
    to_wkt_file(layout, filename);
    assert(std::filesystem::exists(filename));
  }
  // to_wkt_file for 1600x900
  {
    const game_view_layout layout(
      screen_rect(screen_coordinate(0,0), screen_coordinate(1600, 900))
    );
    assert(get_width(layout.get_background()) == 1600);
    assert(get_height(layout.get_background()) == 900);
    const std::string filename{"tmp_game_view_layout_1600_x_900.wkt"};
    std::filesystem::remove(filename); // Does nothing if absent
    assert(!std::filesystem::exists(filename));
    to_wkt_file(layout, filename);
    assert(std::filesystem::exists(filename));
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::string to_wkt(const game_view_layout& layout)
{
  const auto rs = collect_screen_rects(layout);
  std::stringstream s;
  for (const screen_rect& r: rs)
  {
    s << to_wkt(r) << '\n';
  }
  std::string t{s.str()};
  assert(!t.empty());
  t.pop_back();
  return t;
}

void to_wkt_file(const game_view_layout& layout, const std::string& filename)
{
  std::ofstream f(filename);
  f << to_wkt(layout);
}

std::ostream& operator<<(std::ostream& os, const game_view_layout& layout) noexcept
{
  std::stringstream s;
  s
    << "background: " << layout.get_background() << '\n'
    << "board: " << layout.get_board().get_board() << '\n'
  ;
  for (const auto side: get_all_sides())
  {
    s
      << side << " units: " << layout.get_unit_info(side) << '\n'
      << side << " controls: " << layout.get_controls(side) << '\n'
      << side << " log: " << layout.get_log(side) << '\n'
      << side << " debug: " << layout.get_debug(side) << '\n'
    ;
  }
  std::string t{s.str()};
  assert(!t.empty());
  t.pop_back(); // the newline
  os << t;
  return os;
}
