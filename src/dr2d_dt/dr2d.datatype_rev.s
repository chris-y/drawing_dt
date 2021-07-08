VERSION = 53
REVISION = 7

.macro DATE
.ascii "8.7.2021"
.endm

.macro VERS
.ascii "dr2d.datatype 53.7"
.endm

.macro VSTRING
.ascii "dr2d.datatype 53.7 (8.7.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: dr2d.datatype 53.7 (8.7.2021)"
.byte 0
.endm
