#ifndef LITERAL_TABLE_H
#define LITERAL_TABLE_H

#include <string>
#include <vector>

using namespace std;

// Literal structure
struct Literal {
    string name;        // =C'EOF' or =X'05'
    string value;       // Actual value
    int length;         // Length in bytes
    int address;        // Assigned address
    string csect;       // Control section
    bool assigned;      // Address assigned
};

// Literal Table Class
class LiteralTable {
private:
    vector<Literal> literals;
    string currentCSECT;
    
    bool parseLiteral(const string& literal, string& value, int& length);
    string charToHex(const string& str) const;
    string toUpper(const string& str) const;
    string formatHex(int value, int width) const;

public:
    LiteralTable();
    
    void setCurrentCSECT(const string& csect);
    string getCurrentCSECT() const;
    
    bool insert(const string& name);
    bool contains(const string& name) const;
    
    int getAddress(const string& name) const;
    int getLength(const string& name) const;
    
    void assignAddress(const string& name, int addr);
    vector<Literal> getUnassignedLiterals() const;
    vector<Literal> getAllLiterals() const;
    
    string getObjectCode(const string& name) const;
    void writeToFile(const string& filename) const;
};

#endif // LITERAL_TABLE_H
