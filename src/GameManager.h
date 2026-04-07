#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <memory>
#include <string>
#include <vector>
#include "Terrain.h"
#include "spdlog/spdlog.h"
#include <spdlog/sinks/basic_file_sink.h>
#include "StrategyParser.h"
using namespace std;
class GameField;
class Player;

using fieldPointer = unique_ptr<GameField>;
using playerPointer = unique_ptr<Player>;

//GameField class, holds terrain and obstacle 
///@brief GameField class, holds terrain and obstacle on the field
class GameField {
private:
    unique_ptr<Terrain> terrain;
    unique_ptr<Obstacle> obstacle;

public:
///@brief Constructor for GameField class
///@param terrain Pointer to Terrain object
///@param obstacle Pointer to Obstacle object
    GameField(unique_ptr<Terrain> terrain, unique_ptr<Obstacle> obstacle);
    /// @brief Get the terrain of this field
    /// @return Reference to the terrain object
    const Terrain& getTerrain() const;
    /// @brief Get the obstacle of this field
    /// @return Reference to the obstacle object
    const Obstacle& getObstacle() const;
};
//Player class, holds players remaining units and strategy
///@brief Player class, holds players remaining units, strategy and information about the last round
class Player {
private:
    ///@brief Vector of remaining units for each unit type
    vector<int> unitsAlive;
    ///@brief Strategy interpreter object
    InterpretStrategy strategyInterpret;
    ///@brief Information about the last round
    bool wonLastRound;
    ///@brief Set starting units for the player
    void SetStartUnits();
    vector<int> ValidateMove(vector<int> strategy);
    void recountAlive(vector<int> strategy);

public:
///@brief Constructor for Player class
///@param filename Name of the strategy file
    Player(const string& filename);
    ///@brief Play one round of the game accordint to the strategy and the field information
    ///@param position Position on the field from players pov
    ///@param terrain Terrain object
    ///@param obstacle Obstacle object
    ///@param unitsAlive Vector of remaining units for each unit type
    ///@return vector of units to send
    vector<int> play(int position, const Terrain& terrain, const Obstacle& obstacle, const vector<int>& unitsAlive);
    ///@brief set who won last round from player pov
    ///@param last round winner
    void setWin(bool win);
    vector<int> getUnitsAlive() const { return unitsAlive; }
};
//Main game class, has information has pointers to players, holds the map and manages individual rounds
///@brief Main game class
///@details Main game class, has information has pointers to players, holds the map and manages individual rounds
class Game {
private:
    ///@brief Current terrain object
    unique_ptr<Terrain> curTerrain;
    ///@brief Current obstacle object
    unique_ptr<Obstacle> curObstacle;
    ///@brief Current position on the field
    int position;
    ///@brief Information if players are on the same position as last round
    bool samePlace = false;
    ///@brief Size of the field
    int gamesize;
    ///@brief Pointers to players
    pair<playerPointer, playerPointer> players;
    ///@brief game map which has pointers to GameField objects
    vector<fieldPointer> gameMap;
    /// @brief Number of rounds with no progress
    int noProgressRounds = 0;

    unique_ptr<GameField> generateGameField();
    vector<fieldPointer> generateMap();
    void FindWinner(const Terrain& terrain, const Obstacle& obstacle, vector<int>& firstStrategy, vector<int>& secondStrategy);
    double calculatePower(const vector<int>& units, const Terrain& terrain);

public:
///@brief Maximum number of rounds where players stay on the same position
    static constexpr int MAX_NO_PROGRESS_ROUNDS = 2;
    ///@brief Maximum number of rounds in the game
    static constexpr int MAX_TOTAL_ROUNDS = 100;
    ///@brief Constructor for Game class
    Game();
    ///@brief Starting the game
    ///@param firstPlayerStrategy Path to the first strategy file
    ///@param secondPlayerStrategy Path to the second strategy file
    void StartGame(const string& firstPlayerStrategy, const string& secondPlayerStrategy);
    ///@brief Playing one round of the game
    void Play();
    ///@brief Getting the current position on the field
    int getPosition() const { return position; }
    ///@brief Getting the number of rounds where players stay on the same position
    int getNoProgressRounds() const { return noProgressRounds; }
};

// Starting game function
void RunGame(const string& player1File, const string& player2File);

#endif // GAMEMANAGER_H
