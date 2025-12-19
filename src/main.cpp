// main.cpp - Entry point for SIC/XE Assembler
// Command-line interface

#include "assembler.h"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: " << argv[0] << " <input_file> [output_directory]\n";
        cout << "\nExample:\n";
        cout << "  " << argv[0] << " program.asm\n";
        cout << "  " << argv[0] << " program.asm output\n";
        return 1;
    }
    
    string inputFile = argv[1];
    string outputDir = (argc >= 3) ? argv[2] : "output";
    
    try {
        Assembler assembler(inputFile, outputDir);
        
        if (assembler.assemble()) {
            return 0;  // Success
        } else {
            return 1;  // Assembly failed
        }
    }
    catch (const exception& e) {
        cerr << "\n[FATAL ERROR] " << e.what() << "\n";
        return 2;
    }
    catch (...) {
        cerr << "\n[FATAL ERROR] Unknown exception occurred\n";
        return 2;
    }
}
