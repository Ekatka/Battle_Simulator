#include "Evaluator.h"
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <algorithm>

using namespace std;
Evaluator::Evaluator(const string& exprToParse, const vector<int>& unitsAlive_)
    : s_(make_unique<istringstream>(exprToParse)), next_(0), cur_(0), root(nullptr), unitsAlive(unitsAlive_) {}

        
///@brief parsing the expression either as a condition or an expression
void Evaluator::parse() {
    root = ParseA();
}
/// @brief Parsing the condition, starting with ParseOr
/// @return Pointer to the root of the boolean expression tree
bool_ptr Evaluator::ParseCondition() {
    return ParseOr();
}   
/// @brief Evaluating from the root
/// @param Vars Map of variables and their values
/// @return Value of the evaluated expression
val_t Evaluator::eval(VarsMap& Vars) {
    if (!root) throw runtime_error("Expression not parsed");
    return root->eval(Vars);
}

/// @brief Parsing individual terms and parentheses
/// @details Handles unary minus, parentheses, numbers, variables, functions, and RAND() calls
/// @return Pointer to the parsed term node
owner_ptr_t Evaluator::ParseT() {
    owner_ptr_t left;
    if (next() == '-') {
        eat();
        left = ParseT();
        owner_ptr_t zero = make_unique<constNode>(0);
        left = make_unique<MinusNode>(move(zero), move(left));
    } else if (next() == '(') {
        eat();
        left = ParseA();
        if (next() != ')') throw runtime_error("')' expected.");
        eat();
    } else if (isdigit(next())) {
        val_t value = eatNumber();
        left = make_unique<constNode>(value);
    } else {
        // next() is not a digit or '(', so it must be an variable or function
        string ident = eatIdentifier();
        if (ident == "RAND") {
            if (next() != '(') throw runtime_error("Missing '(' after RAND");
            eat();
            auto minArg = ParseA();
            if (next() != ',') throw runtime_error("Missing ',' in RAND");
            eat();
            auto maxArg = ParseA();
            if (next() != ')') throw runtime_error("Missing ')' after RAND arguments");
            eat();
            left = make_unique<RandNode>(move(minArg), move(maxArg));
        } else if (next() == '(') {
            // identifier is not RAND, but has ( after it, so it is a function
            eat();
            if (next() != ')') throw runtime_error("Missing ')' after Function");
            eat();
            left = make_unique<FunctionNode>(ident, unitsAlive);
        } else {
            left = make_unique<VarNode>(ident);
        }
    }
    return left;
}
///@brief parsing multiplication and division
owner_ptr_t Evaluator::ParseM() {
    owner_ptr_t left = ParseT();
    while (next() == '*' || next() == '/') {
        char op = next();
        eat();
        owner_ptr_t right = ParseT();
        if (op == '*')
            left = make_unique<TimesNode>(move(left), move(right));
        else
            left = make_unique<DivideNode>(move(left), move(right));
    }
    return left;
}
///@brief parsing addition and subtraction
owner_ptr_t Evaluator::ParseA() {
    owner_ptr_t left = ParseM();
    while (next() == '+' || next() == '-') {
        char op = next();
        eat();
        owner_ptr_t right = ParseM();
        if (op == '+')
            left = make_unique<PlusNode>(move(left), move(right));
        else
            left = make_unique<MinusNode>(move(left), move(right));
    }
    return left;
}
///@brief parsing logical OR
bool_ptr Evaluator::ParseOr() {
    auto left = ParseAnd();
    while (next() == '|') {
        eat();
        if (next() != '|') throw runtime_error("Invalid operator: |");
        eat();
        auto right = ParseAnd();
        left = make_unique<OrNode>(move(left), move(right));
    }
    return left;
}
///@brief parsing logical AND
bool_ptr Evaluator::ParseAnd() {
    auto left = ParseLast();
    while (next() == '&') {
        eat();
        if (next() != '&') throw runtime_error("Invalid operator: &");
        eat();
        auto right = ParseLast();
        left = make_unique<AndNode>(move(left), move(right));
    }
    return left;
}
///@brief parsing what is left at after AND and OR
bool_ptr Evaluator::ParseLast() {
    if (next() == '!') {
        eat();
        auto expr = ParseLast();
        return make_unique<NotNode>(move(expr));
    }
    if (next() == '(') {
        eat();
        auto expr = ParseOr();
        if (next() != ')') throw runtime_error("Missing ')' after expression");
        eat();
        return expr;
    }
    return ParseComparison();
}
///@brief parsing comparison operators
bool_ptr Evaluator::ParseComparison() {
    auto left = ParseA();
    string op;
    if (next() == '<' || next() == '>' || next() == '=' || next() == '!') {
        op += next();
        eat();
        if (next() == '=') {
            op += next();
            eat();
        }
    }
    if (op.empty()) {
        op = "==";
        auto right = make_unique<constNode>(1);
        return make_unique<CompareNode>(move(left), move(right), op);

    }
    else if (op != "==" && op != "!=" && op != "<" && op != ">" && op != "<=" && op != ">=")
        throw runtime_error("Invalid comparison operator: " + op);
    auto right = ParseA();
    return make_unique<CompareNode>(move(left), move(right), op);
}
// see next symbol without removing it
char Evaluator::next() {
    next_ = s_->peek();
    while (next_ == ' ') {
        eat();
        next_ = s_->peek();
    }
    return next_;
}
// removing the current symbol
void Evaluator::eat() {
    s_->get(cur_);
}
//eat text while it is a symbol, number or '_'
string Evaluator::eatIdentifier() {
    string name;
    while (isalnum(next()) || next() == '_') {
        name += next();
        eat();
    }
    return name;
}
// eat text while it is a digit
val_t Evaluator::eatNumber() {
    string numStr;
    while (isdigit(next())) {
        numStr += next();
        eat();
    }
    return stoi(numStr);
}
const Unit* Evaluator::findUnitByNameForEvaluator(const std::string& name) {
    std::string processedName = name;
    
    // Remove "GET_" prefix if present (case-insensitive)
    if (processedName.length() > 4) {
        std::string prefix = processedName.substr(0, 4);
        std::transform(prefix.begin(), prefix.end(), prefix.begin(), ::toupper);
        if (prefix == "GET_") {
            processedName = processedName.substr(4);
        }
    }
    
    // Convert to proper case - first letter uppercase, rest lowercase
    if (!processedName.empty()) {
        std::string result;
        result += static_cast<char>(::toupper(processedName[0]));
        for (size_t i = 1; i < processedName.length(); ++i) {
            result += static_cast<char>(::tolower(processedName[i]));
        }
        processedName = result;
    }
    
    // Use the standard findUnitByName from Unit.h
    return findUnitByName(processedName);
}

int Evaluator::UnitCountByName(const std::string& name, const std::vector<int>& unitsAlive) {
    const Unit* unit = findUnitByNameForEvaluator(name);
    if (unit) {
        return unitsAlive.at(unit->getPosition());
    }
    throw std::runtime_error("Unknown unit count function: " + name);
}
