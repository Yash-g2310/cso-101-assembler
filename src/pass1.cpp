// pass1.cpp - Pass 1 of SIC/XE Assembler
// Builds symbol table, assigns addresses, processes literals

#include "pass1.h"
#include "utils.h"
#include "expression.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

using namespace std;

Pass1::Pass1(OPTAB* op, SymbolTable* st, LiteralTable* lt) 
    : optab(op), symtab(st), littab(lt), locationCounter(0),
      startAddress(0), programLength(0), baseRegister(0), 
      baseSet(false), currentCSECT("DEFAULT") {}

bool Pass1::processFile(const string& inputFile, const string& intermediateFile) {
        ifstream inFile(inputFile);
        if (!inFile.is_open()) {
            errors.push_back("ERROR: Cannot open input file: " + inputFile);
            return false;
        }
        
        string line;
        int lineNumber = 0;
        bool started = false;
        bool hasEnd = false;
        
        while (getline(inFile, line)) {
            lineNumber++;
            
            // Skip comments and empty lines
            if (isComment(line)) continue;
            
            line = removeComment(line);
            if (trim(line).empty()) continue;
            
            SourceLine srcLine = parseLine(line, lineNumber);
            
            if (!started && toUpper(srcLine.opcode) != "START" && 
                toUpper(srcLine.opcode) != "CSECT") {
                errors.push_back("Line " + to_string(lineNumber) + 
                    ": ERROR - Program must start with START or CSECT");
                inFile.close();
                return false;
            }
            
            if (!processLine(srcLine)) {
                // Continue processing to find all errors
            }
            
            if (toUpper(srcLine.opcode) == "START" || toUpper(srcLine.opcode) == "CSECT") {
                started = true;
            }
            
            if (toUpper(srcLine.opcode) == "END") {
                hasEnd = true;
            }
        }
        
        inFile.close();
        
        // ERROR CHECK: Missing END directive
        if (!hasEnd) {
            errors.push_back("ERROR: Program missing END directive");
        }
        
        // Assign addresses to remaining literals at END
        assignLiterals();
        
        // Check if there were any errors during pass 1
        if (!errors.empty()) {
            return false;  // Don't write intermediate file if errors exist
        }
        
        // Write intermediate file
        return writeIntermediateFile(intermediateFile);
}

vector<string> Pass1::getErrors() const {
    return errors;
}

int Pass1::getProgramLength() const {
    return programLength;
}

string Pass1::getProgramName() const {
    return programName;
}

int Pass1::getStartAddress() const {
    return startAddress;
}

vector<Pass1::CSECTInfo> Pass1::getCSECTs() const {
    return csects;
}

SourceLine Pass1::parseLine(const string& line, int lineNum) {
        SourceLine srcLine;
        srcLine.lineNumber = lineNum;
        srcLine.originalLine = line;
        
        // Check if line starts with whitespace (no label)
        bool hasLabel = !line.empty() && !isspace(line[0]);
        
        istringstream iss(line);
        string token;
        
        if (hasLabel) {
            iss >> srcLine.label;
            srcLine.label = toUpper(srcLine.label);
        }
        
        iss >> srcLine.opcode;
        srcLine.opcode = toUpper(srcLine.opcode);
        
        // Get rest of line as operand
        string rest;
        getline(iss, rest);
        srcLine.operand = trim(rest);
        
        return srcLine;
}

bool Pass1::processLine(const SourceLine& srcLine) {
        // cout << "Processing line " << srcLine.lineNumber << ": " << srcLine.originalLine << endl;
        // cout.flush();  // Force flush
        
        IntermediateLine iLine;
        iLine.lineNumber = srcLine.lineNumber;
        iLine.label = srcLine.label;
        iLine.opcode = srcLine.opcode;
        iLine.operand = srcLine.operand;
        iLine.address = locationCounter;
        iLine.csect = currentCSECT;
        
        // Process label
        if (!srcLine.label.empty()) {
            if (!isValidSymbol(srcLine.label)) {
                addError(srcLine.lineNumber, "Invalid symbol name: " + srcLine.label);
                return false;
            }
            // cout << "Inserting symbol: " << srcLine.label << " at address: " << hex << locationCounter << dec << endl;
            // cout.flush();
            
            if (!symtab->insert(srcLine.label, locationCounter)) {
                addError(srcLine.lineNumber, "Duplicate symbol: " + srcLine.label);
                return false;
            }
            
        }
        
        // Process opcode
        string opcode = srcLine.opcode;
        bool extended = false;
        
        // Check for extended format (+)
        if (!opcode.empty() && opcode[0] == '+') {
            extended = true;
            opcode = opcode.substr(1);
        }
        
        // Check if it's an assembler directive
        if (handleDirective(srcLine, iLine, extended)) {
            intermediateCode.push_back(iLine);
            return true;
        }
        
        // Check if it's an instruction
        if (optab->contains(opcode)) {
            return handleInstruction(srcLine, iLine, extended);
        }
        
        addError(srcLine.lineNumber, "Invalid opcode: " + srcLine.opcode);
        return false;
}

bool Pass1::handleDirective(const SourceLine& srcLine, IntermediateLine& iLine, bool extended) {
        string directive = srcLine.opcode;
        if (extended) directive = "+" + directive;
        
        if (directive == "START") {
            if (!srcLine.operand.empty()) {
                // START operand is ALWAYS hexadecimal in SIC/XE
                try {
                    startAddress = stoi(srcLine.operand, nullptr, 16);
                } catch (...) {
                    addError(srcLine.lineNumber, "Invalid START address: " + srcLine.operand);
                    startAddress = 0;
                }
                locationCounter = startAddress;
            }
            programName = srcLine.label.empty() ? "PROG" : srcLine.label;
            currentCSECT = programName;
            symtab->setCurrentCSECT(currentCSECT);
            littab->setCurrentCSECT(currentCSECT);
            
            CSECTInfo csect;
            csect.name = currentCSECT;
            csect.startAddr = startAddress;
            csect.length = 0;
            csects.push_back(csect);
            
            return true;
        }
        
        if (directive == "END") {
            // Assign remaining literals
            assignLiterals();
            programLength = locationCounter - startAddress;
            if (!csects.empty()) {
                csects.back().length = locationCounter - csects.back().startAddr;
            }
            return true;
        }
        
        if (directive == "CSECT") {
            // Start new control section
            if (!csects.empty()) {
                csects.back().length = locationCounter - csects.back().startAddr;
            }
            
            currentCSECT = srcLine.label.empty() ? "CSECT" + to_string(csects.size()) : srcLine.label;
            symtab->setCurrentCSECT(currentCSECT);
            littab->setCurrentCSECT(currentCSECT);
            locationCounter = 0;
            
            CSECTInfo csect;
            csect.name = currentCSECT;
            csect.startAddr = 0;
            csect.length = 0;
            csects.push_back(csect);
            
            return true;
        }
        
        if (directive == "EXTDEF") {
            // External definitions
            vector<string> symbols = split(srcLine.operand, ',');
            for (const string& sym : symbols) {
                string symbol = trim(toUpper(sym));
                
                // ERROR CHECK: Validate symbol name
                if (!isValidSymbol(symbol)) {
                    addError(srcLine.lineNumber, "Invalid symbol name in EXTDEF: " + symbol);
                    continue;
                }
                
                // ERROR CHECK: Symbol already marked as external reference
                if (symtab->isExternal(symbol)) {
                    addError(srcLine.lineNumber, "Symbol '" + symbol + 
                        "' already declared in EXTREF - cannot be in EXTDEF");
                    continue;
                }
                
                symtab->markAsDefined(symbol);
            }
            return true;
        }
        
        if (directive == "EXTREF") {
            // External references
            vector<string> symbols = split(srcLine.operand, ',');
            for (const string& sym : symbols) {
                string symbol = trim(toUpper(sym));
                
                // ERROR CHECK: Validate symbol name
                if (!isValidSymbol(symbol)) {
                    addError(srcLine.lineNumber, "Invalid symbol name in EXTREF: " + symbol);
                    continue;
                }
                
                // ERROR CHECK: Symbol already exists in symbol table
                if (symtab->contains(symbol)) {
                    addError(srcLine.lineNumber, "Symbol '" + symbol + 
                        "' already defined in this CSECT - cannot be in EXTREF");
                    continue;
                }
                
                symtab->markAsExternal(symbol);
            }
            return true;
        }
        
        if (directive == "BYTE") {
            int length = calculateByteLength(srcLine.operand);
            if (length < 0) {
                addError(srcLine.lineNumber, "Invalid BYTE operand: " + srcLine.operand);
                return false;
            }
            locationCounter += length;
            return true;
        }
        
        if (directive == "WORD") {
            locationCounter += 3;
            return true;
        }
        
        if (directive == "RESB") {
            if (!isNumber(srcLine.operand)) {
                addError(srcLine.lineNumber, "RESB requires numeric operand");
                return false;
            }
            locationCounter += stoi(srcLine.operand);
            return true;
        }
        
        if (directive == "RESW") {
            if (!isNumber(srcLine.operand)) {
                addError(srcLine.lineNumber, "RESW requires numeric operand");
                return false;
            }
            locationCounter += 3 * stoi(srcLine.operand);
            return true;
        }
        
        if (directive == "EQU") {
            if (srcLine.label.empty()) {
                addError(srcLine.lineNumber, "EQU requires a label");
                return false;
            }
            
            ExpressionEvaluator evaluator(symtab, locationCounter);
            try {
                ExpressionResult result = evaluator.evaluate(srcLine.operand);
                
                if (!symtab->updateValue(srcLine.label, result.value, result.relocatable, !result.relocatable)) {
                    symtab->insert(srcLine.label, locationCounter, result.value, result.relocatable, !result.relocatable);
                }
            } catch (const exception& e) {
                addError(srcLine.lineNumber, "EQU error: " + string(e.what()));
                return false;
            }
            return true;
        }
        
        if (directive == "ORG") {
            if (srcLine.operand.empty()) {
                // ORG with no operand - reset to current max
                return true;
            }
            
            ExpressionEvaluator evaluator(symtab, locationCounter);
            try {
                ExpressionResult result = evaluator.evaluate(srcLine.operand);
                locationCounter = result.value;
            } catch (const exception& e) {
                addError(srcLine.lineNumber, "ORG error: " + string(e.what()));
                return false;
            }
            return true;
        }
        
        if (directive == "LTORG") {
            assignLiterals();
            return true;
        }
        
        if (directive == "BASE") {
            // Set base register (for base-relative addressing)
            baseSet = true;
            // Value will be resolved in pass 2
            return true;
        }
        
        if (directive == "NOBASE") {
            baseSet = false;
            baseRegister = 0;
            return true;
        }
        
        return false;  // Not a directive
}

bool Pass1::handleInstruction(const SourceLine& srcLine, IntermediateLine& iLine, bool extended) {
        string opcode = srcLine.opcode;
        if (extended) opcode = opcode.substr(1);
        
        int format = optab->getFormat(opcode);
        
        // Check for literals in operand
        if (!srcLine.operand.empty() && isLiteral(srcLine.operand)) {
            vector<string> parts = split(srcLine.operand, ',');
            string literal = trim(parts[0]);
            if (isLiteral(literal)) {
                littab->insert(literal);
            }
        }
        
        // Update location counter
        if (extended) {
            locationCounter += 4;  // Format 4
        } else {
            locationCounter += format;
        }
        
        intermediateCode.push_back(iLine);
        return true;
}

void Pass1::assignLiterals() {
        vector<Literal> unassigned = littab->getUnassignedLiterals();
        for (const auto& lit : unassigned) {
            littab->assignAddress(lit.name, locationCounter);
            locationCounter += lit.length;
        }
}

int Pass1::calculateByteLength(const string& operand) {
        if (operand.length() < 3) return -1;
        
        char type = toupper(operand[0]);
        if (operand[1] != '\'' || operand[operand.length()-1] != '\'') {
            return -1;
        }
        
        string content = operand.substr(2, operand.length() - 3);
        
        if (type == 'C') {
            return content.length();
        } else if (type == 'X') {
            return (content.length() + 1) / 2;
        }
        
        return -1;
}

void Pass1::addError(int lineNum, const string& message) {
        errors.push_back("Line " + to_string(lineNum) + ": " + message);
}

bool Pass1::writeIntermediateFile(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            errors.push_back("ERROR: Cannot create intermediate file: " + filename);
            return false;
        }
        
        for (const auto& line : intermediateCode) {
            // Format address as 6-digit hex
            stringstream addrStream;
            addrStream << hex << uppercase << setw(6) << setfill('0') << line.address;
            string addrStr = addrStream.str();
            
            // Write formatted line
            file << addrStr << " "
                 << setw(10) << left << setfill(' ') << line.label << " "
                 << setw(10) << line.opcode << " "
                 << line.operand << endl;
        }
        
        file.close();
        return true;
}
