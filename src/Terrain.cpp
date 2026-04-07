#include "Terrain.h"
#include <memory>
#include <array>

using TerrainCreator = std::unique_ptr<Terrain>(*)();

/// @brief Factory method for creating terrains based on index
constexpr array<TerrainCreator, 4> terrainCreators = {
    []() -> std::unique_ptr<Terrain> { return std::make_unique<Mountains>(); },
    []() -> std::unique_ptr<Terrain> { return std::make_unique<Forest>(); }, 
    []() -> std::unique_ptr<Terrain> { return std::make_unique<Swamp>(); },
    []() -> std::unique_ptr<Terrain> { return std::make_unique<Plain>(); }
};

/// @brief Creates a terrain object based on the given index, called by Game::generateGameField
/// @param index 
/// @return Pointer to the created terrain object
std::unique_ptr<Terrain> Terrain::createTerrainByIndex(int index) {
    return terrainCreators[index % terrainCreators.size()]();
}
/// @brief Returns the number of terrain types
int Terrain::numOfTerrains() {
    return terrainCreators.size();
}

using ObstacleCreator = std::unique_ptr<Obstacle>(*)();

/// @brief Factory method for creating obstacles based on index
/// @param index
/// @return Pointer to the created obstacle object
constexpr array<ObstacleCreator, 3> obstacleCreators = {
    []() -> std::unique_ptr<Obstacle> { return std::make_unique<None>(); },
    []() -> std::unique_ptr<Obstacle> { return std::make_unique<River>(); }, 
    []() -> std::unique_ptr<Obstacle> { return std::make_unique<Cliff>(); }
};

/// @brief Returns the number of obstacle types
int Obstacle::numOfObstacles() {
    return obstacleCreators.size();
}
/// @brief Creates an obstacle object based on the given index, called by Game::generateGameField
/// @param index 
/// @return Pointer to the created obstacle object
std::unique_ptr<Obstacle> Obstacle::createObstacleByIndex(int index) {
    return obstacleCreators[index % obstacleCreators.size()]();
}

