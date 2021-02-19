VERSION		EQU	53
REVISION	EQU	3

DATE	MACRO
		dc.b '19.2.2021'
		ENDM

VERS	MACRO
		dc.b 'svg.datatype 53.3'
		ENDM

VSTRING	MACRO
		dc.b 'svg.datatype 53.3 (19.2.2021)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: svg.datatype 53.3 (19.2.2021)',0
		ENDM
