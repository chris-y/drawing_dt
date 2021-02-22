VERSION		EQU	53
REVISION	EQU	4

DATE	MACRO
		dc.b '22.2.2021'
		ENDM

VERS	MACRO
		dc.b 'svg.datatype 53.4'
		ENDM

VSTRING	MACRO
		dc.b 'svg.datatype 53.4 (22.2.2021)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: svg.datatype 53.4 (22.2.2021)',0
		ENDM
