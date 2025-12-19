// utils.cpp - Utility functions for SIC/XE Assembler
// String manipulation, number conversion, validation functions

#include "utils.h"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iomanip>

using namespace std;

// String trimming
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// Convert to uppercase
string toUpper(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

// Split string by delimiter
vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Check if string is a number
bool isNumber(const string& str) {
    if (str.empty()) return false;
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') start = 1;
    if (start >= str.length()) return false;
    
    for (size_t i = start; i < str.length(); i++) {
        if (!isdigit(str[i])) return false;
    }
    return true;
}

// Check if string is hexadecimal
bool isHexNumber(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isxdigit(c)) return false;
    }
    return true;
}

// Convert hexadecimal string to decimal
int hexToDecimal(const string& hex) {
    int result = 0;
    stringstream ss;
    ss << hex;
    ss >> std::hex >> result;
    return result;
}

// Convert decimal to hexadecimal string
string decimalToHex(int value, int width) {
    stringstream ss;
    ss << uppercase << hex;
    if (width > 0) {
        ss << setfill('0') << setw(width);
    }
    ss << value;
    return ss.str();
}

// Format hexadecimal with specific width
string formatHex(int value, int width) {
    stringstream ss;
    ss << uppercase << hex << setfill('0') << setw(width) << value;
    return ss.str();
}

// Check if valid symbol name
bool isValidSymbol(const string& symbol) {
    if (symbol.empty() || symbol.length() > 6) return false;
    if (!isalpha(symbol[0])) return false;
    for (char c : symbol) {
        if (!isalnum(c)) return false;
    }
    return true;
}

// Check if string is a register
bool isRegister(const string& str) {
    return str == "A" || str == "X" || str == "L" || str == "B" ||
           str == "S" || str == "T" || str == "F" || str == "PC" ||
           str == "SW";
}

// Get register number
int getRegisterNumber(const string& reg) {
    if (reg == "A") return 0;
    if (reg == "X") return 1;
    if (reg == "L") return 2;
    if (reg == "B") return 3;
    if (reg == "S") return 4;
    if (reg == "T") return 5;
    if (reg == "F") return 6;
    if (reg == "PC") return 8;
    if (reg == "SW") return 9;
    return -1;
}

// Remove comments from line
string removeComment(const string& line) {
    size_t pos = line.find('.');
    if (pos != string::npos) {
        return line.substr(0, pos);
    }
    return line;
}

// Check if line is comment
bool isComment(const string& line) {
    string trimmed = trim(line);
    return trimmed.empty() || trimmed[0] == '.';
}

OperandInfo parseOperand(const string& op) {
    OperandInfo info;
    string operand = trim(op);
    
    if (operand.empty()) {
        return info;
    }
    
    // Check for immediate addressing
    if (operand[0] == '#') {
        info.immediate = true;
        operand = operand.substr(1);
    }
    // Check for indirect addressing
    else if (operand[0] == '@') {
        info.indirect = true;
        operand = operand.substr(1);
    }
    
    // Check for indexed addressing
    size_t commaPos = operand.find(',');
    if (commaPos != string::npos) {
        string index = trim(operand.substr(commaPos + 1));
        if (toUpper(index) == "X") {
            info.indexed = true;
            operand = operand.substr(0, commaPos);
        }
    }
    
    info.operand = trim(operand);
    return info;
}

// Convert character constant to hex
string charToHex(const string& str) {
    string result;
    for (char c : str) {
        result += formatHex(static_cast<unsigned char>(c), 2);
    }
    return result;
}

// Validate and extract literal value
bool isLiteral(const string& str) {
    if (str.empty() || str[0] != '=') return false;
    if (str.length() < 4) return false;
    
    char type = str[1];
    if (type != 'C' && type != 'X' && type != 'c' && type != 'x') return false;
    if (str[2] != '\'' || str[str.length()-1] != '\'') return false;
    
    return true;
}
