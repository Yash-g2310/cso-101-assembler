# SIC/XE Two-Pass Assembler

A complete implementation of a Two-Pass Assembler for the Simplified Instructional Computer with eXtra Equipment (SIC/XE) architecture in C++. This assembler supports all SIC/XE features including multiple control sections, external linking, all addressing modes, and generates properly formatted object files.

---

## 📋 Table of Contents
- [Quick Start](#-quick-start)
- [Features](#-features)
- [Project Structure](#-project-structure)
- [How to Use](#-how-to-use)
- [Writing Assembly Code](#-writing-assembly-code)
- [Output Files](#-output-files)
- [What's Covered in comprehensive.asm](#-whats-covered-in-comprehensiveasm)
- [Error Handling](#️-error-handling)
- [Troubleshooting](#-troubleshooting)

---

## 🚀 Quick Start

### Prerequisites
- **Compiler:** g++ with C++17 support (MinGW on Windows, gcc on Linux/Mac)
- Check if installed: `g++ --version`
- If not, download MinGW: https://sourceforge.net/projects/mingw/

### Three Steps to Get Running

**1. Build the Assembler**
```batch
build.bat          # Windows
make              # Linux/Mac
```

**2. Test It Works**
```batch
run.bat           # Windows
./bin/assembler input/comprehensive.asm   # Linux/Mac
```

**3. Assemble Your Own Code**
```batch
bin\assembler.exe input\yourfile.asm      # Windows
./bin/assembler input/yourfile.asm        # Linux/Mac
```

**Check Results:** Output files appear in the `output/` directory!

---

## ✨ Features

This assembler implements the **complete SIC/XE specification** with:

### Addressing Modes (All 5)
- **Immediate** (`#operand`) - Load constant values
- **Direct** (`operand`) - Simple addressing  
- **Indirect** (`@operand`) - Load from address
- **Indexed** (`operand,X`) - Array access
- **Extended** (`+instruction`) - Format 4 with 20-bit addressing

### Instruction Formats (All 4)
- **Format 1** (1 byte) - No operands: `FIX`, `FLOAT`, `NORM`
- **Format 2** (2 bytes) - Register operations: `ADDR`, `CLEAR`, `TIXR`
- **Format 3** (3 bytes) - Standard instructions with PC/Base relative
- **Format 4** (4 bytes) - Extended format with absolute addressing

### Assembler Directives (15+)
`START`, `END`, `BYTE`, `WORD`, `RESB`, `RESW`, `EQU`, `ORG`, `BASE`, `NOBASE`, `LTORG`, `CSECT`, `EXTDEF`, `EXTREF`

### Advanced Features
✅ Literals (character and hexadecimal)  
✅ Expression evaluation with arithmetic  
✅ Multiple Control Sections (CSECT)  
✅ External references and linking  
✅ Relocatable code with modification records  
✅ BASE-relative addressing  

### Object File Records (All 6)
- **H** - Header (program name, start, length)
- **D** - Define (export symbols)
- **R** - Refer (import symbols)
- **T** - Text (object code)
- **M** - Modification (relocation info)
- **E** - End (execution start address)

---

## 📁 Project Structure

```
cso-project/
│
├── README.md              # This file
├── README_FIRST.txt       # Quick start for new users
├── GETTING_STARTED.md     # Beginner's guide
│
├── build.bat              # Build script (Windows)
├── run.bat                # Quick run script
├── Makefile               # Build for Linux/Mac
│
├── input/
│   └── comprehensive.asm  # Example showing ALL features
│
├── output/                # Generated files
│   ├── *.obj             # Object code (one per CSECT)
│   ├── listing.lst       # Assembly listing
│   ├── symtab.txt        # Symbol table
│   └── littab.txt        # Literal table
│
├── include/               # Header files
│   ├── assembler.h
│   ├── pass1.h
│   ├── pass2.h
│   ├── optab.h
│   ├── symbol_table.h
│   ├── literal_table.h
│   ├── expression.h
│   └── utils.h
│
├── src/                   # C++ source files
│   ├── main.cpp
│   ├── assembler.cpp
│   ├── pass1.cpp
│   ├── pass2.cpp
│   └── ... (9 files total)
│
├── bin/                   # Executable (after build)
└── obj/                   # Compiled objects
```

---

## 📖 How to Use

### Building the Assembler

**Windows:**
```batch
build.bat
```

**Linux/Mac:**
```bash
make
```

**Manual Build:**
```bash
g++ -std=c++17 -Iinclude -c src/*.cpp -O2
g++ -o bin/assembler obj/*.o
```

### Running the Assembler

**Basic Usage:**
```batch
bin\assembler.exe input\program.asm       # Windows
./bin/assembler input/program.asm         # Linux/Mac
```

**Example:** Test with the provided comprehensive program
```batch
run.bat                                   # Windows
./bin/assembler input/comprehensive.asm   # Linux/Mac
```

### What Happens?
1. **Pass 1:** Builds symbol table, assigns addresses
2. **Pass 2:** Generates object code and all output files
3. **Output:** Files created in `output/` directory

---

## 📝 Writing Assembly Code

### Basic Program Structure

```assembly
PROGNAME START   address          .Start of program

.Code section
LABEL    LDA     OPERAND          .Instructions go here
         STA     RESULT

.Data section  
OPERAND  WORD    100              .Data definitions
RESULT   RESW    1

         END     PROGNAME         .End with first executable instruction
```

### Common Instructions

```assembly
.Load and Store
LDA   ALPHA       .Load accumulator from ALPHA
LDB   BETA        .Load base register
LDX   INDEX       .Load index register
STA   GAMMA       .Store accumulator to GAMMA

.Arithmetic
ADD   NUM         .Add
SUB   NUM         .Subtract
MUL   NUM         .Multiply
DIV   NUM         .Divide

.Immediate Mode (constants)
LDA   #5          .Load constant 5
ADD   #10         .Add constant 10

.Indirect Mode
LDA   @PTR        .Load from address stored in PTR

.Indexed Mode (arrays)
LDA   TABLE,X     .Load from TABLE[X]

.Extended Format (Format 4)
+LDA  FARAWAY     .20-bit addressing
+JSUB ROUTINE     .Call distant subroutine

.Control Flow
J     LOOP        .Unconditional jump
JEQ   DONE        .Jump if equal
JLT   LOOP        .Jump if less than
JSUB  FUNC        .Call subroutine
RSUB              .Return from subroutine

.Register Operations (Format 2)
CLEAR A           .Clear accumulator
TIXR  X           .Test and increment index
ADDR  A,X         .Add registers
```

### Data Definition Directives

```assembly
.Word (3 bytes)
NUM     WORD    100        .Integer value
PTR     WORD    LABEL      .Address of LABEL

.Byte (character)
CH      BYTE    C'A'       .Single character (value 41 hex)
MSG     BYTE    C'HELLO'   .Character string

.Byte (hexadecimal)
HEX     BYTE    X'FF'      .Hex value
BYTES   BYTE    X'ABCDEF'  .Multiple hex bytes

.Reserve Space
BUFFER  RESB    100        .Reserve 100 bytes
ARRAY   RESW    10         .Reserve 10 words (30 bytes)
```

### Using Literals

```assembly
.Character Literals
LDA   =C'A'         .Load character 'A'
LDB   =C'HELLO'     .Load first 3 bytes of 'HELLO'

.Hexadecimal Literals
LDA   =X'FF'        .Load hex value FF
LDB   =X'123456'    .Load 3-byte hex value

.Force Literal Pool Generation
      LTORG         .Generate all pending literals here
```

### EQU Directive (Define Constants)

```assembly
.Simple Constants
MAXLEN  EQU     4096       .Define MAXLEN = 4096
THREE   EQU     3          .Define THREE = 3

.Expressions
HALF    EQU     MAXLEN/2   .HALF = 2048
SIZE    EQU     100*3      .SIZE = 300

.Use in Code
        LDA     #MAXLEN    .Load constant 4096
BUFFER  RESB    MAXLEN     .Reserve 4096 bytes
```

### ORG Directive (Change Location Counter)

```assembly
BUFFER  RESB    256        .Reserve 256 bytes starting at current LC

        ORG     BUFFER+100 .Set LC to BUFFER+100
MIDDLE  WORD    5          .This word is at offset 100 in BUFFER

        ORG     BUFFER+200 .Set LC to BUFFER+200  
END_BUF BYTE    C'END'     .At offset 200

        ORG                .Resume normal LC (after BUFFER)
```

### Multiple Control Sections (CSECT)

```assembly
.Main Program (CSECT 1)
PROG    START   0
        EXTDEF  MAIN,DATA1      .Export these symbols
        EXTREF  SUB1            .Import SUB1 from another CSECT

MAIN    +JSUB   SUB1            .Call external subroutine
DATA1   WORD    100
        END     MAIN

.Subroutine (CSECT 2)
SUB     CSECT
        EXTDEF  SUB1            .Export SUB1
        EXTREF  MAIN            .Import MAIN

SUB1    LDA     #10
        RSUB
        END
```

### BASE/NOBASE Directive

```assembly
        BASE    TABLE      .Set base register to TABLE address
        LDA     FARAWAY    .Can now use base-relative addressing
        NOBASE             .Disable base-relative addressing
```

---

## 📤 Output Files

After successful assembly, check the `output/` directory:

### 1. Object Files (`*.obj`)

**Single CSECT Program:**
- Creates `object.obj`

**Multiple CSECT Program:**
- `PROG.obj` - Main program CSECT
- `SUB.obj` - Subroutine CSECT
- `DATSEC.obj` - Data CSECT
- `object.obj` - Combined reference file

**Format:** Standard SIC/XE object file
```
HPROG  00000000012F        ← Header

DMAIN  000000DATA1 000070  ← Define exports

RSUB1  VAR1                ← Refer to imports

T000000140100050F206A...   ← Text records (object code)

M00000D05+VAR1             ← Modification records

E000000                    ← End record
```

### 2. Listing File (`listing.lst`)

Human-readable assembly listing with line numbers, addresses, and object codes:

```
LINE  ADDRESS  LABEL      OPCODE     OPERAND         OBJECT CODE
======================================================================
1     000000   PROG       START      0               
2     000000              EXTDEF     MAIN,DATA1      
3     000000              EXTREF     SUB1,VAR1       
4     000000   MAIN       LDA        #5              01 00 05
5     000003              STA        DATA1           0F 20 6A
6     000006              LDA        @PTR            02 20 6D
7     000009              LDB        TABLE,X         6B A0 6D
8     00000C              +LDA       VAR1            03 10 00 00
```

### 3. Symbol Table (`symtab.txt`)

All symbols with their addresses and types:

```
Symbol Table for CSECT: PROG
========================
MAIN        Address: 000000  (Relative)
DATA1       Address: 000070  (Relative)
TABLE       Address: 00006D  (Relative)
PTR         Address: 000076  (Relative)
```

### 4. Literal Table (`littab.txt`)

All literals with addresses and values:

```
Literal Table for CSECT: PROG
========================
=C'A'       Address: 00019B  Value: 41
=X'FF'      Address: 00019C  Value: FF
=C'TEST'    Address: 00019D  Value: 54455354
```

### 5. Intermediate File (`intermediate.txt`)

Pass 1 output (used internally by Pass 2):

```
000000 PROG       START      0
000000             EXTDEF     MAIN,DATA1
000000             EXTREF     SUB1,VAR1
000000 MAIN       LDA        #5
000003             STA        DATA1
```

---

## 🎯 What's Covered in comprehensive.asm

The included `input/comprehensive.asm` demonstrates **ALL assembler features**:

### ✅ All 5 Addressing Modes
```assembly
Line 7:  LDA   #5          → Immediate
Line 8:  STA   DATA1       → Direct
Line 9:  LDA   @PTR        → Indirect
Line 10: LDB   TABLE,X     → Indexed
Line 11: +LDA  VAR1        → Extended (Format 4)
```

### ✅ All 4 Instruction Formats
```assembly
Format 1 (1 byte):
  Line 12: FIX               → C4
  Line 13: FLOAT             → C0

Format 2 (2 bytes):
  Line 15: ADDR  A,X         → 90 1
  Line 17: CLEAR A           → B4 0

Format 3 (3 bytes):
  Line 21: ADD   DATA1       → 1B 20 4E
  Line 22: SUB   DATA2       → 1F 20 4E

Format 4 (4 bytes):
  Line 30: +JSUB SUB1        → 4B 10 00 00
  Line 31: +LDA  VAR1        → 03 10 00 00
```

### ✅ All Assembler Directives

**EQU Examples:**
```assembly
Line 4:  MAXLEN  EQU  4096        → Constant
Line 5:  HALF    EQU  MAXLEN/2    → Expression (2048)
Line 6:  THREE   EQU  3           → Simple constant
```

**ORG Examples:**
```assembly
Line 54: ORG     BUFFER+100       → Set LC to BUFFER+100
Line 55: MIDBUF  WORD  5          → Defined at 0x109
Line 56: ORG     BUFFER+200       → Set LC to BUFFER+200
Line 57: ENDBUF  BYTE  C'END'     → Defined at 0x16D
Line 58: ORG                      → Resume normal LC
```

**Data Directives:**
```assembly
Line 47: DATA1   WORD  100        → 00 00 64
Line 51: MSG     BYTE  C'HELLO WORLD' → 48 45 4C 4C 4F...
Line 52: HEX     BYTE  X'ABCDEF'  → AB CD EF
Line 50: TABLE   RESW  10         → Reserve 30 bytes
Line 53: BUFFER  RESB  256        → Reserve 256 bytes
```

**BASE/NOBASE:**
```assembly
Line 33: BASE    TABLE            → Enable base addressing
Line 34: LDA     FARAWAY          → Uses base register
Line 35: NOBASE                   → Disable base addressing
```

**Literals:**
```assembly
Line 36: LDA     =C'A'            → Character literal
Line 37: LDB     =X'FF'           → Hex literal
Line 38: LDT     =C'TEST'         → Multi-char literal
Line 46: LTORG                    → Force literal pool
```

### ✅ All 6 Object File Records

**Generated for comprehensive.asm:**

```
H Record: HPROG  000000000003
D Record: DMAIN  000000DATA1 000070DATA2 000073
R Record: RSUB1  VAR1  
T Record: T000000140100050F206A02206D6BA06D03100000C4C0C8901
M Record: M00000D05+VAR1
E Record: E000000
```

### ✅ Multiple Control Sections

The program has **3 CSECTs**, each generating its own object file:

1. **PROG** (Lines 1-62) → `PROG.obj`
   - Main program with all features
   
2. **SUB** (Lines 63-72) → `SUB.obj`
   - Subroutine control section
   
3. **DATSEC** (Lines 73-76) → `DATSEC.obj`
   - Data control section

### ✅ Expression Evaluation

```assembly
Line 5:  HALF    EQU  MAXLEN/2     → 2048 (arithmetic)
Line 49: PTR     WORD DATA1        → Relocatable address
Line 59: EXPR1   WORD THREE*10     → 30 (0x1E)
Line 60: EXPR2   WORD MAXLEN-100   → 3996 (0xF9C)
Line 61: ADDR1   WORD MAIN         → Relocatable (generates M record)
```

### Coverage Summary

| Feature | Count | Status |
|---------|-------|--------|
| Addressing Modes | 5/5 | ✅ Complete |
| Instruction Formats | 4/4 | ✅ Complete |
| Directives | 15+ | ✅ Complete |
| Object Records | 6/6 | ✅ Complete |
| Control Sections | 3 | ✅ Complete |
| Literals | 4+ | ✅ Complete |
| Expressions | 7+ | ✅ Complete |

**Result:** The comprehensive.asm file demonstrates **100% of assembler features**!

---

## 🔧 Troubleshooting

### Build Issues

**Error: "g++ not recognized"**
- **Solution:** Install MinGW (Windows) or gcc (Linux)
- Download: https://sourceforge.net/projects/mingw/
- Add to PATH environment variable

**Error: "Permission denied"**
- **Solution:** Run as administrator or check folder permissions

### Assembly Errors

**Error: "Undefined symbol 'ALPHA'"**
- **Cause:** Using a symbol before defining it
- **Solution:** Define the symbol with a label
  ```assembly
  LDA   ALPHA    ← ERROR if not defined
  ALPHA WORD 5   ← Define it
  ```

**Error: "Invalid opcode 'LOD'"**
- **Cause:** Misspelled instruction
- **Solution:** Check instruction spelling
  ```assembly
  LOD   NUM      ← Wrong
  LDA   NUM      ← Correct
  ```

**Error: "Duplicate symbol 'LOOP'"**
- **Cause:** Same label used twice
- **Solution:** Use unique labels
  ```assembly
  LOOP  LDA  NUM
  LOOP  ADD  #1   ← ERROR: Duplicate
  ```

**Error: "Invalid operand format"**
- **Cause:** Wrong addressing mode syntax
- **Solution:**
  ```assembly
  LDA   5        ← Wrong (looks for address 5)
  LDA   #5       ← Correct (load constant 5)
  ```

### Common Mistakes

❌ **Missing START/END:**
```assembly
LDA   NUM      ← Wrong: No START directive
```

✅ **Always use START/END:**
```assembly
PROG  START  0
      LDA    NUM
NUM   WORD   5
      END    PROG
```

❌ **Using undefined symbols:**
```assembly
LDA   BETA     ← ERROR if BETA undefined
```

✅ **Define all symbols:**
```assembly
LDA   BETA
BETA  WORD  10   ← Now defined
```

### Output Issues

**No output files created:**
- Check console for assembly errors
- Ensure `output/` directory exists
- Verify write permissions

**Object code looks wrong:**
- Check `listing.lst` for verification
- Compare addresses with expected values
- Review modification records

---

## 📊 Complete Examples

### Example 1: Simple Program
```assembly
SIMPLE  START   0
        LDA     FIVE
        ADD     THREE
        STA     RESULT
        RSUB
FIVE    WORD    5
THREE   WORD    3
RESULT  RESW    1
        END     SIMPLE
```

### Example 2: Using Literals and Loops
```assembly
PROG    START   1000
LOOP    LDX     #0
        LDA     =C'A'
        STA     BUFFER,X
        TIX     =C'Z'
        JLT     LOOP
        RSUB
BUFFER  RESB    26
        END     PROG
```

### Example 3: Multiple CSECTs
```assembly
.Main program
MAIN    START   0
        EXTDEF  PROG1
        EXTREF  SUB1
PROG1   +JSUB   SUB1
        RSUB
        END     MAIN

.Subroutine
SUB     CSECT
        EXTDEF  SUB1
SUB1    LDA     #10
        RSUB
        END
```

---

## 📚 Quick Reference

### Common Instructions
```
LDA/LDB/LDX  - Load registers
STA/STB/STX  - Store registers
ADD/SUB/MUL/DIV - Arithmetic
COMP - Compare
J/JEQ/JLT/JGT - Jumps
JSUB/RSUB - Subroutine call/return
```

### Register Codes (Format 2)
```
A=0  X=1  L=2  B=3  S=4  T=5  F=6
```

### Addressing Mode Indicators
```
#  - Immediate
@  - Indirect
,X - Indexed
+  - Extended format (Format 4)
```

---

## 🛡️ Error Handling

The assembler includes comprehensive error detection for common programming mistakes:

### Error Types Detected

**Pass 1 Errors (Syntax & Symbol Errors):**
1. **Invalid Opcode** - Unrecognized mnemonic
   ```
   INVALID BUFFER    → Error: Invalid opcode: INVALID
   ```

2. **Duplicate Labels** - Same label defined twice in a CSECT
   ```
   DATA  RESW  1
   DATA  RESW  1     → Error: Duplicate symbol: DATA
   ```

3. **Invalid Label Names** - Labels > 6 chars or invalid characters
   ```
   TOOLONG1234 LDA #5  → Error: Invalid symbol name: TOOLONG1234
   ```

4. **Invalid EQU Expression** - Undefined symbols in EQU
   ```
   VAL1  EQU  UNDEF+5  → Error: EQU error: Undefined symbol: UNDEF
   ```

5. **EXTDEF/EXTREF Conflicts** - Symbol in both declarations
   ```
   EXTREF  DATA
   EXTDEF  DATA      → Error: Symbol 'DATA' already declared in EXTREF - cannot be in EXTDEF
   ```

6. **Missing END Directive** - Program without END
   ```
   PROG  START  0
   ...
   (no END)          → Error: Program missing END directive
   ```

**Pass 2 Errors (Code Generation & Addressing):**

7. **Undefined Symbols** - Symbol used but never defined
   ```
   LDA  UNDEF        → Error: Undefined symbol: UNDEF
   ```

8. **Invalid Addressing Modes** - Illegal bit combinations
   ```
   LDA  #5,X         → Error: Indexed (X) cannot be used with immediate (#) or indirect (@)
   ```

9. **Displacement Out of Range** - Target too far for PC/Base relative
   ```
   LDA  FARAWAY      → Error: Displacement out of range (3006) - use Format 4 with + or set BASE register
   ```

10. **Immediate Value Too Large** - Value > 4095 for Format 3
    ```
    LDA  #5000        → Error: Immediate value out of range (max 4095): 5000
    ```

11. **Undefined Literals** - Malformed literal constants
    ```
    LDA  =C'TEST      → Error: Undefined symbol: =C'TEST
    ```

12. **Format 4 Address Range** - Address > 20 bits (0xFFFFF)
    ```
    +LDA #0x100000    → Error: Address out of range for Format 4 (max 1048575)
    ```

### Testing Error Detection

All error cases have test programs in `input/` directory:

```batch
# Test individual errors
bin\assembler.exe input\test_error_01_invalid_opcode.asm
bin\assembler.exe input\test_error_02_undefined_symbol.asm
bin\assembler.exe input\test_error_03_duplicate_label.asm
# ... and so on for errors 04-12
```

**Expected Behavior:**
- Assembly fails with clear error message
- Error shows line number (when applicable)
- Helpful hint on how to fix (when possible)

### Error Message Format

```
[ERROR] Pass X failed!

Errors found:
----------------------------------------
  Line N: Error description
  Another error description
----------------------------------------
```

---

## 🎓 Learning Path

**Day 1:** Build and test
- Run `build.bat` and `run.bat`
- View `output/listing.lst`

**Day 2:** Simple programs
- Write load/store programs
- Use WORD and BYTE

**Day 3:** Advanced features
- Try literals, EQU, ORG
- Use different addressing modes

**Day 4:** Multiple CSECTs
- Create programs with EXTDEF/EXTREF
- Understand object file records

---

## 👨‍💻 Author & Credits

**Project:** System Software Laboratory - Tutorial 7  
**Topic:** Two-Pass Assembler for SIC/XE  
**Language:** C++17  
**Reference:** Leland L. Beck - System Software: An Introduction to Systems Programming

---

## 📄 License

Educational project for System Software course.

---

**Happy Assembling! 🚀**

*For absolute beginners, start with GETTING_STARTED.md*  
*For complete walkthrough, see README_FIRST.txt*
