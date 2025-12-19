#include "symbol_table.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

SymbolTable::SymbolTable() : currentCSECT("DEFAULT") {}

void SymbolTable::setCurrentCSECT(const string& csect) {
    currentCSECT = csect;
}

string SymbolTable::getCurrentCSECT() const {
    return currentCSECT;
}

bool SymbolTable::insert(const string& name, int address, int value, bool relocatable, bool isAbsolute) {
        string key = currentCSECT + ":" + name;
        
        if (symbols.find(key) != symbols.end()) {
            return false;  // Symbol already exists
        }
        
        Symbol sym;
        sym.name = name;
        sym.address = address;
        sym.value = value;
        sym.csect = currentCSECT;
        sym.relocatable = relocatable;
        sym.isExternal = false;
        sym.isDefined = false;
        sym.isAbsolute = isAbsolute;
        
    symbols[key] = sym;
    return true;
}

bool SymbolTable::insert(const string& name, int value, bool relocatable) {
    return insert(name, value, value, relocatable, !relocatable);
}

bool SymbolTable::updateValue(const string& name, int value, bool relocatable, bool isAbsolute) {
    string key = currentCSECT + ":" + name;
    auto it = symbols.find(key);
    
    if (it == symbols.end()) {
        return false;  // Symbol doesn't exist
    }
    
    // Update the value and flags
    it->second.value = value;
    it->second.relocatable = relocatable;
    it->second.isAbsolute = isAbsolute;
    
    return true;
}

bool SymbolTable::contains(const string& name) const {
    string key = currentCSECT + ":" + name;
    return symbols.find(key) != symbols.end();
}

bool SymbolTable::containsInAnyCSECT(const string& name) const {
        for (const auto& pair : symbols) {
            if (pair.second.name == name) {
                return true;
            }
        }
        return false;
    }

Symbol SymbolTable::getSymbol(const string& name) const {
        string key = currentCSECT + ":" + name;
        auto it = symbols.find(key);
        if (it != symbols.end()) {
            return it->second;
        }
        
        // Try to find in other control sections
        for (const auto& pair : symbols) {
            if (pair.second.name == name) {
                return pair.second;
            }
        }
        
        throw runtime_error("Symbol not found: " + name);
    }

int SymbolTable::getAddress(const string& name) const {
        return getSymbol(name).address;
    }

int SymbolTable::getValue(const string& name) const {
        return getSymbol(name).value;
    }

bool SymbolTable::isRelocatable(const string& name) const {
        return getSymbol(name).relocatable;
    }

bool SymbolTable::isAbsolute(const string& name) const {
        try {
            return getSymbol(name).isAbsolute;
        } catch (...) {
            return false;
        }
    }

bool SymbolTable::isExternal(const string& name) const {
        try {
            return getSymbol(name).isExternal;
        } catch (...) {
            return false;
        }
    }

bool SymbolTable::isDefined(const string& name) const {
        try {
            return getSymbol(name).isDefined;
        } catch (...) {
            return false;
        }
    }

void SymbolTable::markAsExternal(const string& name) {
        string key = currentCSECT + ":" + name;
        if (symbols.find(key) == symbols.end()) {
            // Create external reference symbol
            Symbol sym;
            sym.name = name;
            sym.address = 0;
            sym.value = 0;
            sym.csect = currentCSECT;
            sym.relocatable = true;
            sym.isExternal = true;
            sym.isDefined = false;
            sym.isAbsolute = false;
            symbols[key] = sym;
        } else {
            symbols[key].isExternal = true;
        }
    }

void SymbolTable::markAsDefined(const string& name) {
        string key = currentCSECT + ":" + name;
        if (symbols.find(key) != symbols.end()) {
            symbols[key].isDefined = true;
        }
    }

vector<Symbol> SymbolTable::getSymbolsByCSECT(const string& csect) const {
        vector<Symbol> result;
        for (const auto& pair : symbols) {
            if (pair.second.csect == csect) {
                result.push_back(pair.second);
            }
        }
        return result;
    }

vector<string> SymbolTable::getExternalRefs(const string& csect) const {
        vector<string> result;
        for (const auto& pair : symbols) {
            if (pair.second.csect == csect && pair.second.isExternal && !pair.second.isDefined) {
                result.push_back(pair.second.name);
            }
        }
        return result;
    }

vector<string> SymbolTable::getExternalDefs(const string& csect) const {
        vector<string> result;
        for (const auto& pair : symbols) {
            if (pair.second.csect == csect && pair.second.isDefined) {
                result.push_back(pair.second.name);
            }
        }
        return result;
    }

void SymbolTable::writeToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Cannot open file: " + filename);
        }
        
        file << left << setw(10) << "SYMBOL" 
             << setw(10) << "ADDRESS"
             << setw(10) << "VALUE" 
             << setw(12) << "CSECT"
             << setw(12) << "RELOCATABLE"
             << setw(10) << "EXTERNAL"
             << setw(10) << "DEFINED" << endl;
        file << string(74, '-') << endl;
        
        for (const auto& pair : symbols) {
            const Symbol& sym = pair.second;
            file << left << setw(10) << sym.name
                 << setw(10) << formatHex(sym.address, 4)
                 << setw(10) << formatHex(sym.value, 4)
                 << setw(12) << sym.csect
                 << setw(12) << (sym.relocatable ? "YES" : "NO")
                 << setw(10) << (sym.isExternal ? "YES" : "NO")
                 << setw(10) << (sym.isDefined ? "YES" : "NO") << endl;
        }
        
        file.close();
}

string SymbolTable::formatHex(int value, int width) const {
        stringstream ss;
        ss << uppercase << hex << setfill('0') << setw(width) << value;
        return ss.str();
}
