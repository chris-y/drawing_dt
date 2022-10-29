VERSION = 53
REVISION = 7

.macro DATE
.ascii "29.10.2022"
.endm

.macro VERS
.ascii "svg.datatype 53.7"
.endm

.macro VSTRING
.ascii "svg.datatype 53.7 (29.10.2022)"
.byte 13,10,0
.endm

.macro VERSTAG
.byte 0
.ascii "$VER: svg.datatype 53.7 (29.10.2022)"
.byte 0
.endm
