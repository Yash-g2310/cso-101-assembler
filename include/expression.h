#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <string>
#include <vector>
#include "symbol_table.h"

using namespace std;

// Expression evaluation result
struct ExpressionResult {
    int value;
    bool relocatable;
    bool isExternal;
    string externalSymbol;
};

// Expression Evaluator Class
class ExpressionEvaluator {
private:
    SymbolTable* symtab;
    int locationCounter;
    
    ExpressionResult evaluateSymbol(const string& symbol);
    ExpressionResult evaluateComplex(const string& expr);
    ExpressionResult evaluateTerm(const string& term);

public:
    ExpressionEvaluator(SymbolTable* st, int lc = 0);
    
    void setLocationCounter(int lc);
    ExpressionResult evaluate(const string& expr);
};

#endif // EXPRESSION_H
