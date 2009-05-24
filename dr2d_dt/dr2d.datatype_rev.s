VERSION = 53
REVISION = 1

.macro DATE
.ascii "24.5.2009"
.endm

.macro VERS
.ascii "dr2d.datatype 53.1"
.endm

.macro VSTRING
.ascii "dr2d.datatype 53.1 (24.5.2009)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: dr2d.datatype 53.1 (24.5.2009)"
.byte 0
.endm
