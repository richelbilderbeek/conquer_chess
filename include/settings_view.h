#ifndef SETTINGS_VIEW_H
#define SETTINGS_VIEW_H

#ifndef LOGIC_ONLY

#include "controls_bar.h"
#include "game_options.h"
#include "settings.h"
#include "settings_view_layout.h"
#include "view.h"

#include <SFML/System/String.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <cstddef>
#include <vector>

/// A settings screen, such as the 'Laws', 'Controls' and 'Audio and video' screens.
///
/// 'Enter' accepts the changes and goes back to the 'Options' screen,
/// 'Escape' rejects the changes and goes back
class settings_view : public view
{
public:
  settings_view(sf::String title, std::vector<setting> settings);

  const auto& get_game_options() const noexcept { return m_game_options; }
  const auto& get_layout() const noexcept { return m_layout; }
  auto get_selected() const noexcept { return m_selected; }
  const auto& get_settings() const noexcept { return m_settings; }

  /// Did the user accept the changes?
  bool has_accepted() const noexcept { return m_has_accepted; }

  void set_game_options(const game_options& options) noexcept { m_game_options = options; }

private:
  controls_bar m_controls_bar;
  game_options m_game_options;
  bool m_has_accepted{false};
  settings_view_layout m_layout;
  std::size_t m_selected{0};
  std::vector<setting> m_settings;
  sf::String m_title;

  /// Change the setting at the index: to the next value,
  /// or to the previous value if 'decrease' is true,
  /// or go to its screen
  void change(std::size_t i, bool decrease);

  void draw_impl() override;
  bool process_event_impl(sf::Event& event) override;
  void process_key_pressed(sf::Keyboard::Key key);
  void process_resize_event_impl(sf::Event& event) override;
  void start_impl() override;
  void stop_impl() override;
  void tick_impl(delta_t dt) override;
};

#endif // LOGIC_ONLY

#endif // SETTINGS_VIEW_H
