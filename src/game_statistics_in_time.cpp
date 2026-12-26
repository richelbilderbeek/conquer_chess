#include "game_statistics_in_time.h"

#include "delta_t.h"
#include "game.h"
#include "game_controller.h"
#include "game_statistics.h"
#include "lobby_options.h"
#include "user_input.h"
#include <cassert>
#include <random>

game_statistics_in_time::game_statistics_in_time()
= default;

void game_statistics_in_time::add(const game_controller& c)
{
  m_statistics.emplace_back(c);
}

void game_statistics_in_time::add(const game_statistics& s)
{
  m_statistics.push_back(s);
}

game_statistics_in_time create_test_game_statistics_in_time()
{
  auto s = create_test_game_statistics();
  game_statistics_in_time t;

  for (int i=0; i!=2; ++i)
  {
    t.add(s);
  }
  return t;
}

game_statistics_in_time play_random_game_to_get_statistics_in_time(const int n_turns)
{
  game_controller c(
    create_game_with_standard_starting_position(),
    lobby_options()
  );
  game_statistics_in_time s;

  std::random_device rd;
  std::default_random_engine rng_engine(rd());

  // Play until there is a winner, or until all turns are played
  for (int i=0; i!=n_turns && !get_winner(c).has_value(); ++i)
  {
    c.add_user_input(create_useful_random_user_input(rng_engine));
    c.apply_user_inputs_to_game();
    const delta_t tick_size(0.1);
    c.tick(tick_size);
    s.add(c);
  }
  return s;
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_game_statistics_in_time()
{
  #ifndef NDEBUG
  {
    game_statistics_in_time s;
    assert(s.get().empty());
    const game_controller c;
    s.add(c);
    assert(s.get().size() == 1);
  }
  // create_test_game_statistics_in_time
  {
    const game_statistics_in_time s{create_test_game_statistics_in_time()};
    assert(!s.get().empty());
  }
  // play_random_game_to_get_statistics_in_time
  {
    const int n{2};
    const auto g{play_random_game_to_get_statistics_in_time(n)};
    assert(n == static_cast<int>(g.get().size()));
  }
  #endif

  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

