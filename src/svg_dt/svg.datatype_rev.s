VERSION = 53
REVISION = 2

.macro DATE
.ascii "18.1.2015"
.endm

.macro VERS
.ascii "svg.datatype 53.2"
.endm

.macro VSTRING
.ascii "svg.datatype 53.2 (18.1.2015)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: svg.datatype 53.2 (18.1.2015)"
.byte 0
.endm
