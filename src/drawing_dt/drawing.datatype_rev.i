VERSION		EQU	53
REVISION	EQU	4

DATE	MACRO
		dc.b '23.1.2016'
		ENDM

VERS	MACRO
		dc.b 'drawing.datatype 53.4'
		ENDM

VSTRING	MACRO
		dc.b 'drawing.datatype 53.4 (23.1.2016)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: drawing.datatype 53.4 (23.1.2016)',0
		ENDM
