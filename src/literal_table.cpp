// literal_table.cpp - Literal Table Management for SIC/XE Assembler
// Manages literal constants and their addresses

#include "literal_table.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <algorithm>

using namespace std;

LiteralTable::LiteralTable() : currentCSECT("DEFAULT") {}

void LiteralTable::setCurrentCSECT(const string& csect) {
    currentCSECT = csect;
}

string LiteralTable::getCurrentCSECT() const {
    return currentCSECT;
}

bool LiteralTable::insert(const string& name) {
        // Check if literal already exists
        for (const auto& lit : literals) {
            if (lit.name == name && lit.csect == currentCSECT) {
                return true;  // Already exists
            }
        }
        
        Literal lit;
        lit.name = name;
        lit.csect = currentCSECT;
        lit.assigned = false;
        lit.address = 0;
        
        // Parse literal
        if (!parseLiteral(name, lit.value, lit.length)) {
            return false;
        }
        
    literals.push_back(lit);
    return true;
}

bool LiteralTable::contains(const string& name) const {
        for (const auto& lit : literals) {
            if (lit.name == name && lit.csect == currentCSECT) {
                return true;
            }
    }
    return false;
}

int LiteralTable::getAddress(const string& name) const {
        for (const auto& lit : literals) {
            if (lit.name == name && lit.csect == currentCSECT) {
                if (!lit.assigned) {
                    throw runtime_error("Literal address not assigned: " + name);
                }
                return lit.address;
            }
        }
    throw runtime_error("Literal not found: " + name);
}

int LiteralTable::getLength(const string& name) const {
        for (const auto& lit : literals) {
            if (lit.name == name && lit.csect == currentCSECT) {
                return lit.length;
            }
        }
    throw runtime_error("Literal not found: " + name);
}

void LiteralTable::assignAddress(const string& name, int addr) {
        for (auto& lit : literals) {
            if (lit.name == name && lit.csect == currentCSECT) {
                lit.address = addr;
                lit.assigned = true;
                return;
            }
        }
    throw runtime_error("Literal not found: " + name);
}

vector<Literal> LiteralTable::getUnassignedLiterals() const {
        vector<Literal> unassigned;
        for (const auto& lit : literals) {
            if (!lit.assigned && lit.csect == currentCSECT) {
                unassigned.push_back(lit);
            }
        }
    return unassigned;
}

vector<Literal> LiteralTable::getAllLiterals() const {
    return literals;
}

void LiteralTable::writeToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Cannot open file: " + filename);
        }
        
        file << left << setw(15) << "LITERAL" 
             << setw(15) << "VALUE" 
             << setw(8) << "LENGTH"
             << setw(10) << "ADDRESS"
             << setw(12) << "CSECT" << endl;
        file << string(60, '-') << endl;
        
        for (const auto& lit : literals) {
            file << left << setw(15) << lit.name
                 << setw(15) << lit.value
                 << setw(8) << lit.length
                 << setw(10) << (lit.assigned ? formatHex(lit.address, 4) : "N/A")
                 << setw(12) << lit.csect << endl;
        }
        
    file.close();
}

string LiteralTable::getObjectCode(const string& name) const {
        for (const auto& lit : literals) {
            if (lit.name == name && lit.csect == currentCSECT) {
                return lit.value;
            }
        }
    throw runtime_error("Literal not found: " + name);
}

bool LiteralTable::parseLiteral(const string& literal, string& value, int& length) {
        if (literal.length() < 4 || literal[0] != '=') {
            return false;
        }
        
        char type = toupper(literal[1]);
        if (literal[2] != '\'' || literal[literal.length()-1] != '\'') {
            return false;
        }
        
        string content = literal.substr(3, literal.length() - 4);
        
        if (type == 'C') {
            // Character literal
            value = charToHex(content);
            length = content.length();
            return true;
        } else if (type == 'X') {
            // Hexadecimal literal
            if (content.length() % 2 != 0) {
                content = "0" + content;  // Pad with leading zero
            }
            value = toUpper(content);
            length = content.length() / 2;
            return true;
        }
        
    return false;
}

string LiteralTable::charToHex(const string& str) const {
        stringstream ss;
        for (char c : str) {
            ss << uppercase << hex << setfill('0') << setw(2) 
               << static_cast<int>(static_cast<unsigned char>(c));
        }
    return ss.str();
}

string LiteralTable::toUpper(const string& str) const {
        string result = str;
        transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

string LiteralTable::formatHex(int value, int width) const {
        stringstream ss;
        ss << uppercase << hex << setfill('0') << setw(width) << value;
    return ss.str();
}
