#include "about_view_layout.h"
#include "about.h"
#include "screen_rect.h"

#include <string>
#include <cassert>
#include <cmath>
#include <vector>

about_view_layout::about_view_layout(
  const screen_rect& r,
  const int margin_width
) : m_background{r}
{
  const int panel_height{64};
  const int panel_width{800};
  const int contributors_height{panel_height * 4};
  const int x1{128};
  const int x2{x1 + margin_width};
  const int x3{x2 + panel_width};
  const int x4{x3 + margin_width};

  const int y1{128};
  const int y2{y1 + margin_width};
  const int y3{y2 + 200};
  const int y4{y3 + margin_width};
  const int y5{y4 + (1 * panel_height)};
  const int y6{y5 + margin_width};
  const int y7{y6 + (1 * panel_height)};
  const int y8{y7 + margin_width};
  const int y9{y8 + (1 * panel_height)};
  const int y10{y9 + margin_width};
  const int y11{y10 + contributors_height};
  const int y12{y11 + margin_width};

  m_title = screen_rect(
    screen_coordinate(x2, y2),
    screen_coordinate(x3, y3)
  );
  m_subtitle = screen_rect(
    screen_coordinate(x2, y3),
    screen_coordinate(x3, y5)
  );
  m_copyright = screen_rect(
    screen_coordinate(x2, y6),
    screen_coordinate(x3, y7)
  );
  m_url = screen_rect(
    screen_coordinate(x2, y8),
    screen_coordinate(x3, y9)
  );
  m_contributors = screen_rect(
    screen_coordinate(x2, y10),
    screen_coordinate(x3, y11)
  );
  m_panel_outline = screen_rect(
    screen_coordinate(x1, y1),
    screen_coordinate(x4, y12)
  );
}

std::vector<screen_rect> get_panels(const about_view_layout& layout)
{
  return
  {
    layout.get_title(),
    layout.get_subtitle(),
    layout.get_copyright(),
    layout.get_url(),
    layout.get_contributors()
  };
}

std::string get_clicked_url(const about_view_layout& layout, const screen_coordinate& pos)
{
  // The website is shown at the upper half, the Discord server at the lower half
  const auto& r{layout.get_url()};
  if (is_in(pos, get_upper_half(r)))
  {
    return get_homepage_url();
  }
  if (is_in(pos, get_lower_half(r)))
  {
    return get_discord_url();
  }
  return "";
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_about_view_layout()
{
  #ifndef NDEBUG
  /// Tests R13.2: The 'About' screen shows the URL of the website as a clickable link
  /// Tests R13.3: The 'About' screen shows the invite to the Discord server as a clickable link
  {
    const about_view_layout layout;
    const auto& r{layout.get_url()};
    assert(get_clicked_url(layout, get_center(get_upper_half(r))) == get_homepage_url());
    assert(get_clicked_url(layout, get_center(get_lower_half(r))) == get_discord_url());
    assert(get_clicked_url(layout, screen_coordinate(0, 0)).empty());
  }
  // get_panels
  {
    const about_view_layout layout;
    assert(!get_panels(layout).empty());
  }
  #endif
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}
