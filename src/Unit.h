#ifndef UNIT_H
#define UNIT_H

#include <string>
#include <vector>


/// @brief Class template for all units in the game
/// @details
/// ### Adding a new unit type
/// 1. Declare a new class deriving from Unit
/// 2. Implement `getName()`, `getPosition()`, and `getInitialCount()` in `Unit.cpp`.
/// 3. Add units address into allUnits
/// 4. Add units effectiveness for each terrain in Terrain.h
/// 5. Modify the codingDocumentation.md
class Unit {
public:
    /// @brief Virtual destructor
    virtual ~Unit() = default;
    /// @brief Get the human readable name of the unit
    virtual std::string getName() const = 0;
    /// @brief Get the position of the unit in the list of all units
    virtual int getPosition() const = 0;
    /// @brief Get the initial count of the unit - some units have different initial counts
    virtual int getInitialCount() const = 0;

    /// @brief Returns a vector of pointers to all unit types
    static const std::vector<const Unit*>& allUnits();
};
/// @brief Class for Horse unit
class Horse : public Unit {
public:
    std::string getName() const override;
    int getPosition() const override;
    int getInitialCount() const override;
};

/// @brief Class for Heavy unit
class Heavy : public Unit {
public:
    std::string getName() const override;
    int getPosition() const override;
    int getInitialCount() const override;
};

/// @brief Class for Light unit
class Light : public Unit {
public:
    std::string getName() const override;
    int getPosition() const override;
    int getInitialCount() const override;
};

/// @brief Class for Constructors unit
class Constructors : public Unit {
public:
    std::string getName() const override;
    int getPosition() const override;
    int getInitialCount() const override;
};

/// @brief Class for Normal unit
class Normal : public Unit {
public:
    std::string getName() const override;
    int getPosition() const override;
    int getInitialCount() const override;
};

// Find unit by name
///@brief return unit by the name
///@details returned pointer is valid until the end of the program
/// @param name - the name of the unit
/// @return the unit if found, otherwise nullptr
inline const Unit* findUnitByName(const std::string& name) {
    const auto& units = Unit::allUnits();
    for (const Unit* unit : units) {
        if (unit->getName() == name) {
            return unit;
        }
    }
    return nullptr;
}

#endif // UNIT_H
