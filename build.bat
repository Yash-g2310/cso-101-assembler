@echo off
REM Build script for SIC/XE Assembler on Windows

echo ============================================
echo Building SIC/XE Assembler
echo ============================================
echo.

REM Create directories
if not exist obj mkdir obj
if not exist bin mkdir bin

REM Compile source files
echo Compiling source files...
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/main.cpp -o obj/main.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/assembler.cpp -o obj/assembler.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/pass1.cpp -o obj/pass1.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/pass2.cpp -o obj/pass2.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/symbol_table.cpp -o obj/symbol_table.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/literal_table.cpp -o obj/literal_table.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/optab.cpp -o obj/optab.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/expression.cpp -o obj/expression.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/utils.cpp -o obj/utils.o

echo.
echo Linking...
g++ -std=c++17 -o bin/assembler.exe obj/main.o obj/assembler.o obj/pass1.o obj/pass2.o obj/symbol_table.o obj/literal_table.o obj/optab.o obj/expression.o obj/utils.o

echo.
echo ============================================
echo Build complete! Executable: bin/assembler.exe
echo ============================================
echo.
echo To run the assembler:
echo   bin\assembler.exe input\program.asm
echo   bin\assembler.exe input\test.asm
echo   bin\assembler.exe input\comprehensive.asm
echo.

pause
