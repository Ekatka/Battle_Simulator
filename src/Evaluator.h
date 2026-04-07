#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <memory>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <memory> 
#include <sstream>
#include <limits>
#include <vector>
#include <unordered_map>
#include <random>
#include "Unit.h"

using namespace std;
using VarsMap = unordered_map<string, int>;
using val_t = int;

///@brief Abstract node class, each has a function to evaluate itself
///@details the expression is processed recursively into a tree of nodes and each node evaluates itself
class AbstractNode {
public:
    ///@brief Evaluate the node
    ///@param Vars Map of variables and their values
    ///@return Value of the node
    virtual val_t eval(VarsMap& Vars) const = 0;
    virtual ~AbstractNode() = default;
};
///@brief Abstract boolean node class, has a function to evaluate itself
/// @details used for to evaluate comparisons
class AbstractBoolNode {
public:
    ///@brief Evaluate the node
    ///@param Vars Map of variables and their values
    ///@return bool value of the node
    virtual bool eval(VarsMap& Vars) const = 0;
    virtual ~AbstractBoolNode() = default;
};

using owner_ptr_t = unique_ptr<AbstractNode>;
using bool_ptr = unique_ptr<AbstractBoolNode>;
///@brief Evaluator class, parses the expression and evaluates it
class Evaluator {
public:
    /// @brief Constructor for Evaluator
    /// @param exprToParse Expression string to parse
    /// @param unitsAlive Vector of units alive for function evaluation
    Evaluator(const string& exprToParse, const vector<int>& unitsAlive);
    ///@brief Parse the expression
    void parse();                     
    ///@brief Parse the condition
    ///@details Parses a boolean condition recursively. Supports logical operators and, or, not and comparisons.
    ///@return Pointer to the root of the boolean expression tree
    bool_ptr ParseCondition();       
    /// @brief Evaluate the expression
    /// @param Vars Map of variables and their values
    /// @return Value of the evaluated expression
    val_t eval(VarsMap& Vars);
    /// @brief Helper function to find unit by name, handling GET_ prefix and case conversion
    /// @param name - the name (may have GET_ prefix and be in any case)
    /// @return the unit if found, otherwise nullptr
    static const Unit* findUnitByNameForEvaluator(const std::string& name);

private:
    ///@brief String stream to parse the expression
    unique_ptr<istringstream> s_;
    ///@brief Next character to parse
    char next_;
    ///@brief Current character to parse
    char cur_;
    ///@brief Root node of the expression
    owner_ptr_t root = nullptr;
    ///@brief Vector of units alive
    const vector<int>& unitsAlive;

    // parse functions
    owner_ptr_t ParseA();   
    owner_ptr_t ParseM();   
    owner_ptr_t ParseT();   
    bool_ptr ParseOr();
    bool_ptr ParseAnd();
    bool_ptr ParseLast();
    bool_ptr ParseComparison();
    ///@brief Get the next character, but don't process it - skips whitespace
    char next();
    ///@brief process the current character
    void eat();
    ///@brief process the identifier
    string eatIdentifier();
    ///@brief process the number
    val_t eatNumber();
    /// @brief Get the count of units by name
    /// @param name Unit name
    /// @param unitsAlive Vector of units alive
    /// @return Count of units of the specified type
    int UnitCountByName(const std::string& name, const std::vector<int>& unitsAlive);
};

///@brief Not node class, returns the negation of the expression
class NotNode : public AbstractBoolNode {
private:
    bool_ptr expr;
public:
    NotNode(bool_ptr&& e) : expr(move(e)) {}
    bool eval(VarsMap& Vars) const override {
        return !expr->eval(Vars);
    }
};
///@brief And node class
class AndNode : public AbstractBoolNode {
private:
    bool_ptr left_, right_;
public:
    AndNode(bool_ptr&& left, bool_ptr&& right) : left_(move(left)), right_(move(right)) {}
    bool eval(VarsMap& Vars) const override {
        return left_->eval(Vars) && right_->eval(Vars);
    }
};

///@brief Or node class
class OrNode : public AbstractBoolNode {
private:
    bool_ptr left_, right_; 
public:
    OrNode(bool_ptr&& left, bool_ptr&& right) : left_(move(left)), right_(move(right)) {}
    bool eval(VarsMap& Vars) const override {
        return left_->eval(Vars) || right_->eval(Vars);
    }
};

///@brief Compare node class, returns the result of the comparison of the two expressions
class CompareNode : public AbstractBoolNode {
private:
    owner_ptr_t left_, right_;
    string op_;
public:
    CompareNode(owner_ptr_t&& left, owner_ptr_t&& right, const string& op) : left_(move(left)), right_(move(right)), op_(op) {}
    bool eval(VarsMap& Vars) const override {
        val_t l = left_->eval(Vars);
        val_t r = right_->eval(Vars);
        if (op_ == "==") return l == r;
        if (op_ == "!=") return l != r;
        if (op_ == "<") return l < r;
        if (op_ == ">") return l > r;
        if (op_ == "<=") return l <= r;
        if (op_ == ">=") return l >= r;
        throw runtime_error("Invalid comparison: " + op_);
    }
};
///@brief addition node
class PlusNode: public AbstractNode{
private:
    owner_ptr_t left_, right_; 
public:
    PlusNode(owner_ptr_t&& left, owner_ptr_t&& right):
        left_(move(left)), right_(move(right))
        {}   
    val_t eval(VarsMap& Vars) const override{
        val_t value = left_->eval(Vars) + right_->eval(Vars);
        return value;
    }
};
///@brief subtraction node
class MinusNode : public AbstractNode{
private:
    owner_ptr_t left_, right_; 
public:
    MinusNode(owner_ptr_t&& left, owner_ptr_t&& right):
        left_(move(left)), right_(move(right))
        {}   
    val_t eval(VarsMap& Vars) const override{
        val_t value = left_->eval(Vars) - right_->eval(Vars);
        return value;
    }
};
///@brief multiplication node
class TimesNode : public AbstractNode{
private:
    owner_ptr_t left_, right_;
public:
    TimesNode(owner_ptr_t&& left, owner_ptr_t&& right): left_(move(left)), right_(move(right)){}
    val_t eval(VarsMap& Vars) const override{
        val_t value = left_->eval(Vars) * right_->eval(Vars);
        return value;
    }
};
///@brief division node
class DivideNode: public AbstractNode{
private:
    owner_ptr_t left_, right_;
public:
    DivideNode(owner_ptr_t&& left, owner_ptr_t&& right): left_(move(left)), right_(move(right)){}
    val_t eval(VarsMap& Vars) const override{
        val_t rightv = right_->eval(Vars);
        if (rightv == 0){
            throw runtime_error("Zero division");  
        }
        val_t value = left_->eval(Vars) / right_->eval(Vars);
        return value;
    }
};
///@brief constant node
class constNode : public AbstractNode{
private:
    val_t value;
public:
    constNode(val_t k) : value(k) {}
    val_t eval(VarsMap& Vars) const override{
        return value;
    }
};
///@brief function node, either returns a value that is in the Vars or returns the number of units alive
class FunctionNode : public AbstractNode{
private:
    string functionName;
    const vector<int>& unitsAlive;
public:
    FunctionNode(const string& name, const vector<int>& unitsAlive_) : functionName(name), unitsAlive(unitsAlive_){}
    val_t eval(VarsMap& Vars) const override {
        const Unit* unit = Evaluator::findUnitByNameForEvaluator(functionName);
        if (unit) {
            return unitsAlive.at(unit->getPosition());
        }
        if (Vars.find(functionName) == Vars.end()) {
            throw runtime_error("Function not found: " + functionName);
        }
        return Vars[functionName];
    }
};
/// @brief Looks up the variable name in the Vars map and returns its value
class VarNode : public AbstractNode{
private:
    string varName;
public:
    VarNode(const string& name) : varName(name) {}
    val_t eval(VarsMap& Vars) const override{ 
        if (Vars.find(varName) == Vars.end()) {
            throw runtime_error("Variable not found: " + varName);
        }
        return Vars[varName];
    }
};

/// @brief Generates a random integer in the range [min, max] (inclusive), throws runtime_error if min > max.
class RandNode : public AbstractNode{
private:
    owner_ptr_t minNode, maxNode;
public:
    RandNode(owner_ptr_t min, owner_ptr_t max) : minNode(move(min)), maxNode(move(max)) {}
    val_t eval(VarsMap& Vars) const override {
        val_t min = minNode->eval(Vars);
        val_t max = maxNode->eval(Vars);
        if (min > max) {
            throw runtime_error("Invalid range for random number");
        }
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(min, max);
        return dis(gen);
    }
};



#endif // EVALUATOR_H