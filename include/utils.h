#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

using namespace std;

// String manipulation
string trim(const string& str);
string toUpper(const string& str);
vector<string> split(const string& str, char delimiter);

// Number checking and conversion
bool isNumber(const string& str);
bool isHexNumber(const string& str);
int hexToDecimal(const string& hex);
string decimalToHex(int value, int width = 0);
string formatHex(int value, int width);

// Symbol and identifier validation
bool isValidSymbol(const string& symbol);
bool isRegister(const string& str);
int getRegisterNumber(const string& reg);

// Comment and literal handling
string removeComment(const string& line);
bool isComment(const string& line);
bool isLiteral(const string& str);
string charToHex(const string& str);

// Operand parsing
struct OperandInfo {
    bool immediate = false;     // #
    bool indirect = false;      // @
    bool indexed = false;       // ,X
    bool extended = false;      // + prefix on instruction
    string operand;
};

OperandInfo parseOperand(const string& op);

#endif // UTILS_H
