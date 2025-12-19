#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <string>
#include <vector>
#include "optab.h"
#include "symbol_table.h"
#include "literal_table.h"
#include "pass1.h"
#include "pass2.h"

using namespace std;

class Assembler {
private:
    OPTAB* optab;
    SymbolTable* symtab;
    LiteralTable* littab;
    Pass1* pass1;
    Pass2* pass2;
    
    string inputFile;
    string outputDir;
    
    void printErrors(const vector<string>& errors);

public:
    Assembler(const string& input, const string& output = "output");
    ~Assembler();
    
    bool assemble();
};

#endif // ASSEMBLER_H
