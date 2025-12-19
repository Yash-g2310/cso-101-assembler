// expression.cpp - Expression Evaluator for SIC/XE Assembler
// Evaluates expressions with relocatability tracking

#include "expression.h"
#include "utils.h"
#include <stdexcept>
#include <cctype>

using namespace std;

ExpressionEvaluator::ExpressionEvaluator(SymbolTable* st, int lc) 
    : symtab(st), locationCounter(lc) {}

void ExpressionEvaluator::setLocationCounter(int lc) {
        locationCounter = lc;
    }

ExpressionResult ExpressionEvaluator::evaluate(const string& expr) {
        string expression = trim(expr);
        
        // Handle special case: * (current location counter)
        if (expression == "*") {
            ExpressionResult result;
            result.value = locationCounter;
            result.relocatable = true;
            result.isExternal = false;
            return result;
        }
        
        // Handle simple number
        if (isNumber(expression)) {
            ExpressionResult result;
            result.value = stoi(expression);
            result.relocatable = false;
            result.isExternal = false;
            return result;
        }
        
        // Handle simple symbol
        if (isValidSymbol(toUpper(expression))) {
            return evaluateSymbol(toUpper(expression));
        }
        
        // Handle expression with operators
        return evaluateComplex(expression);
}

ExpressionResult ExpressionEvaluator::evaluateSymbol(const string& symbol) {
        ExpressionResult result;
        
        try {
            result.value = symtab->getValue(symbol);
            result.relocatable = symtab->isRelocatable(symbol);
            result.isExternal = symtab->isExternal(symbol);
            if (result.isExternal) {
                result.externalSymbol = symbol;
            }
        } catch (...) {
            throw runtime_error("Undefined symbol: " + symbol);
        }
        
        return result;
}

ExpressionResult ExpressionEvaluator::evaluateComplex(const string& expr) {
        // Parse expression for +, -, *, /
        vector<string> terms;
        vector<char> operators;
        
        string current;
        bool expectOperator = false;
        
        for (size_t i = 0; i < expr.length(); i++) {
            char c = expr[i];
            
            if (c == ' ' || c == '\t') continue;
            
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                if (i == 0 || !expectOperator) {
                    // Unary operator or start of expression
                    if (c == '-' || c == '+') {
                        current += c;
                        continue;
                    }
                }
                
                if (!current.empty()) {
                    terms.push_back(trim(current));
                    current.clear();
                }
                operators.push_back(c);
                expectOperator = false;
            } else {
                current += c;
                expectOperator = true;
            }
        }
        
        if (!current.empty()) {
            terms.push_back(trim(current));
        }
        
        // Evaluate terms
        if (terms.empty()) {
            throw runtime_error("Invalid expression: " + expr);
        }
        
        ExpressionResult result = evaluateTerm(terms[0]);
        
        for (size_t i = 0; i < operators.size() && i + 1 < terms.size(); i++) {
            ExpressionResult nextTerm = evaluateTerm(terms[i + 1]);
            
            switch (operators[i]) {
                case '+':
                    result.value += nextTerm.value;
                    // rel + abs = rel, abs + abs = abs
                    result.relocatable = result.relocatable || nextTerm.relocatable;
                    if (nextTerm.isExternal) {
                        result.isExternal = true;
                        result.externalSymbol = nextTerm.externalSymbol;
                    }
                    break;
                    
                case '-':
                    result.value -= nextTerm.value;
                    // rel - rel = abs, rel - abs = rel
                    if (result.relocatable && nextTerm.relocatable) {
                        result.relocatable = false;
                    }
                    break;
                    
                case '*':
                    result.value *= nextTerm.value;
                    // Only abs * abs = abs
                    if (result.relocatable || nextTerm.relocatable) {
                        throw runtime_error("Cannot multiply relocatable values");
                    }
                    break;
                    
                case '/':
                    if (nextTerm.value == 0) {
                        throw runtime_error("Division by zero");
                    }
                    result.value /= nextTerm.value;
                    // Only abs / abs = abs
                    if (result.relocatable || nextTerm.relocatable) {
                        throw runtime_error("Cannot divide relocatable values");
                    }
                    break;
            }
        }
        
        return result;
}

ExpressionResult ExpressionEvaluator::evaluateTerm(const string& term) {
        string t = trim(term);
        
        // Handle * (current location)
        if (t == "*") {
            ExpressionResult result;
            result.value = locationCounter;
            result.relocatable = true;
            result.isExternal = false;
            return result;
        }
        
        // Handle number
        if (isNumber(t)) {
            ExpressionResult result;
            result.value = stoi(t);
            result.relocatable = false;
            result.isExternal = false;
            return result;
        }
        
        // Handle symbol
        if (isValidSymbol(toUpper(t))) {
            return evaluateSymbol(toUpper(t));
        }
        
        throw runtime_error("Invalid term in expression: " + t);
}
