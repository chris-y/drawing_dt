VERSION		EQU	53
REVISION	EQU	2

DATE	MACRO
		dc.b '11.8.2013'
		ENDM

VERS	MACRO
		dc.b 'drawing.datatype 53.2'
		ENDM

VSTRING	MACRO
		dc.b 'drawing.datatype 53.2 (11.8.2013)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: drawing.datatype 53.2 (11.8.2013)',0
		ENDM
