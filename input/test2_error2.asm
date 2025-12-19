PROGA   START   0
        EXTDEF  VLA
        EXTREF  VALB, VALC
REF1    +LDA    VALB
REF2    LDT     VLA
REF3    +LDX    VALC
        RSUB
VALA    WORD    0
REF4    WORD    VALB
        END     REF1