#include "map_filenames.h"

#include "race.h"

#include <cstddef>
#include <random>
#include <string>
#include <vector>

std::vector<std::string> get_map_filenames(const race r)
{
  // R36.4: each race has two maps
  const std::string folder{"resources/textures/maps/"};
  return {
    folder + to_str(r) + "_map.jpg",
    folder + to_str(r) + "_map_2.jpg"
  };
}

int pick_map_index(const race r, std::default_random_engine& rng)
{
  // R36.6: one of the maps, at random
  const auto n_maps{get_map_filenames(r).size()};
  std::uniform_int_distribution<std::size_t> distribution(0, n_maps - 1);
  return static_cast<int>(distribution(rng));
}
