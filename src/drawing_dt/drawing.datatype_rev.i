VERSION		EQU	53
REVISION	EQU	8

DATE	MACRO
		dc.b '8.7.2021'
		ENDM

VERS	MACRO
		dc.b 'drawing.datatype 53.8'
		ENDM

VSTRING	MACRO
		dc.b 'drawing.datatype 53.8 (8.7.2021)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: drawing.datatype 53.8 (8.7.2021)',0
		ENDM
