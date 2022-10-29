VERSION		EQU	53
REVISION	EQU	7

DATE	MACRO
		dc.b '29.10.2022'
		ENDM

VERS	MACRO
		dc.b 'svg.datatype 53.7'
		ENDM

VSTRING	MACRO
		dc.b 'svg.datatype 53.7 (29.10.2022)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: svg.datatype 53.7 (29.10.2022)',0
		ENDM
