VERSION = 53
REVISION = 3

.macro DATE
.ascii "8.1.2015"
.endm

.macro VERS
.ascii "drawing.datatype 53.3"
.endm

.macro VSTRING
.ascii "drawing.datatype 53.3 (8.1.2015)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: drawing.datatype 53.3 (8.1.2015)"
.byte 0
.endm
