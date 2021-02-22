VERSION = 53
REVISION = 4

.macro DATE
.ascii "22.2.2021"
.endm

.macro VERS
.ascii "svg.datatype 53.4"
.endm

.macro VSTRING
.ascii "svg.datatype 53.4 (22.2.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: svg.datatype 53.4 (22.2.2021)"
.byte 0
.endm
