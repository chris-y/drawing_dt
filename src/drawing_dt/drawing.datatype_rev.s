VERSION = 53
REVISION = 9

.macro DATE
.ascii "29.10.2022"
.endm

.macro VERS
.ascii "drawing.datatype 53.9"
.endm

.macro VSTRING
.ascii "drawing.datatype 53.9 (29.10.2022)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: drawing.datatype 53.9 (29.10.2022)"
.byte 0
.endm
