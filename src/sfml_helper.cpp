#include "sfml_helper.h"

#include <SFML/Graphics/Rect.hpp>

#include "side.h"

#include "chess_color.h"
#include "magic_enum/magic_enum.hpp" // https://github.com/Neargye/magic_enum
#include "piece_action_type.h"
#include "screen_coordinate.h"
#include "screen_rect.h"

#include <SFML/Config.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <algorithm>

#include <cassert>
#include <map>
#include <cctype>
#include <cmath>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

std::string button_str_to_resource_name(std::string button_str)
{
  // This can be made constant-time, by using a LUT
  assert(!button_str.empty());

  if (button_str == "Extra1" || button_str == "Extra2")
  {
    return "keyboard_question_outline";
  }
  if (button_str == "Middle")
  {
    return "mouse_scroll";
  }

  button_str[0] = static_cast<char>(std::tolower(static_cast<unsigned char>(button_str[0])));
  return std::string("mouse_") + button_str;
}

sf::Color f_health_to_color(const double f)
{
  assert(f >= 0.0);
  assert(f <= 1.0);
  constexpr double one_quarter{0.25};
  constexpr double half{0.5};
  constexpr double three_quarters{0.75};
  constexpr sf::Color orange{255, 128, 0};
  if (f < one_quarter)
  {
    return sf::Color::Red;
  }
  if (f < half)
  {
    return orange;
  }
  if (f < three_quarters)
  {
    return sf::Color::Yellow;
  }
  return sf::Color::Green;
}

sf::Color f_shield_to_color(const double f)
{
  assert(f >= 0.0);
  assert(f <= 1.0);
  // Shades of blue that are almost the same
  constexpr double one_quarter{0.25};
  constexpr double half{0.5};
  constexpr double three_quarters{0.75};
  constexpr sf::Color blue_1{0, 0, 252};
  constexpr sf::Color blue_2{0, 0, 253};
  constexpr sf::Color blue_3{0, 0, 254};
  if (f < one_quarter)
  {
    return blue_1;
  }
  if (f < half)
  {
    return blue_2;
  }
  if (f < three_quarters)
  {
    return blue_3;
  }
  return sf::Color::Blue;
}

std::vector<sf::Mouse::Button> get_all_sfml_buttons() noexcept
{
  const auto a{magic_enum::enum_values<sf::Mouse::Button>()};
  std::vector<sf::Mouse::Button> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

std::vector<sf::Keyboard::Key> get_all_sfml_keys() noexcept
{
  const auto a{magic_enum::enum_values<sf::Keyboard::Key>()};
  std::vector<sf::Keyboard::Key> v;
  v.reserve(a.size());
  std::copy(std::begin(a), std::end(a), std::back_inserter(v));
  assert(a.size() == v.size());
  return v;
}

std::string get_sfml_version() noexcept
{
  std::stringstream s;
  s << SFML_VERSION_MAJOR
    << "." << SFML_VERSION_MINOR
    << "." << SFML_VERSION_PATCH
  ;
  return s.str();
}

#ifndef LOGIC_ONLY
bool is_shift_pressed() noexcept
{
  return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)
    || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift)
  ;
}
#endif // LOGIC_ONLY

screen_coordinate to_screen_coordinate(const sf::Vector2u& size) noexcept
{
  return screen_coordinate(static_cast<int>(size.x), static_cast<int>(size.y));
}

sf::Vector2f to_sfml_vector(const screen_coordinate& c) noexcept
{
  return {static_cast<float>(c.get_x()), static_cast<float>(c.get_y())};
}

std::string key_str_to_resource_name(std::string key_str)
{
  assert(!key_str.empty());
  // The keys that have another name as a resource.
  // Keys without a symbol use a question mark
  static const std::map<std::string, std::string> names{
    {"Unknown", "keyboard_question_outline"},
    {"F13", "keyboard_question_outline"},
    {"F14", "keyboard_question_outline"},
    {"F15", "keyboard_question_outline"},
    {"Pause", "keyboard_question_outline"},
    {"LAlt", "keyboard_alt"},
    {"RAlt", "keyboard_alt"},
    {"LControl", "keyboard_ctrl"},
    {"RControl", "keyboard_ctrl"},
    {"LShift", "keyboard_shift"},
    {"RShift", "keyboard_shift"},
    {"LSystem", "keyboard_win"},
    {"RSystem", "keyboard_win"},
    {"Menu", "keyboard_function"},
    {"LBracket", "keyboard_bracket_open"},
    {"RBracket", "keyboard_bracket_close"},
    {"Slash", "keyboard_slash_forward"},
    {"Divide", "keyboard_slash_forward"},
    {"BackSlash", "keyboard_slash_back"},
    {"Backslash", "keyboard_slash_back"},
    {"Grave", "keyboard_apostrophe"},
    {"Hyphen", "keyboard_apostrophe"},
    {"Equal", "keyboard_equals"},
    {"PageUp", "keyboard_page_up"},
    {"PageDown", "keyboard_page_down"},
    {"Add", "keyboard_plus"},
    {"Subtract", "keyboard_minus"},
    {"Multiply", "keyboard_asterisk"},
    {"Up", "keyboard_arrow_up"},
    {"Right", "keyboard_arrow_right"},
    {"Down", "keyboard_arrow_down"},
    {"Left", "keyboard_arrow_left"}
  };
  if (const auto there{names.find(key_str)}; there != names.end())
  {
    return there->second;
  }
  // Numpad keys and number keys use the symbol of the number
  for (const std::string prefix: { "Numpad", "Num" })
  {
    if (key_str.size() > prefix.size() && key_str.substr(0, prefix.size()) == prefix)
    {
      key_str = key_str.substr(prefix.size());
      break;
    }
  }
  key_str[0] = static_cast<char>(std::tolower(static_cast<unsigned char>(key_str[0])));
  return std::string("keyboard_") + key_str;
}

void set_rect(sf::RectangleShape& rectangle, const screen_coordinate& screen_size)
{
  set_rect(
    rectangle,
    screen_rect(
      screen_coordinate(0, 0),
      screen_size
    )
  );
}

void set_rect(sf::RectangleShape& rectangle, const screen_rect& screen_rect)
{
  const auto width{static_cast<float>(get_width(screen_rect))};
  const auto height{static_cast<float>(get_height(screen_rect))};
  rectangle.setOrigin(sf::Vector2f(width / 2, height / 2));
  rectangle.setPosition(sf::Vector2f(
    static_cast<float>(get_center(screen_rect).get_x()),
    static_cast<float>(get_center(screen_rect).get_y())
  ));
  rectangle.setSize(sf::Vector2f(width, height));
}

#ifndef LOGIC_ONLY
void set_text_position(sf::Text& text, const screen_rect& screen_rect)
{
  assert(text.getString().getSize() > 0);
  // https://en.sfml-dev.org/forums/index.php?topic=15875.msg113439#msg113439
  text.setPosition(sf::Vector2f(
    static_cast<float>(get_center(screen_rect).get_x()),
    static_cast<float>(get_center(screen_rect).get_y())
  ));
  // https://en.sfml-dev.org/forums/index.php?topic=15875.msg113439#msg113439
  const float text_center_y{text.getLocalBounds().size.y / 2};

  // Text always seems to appear too low, move it somewhat up
  const float f_correction{0.08F}; // Set to zero for no correction
  const float corrected_text_center_y{
    text_center_y + (f_correction * static_cast<float>(get_height(screen_rect)))
  };
  text.setOrigin(sf::Vector2f(
    text.getLocalBounds().size.x / 2,
    corrected_text_center_y
  ));

}
#endif // LOGIC_ONLY

sf::IntRect get_cover_rect(const sf::Vector2u& texture_size, const int target_width, const int target_height)
{
  assert(target_width > 0);
  assert(target_height > 0);
  const double texture_width{static_cast<double>(texture_size.x)};
  const double texture_height{static_cast<double>(texture_size.y)};
  const double target_ratio{static_cast<double>(target_width) / static_cast<double>(target_height)};
  constexpr double half{0.5};
  // Use the full width or the full height of the image, whichever is limiting
  const double width{std::min(texture_width, texture_height * target_ratio)};
  const double height{width / target_ratio};
  return {
    sf::Vector2i(static_cast<int>((texture_width - width) * half), static_cast<int>((texture_height - height) * half)),
    sf::Vector2i(static_cast<int>(width), static_cast<int>(height))
  };
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_sfml_helper()
{
#ifndef NDEBUG
  // to_screen_coordinate
  {
    assert(to_screen_coordinate(sf::Vector2u(3, 4)) == screen_coordinate(3, 4));
  }
  // to_sfml_vector
  {
    assert(to_sfml_vector(screen_coordinate(3, 4)) == sf::Vector2f(3.0F, 4.0F));
  }

  // f_health_to_color
  {
    const sf::Color lowest{f_health_to_color(1.0 * 0.125)};
    const sf::Color low{f_health_to_color(3.0 * 0.125)};
    const sf::Color mid{f_health_to_color(5.0 * 0.125)};
    const sf::Color high{f_health_to_color(7.0 * 0.125)};
    assert(lowest != low);
    assert(lowest != mid);
    assert(lowest != high);
    assert(low != mid);
    assert(low != high);
    assert(mid != high);
  }
  // f_shield_to_color
  {
    const sf::Color lowest{f_shield_to_color(1.0 * 0.125)};
    const sf::Color low{f_shield_to_color(3.0 * 0.125)};
    const sf::Color mid{f_shield_to_color(5.0 * 0.125)};
    const sf::Color high{f_shield_to_color(7.0 * 0.125)};
    assert(lowest != low);
    assert(lowest != mid);
    assert(lowest != high);
    assert(low != mid);
    assert(low != high);
    assert(mid != high);
  }

  // get_all_sfml_buttons
  {
    const auto v{get_all_sfml_buttons()};
    assert(!v.empty());
  }

  // get_all_sfml_keys
  {
    const auto v{get_all_sfml_keys()};
    assert(!v.empty());
  }
  // get_sfml_version
  {
    assert(!get_sfml_version().empty());
  }
  #ifndef LOGIC_ONLY
  // is_shift_pressed
  {
    const auto b{is_shift_pressed()};
    assert(b || !b);
  }
  #endif // LOGIC_ONLY

  // key_str_to_resource_name
  {
    assert(key_str_to_resource_name("A") == "keyboard_a");
    assert(key_str_to_resource_name("Unknown") == "keyboard_question_outline");
    assert(key_str_to_resource_name("Num0") == "keyboard_0");
    assert(key_str_to_resource_name("LAlt") == "keyboard_alt");
    assert(key_str_to_resource_name("RAlt") == "keyboard_alt");
    assert(key_str_to_resource_name("LControl") == "keyboard_ctrl");
    assert(key_str_to_resource_name("RControl") == "keyboard_ctrl");
    assert(key_str_to_resource_name("LShift") == "keyboard_shift");
    assert(key_str_to_resource_name("RShift") == "keyboard_shift");
    assert(key_str_to_resource_name("LSystem") == "keyboard_win");
    assert(key_str_to_resource_name("RSystem") == "keyboard_win");
  }

  // set_rect, on screen_rect
  {
    sf::RectangleShape r;
    const screen_rect screen_size{get_default_screen_rect()};
    set_rect(r, screen_size);
    assert(r.getSize().x == get_width(screen_size));
    assert(r.getSize().y == get_height(screen_size));
  }

  // set_rect, on screen_coordinate
  {
    sf::RectangleShape r;
    const screen_coordinate screen_size(320, 200);
    set_rect(r, screen_size);
    assert(r.getSize().x == screen_size.get_x());
    assert(r.getSize().y == screen_size.get_y());
  }

  // set_text_position
  // In SFML 3, measuring a sf::Text needs an OpenGL context,
  // hence a display, which a LOGIC_ONLY build (e.g. on CI) may not have
  #ifndef LOGIC_ONLY
  {
    const sf::Font font;
    sf::Text t(font);
    t.setString("X");
    const screen_rect screen_size{get_default_screen_rect()};
    set_text_position(t, screen_size);
    assert(!t.getString().isEmpty()); // Does not test set_text_poistion at all
  }
  #endif // LOGIC_ONLY

  // to_resource_name, for keys
  {
    assert(to_resource_name(sf::Keyboard::Key::A) == "keyboard_a");
    assert(to_resource_name(sf::Keyboard::Key::Unknown) == "keyboard_question_outline");
    assert(to_resource_name(sf::Keyboard::Key::Num0) == "keyboard_0");
    assert(to_resource_name(sf::Keyboard::Key::Numpad0) == "keyboard_0");
    assert(to_resource_name(sf::Keyboard::Key::LAlt) == "keyboard_alt");
    assert(to_resource_name(sf::Keyboard::Key::RAlt) == "keyboard_alt");
    assert(to_resource_name(sf::Keyboard::Key::LControl) == "keyboard_ctrl");
    assert(to_resource_name(sf::Keyboard::Key::RControl) == "keyboard_ctrl");
    assert(to_resource_name(sf::Keyboard::Key::LShift) == "keyboard_shift");
    assert(to_resource_name(sf::Keyboard::Key::RShift) == "keyboard_shift");
    assert(to_resource_name(sf::Keyboard::Key::LSystem) == "keyboard_win");
    assert(to_resource_name(sf::Keyboard::Key::RSystem) == "keyboard_win");
    assert(to_resource_name(sf::Keyboard::Key::Menu) == "keyboard_function");
    assert(to_resource_name(sf::Keyboard::Key::LBracket) == "keyboard_bracket_open");
    assert(to_resource_name(sf::Keyboard::Key::RBracket) == "keyboard_bracket_close");
    assert(to_resource_name(sf::Keyboard::Key::Slash) == "keyboard_slash_forward");
    assert(to_resource_name(sf::Keyboard::Key::Grave) == "keyboard_apostrophe");
    assert(to_resource_name(sf::Keyboard::Key::Hyphen) == "keyboard_apostrophe");
    assert(to_resource_name(sf::Keyboard::Key::Equal) == "keyboard_equals");
    assert(to_resource_name(sf::Keyboard::Key::PageUp) == "keyboard_page_up");
    assert(to_resource_name(sf::Keyboard::Key::PageDown) == "keyboard_page_down");
    assert(to_resource_name(sf::Keyboard::Key::Add) == "keyboard_plus");
    assert(to_resource_name(sf::Keyboard::Key::Subtract) == "keyboard_minus");
    assert(to_resource_name(sf::Keyboard::Key::Multiply) == "keyboard_asterisk");
    assert(to_resource_name(sf::Keyboard::Key::Divide) == "keyboard_slash_forward");
    assert(to_resource_name(sf::Keyboard::Key::Up) == "keyboard_arrow_up");
    assert(to_resource_name(sf::Keyboard::Key::Right) == "keyboard_arrow_right");
    assert(to_resource_name(sf::Keyboard::Key::Down) == "keyboard_arrow_down");
    assert(to_resource_name(sf::Keyboard::Key::Left) == "keyboard_arrow_left");
    assert(to_resource_name(sf::Keyboard::Key::F13) == "keyboard_question_outline");
    assert(to_resource_name(sf::Keyboard::Key::F14) == "keyboard_question_outline");
    assert(to_resource_name(sf::Keyboard::Key::F15) == "keyboard_question_outline");
    assert(to_resource_name(sf::Keyboard::Key::Pause) == "keyboard_question_outline");
    {
      const auto *const x{"keyboard_slash_back"};
      const auto r{to_resource_name(sf::Keyboard::Key::Backslash)};
      assert(x == r);
    }
    assert(to_resource_name(sf::Keyboard::Key::Backslash) == "keyboard_slash_back");
  }

  // to_inverted_resource_name, for keys
  {
    assert(to_inverted_resource_name(sf::Keyboard::Key::A) == "keyboard_a_outline");
    assert(to_inverted_resource_name(sf::Keyboard::Key::Unknown) == "keyboard_question");
  }

  // to_resource_name, for mouse buttons
  {
    assert(to_resource_name(sf::Mouse::Button::Left) == "mouse_left");
    assert(to_resource_name(sf::Mouse::Button::Right) == "mouse_right");
    assert(to_resource_name(sf::Mouse::Button::Middle) == "mouse_scroll");
    assert(to_resource_name(sf::Mouse::Button::Extra1) == "keyboard_question_outline");
    assert(to_resource_name(sf::Mouse::Button::Extra2) == "keyboard_question_outline");
  }

  // to_str, for keys
  {
    assert(to_str(sf::Keyboard::Key::A) == "A");
    assert(to_str(sf::Keyboard::Key::Add) == "Add");
    assert(to_str(sf::Keyboard::Key::B) == "B");
    assert(to_str(sf::Keyboard::Key::Backslash) == "Backslash");
    assert(to_str(sf::Keyboard::Key::Backspace) == "Backspace");
    assert(to_str(sf::Keyboard::Key::C) == "C");
    assert(to_str(sf::Keyboard::Key::Comma) == "Comma");
    assert(to_str(sf::Keyboard::Key::D) == "D");
    assert(to_str(sf::Keyboard::Key::Delete) == "Delete");
    assert(to_str(sf::Keyboard::Key::Divide) == "Divide");
    assert(to_str(sf::Keyboard::Key::Down) == "Down");
    assert(to_str(sf::Keyboard::Key::E) == "E");
    assert(to_str(sf::Keyboard::Key::End) == "End");
    assert(to_str(sf::Keyboard::Key::Enter) == "Enter");
    assert(to_str(sf::Keyboard::Key::Equal) == "Equal");
    assert(to_str(sf::Keyboard::Key::Escape) == "Escape");
    assert(to_str(sf::Keyboard::Key::F10) == "F10");
    assert(to_str(sf::Keyboard::Key::F11) == "F11");
    assert(to_str(sf::Keyboard::Key::F12) == "F12");
    assert(to_str(sf::Keyboard::Key::F13) == "F13");
    assert(to_str(sf::Keyboard::Key::F14) == "F14");
    assert(to_str(sf::Keyboard::Key::F15) == "F15");
    assert(to_str(sf::Keyboard::Key::F1) == "F1");
    assert(to_str(sf::Keyboard::Key::F2) == "F2");
    assert(to_str(sf::Keyboard::Key::F3) == "F3");
    assert(to_str(sf::Keyboard::Key::F4) == "F4");
    assert(to_str(sf::Keyboard::Key::F5) == "F5");
    assert(to_str(sf::Keyboard::Key::F6) == "F6");
    assert(to_str(sf::Keyboard::Key::F7) == "F7");
    assert(to_str(sf::Keyboard::Key::F8) == "F8");
    assert(to_str(sf::Keyboard::Key::F9) == "F9");
    assert(to_str(sf::Keyboard::Key::F) == "F");
    assert(to_str(sf::Keyboard::Key::G) == "G");
    assert(to_str(sf::Keyboard::Key::H) == "H");
    assert(to_str(sf::Keyboard::Key::Home) == "Home");
    assert(to_str(sf::Keyboard::Key::Hyphen) == "Hyphen");
    assert(to_str(sf::Keyboard::Key::I) == "I");
    assert(to_str(sf::Keyboard::Key::Insert) == "Insert");
    assert(to_str(sf::Keyboard::Key::J) == "J");
    assert(to_str(sf::Keyboard::Key::K) == "K");
    assert(to_str(sf::Keyboard::Key::L) == "L");
    assert(to_str(sf::Keyboard::Key::LAlt) == "LAlt");
    assert(to_str(sf::Keyboard::Key::LBracket) == "LBracket");
    assert(to_str(sf::Keyboard::Key::LControl) == "LControl");
    assert(to_str(sf::Keyboard::Key::LShift) == "LShift");
    assert(to_str(sf::Keyboard::Key::LSystem) == "LSystem");
    assert(to_str(sf::Keyboard::Key::Left) == "Left");
    assert(to_str(sf::Keyboard::Key::M) == "M");
    assert(to_str(sf::Keyboard::Key::Menu) == "Menu");
    assert(to_str(sf::Keyboard::Key::Multiply) == "Multiply");
    assert(to_str(sf::Keyboard::Key::N) == "N");
    assert(to_str(sf::Keyboard::Key::Num0) == "Num0");
    assert(to_str(sf::Keyboard::Key::Num1) == "Num1");
    assert(to_str(sf::Keyboard::Key::Num2) == "Num2");
    assert(to_str(sf::Keyboard::Key::Num3) == "Num3");
    assert(to_str(sf::Keyboard::Key::Num4) == "Num4");
    assert(to_str(sf::Keyboard::Key::Num5) == "Num5");
    assert(to_str(sf::Keyboard::Key::Num6) == "Num6");
    assert(to_str(sf::Keyboard::Key::Num7) == "Num7");
    assert(to_str(sf::Keyboard::Key::Num8) == "Num8");
    assert(to_str(sf::Keyboard::Key::Num9) == "Num9");
    assert(to_str(sf::Keyboard::Key::Numpad0) == "Numpad0");
    assert(to_str(sf::Keyboard::Key::Numpad1) == "Numpad1");
    assert(to_str(sf::Keyboard::Key::Numpad2) == "Numpad2");
    assert(to_str(sf::Keyboard::Key::Numpad3) == "Numpad3");
    assert(to_str(sf::Keyboard::Key::Numpad4) == "Numpad4");
    assert(to_str(sf::Keyboard::Key::Numpad5) == "Numpad5");
    assert(to_str(sf::Keyboard::Key::Numpad6) == "Numpad6");
    assert(to_str(sf::Keyboard::Key::Numpad7) == "Numpad7");
    assert(to_str(sf::Keyboard::Key::Numpad8) == "Numpad8");
    assert(to_str(sf::Keyboard::Key::Numpad9) == "Numpad9");
    assert(to_str(sf::Keyboard::Key::O) == "O");
    assert(to_str(sf::Keyboard::Key::P) == "P");
    assert(to_str(sf::Keyboard::Key::PageDown) == "PageDown");
    assert(to_str(sf::Keyboard::Key::PageUp) == "PageUp");
    assert(to_str(sf::Keyboard::Key::Pause) == "Pause");
    assert(to_str(sf::Keyboard::Key::Period) == "Period");
    assert(to_str(sf::Keyboard::Key::Q) == "Q");
    // Quote is a deprecated value
    {
      const std::string expected{"Apostrophe"};
      const std::string created{to_str(sf::Keyboard::Key::Apostrophe)};
      assert(expected == created);
    }
    assert(to_str(sf::Keyboard::Key::Apostrophe) == "Apostrophe"); // deprecated value
    assert(to_str(sf::Keyboard::Key::R) == "R");
    assert(to_str(sf::Keyboard::Key::RAlt) == "RAlt");
    assert(to_str(sf::Keyboard::Key::RBracket) == "RBracket");
    assert(to_str(sf::Keyboard::Key::RControl) == "RControl");
    assert(to_str(sf::Keyboard::Key::RShift) == "RShift");
    assert(to_str(sf::Keyboard::Key::RSystem) == "RSystem");
    assert(to_str(sf::Keyboard::Key::Right) == "Right");
    assert(to_str(sf::Keyboard::Key::S) == "S");
    assert(to_str(sf::Keyboard::Key::Semicolon) == "Semicolon");
    assert(to_str(sf::Keyboard::Key::Slash) == "Slash");
    assert(to_str(sf::Keyboard::Key::Space) == "Space");
    assert(to_str(sf::Keyboard::Key::Subtract) == "Subtract");
    assert(to_str(sf::Keyboard::Key::T) == "T");
    assert(to_str(sf::Keyboard::Key::Tab) == "Tab");
    // Tilde is a deprecated value
    {
      const std::string expected{"Grave"};
      const std::string created{to_str(sf::Keyboard::Key::Grave)};
      assert(expected == created);
    }
    assert(to_str(sf::Keyboard::Key::Grave) == "Grave"); // Deprecated value
    assert(to_str(sf::Keyboard::Key::U) == "U");
    assert(to_str(sf::Keyboard::Key::Unknown) == "Unknown");
    assert(to_str(sf::Keyboard::Key::Up) == "Up");
    assert(to_str(sf::Keyboard::Key::V) == "V");
    assert(to_str(sf::Keyboard::Key::W) == "W");
    assert(to_str(sf::Keyboard::Key::X) == "X");
    assert(to_str(sf::Keyboard::Key::Y) == "Y");
    assert(to_str(sf::Keyboard::Key::Z) == "Z");
  }

  // to_sfml_color
  {
    const sf::Color b{to_sfml_color(chess_color::black)};
    const sf::Color w{to_sfml_color(chess_color::white)};
    assert(b != w);
  }
  // to_sfml_color
  {
    const sf::Color ba{to_sfml_color(chess_color::black, piece_action_type::attack)};
    const sf::Color bm{to_sfml_color(chess_color::black, piece_action_type::move)};
    const sf::Color wa{to_sfml_color(chess_color::white, piece_action_type::attack)};
    const sf::Color wm{to_sfml_color(chess_color::white, piece_action_type::move)};
    assert(ba != bm);
    assert(ba != wa);
    assert(ba != wm);
    assert(bm != wa);
    assert(bm != wm);
    assert(wa != wm);
  }
  // to_sfml_color, all must be valid
  {
    for (const auto c: get_all_chess_colors())
    {
      for (const auto t: get_all_piece_action_types())
      {
        assert(to_sfml_color(c, t).r >= 0);
      }
    }
  }

  // 62: to_one_char_str
  {
    assert(to_one_char_str(sf::Keyboard::Key::A) == "A");
    assert(to_one_char_str(sf::Keyboard::Key::Num0) == "0");
    assert(to_one_char_str(sf::Keyboard::Key::Num1) == "1");
    assert(to_one_char_str(sf::Keyboard::Key::Num2) == "2");
    assert(to_one_char_str(sf::Keyboard::Key::Num3) == "3");
    assert(to_one_char_str(sf::Keyboard::Key::Num4) == "4");
    assert(to_one_char_str(sf::Keyboard::Key::Num5) == "5");
    assert(to_one_char_str(sf::Keyboard::Key::Num6) == "6");
    assert(to_one_char_str(sf::Keyboard::Key::Num7) == "7");
    assert(to_one_char_str(sf::Keyboard::Key::Num8) == "8");
    assert(to_one_char_str(sf::Keyboard::Key::Num9) == "9");
    assert(to_one_char_str(sf::Keyboard::Key::LBracket) == "[");
    assert(to_one_char_str(sf::Keyboard::Key::RBracket) == "]");
    assert(to_one_char_str(sf::Keyboard::Key::Semicolon) == ";");
    assert(to_one_char_str(sf::Keyboard::Key::Comma) == ",");
    assert(to_one_char_str(sf::Keyboard::Key::Period) == "'");
    assert(to_one_char_str(sf::Keyboard::Key::Apostrophe) == "\"");
    assert(to_one_char_str(sf::Keyboard::Key::Slash) == "/");
    assert(to_one_char_str(sf::Keyboard::Key::Backslash) == "\\");
    assert(to_one_char_str(sf::Keyboard::Key::Grave) == "~");
    assert(to_one_char_str(sf::Keyboard::Key::Equal) == "=");
    assert(to_one_char_str(sf::Keyboard::Key::Hyphen) == "-");
    assert(to_one_char_str(sf::Keyboard::Key::Add) == "+");
    assert(to_one_char_str(sf::Keyboard::Key::Subtract) == "-");
    assert(to_one_char_str(sf::Keyboard::Key::Multiply) == "*");
    assert(to_one_char_str(sf::Keyboard::Key::Divide) == "/");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad0) == "0");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad1) == "1");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad2) == "2");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad3) == "3");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad4) == "4");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad5) == "5");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad6) == "6");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad7) == "7");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad8) == "8");
    assert(to_one_char_str(sf::Keyboard::Key::Numpad9) == "9");
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

std::string to_one_char_str(const sf::Keyboard::Key k)
{
  switch (k)
  {
    case sf::Keyboard::Key::Num0: return "0";
    case sf::Keyboard::Key::Num1: return "1";
    case sf::Keyboard::Key::Num2: return "2";
    case sf::Keyboard::Key::Num3: return "3";
    case sf::Keyboard::Key::Num4: return "4";
    case sf::Keyboard::Key::Num5: return "5";
    case sf::Keyboard::Key::Num6: return "6";
    case sf::Keyboard::Key::Num7: return "7";
    case sf::Keyboard::Key::Num8: return "8";
    case sf::Keyboard::Key::Num9: return "9";
    case sf::Keyboard::Key::LBracket: return "[";
    case sf::Keyboard::Key::RBracket: return "]";
    case sf::Keyboard::Key::Semicolon: return ";";
    case sf::Keyboard::Key::Comma: return ",";
    case sf::Keyboard::Key::Period: return "'";
    case sf::Keyboard::Key::Apostrophe: return "\"";
    case sf::Keyboard::Key::Slash: return "/";
    case sf::Keyboard::Key::Backslash: return "\\";
    case sf::Keyboard::Key::Grave: return "~";
    case sf::Keyboard::Key::Equal: return "=";
    case sf::Keyboard::Key::Hyphen: return "-";
    case sf::Keyboard::Key::Add: return "+";
    case sf::Keyboard::Key::Subtract: return "-";
    case sf::Keyboard::Key::Multiply: return "*";
    case sf::Keyboard::Key::Divide: return "/";
    case sf::Keyboard::Key::Numpad0: return "0";
    case sf::Keyboard::Key::Numpad1: return "1";
    case sf::Keyboard::Key::Numpad2: return "2";
    case sf::Keyboard::Key::Numpad3: return "3";
    case sf::Keyboard::Key::Numpad4: return "4";
    case sf::Keyboard::Key::Numpad5: return "5";
    case sf::Keyboard::Key::Numpad6: return "6";
    case sf::Keyboard::Key::Numpad7: return "7";
    case sf::Keyboard::Key::Numpad8: return "8";
    case sf::Keyboard::Key::Numpad9: return "9";
    default:
      std::string s{to_str(k)};
      assert(s.length() == 1);
      return s;
  }
}

sf::Color get_selector_color(const side player_side) noexcept
{
  // R38.3: red for the left player, blue for the right player
  return player_side == side::lhs ? sf::Color::Red : sf::Color::Blue;
}

sf::Color to_sfml_color(const chess_color color) noexcept
{
  if (color == chess_color::white)
  {
    return sf::Color::White;
  }
  assert(color == chess_color::black);
  return sf::Color::Black;
}

sf::Color to_sfml_color(
  const chess_color color,
  const piece_action_type t
) noexcept
{
  // White moves are light green, white attacks light red,
  // black moves dark green, black attacks dark red
  constexpr sf::Color light_green{191, 255, 191};
  constexpr sf::Color light_red{255, 191, 191};
  constexpr sf::Color dark_green{64, 128, 64};
  constexpr sf::Color dark_red{128, 64, 64};
  if (t == piece_action_type::select || t == piece_action_type::unselect)
  {
    return sf::Color::Transparent;
  }
  if (color == chess_color::white)
  {
    if (t == piece_action_type::move
      || t == piece_action_type::promote_to_knight
      || t == piece_action_type::promote_to_bishop
      || t == piece_action_type::promote_to_rook
      || t == piece_action_type::promote_to_queen
    )
    {
      return light_green;
    }
    assert(t == piece_action_type::attack
      || t == piece_action_type::attack_en_passant
      || t == piece_action_type::castle_kingside
      || t == piece_action_type::castle_queenside
    );
    return light_red;
  }
  assert(color == chess_color::black);
  if (t == piece_action_type::move
    || t == piece_action_type::promote_to_knight
    || t == piece_action_type::promote_to_bishop
    || t == piece_action_type::promote_to_rook
    || t == piece_action_type::promote_to_queen
  )
  {
    return dark_green;
  }
  assert(t == piece_action_type::attack
    || t == piece_action_type::attack_en_passant
    || t == piece_action_type::castle_kingside
    || t == piece_action_type::castle_queenside
  );
  return dark_red;
}

std::string to_inverted_resource_name(const sf::Keyboard::Key k)
{
  std::string s{key_str_to_resource_name(to_str(k)) + "_outline"};
  const std::string to_remove{"_outline_outline"};
  if (s.size() > to_remove.size()
    && s.substr(s.size() - to_remove.size(), to_remove.size()) == to_remove
  )
  {
    return s.substr(0, s.size() - to_remove.size());
  }
  return s;
}

std::string to_resource_name(const sf::Keyboard::Key k)
{
  return key_str_to_resource_name(to_str(k));
}


std::string to_resource_name(const sf::Mouse::Button k)
{
  return button_str_to_resource_name(to_str(k));
}

std::string to_str(const sf::Keyboard::Key k)
{
  return std::string(magic_enum::enum_name(k));
}

std::string to_str(const sf::Mouse::Button k)
{
  return std::string(magic_enum::enum_name(k));
}
