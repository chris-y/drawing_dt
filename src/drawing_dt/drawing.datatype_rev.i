VERSION		EQU	53
REVISION	EQU	1

DATE	MACRO
		dc.b '23.5.2009'
		ENDM

VERS	MACRO
		dc.b 'drawing.datatype 53.1'
		ENDM

VSTRING	MACRO
		dc.b 'drawing.datatype 53.1 (23.5.2009)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: drawing.datatype 53.1 (23.5.2009)',0
		ENDM
