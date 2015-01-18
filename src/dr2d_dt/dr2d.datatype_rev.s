VERSION = 53
REVISION = 3

.macro DATE
.ascii "18.1.2015"
.endm

.macro VERS
.ascii "dr2d.datatype 53.3"
.endm

.macro VSTRING
.ascii "dr2d.datatype 53.3 (18.1.2015)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: dr2d.datatype 53.3 (18.1.2015)"
.byte 0
.endm
