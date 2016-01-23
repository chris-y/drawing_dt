VERSION = 53
REVISION = 4

.macro DATE
.ascii "23.1.2016"
.endm

.macro VERS
.ascii "drawing.datatype 53.4"
.endm

.macro VSTRING
.ascii "drawing.datatype 53.4 (23.1.2016)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: drawing.datatype 53.4 (23.1.2016)"
.byte 0
.endm
