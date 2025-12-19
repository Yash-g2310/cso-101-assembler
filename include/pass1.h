#ifndef PASS1_H
#define PASS1_H

#include <string>
#include <vector>
#include "optab.h"
#include "symbol_table.h"
#include "literal_table.h"

using namespace std;

// Source line structure
struct SourceLine {
    int lineNumber;
    string label;
    string opcode;
    string operand;
    string originalLine;
    string comment;
};

// Intermediate line structure
struct IntermediateLine {
    int address;
    string label;
    string opcode;
    string operand;
    string objectCode;
    int lineNumber;
    string csect;
};

// Pass 1 class
class Pass1 {
private:
    OPTAB* optab;
    SymbolTable* symtab;
    LiteralTable* littab;
    vector<IntermediateLine> intermediateCode;
    vector<string> errors;
    
    int locationCounter;
    int startAddress;
    int programLength;
    string programName;
    string currentCSECT;
    int baseRegister;
    bool baseSet;
    
    // Control section tracking
    struct CSECTInfo {
        string name;
        int startAddr;
        int length;
    };
    vector<CSECTInfo> csects;
    
    SourceLine parseLine(const string& line, int lineNum);
    bool processLine(const SourceLine& srcLine);
    bool handleDirective(const SourceLine& srcLine, IntermediateLine& iLine, bool extended);
    bool handleInstruction(const SourceLine& srcLine, IntermediateLine& iLine, bool extended);
    void assignLiterals();
    int calculateByteLength(const string& operand);
    void addError(int lineNum, const string& message);
    bool writeIntermediateFile(const string& filename);

public:
    Pass1(OPTAB* op, SymbolTable* st, LiteralTable* lt);
    
    bool processFile(const string& inputFile, const string& intermediateFile);
    vector<string> getErrors() const;
    int getProgramLength() const;
    string getProgramName() const;
    int getStartAddress() const;
    vector<CSECTInfo> getCSECTs() const;
};

#endif // PASS1_H
