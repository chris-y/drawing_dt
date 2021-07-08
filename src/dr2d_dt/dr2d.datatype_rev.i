VERSION		EQU	53
REVISION	EQU	7

DATE	MACRO
		dc.b '8.7.2021'
		ENDM

VERS	MACRO
		dc.b 'dr2d.datatype 53.7'
		ENDM

VSTRING	MACRO
		dc.b 'dr2d.datatype 53.7 (8.7.2021)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: dr2d.datatype 53.7 (8.7.2021)',0
		ENDM
