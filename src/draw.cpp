#include "draw.h"
#include "chess_color.h"
#include "game_speed.h"
#include "options_controls_item.h"
#include "options_laws_item.h"
#include "options_video_and_audio_item.h"
#include "physical_controller_type.h"
#include "screen_rect.h"
#include "side.h"
#include "starting_position_type.h"
#include "volume.h"
#include "when_to_make_a_move_law.h"
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/String.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <vector>

#ifndef LOGIC_ONLY

//#include "game_coordinate.h"
#include "game_resources.h"
#include "navigation_controls_layout.h"
#include "physical_controllers.h"
#include "render_window.h"
#include "sfml_helper.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Texture.hpp>

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sstream>


namespace {

/// The font size of big texts
constexpr int big_font_size{48};

/// The font size of normal texts
constexpr int normal_font_size{32};

/// The font size of the white text drawn on top of a normal black text,
/// so that the text has a black edge
constexpr int normal_fancy_font_size{30};

/// The font size of huge texts
constexpr int huge_font_size{512};

/// The font size of the white text drawn on top of a huge black text
constexpr int huge_fancy_font_size{500};

/// The middle half of a texture, from a quarter to three quarters of its height,
/// used to zoom in
sf::IntRect get_middle_half(const sf::Texture& t)
{
  const int width{static_cast<int>(t.getSize().x)};
  const int height{static_cast<int>(t.getSize().y)};
  return {sf::Vector2i(0, height / 4), sf::Vector2i(width, height / 2)};
}

} // namespace

namespace {

/// The size of the symbol of a key on a menu button, which fits the button
int get_menu_key_size(const screen_rect& sr)
{
  constexpr int max_key_size{64};
  constexpr int key_margin{8};
  return std::min(max_key_size, get_height(sr) - (2 * key_margin));
}

/// Draw the symbol of a key on a menu button,
/// as the key at the given index, counted from the left
void draw_menu_key(const sf::Keyboard::Key k, const screen_rect& sr, const int index)
{
  const int key_size{get_menu_key_size(sr)};
  const int x1{sr.get_tl().get_x() + ((get_height(sr) - key_size) / 2) + (index * key_size)};
  const int y1{sr.get_tl().get_y() + ((get_height(sr) - key_size) / 2)};
  draw_input_prompt_symbol_on_background(
    k,
    screen_rect(screen_coordinate(x1, y1), screen_coordinate(x1 + key_size, y1 + key_size)),
    semi_transparent_grey
  );
}

/// Draw a menu button: a strip, a text and the symbols of its keys
void draw_menu_button(
  const screen_rect& sr,
  const sf::String& text,
  const chess_color strip_color,
  const std::vector<sf::Keyboard::Key>& keys
)
{
  draw_texture(get_strip_texture(strip_color), sr);
  draw_big_text(text, sr);
  for (std::size_t i{0}; i != keys.size(); ++i)
  {
    draw_menu_key(keys[i], sr, static_cast<int>(i));
  }
}

} // namespace

void draw_about_button(const screen_rect& sr)
{
  draw_menu_button(sr, sf::String("About"), chess_color::white, {sf::Keyboard::Key::A});
  const int logo_size{get_menu_key_size(sr)};
  const int margin{(get_height(sr) - logo_size) / 2};
  const screen_rect discord_rect{
    screen_coordinate(sr.get_br().get_x() - logo_size - margin, sr.get_br().get_y() - logo_size - margin),
    screen_coordinate(sr.get_br().get_x() - margin, sr.get_br().get_y() - margin)
  };
  draw_discord_logo(discord_rect);
}

void draw_big_text(const sf::String& s, const screen_rect& sr)
{
  draw_text(s, sr, big_font_size);
}

void draw_chessboard_strip_texture(const chess_color c, const screen_rect& sr)
{
  draw_texture(
    get_strip_texture(c),
    sr
  );
}

void draw_controls_label(const screen_rect& sr)
{
  sf::RectangleShape rectangle;

  set_rect(rectangle, sr);
  rectangle.setTexture(
    &get_game_controls_icon(
      options_controls_item::left_controls
    )
  );
  // Zoom in
  rectangle.setTextureRect(get_middle_half(*rectangle.getTexture()));
  get_render_window().draw(rectangle);

  draw_normal_fancy_text("Controls", sr);
}

void draw_discord_logo(const screen_rect& sr)
{
  sf::RectangleShape rectangle;

  set_rect(rectangle, sr);
  rectangle.setTexture(
    &game_resources::get().get_misc_textures().get_discord_logo()
  );
  get_render_window().draw(rectangle);
}

void draw_fancy_physical_controller_label(const physical_controller_type& t, const screen_rect& sr)
{
  draw_fancy_physical_controller_type(t, sr);
  draw_normal_fancy_text(to_str(t), sr);
}

void draw_fancy_physical_controller_type(const physical_controller_type& t, const screen_rect& sr)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, sr);
  rectangle.setTexture(
    &game_resources::get().get_physical_controller_textures().get_fancy(t)
  );
  // Zoom in
  rectangle.setTextureRect(get_middle_half(*rectangle.getTexture()));
  get_render_window().draw(rectangle);
}

void draw_fancy_text(
  const sf::String& s,
  const screen_rect& sr,
  const int outer_character_size,
  const int inner_character_size
)
{
  assert(inner_character_size < outer_character_size);
  draw_text(s, sr, outer_character_size, sf::Color::Black);
  draw_text(s, sr, inner_character_size, sf::Color::White);
}

void draw_game_speed_icon(const screen_rect& sr)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, sr);
  rectangle.setTexture(
    &get_game_controls_icon(
      options_controls_item::game_speed
      )
    );
  // Zoom in
  rectangle.setTextureRect(get_middle_half(*rectangle.getTexture()));
  get_render_window().draw(rectangle);

  draw_normal_fancy_text("Game speed", sr);
  const sf::Keyboard::Key k{sf::Keyboard::Key::G};
  const int x1{sr.get_tl().get_x() + 16};
  const int x2{x1 + 64};
  const int y1{sr.get_tl().get_y() + 16};
  const int y2{y1 + 64};
  const screen_rect r{
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  };
  if (is_shift_pressed())
  {
    draw_input_prompt_inverted_symbol_on_background(k, r, semi_transparent_grey);
  }
  else
  {
    draw_input_prompt_symbol_on_background(k, r, semi_transparent_grey);
  }
}

void draw_when_to_make_a_move_icon(const screen_rect& sr)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, sr);
  rectangle.setTexture(
    &get_game_laws_icon(
      options_laws_item::when_to_make_a_move
      )
    );
  // Zoom in
  rectangle.setTextureRect(get_middle_half(*rectangle.getTexture()));
  get_render_window().draw(rectangle);

  draw_normal_fancy_text("When to make a move", sr);
  const sf::Keyboard::Key k{sf::Keyboard::Key::W};
  const int x1{sr.get_tl().get_x() + 16};
  const int x2{x1 + 64};
  const int y1{sr.get_tl().get_y() + 16};
  const int y2{y1 + 64};
  const screen_rect r{
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  };
  if (is_shift_pressed())
  {
    draw_input_prompt_inverted_symbol_on_background(k, r, semi_transparent_grey);
  }
  else
  {
    draw_input_prompt_symbol_on_background(k, r, semi_transparent_grey);
  }
}

void draw_game_speed_value(
  const screen_rect& sr,
  const game_speed speed
)
{
  draw_chessboard_strip_texture(chess_color::black, sr);
  draw_normal_text(to_human_str(speed), sr);
}

void draw_when_to_make_a_move_value(
  const screen_rect& sr,
  const when_to_make_a_move_law law
)
{
  draw_chessboard_strip_texture(chess_color::black, sr);
  draw_normal_text(to_human_str(law), sr);
}


void draw_huge_fancy_text(const sf::String& s, const screen_rect& sr)
{
  draw_text(s, sr, huge_font_size, sf::Color::Black);
  draw_text(s, sr, huge_fancy_font_size, sf::Color::White);
}

void draw_input_prompt_inverted_symbol(
  const sf::Keyboard::Key& k,
  const screen_rect& r
)
{
  draw_texture(
    game_resources::get().get_input_prompt_textures().get_inverted_texture(k),
    r
  );
}

void draw_input_prompt_symbol(
  const sf::Keyboard::Key& k,
  const screen_rect& r
)
{
  draw_texture(
    game_resources::get().get_input_prompt_textures().get_texture(k),
    r
  );
}

void draw_input_prompt_symbol(
  const sf::Mouse::Button& k,
  const screen_rect& r
)
{
  draw_texture(
    game_resources::get().get_input_prompt_textures().get_texture(k),
    r
  );
}

void draw_input_prompt_inverted_symbol_on_background(
  const sf::Keyboard::Key& k,
  const screen_rect& r,
  const sf::Color background_color
)
{
  draw_rectangle(r, background_color);
  draw_input_prompt_inverted_symbol(k, r);
}

void draw_input_prompt_symbol_on_background(
  const sf::Keyboard::Key& k,
  const screen_rect& r,
  const sf::Color background_color
)
{
  draw_rectangle(r, background_color);
  draw_input_prompt_symbol(k, r);
}

void draw_music_volume_label(const screen_rect& sr)
{
  sf::RectangleShape rectangle;
  rectangle.setTexture(
    &get_game_video_and_audio_icon(
      options_video_and_audio_item::music_volume
      )
    );
  set_rect(rectangle, sr);
  // Zoom in
  rectangle.setTextureRect(get_middle_half(*rectangle.getTexture()));
  get_render_window().draw(rectangle);

  draw_normal_fancy_text("Music volume", sr);
  const sf::Keyboard::Key k{sf::Keyboard::Key::M};
  const int x1{sr.get_tl().get_x() + 16};
  const int x2{x1 + 64};
  const int y1{sr.get_tl().get_y() + 16};
  const int y2{y1 + 64};
  const screen_rect r{
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  };
  if (is_shift_pressed())
  {
    draw_input_prompt_inverted_symbol_on_background(k, r, semi_transparent_grey);
  }
  else
  {
    draw_input_prompt_symbol_on_background(k, r, semi_transparent_grey);
  }
}

void draw_music_volume_value(
  const screen_rect& sr,
  const volume v
)
{
  draw_texture(get_strip_texture(chess_color::white), sr);
  std::stringstream s;
  s << v << " %";
  draw_normal_text(s.str(), sr);
}

void draw_navigation_controls(
  const physical_controllers& pc,
  const navigation_controls_layout& layout,
  const side p
)
{
  const auto& c{pc.get_controller(p)};
  switch (c.get_type())
  {
    case physical_controller_type::keyboard:
    {
      draw_input_prompt_symbol(
        c.get_key_bindings().get_key_for_move_up(),
        layout.get_up()
      );
      draw_input_prompt_symbol(
        c.get_key_bindings().get_key_for_move_left(),
        layout.get_left()
      );
      draw_input_prompt_symbol(
        c.get_key_bindings().get_key_for_move_down(),
        layout.get_down()
      );
      draw_input_prompt_symbol(
        c.get_key_bindings().get_key_for_move_right(),
        layout.get_right()
      );
    }
    break;
    case physical_controller_type::mouse:
    {
      draw_texture(
        game_resources::get().get_input_prompt_textures().get_texture("mouse_move"),
        layout.get_mouse()
      );
    }
    break;
  }
}



void draw_normal_text(const sf::String& s, const screen_rect& sr)
{
  draw_text(s, sr, normal_font_size);
}

void draw_normal_fancy_text(const sf::String& s, const screen_rect& sr)
{
  draw_text(s, sr, normal_font_size, sf::Color::Black);
  draw_text(s, sr, normal_fancy_font_size, sf::Color::White);
}

void draw_normal_texts(const std::vector<sf::String>& s, const screen_rect& r)
{
  draw_texts(s, r, normal_font_size);
}

void draw_options_button(const screen_rect& sr)
{
  draw_menu_button(sr, sf::String("Options"), chess_color::black, {sf::Keyboard::Key::O});
}

void draw_options_controls_button(const screen_rect& sr)
{
  draw_texture(get_strip_texture(chess_color::white), sr);
  draw_big_text(sf::String("Controls"), sr);
  const screen_rect key_rect{
    screen_coordinate(
      sr.get_tl().get_x() + 16,
      sr.get_tl().get_y() + 16
    ),
    screen_coordinate(
      sr.get_tl().get_x() + 16 + 64,
      sr.get_tl().get_y() + 16 + 64
    )
  };
  draw_input_prompt_symbol_on_background(
    sf::Keyboard::Key::C,
    key_rect,
    semi_transparent_grey
  );
}

void draw_options_laws_button(const screen_rect& sr)
{
  draw_texture(get_strip_texture(chess_color::black), sr);
  draw_big_text(sf::String("Laws"), sr);
  const screen_rect key_rect{
    screen_coordinate(
      sr.get_tl().get_x() + 16,
      sr.get_tl().get_y() + 16
    ),
    screen_coordinate(
      sr.get_tl().get_x() + 16 + 64,
      sr.get_tl().get_y() + 16 + 64
    )
  };
  draw_input_prompt_symbol_on_background(
    sf::Keyboard::Key::L,
    key_rect,
    semi_transparent_grey
  );
}

void draw_options_video_and_audio_button(const screen_rect& sr)
{
  draw_texture(get_strip_texture(chess_color::black), sr);
  draw_big_text(sf::String("Audio and video"), sr);
  const screen_rect key_rect{
    screen_coordinate(
      sr.get_tl().get_x() + 16,
      sr.get_tl().get_y() + 16
    ),
    screen_coordinate(
      sr.get_tl().get_x() + 16 + 64,
      sr.get_tl().get_y() + 16 + 64
    )
  };
  draw_input_prompt_symbol_on_background(
    sf::Keyboard::Key::V,
    key_rect,
    semi_transparent_grey
  );
}

void draw_outline(
  const screen_rect& sr,
  const sf::Color& outline_color,
  const int outline_thickness
)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, sr);
  rectangle.setFillColor(sf::Color::Transparent);
  rectangle.setOutlineColor(outline_color);
  rectangle.setOutlineThickness(static_cast<float>(outline_thickness));
  get_render_window().draw(rectangle);
}

void draw_physical_controller_symbol(const physical_controller_type& t, const screen_rect& sr)
{
  draw_texture(
    game_resources::get().get_physical_controller_textures().get_symbol(t),
    sr
  );
}



void draw_quit_button(const screen_rect& sr)
{
  draw_menu_button(sr, sf::String("Quit"), chess_color::black, {sf::Keyboard::Key::Q, sf::Keyboard::Key::Escape});
}

void draw_replays_button(const screen_rect& sr)
{
  draw_menu_button(sr, sf::String("Replays"), chess_color::black, {sf::Keyboard::Key::R});
}

void draw_rectangle(const screen_rect& sr, const sf::Color& fill_color)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, sr);
  rectangle.setFillColor(fill_color);
  get_render_window().draw(rectangle);
}

void draw_sound_effects_volume_label(const screen_rect& sr)
{
  sf::RectangleShape rectangle;
  rectangle.setTexture(
    &get_game_video_and_audio_icon(
      options_video_and_audio_item::sound_effects_volume
    )
  );
  // Zoom in
  rectangle.setTextureRect(get_middle_half(*rectangle.getTexture()));
  set_rect(rectangle, sr);
  get_render_window().draw(rectangle);

  draw_normal_fancy_text("Sound effects volume", sr);
  const sf::Keyboard::Key k{sf::Keyboard::Key::S};
  const int x1{sr.get_tl().get_x() + 16};
  const int x2{x1 + 64};
  const int y1{sr.get_tl().get_y() + 16};
  const int y2{y1 + 64};
  const screen_rect r{
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  };
  if (is_shift_pressed())
  {
    draw_input_prompt_inverted_symbol_on_background(k, r, semi_transparent_grey);
  }
  else
  {
    draw_input_prompt_symbol_on_background(k, r, semi_transparent_grey);
  }
}

void draw_sound_effects_volume_value(
  const screen_rect& sr,
  const volume v
)
{
  draw_chessboard_strip_texture(chess_color::black, sr);

  std::stringstream s;
  s << v << " %";
  draw_normal_text(s.str(), sr);
}

void draw_start_button(const screen_rect& sr)
{
  draw_menu_button(sr, sf::String("Start"), chess_color::white, {sf::Keyboard::Key::S});
}

void draw_starting_position_label(const screen_rect& sr)
{
  sf::RectangleShape rectangle;
  rectangle.setTexture(
    &get_game_laws_icon(
      options_laws_item::starting_position
    )
  );
  set_rect(rectangle, sr);
  // Zoom in
  rectangle.setTextureRect(get_middle_half(*rectangle.getTexture()));
  get_render_window().draw(rectangle);

  draw_normal_fancy_text("Starting position", sr);
  const sf::Keyboard::Key k{sf::Keyboard::Key::T};
  const int x1{sr.get_tl().get_x() + 16};
  const int x2{x1 + 64};
  const int y1{sr.get_tl().get_y() + 16};
  const int y2{y1 + 64};
  const screen_rect r{
    screen_coordinate(x1, y1),
    screen_coordinate(x2, y2)
  };
  if (is_shift_pressed())
  {
    draw_input_prompt_inverted_symbol_on_background(k, r, semi_transparent_grey);
  }
  else
  {
    draw_input_prompt_symbol_on_background(k, r, semi_transparent_grey);
  }
}

void draw_starting_position_value(
  const screen_rect& sr,
  const starting_position_type t
)
{
  draw_texture(
    get_strip_texture(chess_color::white),
    sr
  );
  draw_normal_text(to_human_str(t), sr);
}

void draw_text(
  const sf::String& s,
  const screen_rect& sr,
  const int character_size,
  const sf::Color fill_color
)
{
  assert(character_size > 7);
  sf::Text text(get_arial_font());
  text.setStyle(sf::Text::Bold);
  text.setString(s);
  text.setCharacterSize(character_size);
  text.setFillColor(fill_color);
  set_text_position(text, sr);
  get_render_window().draw(text);
}

float get_text_width(const sf::String& s, const int character_size)
{
  sf::Text text(get_arial_font());
  text.setStyle(sf::Text::Bold);
  text.setString(s);
  text.setCharacterSize(character_size);
  return text.getLocalBounds().size.x;
}

void draw_texts(
  const std::vector<sf::String>& s,
  const screen_rect& r,
  const int character_size,
  const sf::Color fill_color
  )
{
  const int n_lines{static_cast<int>(s.size())};
  const double row_height{
    static_cast<double>(get_height(r))
    / static_cast<double>(s.size())
  };

  for (int i{0}; i!=n_lines; ++i)
  {
    const int x1{r.get_tl().get_x()};
    const int x2{r.get_br().get_x()};
    const int y1{r.get_tl().get_y() + static_cast<int>(row_height * i)};
    const int y2{r.get_tl().get_y() + static_cast<int>(row_height * (i + 1))};
    const screen_rect row_rect(
      screen_coordinate(x1, y1),
      screen_coordinate(x2, y2)
    );
    // An empty line is a blank row, which has nothing to draw
    if (!s[i].isEmpty())
    {
      draw_text(s[i], row_rect, character_size, fill_color);
    }
  }

}

void draw_texture(sf::Texture& t, const screen_rect& sr, const sf::Color& fill_color)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, sr);
  rectangle.setTexture(&t);
  if (fill_color != sf::Color::Transparent)
  {
    rectangle.setFillColor(fill_color);
  }
  get_render_window().draw(rectangle);
}

void draw_texture_cover(sf::Texture& t, const screen_rect& sr)
{
  sf::RectangleShape rectangle;
  set_rect(rectangle, sr);
  rectangle.setTexture(&t);
  rectangle.setTextureRect(get_cover_rect(t.getSize(), get_width(sr), get_height(sr)));
  get_render_window().draw(rectangle);
}

void draw_texture(sf::Texture& t, const screen_coordinate& c, const screen_coordinate& size)
{
  const int w = size.get_x();
  const int h = size.get_y();
  const screen_rect sr{
    screen_coordinate(c.get_x() - (w / 2), c.get_y() - (h / 2)),
    screen_coordinate(c.get_x() + (w / 2), c.get_y() + (h / 2))
  };
  draw_texture(t, sr);
}

#endif // LOGIC_ONLY

