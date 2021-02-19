VERSION = 53
REVISION = 3

.macro DATE
.ascii "19.2.2021"
.endm

.macro VERS
.ascii "svg.datatype 53.3"
.endm

.macro VSTRING
.ascii "svg.datatype 53.3 (19.2.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: svg.datatype 53.3 (19.2.2021)"
.byte 0
.endm
