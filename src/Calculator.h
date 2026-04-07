#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>
#include <unordered_map>
#include "Evaluator.h"
#include "StrategyContext.h"
using VarsMap = std::unordered_map<std::string, int>;

///@brief class that calculates value of expressions, holds evaluator, which parses it and is used to evaluate it
class Calculator {
private:
    Evaluator evaluator;
public:
    ///@brief Constructor for Calculator class
    Calculator();

    ///@brief Calculating the value of an expression
    ///@param expression String expression to calculate the value of
    ///@param Vars Map of variables and their values
    ///@param context Strategy context
    ///@return Value of the expression
    int CalculateValue(const std::string& expression, std::unordered_map<std::string, int>& Vars,
                      const StrategyContext& context);
    ///@brief Calculating the value of a condition
    ///@param expression String expression to calculate the value of
    ///@param Vars Map of variables and their values
    ///@param context Strategy context
    ///@return Value of the condition
    bool CalculateCondition(const std::string& expression, std::unordered_map<std::string, int>& Vars, const StrategyContext& context);

};

#endif // CALCULATOR_H