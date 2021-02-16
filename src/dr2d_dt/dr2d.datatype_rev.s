VERSION = 53
REVISION = 4

.macro DATE
.ascii "16.2.2021"
.endm

.macro VERS
.ascii "dr2d.datatype 53.4"
.endm

.macro VSTRING
.ascii "dr2d.datatype 53.4 (16.2.2021)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: dr2d.datatype 53.4 (16.2.2021)"
.byte 0
.endm
