#include "about_view.h"
#include "about_view_layout.h"
#include "chess_color.h"
#include "controls_bar.h"
#include "delta_t.h"
#include "layout.h"
#include "options_laws_item.h"
#include "program_state.h"
#include "screen_rect.h"
#include <string>
#include <cstdlib>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/String.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <vector>

#ifndef LOGIC_ONLY

#include "about.h"
#include "draw.h"
#include "screen_coordinate.h"
#include "game_resources.h"
#include "sfml_helper.h"
#include "render_window.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iterator>

about_view::about_view()
{
  m_controls_bar.set_draw_up_down(false);
  m_controls_bar.set_draw_select(false);
  m_controls_bar.set_draw_player_controls(false);
}

void about_view::tick_impl(const delta_t /*dt*/)
{
  assert(is_active());
}

namespace {

/// Open a URL in the web browser of the user
void open_url(const std::string& url)
{
#ifdef _WIN32
  const std::string command{"start \"\" \"" + url + "\""};
#elif __APPLE__
  const std::string command{"open \"" + url + "\""};
#else
  const std::string command{"xdg-open \"" + url + "\" &"};
#endif
  // The URLs are fixed texts of the game, not input of the user
  static_cast<void>(std::system(command.c_str())); // NOLINT(cert-env33-c,concurrency-mt-unsafe)
}

} // namespace

bool about_view::process_event_impl(sf::Event& event)
{
  if (event.is<sf::Event::Closed>())
  {
    set_next_state(program_state::main_menu);
    return false;
  }
  if (event.is<sf::Event::KeyPressed>())
  {
    const sf::Keyboard::Key key_pressed = event.getIf<sf::Event::KeyPressed>()->code;
    if (key_pressed == sf::Keyboard::Key::Escape)
    {
      set_next_state(program_state::main_menu);
      return false;
    }
  }
  // R13.2, R13.3: the URLs are clickable links
  if (const auto* const pressed{event.getIf<sf::Event::MouseButtonPressed>()})
  {
    const std::string url{get_clicked_url(m_layout, screen_coordinate(pressed->position.x, pressed->position.y))};
    if (!url.empty())
    {
      open_url(url);
    }
  }

  return false;
}

void about_view::process_resize_event_impl(sf::Event& event)
{
  assert(event.is<sf::Event::Resized>());
  const screen_coordinate br(
    static_cast<int>(event.getIf<sf::Event::Resized>()->size.x),
    static_cast<int>(event.getIf<sf::Event::Resized>()->size.y)
  );

  const screen_rect window_rect(screen_coordinate(0,0), br);
  m_layout = about_view_layout(
    window_rect,
    get_default_margin_width()
  );
  // R25.3: the Controls Bar is at the same height on all screens
  m_controls_bar.set_screen_rect(screen_rect(screen_coordinate(0, 0), br));
}

void about_view::draw_impl()
{
  draw_background(*this);
  draw_panel(*this);
  draw_layout_panels(*this);
  draw_title(*this);
  draw_subtitle(*this);
  draw_copyright(*this);
  draw_url(*this);
  draw_contributors(*this);
  m_controls_bar.draw();
}

void draw_background(about_view& v)
{
  draw_texture(
    get_game_laws_icon(options_laws_item::starting_position),
    v.get_layout().get_background()
  );

}


void draw_contributors(about_view& v)
{
  const auto screen_rect{v.get_layout().get_contributors()};
  draw_texture(
    get_strip_texture(chess_color::white),
    screen_rect
  );

  std::vector<sf::String> texts;
  texts.emplace_back("Contributors:");
  const auto names = get_contributor_names();
  std::transform(
    std::begin(names),
    std::end(names),
    std::back_inserter(texts),
    [](const auto& n) { return sf::String("- ") + n; }
  );
  draw_normal_texts(texts, screen_rect);

}

void draw_copyright(about_view& v)
{
  draw_texture(
    get_strip_texture(chess_color::white),
    v.get_layout().get_copyright()
  );
  // R13.4, R13.5: the copyright, with the years of development, and the licence
  draw_normal_texts(
    {
      sf::String("(C) " + get_development_years_str(get_current_year()) + " ") + sf::String(get_author_name()),
      sf::String("Licence: " + get_licence_name())
    },
    v.get_layout().get_copyright()
  );
}

void draw_url(about_view& v)
{
  draw_texture(
    get_strip_texture(chess_color::black),
    v.get_layout().get_url()
  );

  // R13.1: the URL of the Discord server, below the URL of the website
  draw_normal_texts(
    {
      sf::String(get_homepage_url()),
      sf::String(get_discord_url())
    },
    v.get_layout().get_url()
  );
}

void draw_layout_panels(about_view& v)
{
  for (const auto& screen_rect: get_panels(v.get_layout()))
  {
    sf::RectangleShape rectangle;
    set_rect(rectangle, screen_rect);
    rectangle.setFillColor(dark_grey);
    get_render_window().draw(rectangle);
  }
}

void draw_panel(about_view& v)
{
  draw_outline(
    v.get_layout().get_panel_outline()
  );

}

void draw_subtitle(about_view& v)
{
  draw_texture(
    get_subtitle_texture(),
    v.get_layout().get_subtitle()
  );
}

void draw_title(about_view& v)
{
  draw_texture(
    get_title_texture(),
    v.get_layout().get_title()
  );
}

void about_view::start_impl()
{
  assert(!is_active());
  set_is_active(true);
}

void about_view::stop_impl()
{
  assert(is_active());
  clear_next_state();
  set_is_active(false);
}

#endif // LOGIC_ONLY
