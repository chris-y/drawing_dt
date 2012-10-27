VERSION = 53
REVISION = 1

.macro DATE
.ascii "28.10.2012"
.endm

.macro VERS
.ascii "svg.datatype 53.1"
.endm

.macro VSTRING
.ascii "svg.datatype 53.1 (28.10.2012)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: svg.datatype 53.1 (28.10.2012)"
.byte 0
.endm
