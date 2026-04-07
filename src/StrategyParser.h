#ifndef STRATEGYPARSER_H
#define STRATEGYPARSER_H

#include <fstream>
#include <string>
#include <vector>
#include "Terrain.h"
#include <unordered_map>
#include "Calculator.h"
#include "StrategyContext.h"
#include "Unit.h"

using namespace std;

// class Interpret strategy -- parses the strategy and returns the units to send
/// @brief Strategy parser - play according to the strategy file
/// @details 
// This class reads and validates the strategy file according to the syntax. It supports
/// - variables assignment
/// - conditions (IF, ELSEIF, ...)
/// - expression evaluations using Calculator class
/// - limited functions (GET_WIN, GET_POSITION, ...)
/// - validation of the strategy file
/// ### Lifecycle and ownership
///  - each player has its own interpret for the duration of the game
class InterpretStrategy {
private:
///@brief File stream to read the strategy file
    fstream file;
///@brief Number of units in the game
    int NumOfUnits;
///@brief Canonical mapping of units to their position in the list of all units
    unordered_map<const Unit*, int> UnitToPosition;
    unordered_map<string, const Unit*> NameToUnit;

    ///@brief Context for the current round
    StrategyContext context;

///@brief Map of variables to their values
    unordered_map<string, int> Vars;
///@brief Units to send for the current round
    vector<int> UnitsToSend;
    ///@brief Calculator for evaluating expressions
    Calculator calculator;

public:
///@brief tracks the execution of ifblocks during evaluation
///@details
/// - isActive: whether the ifblock is currently active
/// - hasExecutedBranch: whether the branch has been executed

    class IfBlock {
    private:
        bool isActive;
        bool hasExecutedBranch;
    public:
        IfBlock(bool active, bool executed)
            : isActive(active), hasExecutedBranch(executed) {}
        bool getIsActive() const { return isActive; }
        void setIsActive(bool value) { isActive = value; }
        bool getHasExecutedBranch() const { return hasExecutedBranch; }
        void setHasExecutedBranch(bool value) { hasExecutedBranch = value; }
    };
    /// @brief Constructor 
    /// @param filename - path to file with strategy
    InterpretStrategy(const string& filename);
    /// @brief Reset the strategy parser to the start of the file
    void Reset();
    /// @brief Get the strategy for the current round
    /// @param position - current position on the field
    /// @param terrain - current terrain
    /// @param obstacle - current obstacle
    /// @param lastWin - whether the last round was won
    /// @param unitsAlive - number of units alive for each unit type
    /// @return vector of units to send for the current round
    vector<int> getStrategy(int position, const Terrain& terrain, const Obstacle& obstacle, bool lastWin, const vector<int>& unitsAlive);

private:
    // decomposition of strategy parsing    
    /// @brief strips whitespaces, removes comments, converts to uppercase
    // following functions check the line for the corresponding syntax
    ///@param line line to preprocess
    ///@return line without whitespaces and comments
    string preprocessLine(const string& line);
    bool isAssignment(const string& line) const;
    bool isIf(const string& line) const;
    bool isElseIf(const string& line) const;
    bool isElse(const string& line) const;
    bool isEndIf(const string& line) const;
    /// @brief Handles assignment of a variable to a value
    /// @details
    /// calculates the rhs of the expression, assigns the value to the possibly new variable
    void handleAssignment(const string& line);
    void handleIf(const string& line, vector<IfBlock>& conditionStack, bool& isActive);
    void handleElseIf(const string& line, vector<IfBlock>& conditionStack, bool& isActive);
    void handleElse(vector<IfBlock>& conditionStack, bool& isActive);
    void handleEndIf(vector<IfBlock>& conditionStack, bool& isActive);
    
    // decomposition of getStrategy
    /// @brief Initializes the strategy state variables - clears the variables 
    void initializeStrategyState();
    /// @brief Sets the context for the current round
    /// @param position - current position on the field
    /// @param terrain - current terrain
    /// @param obstacle - current obstacle
    /// @param lastWin - whether the last round was won
    /// @param unitsAlive - number of units alive for each unit type
    void setContext(int position, const Terrain& terrain, const Obstacle& obstacle, bool lastWin, const vector<int>& unitsAlive);
    /// @brief Processes the strategy file line by line
    void processStrategyFile(bool& isActive, vector<IfBlock>& conditionStack);
    void processLine(const string& line, bool& isActive, vector<IfBlock>& conditionStack);
    void validateConditionStack(const vector<IfBlock>& conditionStack) const;
};

#endif // STRATEGYPARSER_H
