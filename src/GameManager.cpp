#include "GameManager.h"
#include <random>
#include <stdexcept>
#include "Config.h"
// constants about the game
using namespace std;





///@brief formatting the vector of units to send for logging
string joinVector(const vector<int>& vec) {
    string result;
    bool first = true;
    const auto& units = Unit::allUnits();
    for (size_t i = 0; i < vec.size(); ++i) {
        if (!first) result += ", ";
        first = false;
        result += units[i]->getName();
        result += "=";
        result += to_string(vec[i]);
    }
    return result;
}

// GameField class initialization
GameField::GameField(unique_ptr<Terrain> t, unique_ptr<Obstacle> o)
    : terrain(std::move(t)), obstacle(std::move(o)) {}
//returns information about the field
const Terrain& GameField::getTerrain() const { return *terrain; }
const Obstacle& GameField::getObstacle() const { return *obstacle; }
// pair<Terrain, Obstacle> GameField::GetInfoAboutField(int position) {
//     return { terrain, obstacle };
// }
// setting if the player won the last round
void Player::setWin(bool win) {
    wonLastRound = win;
}
// initialization of the player with its strategy
Player::Player(const string& filename)
    : strategyInterpret(filename){
    SetStartUnits();
}
// setting starting units, each unit type defines its own initial count
void Player::SetStartUnits() {
    const auto& units = Unit::allUnits();
    unitsAlive.resize(units.size(), 0);
    for (const Unit* unit : units) {
        unitsAlive[unit->getPosition()] = unit->getInitialCount();
    }
}
///@brief making valid play out of the strategy (in case player wants to send more units than they have)
///@param strategy Vector of units to send
///@return Vector of valid units to send - capped to the maximum of this unit
vector<int> Player::ValidateMove(vector<int> strategy) {
    for (size_t i = 0; i < strategy.size(); ++i) {
        if (unitsAlive[i] < strategy[i]) {
            strategy[i] = unitsAlive[i];
        }
    }
    return strategy;
}
// recounting alive units after seding them 
///@brief recount the units left after sending them
///@param strategy Vector of units to send
void Player::recountAlive(vector<int> strategy) {
    for (size_t i = 0; i < strategy.size(); ++i) {
        unitsAlive[i] -= strategy[i];
    }
}
// running players starategy, resetting and recounting alive units
vector<int> Player::play(int position, const Terrain& terrain, const Obstacle& obstacle, const vector<int>& unitsAlive) {
    try {
        vector<int> move = strategyInterpret.getStrategy(position, terrain, obstacle, wonLastRound, unitsAlive);
        strategyInterpret.Reset();
        move = ValidateMove(move);
        recountAlive(move);
        return move;
    } catch (const runtime_error& e) {
        cerr << "Syntax error in strategy file: " << e.what() << endl;
        throw;
    }
}

// game initialization
Game::Game() : position(0), gamesize(Config::FIELD_LENGTH){}


///@brief generating individual game field
///@details terrain has same probability of any types, obstacle has 1/4 change of being, then each type has half the chance
///@return unique pointer to GameField object
unique_ptr<GameField> Game::generateGameField() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    uniform_int_distribution<> terrainDist(0, Terrain::numOfTerrains() - 1);
    uniform_real_distribution<> probDist(0.0, 1.0);

    unique_ptr<Terrain> terrain = Terrain::createTerrainByIndex(terrainDist(gen));
    
    unique_ptr<Obstacle> obstacle;
    double roll = probDist(gen);
    if (roll < Config::OBSTACLE_NONE_PROBABILITY) {
        obstacle = Obstacle::createObstacleByIndex(0); 
    } 
    else {
        // Obstacles that require units: River (index 1) and Cliff (index 2)
        std::uniform_int_distribution<> obstacleDist(1, Obstacle::numOfObstacles() - 1);
        obstacle = Obstacle::createObstacleByIndex(obstacleDist(gen));
    }
    return make_unique<GameField>(std::move(terrain), std::move(obstacle));

}


///@brief generating the map and logging it
///@details for each position on the field generate a game field 
///@return vector of pointers to GameField objects
vector<fieldPointer> Game::generateMap() {
    vector<fieldPointer> map;
    for (int i = 0; i <= gamesize; ++i) {
        map.push_back(generateGameField());
    }
    spdlog::info("Game map");
    for (int i = 0; i < map.size(); ++i) {
        const Terrain& terrain = map[i]->getTerrain();
        const Obstacle& obstacle = map[i]->getObstacle();
        auto terrainName = terrain.getName();
        auto obstacleName = obstacle.name();
        spdlog::info("Position {}: Terrain {}, Obstacle {}", i, terrainName, obstacleName);
    }
    return map;
}

///@brief calculating the power of the player based on units and terrain
double Game::calculatePower(const vector<int>& units, const Terrain& terrain) {
    double power = 0;
    const auto& allUnits = Unit::allUnits();
    for (size_t i = 0; i < units.size(); ++i) {
        power += units[i] * terrain.getEffectiveness(*allUnits[i]);
    }
    return power;
}
// start the game, create players, generate map and set starting position
void Game::StartGame(const string& firstPlayerStrategy, const string& secondPlayerStrategy) {
    playerPointer player1 = make_unique<Player>(firstPlayerStrategy);
    playerPointer player2 = make_unique<Player>(secondPlayerStrategy);
    players = make_pair(move(player1), move(player2));
    gameMap = generateMap();
    position = 5;

}
// find winner of current round, move current position according to winner and obstacle 
///@brief finding winner of the round and moving the position according to the winner
///@param terrain Terrain object
///@param obstacle Obstacle object
///@param firstStrategy Vector of units to send from first player
///@param secondStrategy Vector of units to send from second player
void Game::FindWinner(const Terrain& terrain, const Obstacle& obstacle, vector<int>& firstStrategy, vector<int>& secondStrategy) {
    double powerFirst = calculatePower(firstStrategy, terrain);
    double powerSecond = calculatePower(secondStrategy, terrain);
    spdlog::info("Power Player 1: {}", powerFirst);
    spdlog::info("Power Player 2: {}", powerSecond);
    spdlog::info("SamePlace: {}", samePlace);

    if (obstacle.name() == "None" || samePlace) {
        if (powerFirst > powerSecond) {
            samePlace = false;
            ++position;
            players.first->setWin(true);
            players.second->setWin(false);
            spdlog::info("Player 1 wins this round!");  
        }
        else if (powerSecond > powerFirst) {
            samePlace = false;
            --position;
            players.first->setWin(false);
            players.second->setWin(true);
            spdlog::info("Player 2 wins this round!");}
        else {
            samePlace = false; // in case players send the same amount of units
            players.first->setWin(false);
            players.second->setWin(false);
            spdlog::info("No progress this round!");
        }
        return;
    }
    const Unit* unitNeeded = obstacle.requiredUnit();
    int idx = unitNeeded->getPosition();
    spdlog::info("Needed unit: {} because of obstacle {}", idx, obstacle.name());
    bool firstMore = firstStrategy[idx] > secondStrategy[idx];

    if (powerFirst > powerSecond && firstMore) {
        samePlace = false;
        ++position;
        players.first->setWin(true);
        players.second->setWin(false);
        spdlog::info("Player 1 wins this round!");}
    else if (powerSecond > powerFirst && !firstMore) {
        samePlace = false;
        players.first->setWin(false);
        players.second->setWin(true);
        --position;
        spdlog::info("Player 2 wins this round!");}
    else {  
        samePlace = true;
        players.first->setWin(false);
        players.second->setWin(false);
        spdlog::info("No progress this round!");}
}

// play one round of the game get the field information and find players strategies
///@details gets the field information, finds the players strategies, finds the winner of the round and moves the position according to the winner
void Game::Play() {
    
    const Terrain& terrain = gameMap[position]->getTerrain();
    const Obstacle& obstacle = gameMap[position]->getObstacle();

    spdlog::info("Current field: Terrain {}, Obstacle {}", terrain.getName(), obstacle.name());
    vector<int> firstMove, secondMove;
    try {
        firstMove = players.first->play(position, terrain, obstacle, players.first->getUnitsAlive());
    } catch (const exception& e) {
        cout << "Player 1 has an invalid strategy file: " << e.what() << endl;
        exit(1);
    }
    try {
        secondMove = players.second->play(Config::FIELD_LENGTH - position, terrain, obstacle, players.second->getUnitsAlive());
    } catch (const exception& e) {
        cout << "Player 2 has an invalid strategy file: " << e.what() << endl;
        exit(1);
    }
    // second player has position from their pov
    spdlog::info("Player 1 sending: {}", joinVector(firstMove));
    spdlog::info("Player 2 sending: {}", joinVector(secondMove));
    


    if (all_of(firstMove.begin(), firstMove.end(), [](int i) { return i == 0; })&& all_of(secondMove.begin(), secondMove.end(), [](int i) { return i == 0; })) {
        noProgressRounds++;
    }

    FindWinner(terrain, obstacle, firstMove, secondMove);

}

///@brief main game loop, runs the game for 100 rounds or until one player wins or until draw is called
///@param player1File Path to the first player's strategy file
///@param player2File Path to the second player's strategy file
///@details runs the game, gets the new positiom after each round winning conditions are checked
void RunGame(const string& player1File, const string& player2File) {
    Game game;
    game.StartGame(player1File, player2File);
    for (int i = 0; i < game.MAX_TOTAL_ROUNDS; ++i) {
        spdlog::info("Round {}", i + 1);
        spdlog::info("Current Position: {}", game.getPosition());

        game.Play();

        int pos = game.getPosition();
        int noProgress = game.getNoProgressRounds();

        // check winning conditions
        if (pos > Config::FIELD_LENGTH) {
            spdlog::info("Player 1 wins by reaching Player 2's castle!");
            cout << "Player 1 wins by reaching Player 2's castle!\n";
            return;
        } 
        else if (pos < 0) {
            spdlog::info("Player 2 wins by reaching Player 1's castle!");
            cout << "Player 2 wins by reaching Player 1's castle!\n";
            return;
        } 
        else if (noProgress >= game.MAX_NO_PROGRESS_ROUNDS) {
            if (pos <= Config::NEAR_CASTLE_THRESHOLD){
                spdlog::info("Player 2 wins by being closer to Player 1's castle!");
                cout<< "Player 2 wins by being closer to Player 1's castle!\n";
            }
            else if (pos >= Config::FIELD_LENGTH - Config::NEAR_CASTLE_THRESHOLD){
                spdlog::info("Player 1 wins by being closer to Player 2's castle!");
                cout<< "Player 1 wins by being closer to Player 2's castle!\n";
            }
            else{
                cout<< "No progress for 2 rounds near enemy castle — draw!\n";
            }
            return;
        }
    }
    
}
