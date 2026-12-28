#ifndef MAP_FILENAMES_H
#define MAP_FILENAMES_H

#include "race.h"

#include <random>
#include <string>
#include <vector>

/// The filenames of the maps of a race (R36.4)
std::vector<std::string> get_map_filenames(const race r);

/// Pick the index of one of the maps of a race at random (R36.6)
int pick_map_index(const race r, std::default_random_engine& rng);

#endif // MAP_FILENAMES_H
