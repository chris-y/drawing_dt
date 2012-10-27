VERSION		EQU	53
REVISION	EQU	1

DATE	MACRO
		dc.b '28.10.2012'
		ENDM

VERS	MACRO
		dc.b 'svg.datatype 53.1'
		ENDM

VSTRING	MACRO
		dc.b 'svg.datatype 53.1 (28.10.2012)',13,10,0
		ENDM

VERSTAG	MACRO
		dc.b 0,'$VER: svg.datatype 53.1 (28.10.2012)',0
		ENDM
