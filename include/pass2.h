#ifndef PASS2_H
#define PASS2_H

#include <string>
#include <vector>
#include "optab.h"
#include "symbol_table.h"
#include "literal_table.h"

using namespace std;

// Text record for object file
struct TextRecord {
    int startAddress;
    vector<string> objectCodes;
    int currentLength;
    
    TextRecord();
};

// Modification record
struct ModificationRecord {
    int address;      // Address to modify
    int length;       // Length in half-bytes
    string symbol;    // External symbol (optional)
    bool isAdd;       // true for +, false for -
};

// CSECT data structure
struct CSECTData {
    string name;
    int startAddress;
    int length;
    vector<string> defineRecords;
    vector<string> referRecords;
    vector<TextRecord> textRecords;
    vector<ModificationRecord> modRecords;
};

// Pass 2 class
class Pass2 {
private:
    OPTAB* optab;
    SymbolTable* symtab;
    LiteralTable* littab;
    vector<string> errors;
    
    string programName;
    int startAddress;
    int programLength;
    int baseRegister;
    bool baseSet;
    
    // Store all CSECTs
    vector<CSECTData> csects;
    CSECTData currentCSECT;
    
    vector<TextRecord> textRecords;
    vector<ModificationRecord> modRecords;
    vector<string> defineRecords;
    vector<string> referRecords;
    
    // Store listing lines for detailed output
    struct ListingLine {
        int lineNum;
        string address;
        string label;
        string opcode;
        string operand;
        string objectCode;
    };
    vector<ListingLine> listingLines;
    
    string generateObjectCode(int address, const string& label, const string& opcode, const string& operand);
    bool handleDirective(int address, const string& opcode, const string& operand);
    string generateFormat1(const string& opcode);
    string generateFormat2(const string& opcode, const string& operand);
    string generateFormat3(const string& opcode, const string& operand, int address);
    string generateFormat4(const string& opcode, const string& operand, int address);
    string generateByteCode(const string& operand);
    string generateWordCode(int address, const string& operand);
    void addTextRecord(TextRecord& record, int address, const string& objectCode);
    bool writeObjectFile(const string& filename);
    bool writeCSECTObjectFile(const CSECTData& csect, const string& filename);
    void writeCSECTToStream(const CSECTData& csect, ofstream& file);
    bool writeListingFile(const string& filename);
    void finalizeCurrentCSECT();
    void startNewCSECT(const string& name, int address);
    void addError(int lineNum, const string& message);
    void addError(const string& message);

public:
    Pass2(OPTAB* op, SymbolTable* st, LiteralTable* lt);
    
    bool processIntermediateFile(const string& intermediateFile, const string& objectFile, const string& listingFile);
    vector<string> getErrors() const;
    void setBaseRegister(int value);
    void setProgramLength(int length);
};

#endif // PASS2_H
