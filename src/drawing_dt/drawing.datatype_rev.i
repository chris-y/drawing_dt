VERSION		EQU	53
REVISION	EQU	6

DATE	MACRO
		dc.b '22.2.2021'
		ENDM

VERS	MACRO
		dc.b 'drawing.datatype 53.6'
		ENDM

VSTRING	MACRO
		dc.b 'drawing.datatype 53.6 (22.2.2021)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: drawing.datatype 53.6 (22.2.2021)',0
		ENDM
