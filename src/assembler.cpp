// assembler.cpp - Main Assembler orchestrator class
// Coordinates Pass 1 and Pass 2

#include "assembler.h"
#include <iostream>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

Assembler::Assembler(const string& input, const string& output) 
        : inputFile(input), outputDir(output) {
        
        // Initialize tables
        optab = new OPTAB();
        symtab = new SymbolTable();
        littab = new LiteralTable();
        
        // Initialize passes
        pass1 = new Pass1(optab, symtab, littab);
        pass2 = new Pass2(optab, symtab, littab);
}

Assembler::~Assembler() {
        delete pass2;
        delete pass1;
        delete littab;
        delete symtab;
        delete optab;
}

bool Assembler::assemble() {
        cout << "==============================================\n";
        cout << "    SIC/XE Assembler - Two Pass Assembly    \n";
        cout << "==============================================\n\n";
        
        // Create output directory
        if (!fs::exists(outputDir)) {
            fs::create_directories(outputDir);
        }
        
        // File paths
        string intermediateFile = outputDir + "/intermediate.txt";
        string objectFile = outputDir + "/object.obj";
        string listingFile = outputDir + "/listing.lst";
        string symtabFile = outputDir + "/symtab.txt";
        string littabFile = outputDir + "/littab.txt";
        
        // Pass 1
        cout << "Starting Pass 1...\n";
        if (!pass1->processFile(inputFile, intermediateFile)) {
            cout << "\n[ERROR] Pass 1 failed!\n\n";
            printErrors(pass1->getErrors());
            return false;
        }
        
        cout << "Pass 1 completed successfully!\n";
        cout << "  Program Name: " << pass1->getProgramName() << "\n";
        cout << "  Start Address: " << hex << uppercase << pass1->getStartAddress() << "\n";
        cout << "  Program Length: " << pass1->getProgramLength() << " bytes\n";
        
        // Write symbol and literal tables
        cout << "\nWriting symbol table to: " << symtabFile << "\n";
        symtab->writeToFile(symtabFile);
        
        cout << "Writing literal table to: " << littabFile << "\n";
        littab->writeToFile(littabFile);
        
        // Pass 2
        cout << "\nStarting Pass 2...\n";
        pass2->setProgramLength(pass1->getProgramLength());
        if (!pass2->processIntermediateFile(intermediateFile, objectFile, listingFile)) {
            cout << "\n[ERROR] Pass 2 failed!\n\n";
            printErrors(pass2->getErrors());
            return false;
        }
        
        cout << "Pass 2 completed successfully!\n";
        cout << "\nOutput files generated:\n";
        cout << "  - Object code: " << objectFile << "\n";
        cout << "  - Listing file: " << listingFile << "\n";
        cout << "  - Symbol table: " << symtabFile << "\n";
        cout << "  - Literal table: " << littabFile << "\n";
        cout << "  - Intermediate: " << intermediateFile << "\n";
        
        cout << "\n==============================================\n";
        cout << "         Assembly completed successfully!\n";
        cout << "==============================================\n\n";
        
        return true;
}

void Assembler::printErrors(const vector<string>& errors) {
        if (errors.empty()) return;
        
        cout << "Errors found:\n";
        cout << "----------------------------------------\n";
        for (const auto& error : errors) {
            cout << "  " << error << "\n";
        }
        cout << "----------------------------------------\n";
}
