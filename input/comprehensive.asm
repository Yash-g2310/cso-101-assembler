PROG    START   0
.==============================================================================
. COMPREHENSIVE SIC/XE ASSEMBLER TEST PROGRAM
. This program demonstrates ALL features of the SIC/XE assembler:
. - All addressing modes (immediate, direct, indirect, indexed, extended)
. - All instruction formats (Format 1, 2, 3, 4)
. - Assembler directives (START, END, BYTE, WORD, RESB, RESW, EQU, ORG, BASE, NOBASE, LTORG)
. - Literals (character and hexadecimal)
. - Multiple Control Sections (CSECT)
. - External references (EXTDEF, EXTREF)
. - Expression evaluation
. - All object file records (H, D, R, T, M, E)
.==============================================================================

.Control section 1 - Main program
        EXTDEF  MAIN,DATA1,DATA2
        EXTREF  SUB1,VAR1

.Test EQU directive - Symbol definition
MAXLEN  EQU     4096        .Define maximum length
HALF    EQU     MAXLEN/2    .Expression in EQU
THREE   EQU     3           .Simple constant

.Test all addressing modes
MAIN    LDA     #5          .Immediate - load constant
        STA     DATA1       .Direct - simple addressing
        LDA     @PTR        .Indirect - load from address in PTR
        LDB     TABLE,X     .Indexed - array access
        +LDA    VAR1        .Extended format (Format 4) - external ref

.Test all instruction formats
.Format 1 (1 byte) - No operands
        FIX                 .Convert float to integer
        FLOAT               .Convert integer to float
        NORM                .Normalize floating point
        
.Format 2 (2 bytes) - Register operations
        ADDR    A,X         .Add register X to A
        SUBR    X,A         .Subtract A from X
        CLEAR   A           .Clear accumulator
        TIXR    X           .Test and increment X
        RMO     A,T         .Move A to T
        SHIFTL  A,2         .Shift A left 2 bits
        
.Format 3 (3 bytes) - Standard instructions
        ADD     DATA1       .Add to accumulator
        SUB     DATA2       .Subtract from accumulator
        MUL     DATA1       .Multiply
        DIV     DATA2       .Divide
        COMP    #0          .Compare with zero
        JEQ     LOOP        .Jump if equal
        JGT     EXIT        .Jump if greater
        JLT     LOOP        .Jump if less
        J       MAIN        .Unconditional jump
        
.Format 4 (4 bytes) - Extended format with 20-bit address
        +JSUB   SUB1        .Call external subroutine
        +LDA    VAR1        .Load from external variable
        +STA    DATA2       .Store to external reference

.Test BASE relative addressing
        BASE    TABLE
        LDA     FAR         .Uses BASE register for addressing
        NOBASE              .Turn off BASE addressing

.Test literals - Character and hexadecimal constants
        LDA     =C'A'       .Character literal
        LDB     =X'FF'      .Hexadecimal literal
        LDT     =C'TEST'    .Multi-character literal
        LDS     =X'123456'  .Multi-byte hex literal
        
.Loop using EQU constant
LOOP    LDX     #0
        LDA     TABLE,X
        ADD     #1
        STA     TABLE,X
        COMP    #10
        JLT     LOOP

.Force literal pool here
        LTORG

.Test data definition directives
DATA1   WORD    100         .Single word
DATA2   WORD    200         .Another word
PTR     WORD    DATA1       .Pointer to DATA1
TABLE   RESW    10          .Reserve 10 words (array)
FAR     WORD    9999        .Far data for BASE test
MSG     BYTE    C'HELLO WORLD'  .Character string
HEX     BYTE    X'ABCDEF'   .Hexadecimal bytes
BUFFER  RESB    256         .Reserve 256 bytes

.Test ORG directive - Change location counter
        ORG     BUFFER+100  .Set LC to BUFFER+100
MIDBUF  WORD    5           .Define word at BUFFER+100
        ORG     BUFFER+200  .Move further
ENDBUF  BYTE    C'END'      .Define at BUFFER+200
        ORG                 .Resume normal LC

.Test WORD with expressions
EXPR1   WORD    THREE*10    .Expression using EQU
EXPR2   WORD    MAXLEN-100  .Arithmetic expression
ADDR1   WORD    MAIN        .Address expression (relocatable)

EXIT    RSUB                .Return to caller

.==============================================================================
.Control section 2 - Subroutine
.==============================================================================
SUB     CSECT
        EXTDEF  SUB2
        EXTREF  MAIN,DATA1

.Constants using EQU
SUBMAX  EQU     1000

SUB2    LDA     DATA1       .Load external data
        ADD     #10         .Add constant
        STA     TEMP        .Store in local variable
        RSUB                .Return
        
TEMP    RESW    1           .Local variable
VALUE   WORD    SUBMAX      .Use EQU constant
        
.==============================================================================
.Control section 3 - Data section
.==============================================================================
DATSEC  CSECT
        EXTDEF  ARRAY,SIZE

.EQU for array size
ASIZE   EQU     100
        
ARRAY   RESW    100         .Array of 100 words
SIZE    WORD    ASIZE       .Size using EQU
        
        END     MAIN        .First executable instruction
