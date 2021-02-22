VERSION = 53
REVISION = 5

.macro DATE
.ascii "22.2.2021"
.endm

.macro VERS
.ascii "dr2d.datatype 53.5"
.endm

.macro VSTRING
.ascii "dr2d.datatype 53.5 (22.2.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: dr2d.datatype 53.5 (22.2.2021)"
.byte 0
.endm
