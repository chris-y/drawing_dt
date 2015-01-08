VERSION		EQU	53
REVISION	EQU	3

DATE	MACRO
		dc.b '8.1.2015'
		ENDM

VERS	MACRO
		dc.b 'drawing.datatype 53.3'
		ENDM

VSTRING	MACRO
		dc.b 'drawing.datatype 53.3 (8.1.2015)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: drawing.datatype 53.3 (8.1.2015)',0
		ENDM
