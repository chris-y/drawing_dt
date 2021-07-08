VERSION = 53
REVISION = 8

.macro DATE
.ascii "8.7.2021"
.endm

.macro VERS
.ascii "drawing.datatype 53.8"
.endm

.macro VSTRING
.ascii "drawing.datatype 53.8 (8.7.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: drawing.datatype 53.8 (8.7.2021)"
.byte 0
.endm
