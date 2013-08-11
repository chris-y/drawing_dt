VERSION = 53
REVISION = 2

.macro DATE
.ascii "11.8.2013"
.endm

.macro VERS
.ascii "dr2d.datatype 53.2"
.endm

.macro VSTRING
.ascii "dr2d.datatype 53.2 (11.8.2013)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: dr2d.datatype 53.2 (11.8.2013)"
.byte 0
.endm
