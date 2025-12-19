#include "optab.h"
#include <stdexcept>
#include <iostream>
using namespace std;

OPTAB::OPTAB() {
        // Format 1 instructions (1 byte)
        instructions["FIX"] = {"FIX", 0xC4, 1};
        instructions["FLOAT"] = {"FLOAT", 0xC0, 1};
        instructions["HIO"] = {"HIO", 0xF4, 1};
        instructions["NORM"] = {"NORM", 0xC8, 1};
        instructions["SIO"] = {"SIO", 0xF0, 1};
        instructions["TIO"] = {"TIO", 0xF8, 1};

        // Format 2 instructions (2 bytes)
        instructions["ADDR"] = {"ADDR", 0x90, 2};
        instructions["CLEAR"] = {"CLEAR", 0xB4, 2};
        instructions["COMPR"] = {"COMPR", 0xA0, 2};
        instructions["DIVR"] = {"DIVR", 0x9C, 2};
        instructions["MULR"] = {"MULR", 0x98, 2};
        instructions["RMO"] = {"RMO", 0xAC, 2};
        instructions["SHIFTL"] = {"SHIFTL", 0xA4, 2};
        instructions["SHIFTR"] = {"SHIFTR", 0xA8, 2};
        instructions["SUBR"] = {"SUBR", 0x94, 2};
        instructions["SVC"] = {"SVC", 0xB0, 2};
        instructions["TIXR"] = {"TIXR", 0xB8, 2};

        // Format 3/4 instructions (3/4 bytes)
        instructions["ADD"] = {"ADD", 0x18, 3};
        instructions["ADDF"] = {"ADDF", 0x58, 3};
        instructions["AND"] = {"AND", 0x40, 3};
        instructions["COMP"] = {"COMP", 0x28, 3};
        instructions["COMPF"] = {"COMPF", 0x88, 3};
        instructions["DIV"] = {"DIV", 0x24, 3};
        instructions["DIVF"] = {"DIVF", 0x64, 3};
        instructions["J"] = {"J", 0x3C, 3};
        instructions["JEQ"] = {"JEQ", 0x30, 3};
        instructions["JGT"] = {"JGT", 0x34, 3};
        instructions["JLT"] = {"JLT", 0x38, 3};
        instructions["JSUB"] = {"JSUB", 0x48, 3};
        instructions["LDA"] = {"LDA", 0x00, 3};
        instructions["LDB"] = {"LDB", 0x68, 3};
        instructions["LDCH"] = {"LDCH", 0x50, 3};
        instructions["LDF"] = {"LDF", 0x70, 3};
        instructions["LDL"] = {"LDL", 0x08, 3};
        instructions["LDS"] = {"LDS", 0x6C, 3};
        instructions["LDT"] = {"LDT", 0x74, 3};
        instructions["LDX"] = {"LDX", 0x04, 3};
        instructions["LPS"] = {"LPS", 0xD0, 3};
        instructions["MUL"] = {"MUL", 0x20, 3};
        instructions["MULF"] = {"MULF", 0x60, 3};
        instructions["OR"] = {"OR", 0x44, 3};
        instructions["RD"] = {"RD", 0xD8, 3};
        instructions["RSUB"] = {"RSUB", 0x4C, 3};
        instructions["SSK"] = {"SSK", 0xEC, 3};
        instructions["STA"] = {"STA", 0x0C, 3};
        instructions["STB"] = {"STB", 0x78, 3};
        instructions["STCH"] = {"STCH", 0x54, 3};
        instructions["STF"] = {"STF", 0x80, 3};
        instructions["STI"] = {"STI", 0xD4, 3};
        instructions["STL"] = {"STL", 0x14, 3};
        instructions["STS"] = {"STS", 0x7C, 3};
        instructions["STSW"] = {"STSW", 0xE8, 3};
        instructions["STT"] = {"STT", 0x84, 3};
        instructions["STX"] = {"STX", 0x10, 3};
        instructions["SUB"] = {"SUB", 0x1C, 3};
        instructions["SUBF"] = {"SUBF", 0x5C, 3};
        instructions["TD"] = {"TD", 0xE0, 3};
        instructions["TIX"] = {"TIX", 0x2C, 3};
    instructions["WD"] = {"WD", 0xDC, 3};
}

bool OPTAB::contains(const string& mnemonic) const {
    return instructions.find(mnemonic) != instructions.end();
}

Instruction OPTAB::getInstruction(const string& mnemonic) const {
        auto it = instructions.find(mnemonic);
        if (it != instructions.end()) {
        return it->second;
    }
    throw runtime_error("Instruction not found: " + mnemonic);
}

int OPTAB::getOpcode(const string& mnemonic) const {
    return getInstruction(mnemonic).opcode;
}

int OPTAB::getFormat(const string& mnemonic) const {
    return getInstruction(mnemonic).format;
}