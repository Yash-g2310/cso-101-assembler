#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// Symbol structure
struct Symbol {
    string name;
    int address;            // Location where symbol is defined (LOCCTR value)
    int value;              // Actual value (may differ for EQU expressions)
    string csect;           // Control section name
    bool relocatable;
    bool isExternal;        // External reference
    bool isDefined;         // External definition
    bool isAbsolute;        // Absolute symbol (from EQU with absolute expression)
};

// Symbol Table Class
class SymbolTable {
private:
    unordered_map<string, Symbol> symbols;
    string currentCSECT;
    string formatHex(int value, int width) const;

public:
    SymbolTable();
    
    void setCurrentCSECT(const string& csect);
    string getCurrentCSECT() const;
    
    bool insert(const string& name, int address, int value, bool relocatable = true, bool isAbsolute = false);
    bool insert(const string& name, int value, bool relocatable = true);
    
    // Update symbol value (for EQU where value differs from address)
    bool updateValue(const string& name, int value, bool relocatable, bool isAbsolute);
    
    bool contains(const string& name) const;
    bool containsInAnyCSECT(const string& name) const;
    
    Symbol getSymbol(const string& name) const;
    int getAddress(const string& name) const;
    int getValue(const string& name) const;
    
    bool isRelocatable(const string& name) const;
    bool isAbsolute(const string& name) const;
    bool isExternal(const string& name) const;
    bool isDefined(const string& name) const;
    
    void markAsExternal(const string& name);
    void markAsDefined(const string& name);
    
    vector<Symbol> getSymbolsByCSECT(const string& csect) const;
    vector<string> getExternalRefs(const string& csect) const;
    vector<string> getExternalDefs(const string& csect) const;
    
    void writeToFile(const string& filename) const;
};

#endif // SYMBOL_TABLE_H
