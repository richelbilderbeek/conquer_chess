#ifndef CLOCK_VIEW_H
#define CLOCK_VIEW_H

#ifndef LOGIC_ONLY

#include "clock_view_item.h"
#include "clock_view_layout.h"
#include "controls_bar.h"
#include "game_options.h"
#include "view.h"

#include <SFML/Window/Event.hpp>

/// The 'Clock' screen, where the player sets up the chess clock (R15)
///
/// The 'Clock' screen (R26.5):
///
/// \image html clock.jpg
class clock_view : public view
{
public:
  clock_view();

  /// The game options, with the settings of the chess clock
  const auto& get_game_options() const noexcept { return m_game_options; }

  const auto& get_layout() const noexcept { return m_layout; }

  auto get_selected() const noexcept { return m_selected; }

  void set_game_options(const game_options& options) noexcept { m_game_options = options; }

private:
  controls_bar m_controls_bar;
  game_options m_game_options;
  clock_view_layout m_layout;
  clock_view_item m_selected{clock_view_item::use_clock};

  /// Change the value of an item, or go back
  void activate(clock_view_item item);

  void draw_impl() override;

  /// @return if the user wants to quit
  bool process_event_impl(sf::Event& event) override;

  void process_resize_event_impl(sf::Event& event) override;

  void start_impl() override;

  void stop_impl() override;

  void tick_impl(delta_t dt) override;
};

/// The text of the value of an item, such as 'Yes' or '5 minutes'
std::string get_value_str(const clock_view& v, clock_view_item item);

#endif // LOGIC_ONLY

#endif // CLOCK_VIEW_H
