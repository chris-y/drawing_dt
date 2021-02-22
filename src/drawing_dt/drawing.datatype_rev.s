VERSION = 53
REVISION = 6

.macro DATE
.ascii "22.2.2021"
.endm

.macro VERS
.ascii "drawing.datatype 53.6"
.endm

.macro VSTRING
.ascii "drawing.datatype 53.6 (22.2.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: drawing.datatype 53.6 (22.2.2021)"
.byte 0
.endm
