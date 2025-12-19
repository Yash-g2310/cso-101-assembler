# 🚀 GETTING STARTED - Quick Guide for New Users

## For Someone Who Just Received This Project

### What You Need
- Windows PC
- g++ compiler (MinGW or MSVC)
- That's it!

---

## 3 Steps to Get Running

### STEP 1️⃣: Build (First Time Only)
```batch
cd cso-project
build.bat
```
**What it does:** Compiles the assembler into `bin\assembler.exe`

---

### STEP 2️⃣: Test It Works
```batch
run.bat
```
**What it does:** Assembles the example program and shows you the output

---

### STEP 3️⃣: Assemble Your Own Code

**A. Create your assembly file:**
Create `input\mycode.asm`:
```assembly
COPY    START   1000
        LDA     FIVE
        STA     ALPHA
ALPHA   RESW    1
FIVE    WORD    5
        END     COPY
```

**B. Assemble it:**
```batch
bin\assembler.exe input\mycode.asm
```

**C. Check the results:**
```batch
dir output
type output\listing.lst
```

---

## Output Files You'll Get

After assembling, check the `output\` folder:

| File | What It Contains |
|------|-----------------|
| `*.obj` | Object code (binary) - Can be multiple files if you use CSECT |
| `listing.lst` | Human-readable listing with addresses and object codes |
| `symtab.txt` | All symbols (labels) with their addresses |
| `littab.txt` | All literals with their values |
| `intermediate.txt` | Pass 1 output (technical) |

---

## Basic Assembly Code Structure

```assembly
PROGNAME START   address          .Start of program

.Your code here
LABEL    LDA     OPERAND          .Instructions
         STA     RESULT

.Your data here
OPERAND  WORD    100              .Data definitions
RESULT   RESW    1

         END     PROGNAME         .End of program
```

---

## Most Common Instructions

```assembly
.Load and Store
LDA   ALPHA     .Load value from ALPHA into accumulator
STA   BETA      .Store accumulator value to BETA

.Arithmetic
ADD   NUM       .Add NUM to accumulator
SUB   NUM       .Subtract NUM from accumulator

.Immediate mode (using constants directly)
LDA   #5        .Load constant 5
ADD   #10       .Add constant 10

.Jumps
J     LOOP      .Jump to LOOP
JEQ   DONE      .Jump to DONE if equal
JSUB  ROUTINE   .Call subroutine
RSUB            .Return from subroutine
```

---

## Defining Data

```assembly
.Word (3 bytes)
NUM     WORD    100        .Integer value

.Byte (character)
CH      BYTE    C'A'       .Single character
MSG     BYTE    C'HELLO'   .String

.Byte (hexadecimal)
HEX     BYTE    X'FF'      .Hex value

.Reserve space
BUFFER  RESB    100        .Reserve 100 bytes
ARRAY   RESW    10         .Reserve 10 words
```

---

## Common Mistakes to Avoid

❌ **Forgetting START/END:**
```assembly
.Missing START/END - Wrong!
LDA   NUM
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
LDA   ALPHA    .ERROR: ALPHA not defined
```

✅ **Define symbols first:**
```assembly
LDA   ALPHA
ALPHA WORD 5   .Now it's defined
```

❌ **Immediate without #:**
```assembly
LDA   5        .ERROR: This looks for address 5
```

✅ **Use # for constants:**
```assembly
LDA   #5       .Correct: Load constant 5
```

---

## Example: Complete Simple Program

**File: `input\simple.asm`**
```assembly
SIMPLE  START   0
        .Load 5 into accumulator
        LDA     FIVE
        
        .Add 3 to it
        ADD     THREE
        
        .Store result (should be 8)
        STA     RESULT
        
        .Stop
        RSUB

.Data area
FIVE    WORD    5
THREE   WORD    3
RESULT  RESW    1

        END     SIMPLE
```

**Assemble it:**
```batch
bin\assembler.exe input\simple.asm
```

**Check the output:**
```batch
type output\listing.lst
```

You'll see:
```
LINE  ADDRESS  LABEL    OPCODE   OPERAND    OBJECT CODE
============================================================
1     000000   SIMPLE   START    0
2     000000            LDA      FIVE       03 20 0C
3     000003            ADD      THREE      19 20 0F
4     000006            STA      RESULT     0F 20 12
5     000009            RSUB                4F 20 00
6     00000C   FIVE     WORD     5          00 00 05
7     00000F   THREE    WORD     3          00 00 03
8     000012   RESULT   RESW     1
```

---

## Need More Help?

📖 **Detailed Guides:**
- `USER_GUIDE.md` - Complete guide with examples
- `README.md` - Full documentation
- `FEATURE_COVERAGE.md` - All features explained

📝 **Example Programs:**
- `input\comprehensive.asm` - Shows ALL features

🆘 **Troubleshooting:**
- Read error messages - they tell you exactly what's wrong
- Check line numbers in errors
- Verify all labels are defined

---

## Quick Checklist

When writing assembly code:
- ✅ Starts with `LABELNAME START address`
- ✅ Ends with `END LABELNAME`
- ✅ All labels are unique
- ✅ All symbols are defined
- ✅ Use `#` for immediate values
- ✅ Instructions are valid SIC/XE opcodes

---

## That's It! 

You now know enough to:
1. ✅ Build the assembler
2. ✅ Run the example
3. ✅ Write your own code
4. ✅ Assemble and check output

**Go ahead and try it! 🎉**

---

*For detailed documentation, see Read_ME.md*
