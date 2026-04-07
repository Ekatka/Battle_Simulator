#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <cstdlib>

using namespace std;

namespace Config {
    // Global constants
    const int FIELD_LENGTH = 10;
    const int START_POSITION = FIELD_LENGTH / 2;
    const int NEAR_CASTLE_THRESHOLD = FIELD_LENGTH / 5;

    // Unit position in the list 
    const int HORSE_POSITION         = 0;
    const int HEAVY_POSITION         = 1;
    const int LIGHT_POSITION         = 2;
    const int CONSTRUCTORS_POSITION  = 3;
    const int NORMAL_POSITION        = 4;

    // Initial counts of units
    const int HORSE_INITIAL_COUNT        = 50;
    const int HEAVY_INITIAL_COUNT        = 50;
    const int LIGHT_INITIAL_COUNT        = 50;
    const int CONSTRUCTORS_INITIAL_COUNT = 50;
    const int NORMAL_INITIAL_COUNT       = 200;

    // Terrain codes
    const int TERRAIN_CODE_MOUNTAINS = 0;
    const int TERRAIN_CODE_FOREST    = 1;
    const int TERRAIN_CODE_SWAMP     = 2;
    const int TERRAIN_CODE_PLAIN     = 3;

    // Obstacle codes 
    const int OBSTACLE_CODE_RIVER = 0;
    const int OBSTACLE_CODE_CLIFF = 1;
    const int OBSTACLE_CODE_NONE  = 2;

    // Obstacle generation 
    const double OBSTACLE_NONE_PROBABILITY = 3.0 / 4.0;

    // Effectiveness coefficients for terrains
    // Plain
    const double PLAIN_LIGHT_EFFECTIVENESS         = 1.0;
    const double PLAIN_NORMAL_EFFECTIVENESS        = 1.0;
    const double PLAIN_HEAVY_EFFECTIVENESS         = 2.0;
    const double PLAIN_CONSTRUCTORS_EFFECTIVENESS  = 1.0;
    const double PLAIN_HORSE_EFFECTIVENESS         = 2.5;

    // Forest
    const double FOREST_LIGHT_EFFECTIVENESS        = 1.25;
    const double FOREST_NORMAL_EFFECTIVENESS       = 1.0;
    const double FOREST_HEAVY_EFFECTIVENESS        = 0.75;
    const double FOREST_CONSTRUCTORS_EFFECTIVENESS = 0.5;
    const double FOREST_HORSE_EFFECTIVENESS        = 0.5;

    // Mountains
    const double MOUNTAINS_LIGHT_EFFECTIVENESS        = 1.5;
    const double MOUNTAINS_NORMAL_EFFECTIVENESS       = 1.0;
    const double MOUNTAINS_HEAVY_EFFECTIVENESS        = 0.5;
    const double MOUNTAINS_CONSTRUCTORS_EFFECTIVENESS = 0.75;
    const double MOUNTAINS_HORSE_EFFECTIVENESS        = 0.25;

    // Swamp
    const double SWAMP_LIGHT_EFFECTIVENESS        = 1.2;
    const double SWAMP_NORMAL_EFFECTIVENESS       = 1.0;
    const double SWAMP_HEAVY_EFFECTIVENESS        = 0.6;
    const double SWAMP_CONSTRUCTORS_EFFECTIVENESS = 0.3;
    const double SWAMP_HORSE_EFFECTIVENESS        = 0.3;
}
#endif