VERSION		EQU	53
REVISION	EQU	9

DATE	MACRO
		dc.b '29.10.2022'
		ENDM

VERS	MACRO
		dc.b 'drawing.datatype 53.9'
		ENDM

VSTRING	MACRO
		dc.b 'drawing.datatype 53.9 (29.10.2022)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: drawing.datatype 53.9 (29.10.2022)',0
		ENDM
