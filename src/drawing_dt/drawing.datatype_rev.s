VERSION = 53
REVISION = 5

.macro DATE
.ascii "16.2.2021"
.endm

.macro VERS
.ascii "drawing.datatype 53.5"
.endm

.macro VSTRING
.ascii "drawing.datatype 53.5 (16.2.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: drawing.datatype 53.5 (16.2.2021)"
.byte 0
.endm
