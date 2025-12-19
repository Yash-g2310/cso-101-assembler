PROGA   START   0
        EXTDEF  VALA
        EXTREF  VALB, VALC
REF1    +LDA    VALB
REF2    LDT     VALA
REF3    +LDX    VALC
        RSB
VALA    WORD    0
REF4    WORD    VALB
        END     REF1