VERSION = 53
REVISION = 6

.macro DATE
.ascii "8.7.2021"
.endm

.macro VERS
.ascii "svg.datatype 53.6"
.endm

.macro VSTRING
.ascii "svg.datatype 53.6 (8.7.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: svg.datatype 53.6 (8.7.2021)"
.byte 0
.endm
