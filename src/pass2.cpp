// pass2.cpp - Pass 2 of SIC/XE Assembler
// Generates object code from intermediate file

#include "pass2.h"
#include "utils.h"
#include "expression.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

TextRecord::TextRecord() : startAddress(0), currentLength(0) {}

Pass2::Pass2(OPTAB* op, SymbolTable* st, LiteralTable* lt)
        : optab(op), symtab(st), littab(lt), startAddress(0),
          programLength(0), baseRegister(0), baseSet(false) {
        currentCSECT.name = "DEFAULT";
        currentCSECT.startAddress = 0;
}

bool Pass2::processIntermediateFile(const string& intermediateFile, const string& objectFile, const string& listingFile) {
        ifstream inFile(intermediateFile);
        if (!inFile.is_open()) {
            errors.push_back("ERROR: Cannot open intermediate file");
            return false;
        }
        
        string line;
        int lineNumber = 0;
        TextRecord currentTextRecord;
        bool firstLine = true;
        
        while (getline(inFile, line)) {
            lineNumber++;
            
            if (trim(line).empty()) continue;
            
            if (line.length() < 18) continue;  // Minimum length
            
            string addrStr = line.substr(0, 6);
            string label = line.substr(7, 10);
            string opcode = "";
            string operand = "";
            
            if (line.length() > 18) {
                opcode = line.substr(18, 10);
                if (line.length() > 29) {
                    operand = line.substr(29);
                }
            }
            
            // Trim all fields
            addrStr = trim(addrStr);
            label = trim(label);
            opcode = trim(opcode);
            operand = trim(operand);
            
            int address = stoi(addrStr, nullptr, 16);
            opcode = toUpper(opcode);
            
            // Handle first line (START/CSECT)
            if (firstLine) {
                if (opcode == "START" || opcode == "CSECT") {
                    startNewCSECT(label, address);
                    currentTextRecord.startAddress = address;
                    
                    // Add to listing
                    ListingLine listLine;
                    listLine.lineNum = lineNumber;
                    listLine.address = addrStr;
                    listLine.label = label;
                    listLine.opcode = opcode;
                    listLine.operand = operand;
                    listLine.objectCode = "";
                    listingLines.push_back(listLine);
                    
                    firstLine = false;
                    continue;
                }
            }
            
            // Handle subsequent CSECT directives
            if (opcode == "CSECT" && !firstLine) {
                // Finalize current text record before starting new CSECT
                if (!currentTextRecord.objectCodes.empty()) {
                    textRecords.push_back(currentTextRecord);
                }
                
                // Start new CSECT
                startNewCSECT(label, address);
                currentTextRecord = TextRecord();
                currentTextRecord.startAddress = address;
                
                // Add to listing
                ListingLine listLine;
                listLine.lineNum = lineNumber;
                listLine.address = addrStr;
                listLine.label = label;
                listLine.opcode = opcode;
                listLine.operand = operand;
                listLine.objectCode = "";
                listingLines.push_back(listLine);
                
                continue;
            }
            
            // Generate object code
            string objectCode = generateObjectCode(address, label, opcode, operand);
            
            // Add to listing
            ListingLine listLine;
            listLine.lineNum = lineNumber;
            listLine.address = addrStr;
            listLine.label = label;
            listLine.opcode = opcode;
            listLine.operand = operand;
            listLine.objectCode = objectCode;
            listingLines.push_back(listLine);
            
            if (!objectCode.empty()) {
                // Add to text record
                addTextRecord(currentTextRecord, address, objectCode);
            }
        }
        
        // Add final text record
        if (!currentTextRecord.objectCodes.empty()) {
            textRecords.push_back(currentTextRecord);
        }
        
        // Finalize the last CSECT
        finalizeCurrentCSECT();
        
        inFile.close();
        
        // Check if there were any errors during pass 2
        if (!errors.empty()) {
            return false;  // Don't write output files if errors exist
        }
        
        // Write object files (one per CSECT) and listing file
        return writeObjectFile(objectFile) && writeListingFile(listingFile);
}

void Pass2::finalizeCurrentCSECT() {
        if (currentCSECT.name.empty()) return;
        
        // Store current CSECT data
        currentCSECT.textRecords = textRecords;
        currentCSECT.modRecords = modRecords;
        currentCSECT.defineRecords = defineRecords;
        currentCSECT.referRecords = referRecords;
        currentCSECT.length = programLength;
        
        csects.push_back(currentCSECT);
}

void Pass2::startNewCSECT(const string& name, int address) {
        // Store previous CSECT
        finalizeCurrentCSECT();
        
        // Initialize new CSECT
        currentCSECT = CSECTData();
        currentCSECT.name = name.empty() ? "PROG" : name;
        currentCSECT.startAddress = address;
        
        // Reset current working data
        textRecords.clear();
        modRecords.clear();
        defineRecords.clear();
        referRecords.clear();
        
        // Update Pass2 state
        programName = currentCSECT.name;
        startAddress = address;
        symtab->setCurrentCSECT(currentCSECT.name);
        littab->setCurrentCSECT(currentCSECT.name);
}

vector<string> Pass2::getErrors() const {
        return errors;
}

void Pass2::setBaseRegister(int value) {
        baseRegister = value;
        baseSet = true;
}

void Pass2::setProgramLength(int length) {
        programLength = length;
}

void Pass2::addError(int lineNum, const string& message) {
        errors.push_back("Line " + to_string(lineNum) + ": " + message);
}

void Pass2::addError(const string& message) {
        errors.push_back(message);
}

string Pass2::generateObjectCode(int address, const string& label, const string& opcode, const string& operand) {
        // Handle BYTE directive
        if (opcode == "BYTE") {
            return generateByteCode(operand);
        }
        
        // Handle WORD directive
        if (opcode == "WORD") {
            return generateWordCode(address, operand);
        }
        
        // Handle other directives
        if (handleDirective(address, opcode, operand)) {
            return "";  // Directives don't generate object code
        }
        
        // Check for extended format
        bool extended = false;
        string actualOpcode = opcode;
        if (!opcode.empty() && opcode[0] == '+') {
            extended = true;
            actualOpcode = opcode.substr(1);
        }
        
        // Check if instruction exists
        if (!optab->contains(actualOpcode)) {
            return "";
        }
        
        int format = optab->getFormat(actualOpcode);
        
        // Generate based on format
        if (format == 1) {
            return generateFormat1(actualOpcode);
        } else if (format == 2) {
            return generateFormat2(actualOpcode, operand);
        } else if (format == 3) {
            if (extended) {
                return generateFormat4(actualOpcode, operand, address);
            } else {
                return generateFormat3(actualOpcode, operand, address);
            }
        }
        
        return "";
}

bool Pass2::handleDirective(int address, const string& opcode, const string& operand) {
        if (opcode == "START" || opcode == "END" || opcode == "CSECT") {
            return true;
        }
        
        if (opcode == "EXTDEF") {
            // Generate Define record
            vector<string> symbols = split(operand, ',');
            string record = "D";
            for (const string& sym : symbols) {
                string symbol = trim(toUpper(sym));
                record += symbol;
                // Pad to 6 characters
                record += string(6 - symbol.length(), ' ');
                int symValue = symtab->getValue(symbol);
                record += formatHex(symValue, 6);
            }
            defineRecords.push_back(record);
            return true;
        }
        
        if (opcode == "EXTREF") {
            // Generate Refer record
            vector<string> symbols = split(operand, ',');
            string record = "R";
            for (const string& sym : symbols) {
                string symbol = trim(toUpper(sym));
                record += symbol;
                record += string(6 - symbol.length(), ' ');
            }
            referRecords.push_back(record);
            return true;
        }
        
        if (opcode == "BASE") {
            baseSet = true;
            // Evaluate BASE operand
            ExpressionEvaluator evaluator(symtab, address);
            try {
                ExpressionResult result = evaluator.evaluate(operand);
                baseRegister = result.value;
            } catch (...) {
                // Error handled elsewhere
            }
            return true;
        }
        
        if (opcode == "NOBASE") {
            baseSet = false;
            baseRegister = 0;
            return true;
        }
        
        if (opcode == "BYTE") {
            return false; 
        }
        
        if (opcode == "WORD") {
            return false;
        }
        
        if (opcode == "RESB" || opcode == "RESW") {
            return true;  // No object code
        }
        
        if (opcode == "EQU" || opcode == "ORG" || opcode == "LTORG") {
            return true;
        }
        
        return false;
}

string Pass2::generateFormat1(const string& opcode) {
        int op = optab->getOpcode(opcode);
        return formatHex(op, 2);
}

string Pass2::generateFormat2(const string& opcode, const string& operand) {
        int op = optab->getOpcode(opcode);
        string objCode = formatHex(op, 2);
        
        // Parse registers
        vector<string> regs = split(operand, ',');
        
        int r1 = 0, r2 = 0;
        
        if (!regs.empty()) {
            string reg1 = trim(toUpper(regs[0]));
            if (isRegister(reg1)) {
                r1 = getRegisterNumber(reg1);
            } else if (isNumber(reg1)) {
                r1 = stoi(reg1);
            }
        }
        
        if (regs.size() > 1) {
            string reg2 = trim(toUpper(regs[1]));
            if (isRegister(reg2)) {
                r2 = getRegisterNumber(reg2);
            } else if (isNumber(reg2)) {
                r2 = stoi(reg2);
            }
        }
        
        objCode += formatHex((r1 << 4) | r2, 1);
        return objCode;
}

string Pass2::generateFormat3(const string& opcode, const string& operand, int address) {
        int op = optab->getOpcode(opcode);
        
        // nixbpe flags
        int n = 1, i = 1, x = 0, b = 0, p = 0, e = 0;
        int disp = 0;
        
        // Parse operand
        OperandInfo opInfo = parseOperand(operand);
        
        if (opInfo.immediate) {
            n = 0; i = 1;
        } else if (opInfo.indirect) {
            n = 1; i = 0;
        }
        
        if (opInfo.indexed) {
            x = 1;
        }
        
        // ERROR CHECK 1: Indexed addressing cannot be used with immediate or indirect
        if (opInfo.indexed && (opInfo.immediate || opInfo.indirect)) {
            addError("Invalid addressing mode: Indexed (X) cannot be used with immediate (#) or indirect (@)");
            return "";
        }
        
        // Calculate displacement
        if (!opInfo.operand.empty()) {
            int targetAddr = 0;
            bool isExternalRef = false;
            
            // Check if it's a literal
            if (isLiteral(opInfo.operand)) {
                try {
                    targetAddr = littab->getAddress(opInfo.operand);
                } catch (...) {
                    // ERROR CHECK 2: Undefined literal
                    addError("Undefined literal: " + opInfo.operand);
                    return "";
                }
            }
            // Check if it's a number
            else if (isNumber(opInfo.operand)) {
                disp = stoi(opInfo.operand);
                // ERROR CHECK 3: Immediate value out of range for 12 bits
                if (disp > 4095) {
                    addError("Immediate value out of range (max 4095): " + to_string(disp));
                    disp = disp & 0xFFF;  // Truncate anyway
                }
            }
            // It's a symbol
            else {
                try {
                    targetAddr = symtab->getValue(toUpper(opInfo.operand));
                    isExternalRef = symtab->isExternal(toUpper(opInfo.operand));
                } catch (...) {
                    // ERROR CHECK 4: Undefined symbol
                    addError("Undefined symbol: " + opInfo.operand);
                    return "";
                }
            }
            
            // Calculate displacement for PC-relative or Base-relative
            if (!opInfo.immediate || !isNumber(opInfo.operand)) {
                int pc = address + 3;  // PC points to next instruction
                disp = targetAddr - pc;
                
                // Check if PC-relative fits (-2048 to 2047)
                if (disp >= -2048 && disp <= 2047) {
                    p = 1;
                    // Handle negative displacement (backward reference)
                    if (disp < 0) {
                        disp = (disp & 0xFFF);  // 12-bit two's complement
                    }
                }
                // Try base-relative
                else if (baseSet) {
                    disp = targetAddr - baseRegister;
                    if (disp >= 0 && disp <= 4095) {
                        b = 1;
                    } else {
                        // ERROR CHECK 5: Displacement out of range even with base
                        addError("Displacement out of range for base-relative (0-4095): " + to_string(disp));
                        return "";
                    }
                } else {
                    // ERROR CHECK 6: PC-relative and Base-relative both fail, need Format 4
                    addError("Displacement out of range (" + to_string(disp) + 
                            ") - use Format 4 with + or set BASE register");
                    return "";
                }
            }
        } else {
            // No operand (e.g., RSUB)
            // For instructions with no operand, set n=1, i=1, but don't set p
            n = 1; i = 1;
            // x, b, p, e remain 0
        }
        
        // ERROR CHECK 7: e cannot be 1 in Format 3
        if (e == 1) {
            addError("Internal error: e=1 in Format 3 (should use Format 4)");
            return "";
        }
        
        // Build object code
        int nixbpe = (n << 5) | (i << 4) | (x << 3) | (b << 2) | (p << 1) | e;
        int byte1 = op | (nixbpe >> 4);
        int byte2 = ((nixbpe & 0x0F) << 4) | ((disp >> 8) & 0x0F);
        int byte3 = disp & 0xFF;
        
        string objCode = formatHex(byte1, 2) + formatHex(byte2, 2) + formatHex(byte3, 2);
        return objCode;
}

string Pass2::generateFormat4(const string& opcode, const string& operand, int address) {
        int op = optab->getOpcode(opcode);
        
        // nixbpe flags
        int n = 1, i = 1, x = 0, b = 0, p = 0, e = 1;
        int addr = 0;
        
        // Parse operand
        OperandInfo opInfo = parseOperand(operand);
        
        if (opInfo.immediate) {
            n = 0; i = 1;
        } else if (opInfo.indirect) {
            n = 1; i = 0;
        }
        
        if (opInfo.indexed) {
            x = 1;
        }
        
        // ERROR CHECK 8: Indexed addressing cannot be used with immediate or indirect (Format 4)
        if (opInfo.indexed && (opInfo.immediate || opInfo.indirect)) {
            addError("Invalid addressing mode: Indexed (X) cannot be used with immediate (#) or indirect (@)");
            return "";
        }
        
        // ERROR CHECK 9: In Format 4, b and p must be 0 when e=1
        if (e == 1 && (b != 0 || p != 0)) {
            addError("Invalid addressing mode: b and p must be 0 when e=1 (Format 4)");
            b = 0;
            p = 0;
        }
        
        // Get target address
        bool isExternalRef = false;
        bool isRelocatable = false;
        
        if (!opInfo.operand.empty()) {
            if (isLiteral(opInfo.operand)) {
                try {
                    addr = littab->getAddress(opInfo.operand);
                    // Literals are relocatable
                    isRelocatable = true;
                } catch (...) {
                    // ERROR CHECK 10: Undefined literal
                    addError("Undefined literal: " + opInfo.operand);
                    return "";
                }
            } else if (isNumber(opInfo.operand)) {
                addr = stoi(opInfo.operand);
                // Immediate numbers are absolute (not relocatable)
                isRelocatable = false;
                // ERROR CHECK 11: Address out of range for 20 bits
                if (addr > 0xFFFFF) {
                    addError("Address out of range for Format 4 (max 1048575): " + to_string(addr));
                    addr = addr & 0xFFFFF;  // Truncate anyway
                }
            } else {
                try {
                    addr = symtab->getValue(toUpper(opInfo.operand));
                    isExternalRef = symtab->isExternal(toUpper(opInfo.operand));
                    
                    // Check if symbol is relocatable
                    // Even with immediate addressing (#SYMBOL), if the symbol is relocatable,
                    // we need an M record because we're loading a relocatable address value
                    isRelocatable = symtab->isRelocatable(toUpper(opInfo.operand));
                    
                    if (isExternalRef) {
                        // Add modification record for external reference
                        ModificationRecord mod;
                        mod.address = address + 1;
                        mod.length = 5;  // 5 half-bytes (20 bits)
                        mod.symbol = toUpper(opInfo.operand);
                        mod.isAdd = true;
                        modRecords.push_back(mod);
                    } else if (isRelocatable) {
                        // Add modification record for relocatable symbol
                        // This includes both direct addressing (LDA SYMBOL) and 
                        // immediate addressing with symbols (LDA #SYMBOL)
                        ModificationRecord mod;
                        mod.address = address + 1;
                        mod.length = 5;  // 5 half-bytes (20 bits)
                        mod.symbol = "";  // Empty for internal relocation
                        mod.isAdd = true;
                        modRecords.push_back(mod);
                    }
                } catch (...) {
                    // ERROR CHECK 12: Undefined symbol
                    addError("Undefined symbol: " + opInfo.operand);
                    return "";
                }
            }
        }
        
        // Build object code
        int nixbpe = (n << 5) | (i << 4) | (x << 3) | (b << 2) | (p << 1) | e;
        int byte1 = op | (nixbpe >> 4);
        int byte2 = ((nixbpe & 0x0F) << 4) | ((addr >> 16) & 0x0F);
        int byte3 = (addr >> 8) & 0xFF;
        int byte4 = addr & 0xFF;
        
        string objCode = formatHex(byte1, 2) + formatHex(byte2, 2) + 
                        formatHex(byte3, 2) + formatHex(byte4, 2);
        return objCode;
}

string Pass2::generateByteCode(const string& operand) {
        if (operand.empty()) return "";
        
        if (operand[0] == 'C' || operand[0] == 'c') {
            // Character constant: C'...'
            size_t start = operand.find('\'');
            size_t end = operand.rfind('\'');
            if (start == string::npos || end == string::npos || start >= end) {
                return "";
            }
            string chars = operand.substr(start + 1, end - start - 1);
            string objCode = "";
            for (char c : chars) {
                objCode += formatHex((unsigned char)c, 2);
            }
            return objCode;
        } else if (operand[0] == 'X' || operand[0] == 'x') {
            // Hexadecimal constant: X'...'
            size_t start = operand.find('\'');
            size_t end = operand.rfind('\'');
            if (start == string::npos || end == string::npos || start >= end) {
                return "";
            }
            return operand.substr(start + 1, end - start - 1);
        }
        
        return "";
}

string Pass2::generateWordCode(int address, const string& operand) {
        if (operand.empty()) return "";
        
        // Evaluate expression
        ExpressionEvaluator evaluator(symtab, address);
        try {
            ExpressionResult result = evaluator.evaluate(operand);
            
            // If expression is relocatable, add modification record
            if (result.relocatable) {
                ModificationRecord mod;
                mod.address = address;
                mod.length = 6;  // 6 half-bytes (3 bytes) for WORD
                mod.symbol = "";
                mod.isAdd = true;
                modRecords.push_back(mod);
            }
            
            // If expression references external symbol, add modification record
            if (result.isExternal) {
                ModificationRecord mod;
                mod.address = address;
                mod.length = 6;  // 6 half-bytes (3 bytes) for WORD
                mod.symbol = result.externalSymbol;
                mod.isAdd = true;
                modRecords.push_back(mod);
            }
            
            // Generate 3-byte object code
            int value = result.value & 0xFFFFFF;  // 24 bits
            return formatHex(value, 6);
        } catch (...) {
            errors.push_back("ERROR: Invalid expression in WORD: " + operand);
            return "000000";
        }
}

void Pass2::addTextRecord(TextRecord& record, int address, const string& objectCode) {
        int objCodeLength = objectCode.length() / 2;  // Bytes
        
        // Check if we need to start a new record
        if (record.currentLength == 0) {
            record.startAddress = address;
        } else if (record.currentLength + objCodeLength > 30 || 
                   address != record.startAddress + record.currentLength) {
            // Save current record and start new one
            textRecords.push_back(record);
            record = TextRecord();
            record.startAddress = address;
        }
        
        record.objectCodes.push_back(objectCode);
        record.currentLength += objCodeLength;
}

bool Pass2::writeObjectFile(const string& filename) {
        // If only one CSECT, write to the specified file
        if (csects.size() == 1) {
            return writeCSECTObjectFile(csects[0], filename);
        }
        
        // Multiple CSECTs: write each to a separate file
        bool success = true;
        string baseDir = filename.substr(0, filename.find_last_of("/\\") + 1);
        
        for (const auto& csect : csects) {
            string csectFilename = baseDir + csect.name + ".obj";
            if (!writeCSECTObjectFile(csect, csectFilename)) {
                success = false;
            }
        }
        
        // Also write a combined file for reference
        if (success && csects.size() > 1) {
            ofstream file(filename);
            if (file.is_open()) {
                file << "# Combined object file for all CSECTs\n";
                file << "# Individual CSECT files: ";
                for (size_t i = 0; i < csects.size(); i++) {
                    if (i > 0) file << ", ";
                    file << csects[i].name << ".obj";
                }
                file << "\n\n";
                
                for (const auto& csect : csects) {
                    file << "# CSECT: " << csect.name << "\n";
                    file << "# ==========================================\n";
                    writeCSECTToStream(csect, file);
                    file << "\n";
                }
                file.close();
            }
        }
        
        return success;
}

bool Pass2::writeCSECTObjectFile(const CSECTData& csect, const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            errors.push_back("ERROR: Cannot create object file: " + filename);
            return false;
        }
        
        writeCSECTToStream(csect, file);
        file.close();
        return true;
}

void Pass2::writeCSECTToStream(const CSECTData& csect, ofstream& file) {
        // Header record
        file << "H" << left << setw(6) << setfill(' ') << csect.name
             << formatHex(csect.startAddress, 6)
             << formatHex(csect.length, 6) << endl;
        
        // Define records (with blank line before if any exist)
        if (!csect.defineRecords.empty()) {
            file << endl;
            for (const auto& record : csect.defineRecords) {
                file << record << endl;
            }
        }
        
        // Refer records (with blank line before if any exist)
        if (!csect.referRecords.empty()) {
            file << endl;
            for (const auto& record : csect.referRecords) {
                file << record << endl;
            }
        }
        
        // Text records (with blank line before)
        if (!csect.textRecords.empty()) {
            file << endl;
            for (const auto& record : csect.textRecords) {
                file << "T" << formatHex(record.startAddress, 6)
                     << formatHex(record.currentLength, 2);
                for (const auto& objCode : record.objectCodes) {
                    file << objCode;
                }
                file << endl;
            }
        }
        
        // Modification records (with blank line before if any exist)
        if (!csect.modRecords.empty()) {
            file << endl;
            for (const auto& mod : csect.modRecords) {
                file << "M" << formatHex(mod.address, 6)
                     << formatHex(mod.length, 2);
                if (!mod.symbol.empty()) {
                    file << (mod.isAdd ? "+" : "-") << mod.symbol;
                }
                file << endl;
            }
        }
        
        // End record (with blank line before)
        file << endl;
        file << "E" << formatHex(csect.startAddress, 6) << endl;
}

bool Pass2::writeListingFile(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            errors.push_back("ERROR: Cannot create listing file");
            return false;
        }
        
        // Header
        file << "SIC/XE Assembler - Listing File\n";
        file << "Program: " << programName << "\n";
        file << "================================\n\n";
        
        file << left;
        file << setw(5) << "LINE" << " "
             << setw(8) << "ADDRESS" << " "
             << setw(10) << "LABEL" << " "
             << setw(10) << "OPCODE" << " "
             << setw(15) << "OPERAND" << " "
             << "OBJECT CODE\n";
        file << string(70, '=') << "\n";
        
        // Output all listing lines
        for (const auto& line : listingLines) {
            // Format object code with spaces every 2 characters for readability
            string formattedObjCode = "";
            if (!line.objectCode.empty()) {
                for (size_t i = 0; i < line.objectCode.length(); i += 2) {
                    if (i > 0) formattedObjCode += " ";
                    formattedObjCode += line.objectCode.substr(i, 2);
                }
            }
            
            file << setw(5) << line.lineNum << " "
                 << setw(8) << line.address << " "
                 << setw(10) << line.label << " "
                 << setw(10) << line.opcode << " "
                 << setw(15) << line.operand << " "
                 << formattedObjCode << "\n";
        }
        
        file << "\n" << string(70, '=') << "\n";
        
        // Display program length (programLength is in decimal)
        file << setfill(' ') << "Program Length: " << dec << programLength 
             << " bytes (0x" << hex << uppercase << programLength << ")\n";
        
        file.close();
        return true;
}
