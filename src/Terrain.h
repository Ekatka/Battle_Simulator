#ifndef TERRAIN_H
#define TERRAIN_H


#include <string>
#include "Unit.h"
#include "Config.h"
#include <memory>
using namespace std;

/// @brief Class for terrain - defines terrain effectiveness for each unit
/// @details
/// ### Adding a new terrain type
/// 1. Declare a new class deriving from Terrain
/// 2. Implement `getName()`, `getEffectiveness()`, and `getCode()` in `Terrain.cpp`.
/// 3. Add terrain to Terrain::createTerrainByIndex
/// 4. add +1 in numOfTerrains()
/// 5. modify codingDocumentation.md
class Terrain {
public:
    virtual ~Terrain() = default;   
    virtual string getName() const = 0;
    /// @brief Get the effectiveness of the terrain for a given unit
    virtual double getEffectiveness(const Unit& unit) const = 0;
    /// @brief Get the code of the terrain
    virtual int getCode() const = 0;
    
    static int numOfTerrains();
    static unique_ptr<Terrain> createTerrainByIndex(int index);
};

/// @brief Class for Plain terrain
class Plain : public Terrain {
public:
    string getName() const override { return "Plain"; }
    double getEffectiveness(const Unit& unit) const override {
        if (unit.getName() == "Light") return Config::PLAIN_LIGHT_EFFECTIVENESS;
        if (unit.getName() == "Normal") return Config::PLAIN_NORMAL_EFFECTIVENESS;
        if (unit.getName() == "Heavy") return Config::PLAIN_HEAVY_EFFECTIVENESS;
        if (unit.getName() == "Constructors") return Config::PLAIN_CONSTRUCTORS_EFFECTIVENESS;
        if (unit.getName() == "Horse") return Config::PLAIN_HORSE_EFFECTIVENESS;
        return 0.0;
    }
    int getCode() const override { return Config::TERRAIN_CODE_PLAIN; }
};

/// @brief Class for Forest terrain
class Forest : public Terrain {
public:
    string getName() const override { return "Forest"; }
    double getEffectiveness(const Unit& unit) const override {
        if (unit.getName() == "Light") return Config::FOREST_LIGHT_EFFECTIVENESS;
        if (unit.getName() == "Normal") return Config::FOREST_NORMAL_EFFECTIVENESS;
        if (unit.getName() == "Heavy") return Config::FOREST_HEAVY_EFFECTIVENESS;
        if (unit.getName() == "Constructors") return Config::FOREST_CONSTRUCTORS_EFFECTIVENESS;
        if (unit.getName() == "Horse") return Config::FOREST_HORSE_EFFECTIVENESS;
        return 0.0;
    }
    int getCode() const override { return Config::TERRAIN_CODE_FOREST; }
};

/// @brief Class for Mountains terrain
class Mountains : public Terrain {
public:
    string getName() const override { return "Mountains"; }
    double getEffectiveness(const Unit& unit) const override {
        if (unit.getName() == "Light") return Config::MOUNTAINS_LIGHT_EFFECTIVENESS;
        if (unit.getName() == "Normal") return Config::MOUNTAINS_NORMAL_EFFECTIVENESS;
        if (unit.getName() == "Heavy") return Config::MOUNTAINS_HEAVY_EFFECTIVENESS;
        if (unit.getName() == "Constructors") return Config::MOUNTAINS_CONSTRUCTORS_EFFECTIVENESS;
        if (unit.getName() == "Horse") return Config::MOUNTAINS_HORSE_EFFECTIVENESS;
        return 0.0;
    }
    int getCode() const override { return Config::TERRAIN_CODE_MOUNTAINS; }
};

/// @brief Class for Swamp terrain
class Swamp : public Terrain {
public:
    string getName() const override { return "Swamp"; }
    double getEffectiveness(const Unit& unit) const override {
        if (unit.getName() == "Light") return Config::SWAMP_LIGHT_EFFECTIVENESS;
        if (unit.getName() == "Normal") return Config::SWAMP_NORMAL_EFFECTIVENESS;
        if (unit.getName() == "Heavy") return Config::SWAMP_HEAVY_EFFECTIVENESS;
        if (unit.getName() == "Constructors") return Config::SWAMP_CONSTRUCTORS_EFFECTIVENESS;
        if (unit.getName() == "Horse") return Config::SWAMP_HORSE_EFFECTIVENESS;
        return 0.0;
    }
    int getCode() const override { return Config::TERRAIN_CODE_SWAMP; }
};

/// @brief Class for Obstacle - what unit is required to pass the obstacle
/// @details
/// ### Adding a new obstacle type
/// 1. Declare a new class deriving from Obstacle
/// 2. Implement `name()`, `requiredUnit()`, and `getCode()` in `Obstacle.cpp`.
/// 3. Add obstacle to Obstacle::createObstacleByIndex
/// 4. add +1 in numOfObstacles()
/// 5. modify codingDocumentation.md
class Obstacle {
public:
    virtual ~Obstacle() = default;
    virtual string name() const = 0;
    /// @brief Get the unit required to pass the obstacle
    virtual const Unit* requiredUnit() const { return nullptr; }
    virtual int getCode() const = 0;
    
    static int numOfObstacles();
    static unique_ptr<Obstacle> createObstacleByIndex(int index);
};
/// @brief Class for No obstacle
class None : public Obstacle {
public:
    string name() const override { return "None"; }
    int getCode() const override { return Config::OBSTACLE_CODE_NONE; }
};

/// @brief Class for River obstacle
class River : public Obstacle {
public:
    string name() const override { return "River"; }
    const Unit* requiredUnit() const override {
        return findUnitByName("Constructors");
    }
    int getCode() const override { return Config::OBSTACLE_CODE_RIVER; }
};

/// @brief Class for Cliff obstacle
class Cliff : public Obstacle {
public:
    string name() const override { return "Cliff"; }
    const Unit* requiredUnit() const override {
        return findUnitByName("Horse");
    }
    int getCode() const override { return Config::OBSTACLE_CODE_CLIFF; }
};


#endif // TERRAIN_H