#include <iostream>
#include <fstream>
#include <memory> 
#include <sstream>
#include <limits>
#include <vector>
#include <unordered_map>
#include <random>
#include "Calculator.h"
#include "StrategyContext.h"
using namespace std;
using VarsMap = unordered_map<string, int>;
using val_t = int;

// constructor with empty evaluator
Calculator::Calculator() : evaluator("", {}) {}

//Calculate right side of expression, returns int
int Calculator::CalculateValue(const string& expression, unordered_map<string, int>& Vars, const StrategyContext& context) {
    const Obstacle& obstacle = *context.obstacle;
    const Terrain& terrain = *context.terrain;
    int position = context.position;
    bool lastWin = context.lastWin;
    const vector<int>& unitsAlive = *context.unitsAlive;

    Evaluator evaluator(expression, unitsAlive);
    evaluator.parse();

    Vars["GET_WIN"] = static_cast<int>(lastWin);
    Vars["GET_POSITION"] = position;
    Vars["GET_OBSTACLE"] = obstacle.getCode();
    Vars["GET_TERRAIN"] = terrain.getCode();

    return evaluator.eval(Vars);
}
// calculate condition, returns bool
bool Calculator::CalculateCondition(const string& expression, unordered_map<string, int>& Vars, const StrategyContext& context) {
    const Obstacle& obstacle = *context.obstacle;
    const Terrain& terrain = *context.terrain;
    int position = context.position;
    bool lastWin = context.lastWin;
    const vector<int>& unitsAlive = *context.unitsAlive;

    Vars["GET_WIN"] = static_cast<int>(lastWin);
    Vars["GET_POSITION"] = position;
    Vars["GET_OBSTACLE"] = obstacle.getCode();
    Vars["GET_TERRAIN"] = terrain.getCode();

    Evaluator ev(expression, unitsAlive);
    auto cond = ev.ParseCondition();
    return cond->eval(Vars);
}
