#include "Unit.h"
#include "Config.h"

// Implementations for each unit type
std::string Horse::getName() const { return "Horse"; }
int Horse::getPosition() const { return Config::HORSE_POSITION; }
int Horse::getInitialCount() const { return Config::HORSE_INITIAL_COUNT; }

std::string Heavy::getName() const { return "Heavy"; }
int Heavy::getPosition() const { return Config::HEAVY_POSITION; }
int Heavy::getInitialCount() const { return Config::HEAVY_INITIAL_COUNT; }

std::string Light::getName() const { return "Light"; }
int Light::getPosition() const { return Config::LIGHT_POSITION; }
int Light::getInitialCount() const { return Config::LIGHT_INITIAL_COUNT; }

std::string Constructors::getName() const { return "Constructors"; }
int Constructors::getPosition() const { return Config::CONSTRUCTORS_POSITION; }
int Constructors::getInitialCount() const { return Config::CONSTRUCTORS_INITIAL_COUNT; }

std::string Normal::getName() const { return "Normal"; }
int Normal::getPosition() const { return Config::NORMAL_POSITION; }
int Normal::getInitialCount() const { return Config::NORMAL_INITIAL_COUNT; }


static Horse horse;
static Heavy heavy;
static Light light;
static Constructors constructors;
static Normal normal;

const std::vector<const Unit*>& Unit::allUnits() {
    static std::vector<const Unit*> units = {
        &horse,
        &heavy,
        &light,
        &constructors,
        &normal

    };
    return units;
} 