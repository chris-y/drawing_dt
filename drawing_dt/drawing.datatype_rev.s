VERSION = 53
REVISION = 1

.macro DATE
.ascii "23.5.2009"
.endm

.macro VERS
.ascii "drawing.datatype 53.1"
.endm

.macro VSTRING
.ascii "drawing.datatype 53.1 (23.5.2009)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: drawing.datatype 53.1 (23.5.2009)"
.byte 0
.endm
