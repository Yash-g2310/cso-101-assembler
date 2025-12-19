@echo off
REM Run script for SIC/XE Assembler on Windows

if not exist bin\assembler.exe (
    echo Error: Assembler not built. Run build.bat first.
    pause
    exit /b 1
)

echo.
echo ============================================
echo    SIC/XE Assembler - Run Script
echo ============================================
echo.
echo Assembling: input\comprehensive.asm
echo.

bin\assembler.exe input\comprehensive.asm

echo.
echo ============================================
echo Output Files Generated in 'output' directory:
echo ============================================
echo.
echo Object Files (one per CSECT):
echo   - PROG.obj      (Main program)
echo   - SUB.obj       (Subroutine section)
echo   - DATSEC.obj    (Data section)
echo   - object.obj    (Combined reference)
echo.
echo Other Files:
echo   - listing.lst   (Assembly listing with object code)
echo   - symtab.txt    (Symbol table)
echo   - littab.txt    (Literal table)
echo   - intermediate.txt (Intermediate file from Pass 1)
echo.
echo ============================================
echo.

pause
