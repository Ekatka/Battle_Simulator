#include "StrategyParser.h"
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include "Unit.h"
using namespace std;

// constructor, check file opening
InterpretStrategy::InterpretStrategy(const string& filename) {
    
    file.open(filename);
    if (!file.good()) {
        throw runtime_error("file couldn't be opened");
    }
    for (const Unit* unit : Unit::allUnits()) {
        UnitToPosition[unit] = unit->getPosition();
        string unitName = unit->getName();
        transform(unitName.begin(), unitName.end(), unitName.begin(), ::toupper);
        NameToUnit[unitName] = unit;
    }
}
// reseting after each round
void InterpretStrategy::Reset() {
    file.clear();
    file.seekg(0);
}

// Helper method implementations
string InterpretStrategy::preprocessLine(const string& line) {
    string processed = line.substr(0, line.find("//"));
    processed.erase(remove_if(processed.begin(), processed.end(), ::isspace), processed.end());
    transform(processed.begin(), processed.end(), processed.begin(), ::toupper);
    return processed;
}

/// @brief Check if line is an assignment
/// @param line Line to check
/// @return True if line contains assignment (=) but not comparison (==)
bool InterpretStrategy::isAssignment(const string& line) const {
    return line.find("==") == string::npos && line.find("=") != string::npos;
}

bool InterpretStrategy::isIf(const string& line) const {
    return line.substr(0, 2) == "IF";
}

bool InterpretStrategy::isElseIf(const string& line) const {
    return line.substr(0, 6) == "ELSEIF";
}

bool InterpretStrategy::isElse(const string& line) const {
    return line.substr(0, 4) == "ELSE";
}

bool InterpretStrategy::isEndIf(const string& line) const {
    return line == "ENDIF";
}

void InterpretStrategy::handleAssignment(const string& line) {
    string varName = line.substr(0, line.find("="));
    string expr = line.substr(line.find("=") + 1);
    int value = calculator.CalculateValue(expr, Vars, context);
    Vars[varName] = value;
    auto finding = NameToUnit.find(varName);
    if (finding != NameToUnit.end()) {
        const Unit* unit = finding->second;
        int unitPos = UnitToPosition[unit];
        UnitsToSend[unitPos] = value;
    }
}
///@brief Handles IF statement
///@details
/// calculates the condition, pushes the ifblock to the stack, sets the isActive flag
void InterpretStrategy::handleIf(const string& line, vector<IfBlock>& conditionStack, bool& isActive) {
    string condition = line.substr(2);
    bool parentActive = conditionStack.empty() ? true : conditionStack.back().getIsActive();
    bool ConditionTrue = calculator.CalculateCondition(condition, Vars, context);
    bool currentActive = parentActive && ConditionTrue;
    conditionStack.push_back(IfBlock(currentActive, ConditionTrue));
    isActive = currentActive;
}

void InterpretStrategy::handleElseIf(const string& line, vector<IfBlock>& conditionStack, bool& isActive) {
    if (conditionStack.empty()) {
        throw runtime_error("ELSEIF without IF");
    }
    string condition = line.substr(6);
    auto& top = conditionStack.back();
    if (top.getHasExecutedBranch()) {
        top.setIsActive(false);
    } else {
        bool ConditionTrue = calculator.CalculateCondition(condition, Vars, context);
        bool parentActive = conditionStack.size() == 1 ? true : conditionStack[conditionStack.size() - 2].getIsActive();
        top.setIsActive(ConditionTrue && parentActive);
        top.setHasExecutedBranch(ConditionTrue);
    }
    isActive = top.getIsActive();
}

void InterpretStrategy::handleElse(vector<IfBlock>& conditionStack, bool& isActive) {
    if (conditionStack.empty()) throw runtime_error("ELSE without IF");
    auto& top = conditionStack.back();
    top.setIsActive(!top.getHasExecutedBranch() &&
                (conditionStack.size() == 1 || conditionStack[conditionStack.size() - 2].getIsActive()));
    top.setHasExecutedBranch(true);
    isActive = top.getIsActive();
}

void InterpretStrategy::handleEndIf(vector<IfBlock>& conditionStack, bool& isActive) {
    if (conditionStack.empty()) throw runtime_error("ENDIF without IF");
    conditionStack.pop_back();
    isActive = conditionStack.empty() ? true : conditionStack.back().getIsActive();
}

// Initialize strategy state variables
void InterpretStrategy::initializeStrategyState() {
    NumOfUnits = Unit::allUnits().size();
    UnitsToSend.assign(NumOfUnits, 0);
    Vars.clear();
}

// Update context 
void InterpretStrategy::setContext(int position, const Terrain& terrain, const Obstacle& obstacle, bool lastWin, const vector<int>& unitsAlive) {
    context.obstacle = &obstacle;
    context.terrain = &terrain;
    context.position = position;
    context.lastWin = lastWin;
    context.unitsAlive = &unitsAlive;
}

// Process a line from the strategy file
/// @brief Process a line from the strategy file
void InterpretStrategy::processLine(const string& line, bool& isActive, vector<IfBlock>& conditionStack) {
    if (isAssignment(line)) {
        if (!isActive) return;
        handleAssignment(line);
    } else if (isIf(line)) {
        handleIf(line, conditionStack, isActive);
    } else if (isElseIf(line)) {
        handleElseIf(line, conditionStack, isActive);
    } else if (isElse(line)) {
        handleElse(conditionStack, isActive);
    } else if (isEndIf(line)) {
        handleEndIf(conditionStack, isActive);
    } else {
        throw runtime_error("Invalid expression");
    }
}

// process the entire strategy file line by line
/// @brief process the strategy file line by line
void InterpretStrategy::processStrategyFile(bool& isActive, vector<IfBlock>& conditionStack) {
    string line;
    while (getline(file, line)) {
        line = preprocessLine(line);
        if (line.empty()) continue;
        processLine(line, isActive, conditionStack);
    }
}

// validate that all if blocks are properly closed
/// @brief validate that all if blocks are properly closed
/// @details
/// throws an error if the condition stack is not empty
void InterpretStrategy::validateConditionStack(const vector<IfBlock>& conditionStack) const {
    if (!conditionStack.empty()) {
        throw runtime_error("Unmatched IF/ENDIF block - missing ENDIF");
    }
}

// getting the strategy
vector<int> InterpretStrategy::getStrategy(int position, const Terrain& terrain, const Obstacle& obstacle, bool lastWin, const vector<int>& unitsAlive) {
    initializeStrategyState();
    setContext(position, terrain, obstacle, lastWin, unitsAlive);
    
    bool isActive = true;
    vector<IfBlock> conditionStack;
    processStrategyFile(isActive, conditionStack);
    validateConditionStack(conditionStack);
    
    return UnitsToSend;
}
