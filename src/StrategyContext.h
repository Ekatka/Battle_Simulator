#ifndef STRATEGYCONTEXT_H
#define STRATEGYCONTEXT_H

#include "Terrain.h"
#include <vector>

/// @brief Context for the round
/// @details Contains all information needed to evaluate strategy expressions for a single round
struct StrategyContext {
    /// @brief Pointer to the current obstacle
    const Obstacle* obstacle;
    /// @brief Pointer to the current terrain
    const Terrain* terrain;
    /// @brief Current position on the field from players pov
    int position;
    /// @brief Whether the player won the last round
    bool lastWin;
    /// @brief Pointer to vector of units alive for each unit type
    const std::vector<int>* unitsAlive;
};

#endif // STRATEGYCONTEXT_H 