VERSION		EQU	53
REVISION	EQU	3

DATE	MACRO
		dc.b '18.1.2015'
		ENDM

VERS	MACRO
		dc.b 'dr2d.datatype 53.3'
		ENDM

VSTRING	MACRO
		dc.b 'dr2d.datatype 53.3 (18.1.2015)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: dr2d.datatype 53.3 (18.1.2015)',0
		ENDM
