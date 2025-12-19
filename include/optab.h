#ifndef OPTAB_H
#define OPTAB_H

#include <string>
#include <unordered_map>

using namespace std;

// Instruction structure
struct Instruction {
    string mnemonic;
    int opcode;
    int format;  // 1, 2, 3 (format 4 uses format 3 with + prefix)
};

// OPTAB Class - Operation Code Table
class OPTAB {
private:
    unordered_map<string, Instruction> instructions;

public:
    OPTAB();
    bool contains(const string& mnemonic) const;
    Instruction getInstruction(const string& mnemonic) const;
    int getOpcode(const string& mnemonic) const;
    int getFormat(const string& mnemonic) const;
};

#endif // OPTAB_H
