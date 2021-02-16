VERSION		EQU	53
REVISION	EQU	4

DATE	MACRO
		dc.b '16.2.2021'
		ENDM

VERS	MACRO
		dc.b 'dr2d.datatype 53.4'
		ENDM

VSTRING	MACRO
		dc.b 'dr2d.datatype 53.4 (16.2.2021)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: dr2d.datatype 53.4 (16.2.2021)',0
		ENDM
