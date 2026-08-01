subtitle "Microchip MPLAB XC8 C Compiler v3.00 (Free license) build 20241204225717 Og9 "

pagewidth 120

	opt flic

	processor	18F4520
include "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc\18f4520.cgen.inc"
getbyte	macro	val,pos
	(((val) >> (8 * pos)) and 0xff)
endm
byte0	macro	val
	(getbyte(val,0))
endm
byte1	macro	val
	(getbyte(val,1))
endm
byte2	macro	val
	(getbyte(val,2))
endm
byte3	macro	val
	(getbyte(val,3))
endm
byte4	macro	val
	(getbyte(val,4))
endm
byte5	macro	val
	(getbyte(val,5))
endm
byte6	macro	val
	(getbyte(val,6))
endm
byte7	macro	val
	(getbyte(val,7))
endm
getword	macro	val,pos
	(((val) >> (8 * pos)) and 0xffff)
endm
word0	macro	val
	(getword(val,0))
endm
word1	macro	val
	(getword(val,2))
endm
word2	macro	val
	(getword(val,4))
endm
word3	macro	val
	(getword(val,6))
endm
gettword	macro	val,pos
	(((val) >> (8 * pos)) and 0xffffff)
endm
tword0	macro	val
	(gettword(val,0))
endm
tword1	macro	val
	(gettword(val,3))
endm
tword2	macro	val
	(gettword(val,6))
endm
getdword	macro	val,pos
	(((val) >> (8 * pos)) and 0xffffffff)
endm
dword0	macro	val
	(getdword(val,0))
endm
dword1	macro	val
	(getdword(val,4))
endm
clrc   macro
	bcf	status,0
endm
setc   macro
	bsf	status,0
endm
clrz   macro
	bcf	status,2
endm
setz   macro
	bsf	status,2
endm
skipnz macro
	btfsc	status,2
endm
skipz  macro
	btfss	status,2
endm
skipnc macro
	btfsc	status,0
endm
skipc  macro
	btfss	status,0
endm
pushw macro
	movwf postinc1
endm
pushf macro arg1
	movff arg1, postinc1
endm
popw macro
	movf postdec1,f
	movf indf1,w
endm
popf macro arg1
	movf postdec1,f
	movff indf1,arg1
endm
popfc macro arg1
	movff plusw1,arg1
	decfsz fsr1,f
endm
skiprom24 macro arg1
	btfsc arg1,7
endm
	global	__ramtop
	global	__accesstop
# 52 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PORTA equ 0F80h ;# 
# 271 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PORTB equ 0F81h ;# 
# 450 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PORTC equ 0F82h ;# 
# 632 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PORTD equ 0F83h ;# 
# 774 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PORTE equ 0F84h ;# 
# 977 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
LATA equ 0F89h ;# 
# 1089 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
LATB equ 0F8Ah ;# 
# 1201 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
LATC equ 0F8Bh ;# 
# 1313 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
LATD equ 0F8Ch ;# 
# 1425 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
LATE equ 0F8Dh ;# 
# 1477 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TRISA equ 0F92h ;# 
# 1482 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
DDRA equ 0F92h ;# 
# 1699 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TRISB equ 0F93h ;# 
# 1704 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
DDRB equ 0F93h ;# 
# 1921 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TRISC equ 0F94h ;# 
# 1926 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
DDRC equ 0F94h ;# 
# 2143 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TRISD equ 0F95h ;# 
# 2148 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
DDRD equ 0F95h ;# 
# 2365 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TRISE equ 0F96h ;# 
# 2370 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
DDRE equ 0F96h ;# 
# 2529 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
OSCTUNE equ 0F9Bh ;# 
# 2594 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PIE1 equ 0F9Dh ;# 
# 2671 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PIR1 equ 0F9Eh ;# 
# 2748 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
IPR1 equ 0F9Fh ;# 
# 2825 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PIE2 equ 0FA0h ;# 
# 2891 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PIR2 equ 0FA1h ;# 
# 2957 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
IPR2 equ 0FA2h ;# 
# 3023 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
EECON1 equ 0FA6h ;# 
# 3089 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
EECON2 equ 0FA7h ;# 
# 3096 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
EEDATA equ 0FA8h ;# 
# 3103 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
EEADR equ 0FA9h ;# 
# 3110 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
RCSTA equ 0FABh ;# 
# 3115 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
RCSTA1 equ 0FABh ;# 
# 3320 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TXSTA equ 0FACh ;# 
# 3325 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TXSTA1 equ 0FACh ;# 
# 3576 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TXREG equ 0FADh ;# 
# 3581 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TXREG1 equ 0FADh ;# 
# 3588 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
RCREG equ 0FAEh ;# 
# 3593 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
RCREG1 equ 0FAEh ;# 
# 3600 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SPBRG equ 0FAFh ;# 
# 3605 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SPBRG1 equ 0FAFh ;# 
# 3612 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SPBRGH equ 0FB0h ;# 
# 3619 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
T3CON equ 0FB1h ;# 
# 3731 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR3 equ 0FB2h ;# 
# 3738 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR3L equ 0FB2h ;# 
# 3745 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR3H equ 0FB3h ;# 
# 3752 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CMCON equ 0FB4h ;# 
# 3842 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CVRCON equ 0FB5h ;# 
# 3921 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ECCP1AS equ 0FB6h ;# 
# 3926 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ECCPAS equ 0FB6h ;# 
# 4083 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PWM1CON equ 0FB7h ;# 
# 4088 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ECCP1DEL equ 0FB7h ;# 
# 4221 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
BAUDCON equ 0FB8h ;# 
# 4226 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
BAUDCTL equ 0FB8h ;# 
# 4401 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCP2CON equ 0FBAh ;# 
# 4480 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCPR2 equ 0FBBh ;# 
# 4487 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCPR2L equ 0FBBh ;# 
# 4494 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCPR2H equ 0FBCh ;# 
# 4501 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCP1CON equ 0FBDh ;# 
# 4598 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCPR1 equ 0FBEh ;# 
# 4605 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCPR1L equ 0FBEh ;# 
# 4612 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
CCPR1H equ 0FBFh ;# 
# 4619 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ADCON2 equ 0FC0h ;# 
# 4690 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ADCON1 equ 0FC1h ;# 
# 4775 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ADCON0 equ 0FC2h ;# 
# 4894 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ADRES equ 0FC3h ;# 
# 4901 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ADRESL equ 0FC3h ;# 
# 4908 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
ADRESH equ 0FC4h ;# 
# 4915 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SSPCON2 equ 0FC5h ;# 
# 5010 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SSPCON1 equ 0FC6h ;# 
# 5080 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SSPSTAT equ 0FC7h ;# 
# 5301 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SSPADD equ 0FC8h ;# 
# 5308 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
SSPBUF equ 0FC9h ;# 
# 5315 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
T2CON equ 0FCAh ;# 
# 5413 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PR2 equ 0FCBh ;# 
# 5418 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
MEMCON equ 0FCBh ;# 
# 5523 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR2 equ 0FCCh ;# 
# 5530 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
T1CON equ 0FCDh ;# 
# 5633 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR1 equ 0FCEh ;# 
# 5640 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR1L equ 0FCEh ;# 
# 5647 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR1H equ 0FCFh ;# 
# 5654 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
RCON equ 0FD0h ;# 
# 5787 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
WDTCON equ 0FD1h ;# 
# 5815 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
HLVDCON equ 0FD2h ;# 
# 5820 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
LVDCON equ 0FD2h ;# 
# 6085 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
OSCCON equ 0FD3h ;# 
# 6168 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
T0CON equ 0FD5h ;# 
# 6251 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR0 equ 0FD6h ;# 
# 6258 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR0L equ 0FD6h ;# 
# 6265 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TMR0H equ 0FD7h ;# 
# 6272 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
STATUS equ 0FD8h ;# 
# 6343 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR2 equ 0FD9h ;# 
# 6350 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR2L equ 0FD9h ;# 
# 6357 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR2H equ 0FDAh ;# 
# 6364 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PLUSW2 equ 0FDBh ;# 
# 6371 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PREINC2 equ 0FDCh ;# 
# 6378 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
POSTDEC2 equ 0FDDh ;# 
# 6385 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
POSTINC2 equ 0FDEh ;# 
# 6392 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
INDF2 equ 0FDFh ;# 
# 6399 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
BSR equ 0FE0h ;# 
# 6406 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR1 equ 0FE1h ;# 
# 6413 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR1L equ 0FE1h ;# 
# 6420 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR1H equ 0FE2h ;# 
# 6427 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PLUSW1 equ 0FE3h ;# 
# 6434 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PREINC1 equ 0FE4h ;# 
# 6441 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
POSTDEC1 equ 0FE5h ;# 
# 6448 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
POSTINC1 equ 0FE6h ;# 
# 6455 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
INDF1 equ 0FE7h ;# 
# 6462 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
WREG equ 0FE8h ;# 
# 6474 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR0 equ 0FE9h ;# 
# 6481 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR0L equ 0FE9h ;# 
# 6488 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
FSR0H equ 0FEAh ;# 
# 6495 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PLUSW0 equ 0FEBh ;# 
# 6502 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PREINC0 equ 0FECh ;# 
# 6509 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
POSTDEC0 equ 0FEDh ;# 
# 6516 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
POSTINC0 equ 0FEEh ;# 
# 6523 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
INDF0 equ 0FEFh ;# 
# 6530 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
INTCON3 equ 0FF0h ;# 
# 6622 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
INTCON2 equ 0FF1h ;# 
# 6692 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
INTCON equ 0FF2h ;# 
# 6809 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PROD equ 0FF3h ;# 
# 6816 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PRODL equ 0FF3h ;# 
# 6823 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PRODH equ 0FF4h ;# 
# 6830 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TABLAT equ 0FF5h ;# 
# 6839 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TBLPTR equ 0FF6h ;# 
# 6846 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TBLPTRL equ 0FF6h ;# 
# 6853 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TBLPTRH equ 0FF7h ;# 
# 6860 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TBLPTRU equ 0FF8h ;# 
# 6869 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PCLAT equ 0FF9h ;# 
# 6876 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PC equ 0FF9h ;# 
# 6883 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PCL equ 0FF9h ;# 
# 6890 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PCLATH equ 0FFAh ;# 
# 6897 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
PCLATU equ 0FFBh ;# 
# 6904 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
STKPTR equ 0FFCh ;# 
# 6978 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TOS equ 0FFDh ;# 
# 6985 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TOSL equ 0FFDh ;# 
# 6992 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TOSH equ 0FFEh ;# 
# 6999 "C:\embd_toolchains\pic\xc8\v3.00\pic\include\proc/pic18f4520.h"
TOSU equ 0FFFh ;# 
;; Function _spi_end is unused but had its address taken
global _spi_end
_spi_end equ 0
;; Function _i2c_end is unused but had its address taken
global _i2c_end
_i2c_end equ 0
;; Function _par_end is unused but had its address taken
global _par_end
_par_end equ 0
;; Function _st77_write_pixels is unused but had its address taken
global _st77_write_pixels
_st77_write_pixels equ 0
;; Function _st77_set_sleep is unused but had its address taken
global _st77_set_sleep
_st77_set_sleep equ 0
	debug_source C
	FNCALL	_main,_loop
	FNCALL	_main,_setup
	FNCALL	_setup,_nd_bus_begin
	FNCALL	_setup,_nd_bus_select
	FNCALL	_setup,_nd_bus_spi_setup
	FNCALL	_setup,_nd_gfx_fill_screen
	FNCALL	_setup,_nd_gfx_init
	FNCALL	_setup,_nd_st7789_cfg_240x240
	FNCALL	_setup,_nd_st7789_init
	FNCALL	_setup,_nd_text_init
	FNCALL	_setup,_nd_text_print
	FNCALL	_setup,_nd_text_set_color
	FNCALL	_setup,_nd_text_set_cursor
	FNCALL	_setup,_nd_text_set_size
	FNCALL	_nd_text_print,_nd_text_char
	FNCALL	_nd_text_char,___awdiv
	FNCALL	_nd_text_char,_draw_scaled
	FNCALL	_nd_text_char,_glyph_of
	FNCALL	_nd_text_char,_nd_text_height
	FNCALL	_draw_scaled,___awdiv
	FNCALL	_draw_scaled,_nd_gfx_fill_rect
	FNCALL	_draw_scaled,_nd_gfx_pixel
	FNCALL	_nd_gfx_pixel,_buf_pixel
	FNCALL	_nd_gfx_pixel,_clipped
	FNCALL	_nd_gfx_pixel,_mark_dirty
	FNCALL	_nd_gfx_pixel,_st77_fill_pixels
	FNCALL	_nd_gfx_pixel,_st77_set_window
	FNCALL	_nd_st7789_init,_nd_st77xx_begin
	FNCALL	_nd_st77xx_begin,_nd_panel_apply_size
	FNCALL	_nd_st77xx_begin,_st77_init
	FNCALL	_st77_init,_nd_bus_reset_pulse
	FNCALL	_st77_init,_nd_panel_run_init
	FNCALL	_st77_init,_st77_set_invert
	FNCALL	_st77_init,_st77_set_rotation
	FNCALL	_st77_set_rotation,_madctl_for
	FNCALL	_st77_set_rotation,_nd_bus_cmd
	FNCALL	_st77_set_rotation,_nd_bus_data_u8
	FNCALL	_st77_set_invert,_nd_bus_cmd
	FNCALL	_nd_panel_run_init,_nd_bus_cmd
	FNCALL	_nd_panel_run_init,_nd_bus_data_u8
	FNCALL	_nd_panel_run_init,_nd_hal_delay_ms
	FNCALL	_nd_bus_data_u8,_nd_bus_data
	FNCALL	_nd_bus_reset_pulse,_nd_hal_delay_ms
	FNCALL	_nd_bus_reset_pulse,_nd_hal_gpio_write
	FNCALL	_nd_st7789_cfg_240x240,_base
	FNCALL	_nd_gfx_init,_nd_gfx_buffer_octets
	FNCALL	_nd_gfx_init,_nd_gfx_clear_clip
	FNCALL	_nd_gfx_buffer_octets,___lmul
	FNCALL	_nd_gfx_fill_screen,_nd_gfx_fill_rect
	FNCALL	_nd_bus_spi_setup,_bus_clear
	FNCALL	_nd_bus_select,_i2c_select
	FNCALL	_nd_bus_select,_par_select
	FNCALL	_nd_bus_select,_spi_select
	FNCALL	_spi_select,_nd_hal_gpio_write
	FNCALL	_par_select,_nd_hal_gpio_write
	FNCALL	_nd_bus_begin,_i2c_begin
	FNCALL	_nd_bus_begin,_par_begin
	FNCALL	_nd_bus_begin,_spi_begin
	FNCALL	_spi_begin,_nd_hal_gpio_config
	FNCALL	_spi_begin,_nd_hal_gpio_write
	FNCALL	_spi_begin,_nd_hal_spi_init
	FNCALL	_nd_hal_spi_init,_nd_hal_gpio_config
	FNCALL	_nd_hal_spi_init,_nd_hal_gpio_write
	FNCALL	_par_begin,_nd_hal_gpio_config
	FNCALL	_par_begin,_nd_hal_gpio_write
	FNCALL	_par_begin,_nd_hal_par_init
	FNCALL	_i2c_begin,_nd_hal_gpio_config
	FNCALL	_i2c_begin,_nd_hal_gpio_write
	FNCALL	_i2c_begin,_nd_hal_i2c_init
	FNCALL	_loop,_nd_gfx_fill_rect
	FNCALL	_loop,_nd_hal_delay_ms
	FNCALL	_nd_hal_delay_ms,_nd_hal_delay_us
	FNCALL	_nd_gfx_fill_rect,___lmul
	FNCALL	_nd_gfx_fill_rect,_buf_pixel
	FNCALL	_nd_gfx_fill_rect,_mark_dirty
	FNCALL	_nd_gfx_fill_rect,_st77_fill_pixels
	FNCALL	_nd_gfx_fill_rect,_st77_set_window
	FNCALL	_st77_set_window,_nd_bus_cmd
	FNCALL	_st77_set_window,_nd_bus_data
	FNCALL	_st77_set_window,_nd_panel_offsets
	FNCALL	_nd_bus_data,_i2c_data
	FNCALL	_nd_bus_data,_par_data
	FNCALL	_nd_bus_data,_spi_data
	FNCALL	_spi_data,_nd_hal_gpio_write
	FNCALL	_spi_data,_nd_hal_spi_write
	FNCALL	_par_data,_nd_hal_gpio_write
	FNCALL	_par_data,_nd_hal_par_write
	FNCALL	_i2c_data,_nd_hal_i2c_write
	FNCALL	_nd_bus_cmd,_i2c_cmd
	FNCALL	_nd_bus_cmd,_par_cmd
	FNCALL	_nd_bus_cmd,_spi_cmd
	FNCALL	_spi_cmd,_nd_hal_gpio_write
	FNCALL	_spi_cmd,_nd_hal_spi_write
	FNCALL	_par_cmd,_nd_hal_gpio_write
	FNCALL	_par_cmd,_nd_hal_par_write
	FNCALL	_i2c_cmd,_nd_hal_i2c_write
	FNCALL	_st77_fill_pixels,_nd_bus_fill
	FNCALL	_st77_fill_pixels,_nd_color_pack
	FNCALL	_nd_bus_fill,_i2c_fill
	FNCALL	_nd_bus_fill,_par_fill
	FNCALL	_nd_bus_fill,_spi_fill
	FNCALL	_spi_fill,_nd_hal_gpio_write
	FNCALL	_spi_fill,_nd_hal_spi_fill
	FNCALL	_nd_hal_spi_fill,_nd_hal_spi_write
	FNCALL	_nd_hal_spi_write,_nd_hal_gpio_write
	FNCALL	_par_fill,_nd_hal_gpio_write
	FNCALL	_par_fill,_nd_hal_par_write
	FNCALL	_i2c_fill,___lbdiv
	FNCALL	_i2c_fill,___lbmod
	FNCALL	_i2c_fill,___lldiv
	FNCALL	_i2c_fill,___lmul
	FNCALL	_i2c_fill,___lwdiv
	FNCALL	_i2c_fill,_nd_hal_i2c_write
	FNCALL	_buf_pixel,___lldiv
	FNCALL	_buf_pixel,___lmul
	FNCALL	_buf_pixel,_nd_color_pack
	FNCALL	_buf_pixel,_nd_color_pack_bits
	FNCALL	_nd_color_pack_bits,___lldiv
	FNCALL	_nd_color_pack_bits,___llmod
	FNCALL	_nd_color_pack_bits,___lwdiv
	FNCALL	_nd_color_pack_bits,_nd_color_to_gray2
	FNCALL	_nd_color_pack_bits,_nd_color_to_gray4
	FNCALL	_nd_color_pack_bits,_nd_color_to_mono
	FNCALL	_nd_color_to_mono,_nd_color_luma
	FNCALL	_nd_color_to_gray4,_nd_color_luma
	FNCALL	_nd_color_to_gray2,_nd_color_luma
	FNCALL	_nd_color_pack,_nd_color_to_gray8
	FNCALL	_nd_color_pack,_nd_color_to_rgb332
	FNCALL	_nd_color_pack,_nd_color_to_rgb565
	FNCALL	_nd_color_to_gray8,_nd_color_luma
	FNROOT	_main
psect	mediumconst,class=MEDIUMCONST,space=0,reloc=2,noexec
global __pmediumconst
__pmediumconst:
	db	0
	file	"../../src/core/nd_color.c"
	line	174
_BAYER4:
	db	low(0)
	db	low(088h)
	db	low(022h)
	db	low(0AAh)
	db	low(0CCh)
	db	low(044h)
	db	low(0EEh)
	db	low(066h)
	db	low(033h)
	db	low(0BBh)
	db	low(011h)
	db	low(099h)
	db	low(0FFh)
	db	low(077h)
	db	low(0DDh)
	db	low(055h)
	global __end_of_BAYER4
__end_of_BAYER4:
	global	_nd_pixfmt_bits
psect	mediumconst
	file	"../../src/core/nd_color.c"
	line	10
_nd_pixfmt_bits:
	db	low(01h)
	db	low(02h)
	db	low(04h)
	db	low(08h)
	db	low(08h)
	db	low(010h)
	db	low(012h)
	db	low(018h)
	global __end_of_nd_pixfmt_bits
__end_of_nd_pixfmt_bits:
	global	_FONT5X7_BITS
psect	mediumconst
	file	"../../src/core/nd_font5x7.c"
	line	17
_FONT5X7_BITS:
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(0)
	db	low(020h)
	db	low(050h)
	db	low(050h)
	db	low(050h)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(050h)
	db	low(050h)
	db	low(0F8h)
	db	low(050h)
	db	low(0F8h)
	db	low(050h)
	db	low(050h)
	db	low(020h)
	db	low(078h)
	db	low(0A0h)
	db	low(070h)
	db	low(028h)
	db	low(0F0h)
	db	low(020h)
	db	low(0C0h)
	db	low(0C8h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(098h)
	db	low(018h)
	db	low(040h)
	db	low(0A0h)
	db	low(0A0h)
	db	low(040h)
	db	low(0A8h)
	db	low(090h)
	db	low(068h)
	db	low(020h)
	db	low(020h)
	db	low(040h)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(040h)
	db	low(040h)
	db	low(020h)
	db	low(010h)
	db	low(040h)
	db	low(020h)
	db	low(010h)
	db	low(010h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(0)
	db	low(020h)
	db	low(0A8h)
	db	low(070h)
	db	low(0A8h)
	db	low(020h)
	db	low(0)
	db	low(0)
	db	low(020h)
	db	low(020h)
	db	low(0F8h)
	db	low(020h)
	db	low(020h)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(060h)
	db	low(020h)
	db	low(040h)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0F8h)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(060h)
	db	low(060h)
	db	low(0)
	db	low(08h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(080h)
	db	low(0)
	db	low(070h)
	db	low(088h)
	db	low(098h)
	db	low(0A8h)
	db	low(0C8h)
	db	low(088h)
	db	low(070h)
	db	low(020h)
	db	low(060h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(070h)
	db	low(070h)
	db	low(088h)
	db	low(08h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(0F8h)
	db	low(0F8h)
	db	low(010h)
	db	low(020h)
	db	low(010h)
	db	low(08h)
	db	low(088h)
	db	low(070h)
	db	low(010h)
	db	low(030h)
	db	low(050h)
	db	low(090h)
	db	low(0F8h)
	db	low(010h)
	db	low(010h)
	db	low(0F8h)
	db	low(080h)
	db	low(0F0h)
	db	low(08h)
	db	low(08h)
	db	low(088h)
	db	low(070h)
	db	low(030h)
	db	low(040h)
	db	low(080h)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(0F8h)
	db	low(08h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(040h)
	db	low(040h)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(078h)
	db	low(08h)
	db	low(010h)
	db	low(060h)
	db	low(0)
	db	low(060h)
	db	low(060h)
	db	low(0)
	db	low(060h)
	db	low(060h)
	db	low(0)
	db	low(0)
	db	low(060h)
	db	low(060h)
	db	low(0)
	db	low(060h)
	db	low(020h)
	db	low(040h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(080h)
	db	low(040h)
	db	low(020h)
	db	low(010h)
	db	low(0)
	db	low(0)
	db	low(0F8h)
	db	low(0)
	db	low(0F8h)
	db	low(0)
	db	low(0)
	db	low(040h)
	db	low(020h)
	db	low(010h)
	db	low(08h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(070h)
	db	low(088h)
	db	low(08h)
	db	low(010h)
	db	low(020h)
	db	low(0)
	db	low(020h)
	db	low(070h)
	db	low(088h)
	db	low(08h)
	db	low(068h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(070h)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(0F8h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(0F0h)
	db	low(070h)
	db	low(088h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(088h)
	db	low(070h)
	db	low(0E0h)
	db	low(090h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(090h)
	db	low(0E0h)
	db	low(0F8h)
	db	low(080h)
	db	low(080h)
	db	low(0F0h)
	db	low(080h)
	db	low(080h)
	db	low(0F8h)
	db	low(0F8h)
	db	low(080h)
	db	low(080h)
	db	low(0F0h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(070h)
	db	low(088h)
	db	low(080h)
	db	low(0B8h)
	db	low(088h)
	db	low(088h)
	db	low(078h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(0F8h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(070h)
	db	low(038h)
	db	low(010h)
	db	low(010h)
	db	low(010h)
	db	low(010h)
	db	low(090h)
	db	low(060h)
	db	low(088h)
	db	low(090h)
	db	low(0A0h)
	db	low(0C0h)
	db	low(0A0h)
	db	low(090h)
	db	low(088h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(0F8h)
	db	low(088h)
	db	low(0D8h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(0C8h)
	db	low(0A8h)
	db	low(098h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(0F0h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(0A8h)
	db	low(090h)
	db	low(068h)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(0F0h)
	db	low(0A0h)
	db	low(090h)
	db	low(088h)
	db	low(078h)
	db	low(080h)
	db	low(080h)
	db	low(070h)
	db	low(08h)
	db	low(08h)
	db	low(0F0h)
	db	low(0F8h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(050h)
	db	low(020h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(050h)
	db	low(088h)
	db	low(088h)
	db	low(050h)
	db	low(020h)
	db	low(050h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(050h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(0F8h)
	db	low(08h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(080h)
	db	low(0F8h)
	db	low(070h)
	db	low(040h)
	db	low(040h)
	db	low(040h)
	db	low(040h)
	db	low(040h)
	db	low(070h)
	db	low(0)
	db	low(080h)
	db	low(040h)
	db	low(020h)
	db	low(010h)
	db	low(08h)
	db	low(0)
	db	low(070h)
	db	low(010h)
	db	low(010h)
	db	low(010h)
	db	low(010h)
	db	low(010h)
	db	low(070h)
	db	low(020h)
	db	low(050h)
	db	low(088h)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0F8h)
	db	low(040h)
	db	low(020h)
	db	low(010h)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(0)
	db	low(070h)
	db	low(08h)
	db	low(078h)
	db	low(088h)
	db	low(078h)
	db	low(080h)
	db	low(080h)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(0F0h)
	db	low(0)
	db	low(0)
	db	low(070h)
	db	low(088h)
	db	low(080h)
	db	low(088h)
	db	low(070h)
	db	low(08h)
	db	low(08h)
	db	low(078h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(078h)
	db	low(0)
	db	low(0)
	db	low(070h)
	db	low(088h)
	db	low(0F8h)
	db	low(080h)
	db	low(070h)
	db	low(030h)
	db	low(048h)
	db	low(040h)
	db	low(0E0h)
	db	low(040h)
	db	low(040h)
	db	low(040h)
	db	low(0)
	db	low(078h)
	db	low(088h)
	db	low(088h)
	db	low(078h)
	db	low(08h)
	db	low(070h)
	db	low(080h)
	db	low(080h)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(020h)
	db	low(0)
	db	low(060h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(070h)
	db	low(010h)
	db	low(0)
	db	low(030h)
	db	low(010h)
	db	low(010h)
	db	low(090h)
	db	low(060h)
	db	low(080h)
	db	low(080h)
	db	low(090h)
	db	low(0A0h)
	db	low(0C0h)
	db	low(0A0h)
	db	low(090h)
	db	low(060h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(070h)
	db	low(0)
	db	low(0)
	db	low(0D0h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(0)
	db	low(0)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(0)
	db	low(0)
	db	low(070h)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(070h)
	db	low(0)
	db	low(0F0h)
	db	low(088h)
	db	low(088h)
	db	low(0F0h)
	db	low(080h)
	db	low(080h)
	db	low(0)
	db	low(078h)
	db	low(088h)
	db	low(088h)
	db	low(078h)
	db	low(08h)
	db	low(08h)
	db	low(0)
	db	low(0)
	db	low(0B0h)
	db	low(0C8h)
	db	low(080h)
	db	low(080h)
	db	low(080h)
	db	low(0)
	db	low(0)
	db	low(078h)
	db	low(080h)
	db	low(070h)
	db	low(08h)
	db	low(0F0h)
	db	low(040h)
	db	low(040h)
	db	low(0E0h)
	db	low(040h)
	db	low(040h)
	db	low(048h)
	db	low(030h)
	db	low(0)
	db	low(0)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(098h)
	db	low(068h)
	db	low(0)
	db	low(0)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(050h)
	db	low(020h)
	db	low(0)
	db	low(0)
	db	low(088h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(0A8h)
	db	low(050h)
	db	low(0)
	db	low(0)
	db	low(088h)
	db	low(050h)
	db	low(020h)
	db	low(050h)
	db	low(088h)
	db	low(0)
	db	low(088h)
	db	low(088h)
	db	low(088h)
	db	low(078h)
	db	low(08h)
	db	low(070h)
	db	low(0)
	db	low(0)
	db	low(0F8h)
	db	low(010h)
	db	low(020h)
	db	low(040h)
	db	low(0F8h)
	db	low(010h)
	db	low(020h)
	db	low(020h)
	db	low(040h)
	db	low(020h)
	db	low(020h)
	db	low(010h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(020h)
	db	low(040h)
	db	low(020h)
	db	low(020h)
	db	low(010h)
	db	low(020h)
	db	low(020h)
	db	low(040h)
	db	low(0)
	db	low(0)
	db	low(040h)
	db	low(0A8h)
	db	low(010h)
	db	low(0)
	db	low(0)
	global __end_of_FONT5X7_BITS
__end_of_FONT5X7_BITS:
	global	_ST7789_INIT
psect	mediumconst
	file	"../../src/panels/color/nd_st7789.c"
	line	32
_ST7789_INIT:
	db	low(01h)
	db	low(080h)
	db	low(096h)
	db	low(011h)
	db	low(080h)
	db	low(078h)
	db	low(03Ah)
	db	low(01h)
	db	low(055h)
	db	low(0B2h)
	db	low(05h)
	db	low(0Ch)
	db	low(0Ch)
	db	low(0)
	db	low(033h)
	db	low(033h)
	db	low(0B7h)
	db	low(01h)
	db	low(035h)
	db	low(0BBh)
	db	low(01h)
	db	low(019h)
	db	low(0C0h)
	db	low(01h)
	db	low(02Ch)
	db	low(0C2h)
	db	low(01h)
	db	low(01h)
	db	low(0C3h)
	db	low(01h)
	db	low(012h)
	db	low(0C4h)
	db	low(01h)
	db	low(020h)
	db	low(0C6h)
	db	low(01h)
	db	low(0Fh)
	db	low(0D0h)
	db	low(02h)
	db	low(0A4h)
	db	low(0A1h)
	db	low(0E0h)
	db	low(0Eh)
	db	low(0D0h)
	db	low(04h)
	db	low(0Dh)
	db	low(011h)
	db	low(013h)
	db	low(02Bh)
	db	low(03Fh)
	db	low(054h)
	db	low(04Ch)
	db	low(018h)
	db	low(0Dh)
	db	low(0Bh)
	db	low(01Fh)
	db	low(023h)
	db	low(0E1h)
	db	low(0Eh)
	db	low(0D0h)
	db	low(04h)
	db	low(0Ch)
	db	low(011h)
	db	low(013h)
	db	low(02Ch)
	db	low(03Fh)
	db	low(044h)
	db	low(051h)
	db	low(02Fh)
	db	low(01Fh)
	db	low(01Fh)
	db	low(020h)
	db	low(023h)
	db	low(013h)
	db	low(080h)
	db	low(0Ah)
	db	low(029h)
	db	low(080h)
	db	low(064h)
	db	low(0)
	db	low(0FFh)
	global __end_of_ST7789_INIT
__end_of_ST7789_INIT:
	global	_nd_st77xx_vt
psect	mediumconst
	file	"../../src/panels/color/nd_st77xx.c"
	line	128
_nd_st77xx_vt:
	
		db	low(_st77_init)
	db	high(_st77_init)

	
		db	low(_st77_set_window)
	db	high(_st77_set_window)

		db	low(0)
	db	high(0)

	
		db	low(_st77_fill_pixels)
	db	high(_st77_fill_pixels)

	
		db	low(_st77_set_rotation)
	db	high(_st77_set_rotation)

	
		db	low(_st77_set_invert)
	db	high(_st77_set_invert)

		db	low(0)
	db	high(0)

		db	low(0)
	db	high(0)

	global __end_of_nd_st77xx_vt
__end_of_nd_st77xx_vt:
	global	_PAR_VT
psect	mediumconst
	file	"../../src/core/nd_bus.c"
	line	224
_PAR_VT:
	
		db	low(_par_begin)
	db	high(_par_begin)

		db	low(0)
	db	high(0)

	
		db	low(_par_cmd)
	db	high(_par_cmd)

	
		db	low(_par_data)
	db	high(_par_data)

	
		db	low(_par_fill)
	db	high(_par_fill)

	
		db	low(_par_select)
	db	high(_par_select)

	global __end_of_PAR_VT
__end_of_PAR_VT:
	global	_I2C_VT
psect	mediumconst
	file	"../../src/core/nd_bus.c"
	line	156
_I2C_VT:
	
		db	low(_i2c_begin)
	db	high(_i2c_begin)

		db	low(0)
	db	high(0)

	
		db	low(_i2c_cmd)
	db	high(_i2c_cmd)

	
		db	low(_i2c_data)
	db	high(_i2c_data)

	
		db	low(_i2c_fill)
	db	high(_i2c_fill)

	
		db	low(_i2c_select)
	db	high(_i2c_select)

	global __end_of_I2C_VT
__end_of_I2C_VT:
	global	_SPI_VT
psect	mediumconst
	file	"../../src/core/nd_bus.c"
	line	78
_SPI_VT:
	
		db	low(_spi_begin)
	db	high(_spi_begin)

		db	low(0)
	db	high(0)

	
		db	low(_spi_cmd)
	db	high(_spi_cmd)

	
		db	low(_spi_data)
	db	high(_spi_data)

	
		db	low(_spi_fill)
	db	high(_spi_fill)

	
		db	low(_spi_select)
	db	high(_spi_select)

	global __end_of_SPI_VT
__end_of_SPI_VT:
	global	_nd_font5x7
psect	mediumconst
	file	"../../src/core/nd_font5x7.c"
	line	115
_nd_font5x7:
	db	low(0)
	db	low(020h)
	db	low(07Eh)
	db	low(05h)
	db	low(07h)
	db	low(06h)
	db	low(07h)
		db	low(_FONT5X7_BITS)
	db	high(_FONT5X7_BITS)

		db	low(0)
	db	high(0)

	global __end_of_nd_font5x7
__end_of_nd_font5x7:
	global	_nd_pixfmt_bits
	global	_FONT5X7_BITS
	global	_ST7789_INIT
	global	_nd_st77xx_vt
	global	_PAR_VT
	global	_I2C_VT
	global	_SPI_VT
	global	_nd_font5x7
	global	loop@n
	global	_g_ticks
	global	_txt
	global	_bus
	global	_gfx
	global	_panel
	global	_LATC
_LATC	set	0xF8B
	global	_LATB
_LATB	set	0xF8A
	global	_TRISC
_TRISC	set	0xF94
	global	_TRISB
_TRISB	set	0xF93
	
STR_2:
	db	78	;'N'
	db	105	;'i'
	db	117	;'u'
	db	115	;'s'
	db	68	;'D'
	db	105	;'i'
	db	115	;'s'
	db	112	;'p'
	db	108	;'l'
	db	97	;'a'
	db	121	;'y'
	db	0
	
STR_1:
	db	80	;'P'
	db	73	;'I'
	db	67	;'C'
	db	49	;'1'
	db	56	;'8'
	db	0
; #config settings
	config pad_punits      = on
	config apply_mask      = off
	config ignore_cmsgs    = off
	config default_configs = off
	config default_idlocs  = off
	file	"demo.s"
	line	#
psect	cinit,class=CODE,delta=1,reloc=2
global __pcinit
__pcinit:
global start_initialization
start_initialization:

global __initialization
__initialization:
psect	bssCOMRAM,class=COMRAM,space=1,noexec,lowdata
global __pbssCOMRAM
__pbssCOMRAM:
loop@n:
       ds      1
psect	bssBANK0,class=BANK0,space=1,noexec,lowdata
global __pbssBANK0
__pbssBANK0:
_g_ticks:
       ds      4
_txt:
       ds      18
psect	bssBANK1,class=BANK1,space=1,noexec,lowdata
global __pbssBANK1
__pbssBANK1:
_bus:
       ds      50
_gfx:
       ds      35
_panel:
       ds      29
	file	"demo.s"
	line	#
psect	cinit
; Clear objects allocated to BANK1 (114 bytes)
	global __pbssBANK1
lfsr	0,__pbssBANK1
movlw	114
clear_0:
clrf	postinc0,c
decf	wreg
bnz	clear_0
; Clear objects allocated to BANK0 (22 bytes)
	global __pbssBANK0
lfsr	0,__pbssBANK0
movlw	22
clear_1:
clrf	postinc0,c
decf	wreg
bnz	clear_1
; Clear objects allocated to COMRAM (1 bytes)
	global __pbssCOMRAM
clrf	(__pbssCOMRAM+0)&0xffh,c
psect cinit,class=CODE,delta=1
global end_of_initialization,__end_of__initialization

;End of C runtime variable initialization code

end_of_initialization:
__end_of__initialization:
	GLOBAL	__Lmediumconst
	movlw	low highword(__Lmediumconst)
	movwf	tblptru
movlb 0
goto _main	;jump to C main() function
psect	cstackBANK1,class=BANK1,space=1,noexec,lowdata
global __pcstackBANK1
__pcstackBANK1:
	global	setup@cfg
setup@cfg:	; 16 bytes @ 0x0
	ds   16
	global	setup@spi
setup@spi:	; 14 bytes @ 0x10
	ds   14
psect	cstackBANK0,class=BANK0,space=1,noexec,lowdata
global __pcstackBANK0
__pcstackBANK0:
	global	_nd_gfx_fill_rect$5636
_nd_gfx_fill_rect$5636:	; 4 bytes @ 0x0
	ds   4
	global	nd_gfx_fill_rect@iy
nd_gfx_fill_rect@iy:	; 2 bytes @ 0x4
	ds   2
	global	nd_gfx_fill_rect@ix
nd_gfx_fill_rect@ix:	; 2 bytes @ 0x6
	ds   2
	global	nd_gfx_fill_rect@p
nd_gfx_fill_rect@p:	; 2 bytes @ 0x8
	ds   2
	global	nd_gfx_fill_rect@x1
nd_gfx_fill_rect@x1:	; 2 bytes @ 0xA
	ds   2
	global	nd_gfx_fill_rect@y1
nd_gfx_fill_rect@y1:	; 2 bytes @ 0xC
	ds   2
?_draw_scaled:	; 1 bytes @ 0xE
	global	draw_scaled@g
draw_scaled@g:	; 2 bytes @ 0xE
	ds   2
	global	draw_scaled@t
draw_scaled@t:	; 1 bytes @ 0x10
	ds   1
	global	draw_scaled@bits
draw_scaled@bits:	; 2 bytes @ 0x11
	ds   2
	global	draw_scaled@x0
draw_scaled@x0:	; 2 bytes @ 0x13
	ds   2
	global	draw_scaled@y0
draw_scaled@y0:	; 2 bytes @ 0x15
	ds   2
	global	draw_scaled@w
draw_scaled@w:	; 1 bytes @ 0x17
	ds   1
	global	draw_scaled@h
draw_scaled@h:	; 1 bytes @ 0x18
	ds   1
	global	draw_scaled@row_octets
draw_scaled@row_octets:	; 2 bytes @ 0x19
	ds   2
	global	draw_scaled@idx
draw_scaled@idx:	; 2 bytes @ 0x1B
	ds   2
	global	draw_scaled@octet
draw_scaled@octet:	; 1 bytes @ 0x1D
	ds   1
	global	draw_scaled@on
draw_scaled@on:	; 1 bytes @ 0x1E
	ds   1
	global	draw_scaled@row
draw_scaled@row:	; 1 bytes @ 0x1F
	ds   1
	global	draw_scaled@px
draw_scaled@px:	; 2 bytes @ 0x20
	ds   2
	global	draw_scaled@py
draw_scaled@py:	; 2 bytes @ 0x22
	ds   2
	global	draw_scaled@col
draw_scaled@col:	; 1 bytes @ 0x24
	ds   1
?_nd_text_char:	; 2 bytes @ 0x25
	global	nd_text_char@g
nd_text_char@g:	; 2 bytes @ 0x25
	ds   2
	global	nd_text_char@t
nd_text_char@t:	; 1 bytes @ 0x27
	ds   1
	global	nd_text_char@ch
nd_text_char@ch:	; 1 bytes @ 0x28
	ds   1
??_nd_text_char:	; 1 bytes @ 0x29
	ds   21
	global	nd_text_char@cell_octets
nd_text_char@cell_octets:	; 2 bytes @ 0x3E
	ds   2
	global	nd_text_char@off
nd_text_char@off:	; 2 bytes @ 0x40
	ds   2
	global	nd_text_char@xo
nd_text_char@xo:	; 1 bytes @ 0x42
	ds   1
	global	nd_text_char@yo
nd_text_char@yo:	; 1 bytes @ 0x43
	ds   1
	global	_nd_text_char$3680
_nd_text_char$3680:	; 2 bytes @ 0x44
	ds   2
	global	_nd_text_char$3681
_nd_text_char$3681:	; 2 bytes @ 0x46
	ds   2
	global	nd_text_char@gw
nd_text_char@gw:	; 1 bytes @ 0x48
	ds   1
	global	nd_text_char@gh
nd_text_char@gh:	; 1 bytes @ 0x49
	ds   1
	global	nd_text_char@advance
nd_text_char@advance:	; 2 bytes @ 0x4A
	ds   2
	global	nd_text_char@gl
nd_text_char@gl:	; 2 bytes @ 0x4C
	ds   2
	global	nd_text_char@f
nd_text_char@f:	; 2 bytes @ 0x4E
	ds   2
?_nd_text_print:	; 1 bytes @ 0x50
	global	nd_text_print@g
nd_text_print@g:	; 2 bytes @ 0x50
	ds   2
	global	nd_text_print@t
nd_text_print@t:	; 1 bytes @ 0x52
	ds   1
	global	nd_text_print@s
nd_text_print@s:	; 2 bytes @ 0x53
	ds   2
psect	cstackCOMRAM,class=COMRAM,space=1,noexec,lowdata
global __pcstackCOMRAM
__pcstackCOMRAM:
?_nd_text_init:	; 1 bytes @ 0x0
?_nd_text_set_color:	; 1 bytes @ 0x0
?_nd_text_set_size:	; 1 bytes @ 0x0
?_nd_text_set_cursor:	; 1 bytes @ 0x0
?_nd_gfx_clear_clip:	; 1 bytes @ 0x0
?_setup:	; 1 bytes @ 0x0
?_loop:	; 1 bytes @ 0x0
?_nd_hal_gpio_config:	; 1 bytes @ 0x0
?_nd_hal_gpio_write:	; 1 bytes @ 0x0
?_nd_hal_delay_us:	; 1 bytes @ 0x0
?_nd_hal_i2c_init:	; 1 bytes @ 0x0
?_nd_hal_i2c_write:	; 1 bytes @ 0x0
?_nd_hal_par_init:	; 1 bytes @ 0x0
?_nd_hal_par_write:	; 1 bytes @ 0x0
?_bus_clear:	; 1 bytes @ 0x0
?_nd_panel_apply_size:	; 1 bytes @ 0x0
?_nd_panel_offsets:	; 1 bytes @ 0x0
?_nd_color_to_rgb332:	; 1 bytes @ 0x0
?_nd_color_luma:	; 1 bytes @ 0x0
?_mark_dirty:	; 1 bytes @ 0x0
?_clipped:	; 1 bytes @ 0x0
?_madctl_for:	; 1 bytes @ 0x0
?_base:	; 1 bytes @ 0x0
?___lbdiv:	; 1 bytes @ 0x0
?___lbmod:	; 1 bytes @ 0x0
	global	?_glyph_of
?_glyph_of:	; 2 bytes @ 0x0
?_main:	; 2 bytes @ 0x0
	global	?_nd_color_to_rgb565
?_nd_color_to_rgb565:	; 2 bytes @ 0x0
	global	?_nd_text_height
?_nd_text_height:	; 2 bytes @ 0x0
	global	?___awdiv
?___awdiv:	; 2 bytes @ 0x0
	global	?___lwdiv
?___lwdiv:	; 2 bytes @ 0x0
	global	?___lldiv
?___lldiv:	; 4 bytes @ 0x0
	global	?___llmod
?___llmod:	; 4 bytes @ 0x0
	global	nd_text_init@t
nd_text_init@t:	; 1 bytes @ 0x0
	global	nd_text_set_cursor@t
nd_text_set_cursor@t:	; 1 bytes @ 0x0
	global	nd_text_set_color@t
nd_text_set_color@t:	; 1 bytes @ 0x0
	global	nd_text_set_size@t
nd_text_set_size@t:	; 1 bytes @ 0x0
	global	nd_text_height@t
nd_text_height@t:	; 1 bytes @ 0x0
	global	___lbdiv@divisor
___lbdiv@divisor:	; 1 bytes @ 0x0
	global	___lbmod@divisor
___lbmod@divisor:	; 1 bytes @ 0x0
	global	nd_hal_gpio_config@pin
nd_hal_gpio_config@pin:	; 2 bytes @ 0x0
	global	nd_hal_gpio_write@pin
nd_hal_gpio_write@pin:	; 2 bytes @ 0x0
	global	nd_hal_delay_us@us
nd_hal_delay_us@us:	; 2 bytes @ 0x0
	global	nd_hal_i2c_init@cfg
nd_hal_i2c_init@cfg:	; 2 bytes @ 0x0
	global	nd_hal_i2c_write@cfg
nd_hal_i2c_write@cfg:	; 2 bytes @ 0x0
	global	nd_hal_par_init@cfg
nd_hal_par_init@cfg:	; 2 bytes @ 0x0
	global	nd_hal_par_write@cfg
nd_hal_par_write@cfg:	; 2 bytes @ 0x0
	global	bus_clear@bus
bus_clear@bus:	; 2 bytes @ 0x0
	global	nd_panel_apply_size@panel
nd_panel_apply_size@panel:	; 2 bytes @ 0x0
	global	nd_panel_offsets@panel
nd_panel_offsets@panel:	; 2 bytes @ 0x0
	global	nd_gfx_clear_clip@g
nd_gfx_clear_clip@g:	; 2 bytes @ 0x0
	global	mark_dirty@g
mark_dirty@g:	; 2 bytes @ 0x0
	global	clipped@g
clipped@g:	; 2 bytes @ 0x0
	global	glyph_of@f
glyph_of@f:	; 2 bytes @ 0x0
	global	madctl_for@p
madctl_for@p:	; 2 bytes @ 0x0
	global	base@c
base@c:	; 2 bytes @ 0x0
	global	___awdiv@dividend
___awdiv@dividend:	; 2 bytes @ 0x0
	global	___lwdiv@dividend
___lwdiv@dividend:	; 2 bytes @ 0x0
	global	nd_color_to_rgb565@c
nd_color_to_rgb565@c:	; 4 bytes @ 0x0
	global	nd_color_to_rgb332@c
nd_color_to_rgb332@c:	; 4 bytes @ 0x0
	global	nd_color_luma@c
nd_color_luma@c:	; 4 bytes @ 0x0
	global	___lldiv@dividend
___lldiv@dividend:	; 4 bytes @ 0x0
	global	___llmod@dividend
___llmod@dividend:	; 4 bytes @ 0x0
	ds   1
	global	nd_text_set_size@sx
nd_text_set_size@sx:	; 1 bytes @ 0x1
	global	___lbdiv@dividend
___lbdiv@dividend:	; 1 bytes @ 0x1
	global	___lbmod@dividend
___lbmod@dividend:	; 1 bytes @ 0x1
	global	nd_text_init@font
nd_text_init@font:	; 2 bytes @ 0x1
	global	nd_text_set_cursor@x
nd_text_set_cursor@x:	; 2 bytes @ 0x1
	global	nd_text_set_color@fg
nd_text_set_color@fg:	; 4 bytes @ 0x1
??___lbdiv:	; 1 bytes @ 0x1
??___lbmod:	; 1 bytes @ 0x1
	ds   1
?_nd_bus_spi_setup:	; 1 bytes @ 0x2
?_nd_st7789_cfg_240x240:	; 1 bytes @ 0x2
?_nd_hal_delay_ms:	; 1 bytes @ 0x2
	global	nd_hal_gpio_config@mode
nd_hal_gpio_config@mode:	; 1 bytes @ 0x2
	global	nd_hal_gpio_write@level
nd_hal_gpio_write@level:	; 1 bytes @ 0x2
	global	nd_hal_i2c_write@prefix
nd_hal_i2c_write@prefix:	; 1 bytes @ 0x2
	global	nd_hal_par_write@data
nd_hal_par_write@data:	; 1 bytes @ 0x2
	global	nd_panel_offsets@col
nd_panel_offsets@col:	; 1 bytes @ 0x2
	global	nd_text_set_size@sy
nd_text_set_size@sy:	; 1 bytes @ 0x2
	global	glyph_of@ch
glyph_of@ch:	; 1 bytes @ 0x2
	global	madctl_for@rotation
madctl_for@rotation:	; 1 bytes @ 0x2
	global	___lbdiv@counter
___lbdiv@counter:	; 1 bytes @ 0x2
	global	___lbmod@counter
___lbmod@counter:	; 1 bytes @ 0x2
	global	nd_hal_delay_ms@ms
nd_hal_delay_ms@ms:	; 2 bytes @ 0x2
	global	nd_bus_spi_setup@bus
nd_bus_spi_setup@bus:	; 2 bytes @ 0x2
	global	mark_dirty@x
mark_dirty@x:	; 2 bytes @ 0x2
	global	clipped@x
clipped@x:	; 2 bytes @ 0x2
	global	nd_st7789_cfg_240x240@cfg
nd_st7789_cfg_240x240@cfg:	; 2 bytes @ 0x2
	global	___awdiv@divisor
___awdiv@divisor:	; 2 bytes @ 0x2
	global	___lwdiv@divisor
___lwdiv@divisor:	; 2 bytes @ 0x2
??_nd_gfx_clear_clip:	; 1 bytes @ 0x2
??_nd_hal_delay_us:	; 1 bytes @ 0x2
??_nd_hal_i2c_init:	; 1 bytes @ 0x2
??_nd_hal_par_init:	; 1 bytes @ 0x2
??_bus_clear:	; 1 bytes @ 0x2
??_nd_panel_apply_size:	; 1 bytes @ 0x2
??_nd_text_height:	; 1 bytes @ 0x2
??_base:	; 1 bytes @ 0x2
	ds   1
	global	nd_hal_i2c_write@data
nd_hal_i2c_write@data:	; 1 bytes @ 0x3
	global	nd_panel_offsets@row
nd_panel_offsets@row:	; 1 bytes @ 0x3
	global	___lbdiv@quotient
___lbdiv@quotient:	; 1 bytes @ 0x3
	global	___lbmod@rem
___lbmod@rem:	; 1 bytes @ 0x3
	global	nd_text_set_cursor@y
nd_text_set_cursor@y:	; 2 bytes @ 0x3
	global	_nd_text_set_size$3557
_nd_text_set_size$3557:	; 2 bytes @ 0x3
	global	nd_hal_par_write@octets
nd_hal_par_write@octets:	; 4 bytes @ 0x3
??_nd_text_init:	; 1 bytes @ 0x3
??_nd_text_set_size:	; 1 bytes @ 0x3
??_glyph_of:	; 1 bytes @ 0x3
??_nd_hal_gpio_config:	; 1 bytes @ 0x3
??_nd_hal_gpio_write:	; 1 bytes @ 0x3
??_madctl_for:	; 1 bytes @ 0x3
	ds   1
	global	madctl_for@m
madctl_for@m:	; 1 bytes @ 0x4
	global	___awdiv@counter
___awdiv@counter:	; 1 bytes @ 0x4
	global	___lwdiv@counter
___lwdiv@counter:	; 1 bytes @ 0x4
	global	nd_bus_spi_setup@cfg
nd_bus_spi_setup@cfg:	; 2 bytes @ 0x4
	global	mark_dirty@y
mark_dirty@y:	; 2 bytes @ 0x4
	global	clipped@y
clipped@y:	; 2 bytes @ 0x4
	global	nd_hal_i2c_write@octets
nd_hal_i2c_write@octets:	; 4 bytes @ 0x4
	global	___lldiv@divisor
___lldiv@divisor:	; 4 bytes @ 0x4
	global	___llmod@divisor
___llmod@divisor:	; 4 bytes @ 0x4
??_nd_st7789_cfg_240x240:	; 1 bytes @ 0x4
??_nd_hal_delay_ms:	; 1 bytes @ 0x4
??_nd_panel_offsets:	; 1 bytes @ 0x4
??_nd_color_to_rgb565:	; 1 bytes @ 0x4
??_nd_color_to_rgb332:	; 1 bytes @ 0x4
??_nd_color_luma:	; 1 bytes @ 0x4
??___awdiv:	; 1 bytes @ 0x4
??___lwdiv:	; 1 bytes @ 0x4
	ds   1
	global	nd_hal_gpio_config@mask
nd_hal_gpio_config@mask:	; 1 bytes @ 0x5
	global	nd_hal_gpio_write@mask
nd_hal_gpio_write@mask:	; 1 bytes @ 0x5
	global	___awdiv@sign
___awdiv@sign:	; 1 bytes @ 0x5
	global	_nd_text_set_size$3558
_nd_text_set_size$3558:	; 2 bytes @ 0x5
	global	___lwdiv@quotient
___lwdiv@quotient:	; 2 bytes @ 0x5
	global	nd_text_set_color@bg
nd_text_set_color@bg:	; 4 bytes @ 0x5
??_nd_text_set_cursor:	; 1 bytes @ 0x5
	ds   1
?_nd_hal_spi_init:	; 1 bytes @ 0x6
?_nd_hal_spi_write:	; 1 bytes @ 0x6
?_spi_select:	; 1 bytes @ 0x6
?_i2c_select:	; 1 bytes @ 0x6
?_par_select:	; 1 bytes @ 0x6
?_nd_bus_reset_pulse:	; 1 bytes @ 0x6
	global	nd_hal_spi_init@cfg
nd_hal_spi_init@cfg:	; 2 bytes @ 0x6
	global	nd_hal_spi_write@cfg
nd_hal_spi_write@cfg:	; 2 bytes @ 0x6
	global	spi_select@bus
spi_select@bus:	; 2 bytes @ 0x6
i2c_select@bus:	; 2 bytes @ 0x6
	global	par_select@bus
par_select@bus:	; 2 bytes @ 0x6
	global	nd_bus_spi_setup@dc
nd_bus_spi_setup@dc:	; 2 bytes @ 0x6
	global	nd_bus_reset_pulse@bus
nd_bus_reset_pulse@bus:	; 2 bytes @ 0x6
	global	mark_dirty@w
mark_dirty@w:	; 2 bytes @ 0x6
	global	___awdiv@quotient
___awdiv@quotient:	; 2 bytes @ 0x6
??_clipped:	; 1 bytes @ 0x6
	ds   1
??_nd_hal_par_write:	; 1 bytes @ 0x7
	ds   1
	global	nd_hal_spi_write@data
nd_hal_spi_write@data:	; 1 bytes @ 0x8
	global	spi_select@selected
spi_select@selected:	; 1 bytes @ 0x8
i2c_select@selected:	; 1 bytes @ 0x8
	global	par_select@selected
par_select@selected:	; 1 bytes @ 0x8
	global	___llmod@counter
___llmod@counter:	; 1 bytes @ 0x8
	global	nd_bus_spi_setup@rst
nd_bus_spi_setup@rst:	; 2 bytes @ 0x8
	global	nd_panel_offsets@spare_x
nd_panel_offsets@spare_x:	; 2 bytes @ 0x8
	global	mark_dirty@h
mark_dirty@h:	; 2 bytes @ 0x8
	global	___lldiv@quotient
___lldiv@quotient:	; 4 bytes @ 0x8
??_nd_hal_spi_init:	; 1 bytes @ 0x8
??_nd_hal_i2c_write:	; 1 bytes @ 0x8
??_nd_bus_reset_pulse:	; 1 bytes @ 0x8
??___lldiv:	; 1 bytes @ 0x8
??___llmod:	; 1 bytes @ 0x8
	ds   1
	global	nd_text_set_color@has_bg
nd_text_set_color@has_bg:	; 1 bytes @ 0x9
	global	nd_hal_spi_write@octets
nd_hal_spi_write@octets:	; 4 bytes @ 0x9
??_spi_select:	; 1 bytes @ 0x9
??_i2c_select:	; 1 bytes @ 0x9
??_par_select:	; 1 bytes @ 0x9
	ds   1
?_spi_begin:	; 1 bytes @ 0xA
?_i2c_begin:	; 1 bytes @ 0xA
?_par_begin:	; 1 bytes @ 0xA
	global	spi_begin@bus
spi_begin@bus:	; 2 bytes @ 0xA
	global	i2c_begin@bus
i2c_begin@bus:	; 2 bytes @ 0xA
	global	par_begin@bus
par_begin@bus:	; 2 bytes @ 0xA
	global	nd_bus_spi_setup@bl
nd_bus_spi_setup@bl:	; 2 bytes @ 0xA
	global	nd_panel_offsets@spare_y
nd_panel_offsets@spare_y:	; 2 bytes @ 0xA
??_nd_text_set_color:	; 1 bytes @ 0xA
??_mark_dirty:	; 1 bytes @ 0xA
	ds   1
?_nd_bus_select:	; 1 bytes @ 0xB
	global	nd_bus_select@bus
nd_bus_select@bus:	; 2 bytes @ 0xB
	ds   1
	global	___lldiv@counter
___lldiv@counter:	; 1 bytes @ 0xC
	global	nd_panel_offsets@cs
nd_panel_offsets@cs:	; 2 bytes @ 0xC
??_nd_bus_spi_setup:	; 1 bytes @ 0xC
??_spi_begin:	; 1 bytes @ 0xC
??_i2c_begin:	; 1 bytes @ 0xC
??_par_begin:	; 1 bytes @ 0xC
	ds   1
	global	?___lmul
?___lmul:	; 4 bytes @ 0xD
	global	nd_bus_select@selected
nd_bus_select@selected:	; 1 bytes @ 0xD
	global	_clipped$2616
_clipped$2616:	; 1 bytes @ 0xD
	global	nd_hal_spi_write@i
nd_hal_spi_write@i:	; 4 bytes @ 0xD
	global	___lmul@multiplier
___lmul@multiplier:	; 4 bytes @ 0xD
??_nd_hal_spi_write:	; 1 bytes @ 0xD
	ds   1
?_nd_bus_begin:	; 1 bytes @ 0xE
	global	nd_bus_begin@bus
nd_bus_begin@bus:	; 2 bytes @ 0xE
	global	nd_panel_offsets@rs
nd_panel_offsets@rs:	; 2 bytes @ 0xE
	global	_nd_color_luma$2035
_nd_color_luma$2035:	; 2 bytes @ 0xE
??_nd_bus_select:	; 1 bytes @ 0xE
	ds   2
	global	nd_color_luma@y
nd_color_luma@y:	; 2 bytes @ 0x10
??_nd_bus_begin:	; 1 bytes @ 0x10
	ds   1
	global	nd_hal_spi_write@b
nd_hal_spi_write@b:	; 1 bytes @ 0x11
	global	___lmul@multiplicand
___lmul@multiplicand:	; 4 bytes @ 0x11
	ds   1
?_nd_color_to_gray8:	; 1 bytes @ 0x12
?_nd_color_to_gray4:	; 1 bytes @ 0x12
?_nd_color_to_gray2:	; 1 bytes @ 0x12
?_nd_color_to_mono:	; 1 bytes @ 0x12
	global	nd_hal_spi_write@v
nd_hal_spi_write@v:	; 1 bytes @ 0x12
	global	nd_color_to_gray8@c
nd_color_to_gray8@c:	; 4 bytes @ 0x12
	global	nd_color_to_gray4@c
nd_color_to_gray4@c:	; 4 bytes @ 0x12
	global	nd_color_to_gray2@c
nd_color_to_gray2@c:	; 4 bytes @ 0x12
	global	nd_color_to_mono@c
nd_color_to_mono@c:	; 4 bytes @ 0x12
	ds   1
?_nd_hal_spi_fill:	; 1 bytes @ 0x13
?_spi_cmd:	; 1 bytes @ 0x13
?_spi_data:	; 1 bytes @ 0x13
?_i2c_cmd:	; 1 bytes @ 0x13
?_i2c_data:	; 1 bytes @ 0x13
?_par_cmd:	; 1 bytes @ 0x13
?_par_data:	; 1 bytes @ 0x13
	global	nd_hal_spi_fill@cfg
nd_hal_spi_fill@cfg:	; 2 bytes @ 0x13
	global	spi_cmd@bus
spi_cmd@bus:	; 2 bytes @ 0x13
	global	spi_data@bus
spi_data@bus:	; 2 bytes @ 0x13
	global	i2c_cmd@bus
i2c_cmd@bus:	; 2 bytes @ 0x13
	global	i2c_data@bus
i2c_data@bus:	; 2 bytes @ 0x13
	global	par_cmd@bus
par_cmd@bus:	; 2 bytes @ 0x13
	global	par_data@bus
par_data@bus:	; 2 bytes @ 0x13
	global	mark_dirty@x1
mark_dirty@x1:	; 2 bytes @ 0x13
	ds   2
	global	nd_hal_spi_fill@pattern
nd_hal_spi_fill@pattern:	; 1 bytes @ 0x15
	global	spi_cmd@command
spi_cmd@command:	; 1 bytes @ 0x15
	global	spi_data@data
spi_data@data:	; 1 bytes @ 0x15
	global	i2c_cmd@command
i2c_cmd@command:	; 1 bytes @ 0x15
	global	par_cmd@command
par_cmd@command:	; 1 bytes @ 0x15
	global	par_data@data
par_data@data:	; 1 bytes @ 0x15
	global	i2c_data@data
i2c_data@data:	; 2 bytes @ 0x15
	global	mark_dirty@y1
mark_dirty@y1:	; 2 bytes @ 0x15
	global	___lmul@product
___lmul@product:	; 4 bytes @ 0x15
??___lmul:	; 1 bytes @ 0x15
	ds   1
?_nd_color_pack:	; 1 bytes @ 0x16
	global	nd_hal_spi_fill@pattern_octets
nd_hal_spi_fill@pattern_octets:	; 1 bytes @ 0x16
	global	nd_color_pack@out
nd_color_pack@out:	; 1 bytes @ 0x16
	global	spi_data@octets
spi_data@octets:	; 4 bytes @ 0x16
	global	par_data@octets
par_data@octets:	; 4 bytes @ 0x16
??_spi_cmd:	; 1 bytes @ 0x16
??_i2c_cmd:	; 1 bytes @ 0x16
??_par_cmd:	; 1 bytes @ 0x16
??_nd_color_to_gray8:	; 1 bytes @ 0x16
??_nd_color_to_gray4:	; 1 bytes @ 0x16
??_nd_color_to_gray2:	; 1 bytes @ 0x16
??_nd_color_to_mono:	; 1 bytes @ 0x16
	ds   1
	global	_mark_dirty$2586
_mark_dirty$2586:	; 2 bytes @ 0x17
	global	nd_hal_spi_fill@count
nd_hal_spi_fill@count:	; 4 bytes @ 0x17
	global	i2c_data@octets
i2c_data@octets:	; 4 bytes @ 0x17
	global	nd_color_pack@octet_index
nd_color_pack@octet_index:	; 4 bytes @ 0x17
	ds   1
?_nd_color_pack_bits:	; 1 bytes @ 0x18
	global	spi_cmd@r
spi_cmd@r:	; 1 bytes @ 0x18
	global	par_cmd@r
par_cmd@r:	; 1 bytes @ 0x18
	global	nd_color_pack_bits@out
nd_color_pack_bits@out:	; 2 bytes @ 0x18
	ds   1
?_nd_bus_cmd:	; 1 bytes @ 0x19
	global	?_nd_gfx_buffer_octets
?_nd_gfx_buffer_octets:	; 4 bytes @ 0x19
	global	nd_bus_cmd@bus
nd_bus_cmd@bus:	; 2 bytes @ 0x19
	global	nd_gfx_buffer_octets@w
nd_gfx_buffer_octets@w:	; 2 bytes @ 0x19
	global	_mark_dirty$2587
_mark_dirty$2587:	; 2 bytes @ 0x19
	ds   1
	global	nd_color_pack_bits@pixel_index
nd_color_pack_bits@pixel_index:	; 4 bytes @ 0x1A
??_spi_data:	; 1 bytes @ 0x1A
??_par_data:	; 1 bytes @ 0x1A
	ds   1
	global	nd_bus_cmd@command
nd_bus_cmd@command:	; 1 bytes @ 0x1B
	global	nd_gfx_buffer_octets@h
nd_gfx_buffer_octets@h:	; 2 bytes @ 0x1B
	global	nd_hal_spi_fill@n
nd_hal_spi_fill@n:	; 4 bytes @ 0x1B
	global	nd_color_pack@c
nd_color_pack@c:	; 4 bytes @ 0x1B
??_nd_hal_spi_fill:	; 1 bytes @ 0x1B
??_i2c_data:	; 1 bytes @ 0x1B
	ds   1
?_nd_bus_data:	; 1 bytes @ 0x1C
	global	nd_bus_data@bus
nd_bus_data@bus:	; 2 bytes @ 0x1C
??_nd_bus_cmd:	; 1 bytes @ 0x1C
	ds   1
	global	nd_gfx_buffer_octets@fmt
nd_gfx_buffer_octets@fmt:	; 1 bytes @ 0x1D
	ds   1
	global	nd_bus_data@data
nd_bus_data@data:	; 1 bytes @ 0x1E
	global	nd_gfx_buffer_octets@page_h
nd_gfx_buffer_octets@page_h:	; 2 bytes @ 0x1E
	global	nd_color_pack_bits@c
nd_color_pack_bits@c:	; 4 bytes @ 0x1E
	ds   1
	global	nd_hal_spi_fill@r
nd_hal_spi_fill@r:	; 1 bytes @ 0x1F
	global	nd_color_pack@fmt
nd_color_pack@fmt:	; 1 bytes @ 0x1F
	global	nd_bus_data@octets
nd_bus_data@octets:	; 4 bytes @ 0x1F
	ds   1
?_spi_fill:	; 1 bytes @ 0x20
?_i2c_fill:	; 1 bytes @ 0x20
?_par_fill:	; 1 bytes @ 0x20
	global	nd_color_pack@order
nd_color_pack@order:	; 1 bytes @ 0x20
	global	spi_fill@bus
spi_fill@bus:	; 2 bytes @ 0x20
	global	i2c_fill@bus
i2c_fill@bus:	; 2 bytes @ 0x20
	global	par_fill@bus
par_fill@bus:	; 2 bytes @ 0x20
??_nd_gfx_buffer_octets:	; 1 bytes @ 0x20
	ds   1
??_nd_color_pack:	; 1 bytes @ 0x21
	ds   1
	global	spi_fill@pattern
spi_fill@pattern:	; 1 bytes @ 0x22
	global	par_fill@pattern
par_fill@pattern:	; 1 bytes @ 0x22
	global	nd_color_pack_bits@fmt
nd_color_pack_bits@fmt:	; 1 bytes @ 0x22
	global	i2c_fill@pattern
i2c_fill@pattern:	; 2 bytes @ 0x22
	ds   1
	global	spi_fill@pattern_octets
spi_fill@pattern_octets:	; 1 bytes @ 0x23
	global	par_fill@pattern_octets
par_fill@pattern_octets:	; 1 bytes @ 0x23
??_nd_bus_data:	; 1 bytes @ 0x23
??_nd_color_pack_bits:	; 1 bytes @ 0x23
	ds   1
	global	i2c_fill@pattern_octets
i2c_fill@pattern_octets:	; 1 bytes @ 0x24
	global	spi_fill@count
spi_fill@count:	; 4 bytes @ 0x24
	global	par_fill@count
par_fill@count:	; 4 bytes @ 0x24
	global	nd_gfx_buffer_octets@bits
nd_gfx_buffer_octets@bits:	; 4 bytes @ 0x24
	ds   1
?_nd_bus_data_u8:	; 1 bytes @ 0x25
?_st77_set_window:	; 1 bytes @ 0x25
	global	nd_bus_data_u8@bus
nd_bus_data_u8@bus:	; 2 bytes @ 0x25
	global	st77_set_window@p
st77_set_window@p:	; 2 bytes @ 0x25
	global	i2c_fill@count
i2c_fill@count:	; 4 bytes @ 0x25
	ds   1
	global	nd_color_pack_bits@value
nd_color_pack_bits@value:	; 1 bytes @ 0x26
	ds   1
	global	nd_bus_data_u8@value
nd_bus_data_u8@value:	; 1 bytes @ 0x27
	global	st77_set_window@x
st77_set_window@x:	; 2 bytes @ 0x27
	global	nd_color_pack_bits@per_octet
nd_color_pack_bits@per_octet:	; 4 bytes @ 0x27
	ds   1
?_nd_panel_run_init:	; 1 bytes @ 0x28
?_st77_set_rotation:	; 1 bytes @ 0x28
?_st77_set_invert:	; 1 bytes @ 0x28
	global	nd_panel_run_init@panel
nd_panel_run_init@panel:	; 2 bytes @ 0x28
	global	st77_set_rotation@p
st77_set_rotation@p:	; 2 bytes @ 0x28
	global	st77_set_invert@p
st77_set_invert@p:	; 2 bytes @ 0x28
	global	nd_gfx_buffer_octets@row_octets
nd_gfx_buffer_octets@row_octets:	; 4 bytes @ 0x28
??_spi_fill:	; 1 bytes @ 0x28
??_par_fill:	; 1 bytes @ 0x28
??_nd_bus_data_u8:	; 1 bytes @ 0x28
	ds   1
	global	st77_set_window@y
st77_set_window@y:	; 2 bytes @ 0x29
??_i2c_fill:	; 1 bytes @ 0x29
	ds   1
	global	st77_set_rotation@rotation
st77_set_rotation@rotation:	; 1 bytes @ 0x2A
	global	st77_set_invert@on
st77_set_invert@on:	; 1 bytes @ 0x2A
	global	nd_panel_run_init@seq
nd_panel_run_init@seq:	; 2 bytes @ 0x2A
	global	par_fill@i
par_fill@i:	; 4 bytes @ 0x2A
	ds   1
	global	st77_set_window@w
st77_set_window@w:	; 2 bytes @ 0x2B
	global	_st77_set_invert$4123
_st77_set_invert$4123:	; 2 bytes @ 0x2B
	global	nd_color_pack_bits@octet
nd_color_pack_bits@octet:	; 4 bytes @ 0x2B
??_st77_set_rotation:	; 1 bytes @ 0x2B
??_st77_set_invert:	; 1 bytes @ 0x2B
	ds   1
	global	st77_set_rotation@r
st77_set_rotation@r:	; 1 bytes @ 0x2C
	global	nd_gfx_buffer_octets@rows
nd_gfx_buffer_octets@rows:	; 4 bytes @ 0x2C
??_nd_panel_run_init:	; 1 bytes @ 0x2C
	ds   1
	global	nd_color_pack@t
nd_color_pack@t:	; 1 bytes @ 0x2D
	global	st77_set_window@h
st77_set_window@h:	; 2 bytes @ 0x2D
	ds   1
	global	par_fill@r
par_fill@r:	; 1 bytes @ 0x2E
	global	nd_panel_run_init@cmd
nd_panel_run_init@cmd:	; 1 bytes @ 0x2E
	global	nd_color_pack@v
nd_color_pack@v:	; 2 bytes @ 0x2E
	global	i2c_fill@chunk
i2c_fill@chunk:	; 16 bytes @ 0x2E
	ds   1
	global	nd_panel_run_init@has_delay
nd_panel_run_init@has_delay:	; 1 bytes @ 0x2F
	global	nd_color_pack_bits@shift
nd_color_pack_bits@shift:	; 1 bytes @ 0x2F
??_st77_set_window:	; 1 bytes @ 0x2F
	ds   1
	global	nd_color_pack@g
nd_color_pack@g:	; 1 bytes @ 0x30
	global	nd_color_pack_bits@mask
nd_color_pack_bits@mask:	; 1 bytes @ 0x30
	global	_nd_panel_run_init$1943
_nd_panel_run_init$1943:	; 2 bytes @ 0x30
	global	_nd_gfx_buffer_octets$2293
_nd_gfx_buffer_octets$2293:	; 2 bytes @ 0x30
	ds   1
	global	nd_color_pack@r
nd_color_pack@r:	; 1 bytes @ 0x31
	global	nd_color_pack_bits@cur
nd_color_pack_bits@cur:	; 1 bytes @ 0x31
	global	st77_set_window@x1
st77_set_window@x1:	; 2 bytes @ 0x31
	ds   1
	global	nd_panel_run_init@ms
nd_panel_run_init@ms:	; 1 bytes @ 0x32
	global	nd_color_pack@b
nd_color_pack@b:	; 1 bytes @ 0x32
	global	nd_color_pack_bits@bits
nd_color_pack_bits@bits:	; 1 bytes @ 0x32
	global	nd_gfx_buffer_octets@mode
nd_gfx_buffer_octets@mode:	; 1 bytes @ 0x32
	ds   1
?_nd_gfx_init:	; 1 bytes @ 0x33
?_buf_pixel:	; 1 bytes @ 0x33
	global	nd_panel_run_init@argc
nd_panel_run_init@argc:	; 1 bytes @ 0x33
	global	nd_gfx_init@g
nd_gfx_init@g:	; 2 bytes @ 0x33
	global	buf_pixel@g
buf_pixel@g:	; 2 bytes @ 0x33
	global	st77_set_window@y1
st77_set_window@y1:	; 2 bytes @ 0x33
	ds   1
	global	nd_panel_run_init@r
nd_panel_run_init@r:	; 1 bytes @ 0x34
	ds   1
	global	nd_panel_run_init@i
nd_panel_run_init@i:	; 2 bytes @ 0x35
	global	nd_gfx_init@panel
nd_gfx_init@panel:	; 2 bytes @ 0x35
	global	buf_pixel@x
buf_pixel@x:	; 2 bytes @ 0x35
	global	st77_set_window@buf
st77_set_window@buf:	; 4 bytes @ 0x35
	ds   2
?_st77_init:	; 1 bytes @ 0x37
	global	nd_gfx_init@mode
nd_gfx_init@mode:	; 1 bytes @ 0x37
	global	buf_pixel@y
buf_pixel@y:	; 2 bytes @ 0x37
	global	st77_init@p
st77_init@p:	; 2 bytes @ 0x37
	ds   1
	global	nd_gfx_init@buffer
nd_gfx_init@buffer:	; 2 bytes @ 0x38
	ds   1
	global	st77_init@r
st77_init@r:	; 1 bytes @ 0x39
	global	st77_set_window@x0
st77_set_window@x0:	; 2 bytes @ 0x39
	global	buf_pixel@c
buf_pixel@c:	; 4 bytes @ 0x39
??_st77_init:	; 1 bytes @ 0x39
	ds   1
?_nd_st77xx_begin:	; 1 bytes @ 0x3A
	global	nd_st77xx_begin@panel
nd_st77xx_begin@panel:	; 2 bytes @ 0x3A
	global	nd_gfx_init@buffer_octets
nd_gfx_init@buffer_octets:	; 4 bytes @ 0x3A
	ds   1
	global	st77_set_window@y0
st77_set_window@y0:	; 2 bytes @ 0x3B
	ds   1
	global	nd_st77xx_begin@bus
nd_st77xx_begin@bus:	; 2 bytes @ 0x3C
	ds   1
	global	st77_set_window@cs
st77_set_window@cs:	; 2 bytes @ 0x3D
??_buf_pixel:	; 1 bytes @ 0x3D
	ds   1
	global	nd_gfx_init@page_h
nd_gfx_init@page_h:	; 2 bytes @ 0x3E
	global	nd_st77xx_begin@cfg
nd_st77xx_begin@cfg:	; 2 bytes @ 0x3E
	global	_i2c_fill$1057
_i2c_fill$1057:	; 4 bytes @ 0x3E
	ds   1
	global	st77_set_window@rs
st77_set_window@rs:	; 2 bytes @ 0x3F
	ds   1
	global	nd_st77xx_begin@init_seq
nd_st77xx_begin@init_seq:	; 2 bytes @ 0x40
	global	nd_gfx_init@need
nd_gfx_init@need:	; 4 bytes @ 0x40
??_nd_gfx_init:	; 1 bytes @ 0x40
	ds   1
	global	st77_set_window@r
st77_set_window@r:	; 1 bytes @ 0x41
	ds   1
?_nd_st7789_init:	; 1 bytes @ 0x42
	global	nd_st7789_init@panel
nd_st7789_init@panel:	; 2 bytes @ 0x42
	global	i2c_fill@this_octets
i2c_fill@this_octets:	; 4 bytes @ 0x42
??_nd_st77xx_begin:	; 1 bytes @ 0x42
	ds   2
	global	_nd_gfx_init$2436
_nd_gfx_init$2436:	; 2 bytes @ 0x44
	global	nd_st7789_init@bus
nd_st7789_init@bus:	; 2 bytes @ 0x44
	ds   1
	global	buf_pixel@idx
buf_pixel@idx:	; 4 bytes @ 0x45
	ds   1
	global	i2c_fill@r
i2c_fill@r:	; 1 bytes @ 0x46
	global	_nd_gfx_init$2437
_nd_gfx_init$2437:	; 2 bytes @ 0x46
	global	nd_st7789_init@cfg
nd_st7789_init@cfg:	; 2 bytes @ 0x46
	ds   1
	global	i2c_fill@remaining
i2c_fill@remaining:	; 4 bytes @ 0x47
	ds   1
??_nd_st7789_init:	; 1 bytes @ 0x48
	ds   1
	global	buf_pixel@pix
buf_pixel@pix:	; 4 bytes @ 0x49
	ds   2
	global	i2c_fill@n
i2c_fill@n:	; 1 bytes @ 0x4B
	ds   1
?_nd_bus_fill:	; 1 bytes @ 0x4C
	global	i2c_fill@i
i2c_fill@i:	; 1 bytes @ 0x4C
	global	nd_bus_fill@bus
nd_bus_fill@bus:	; 2 bytes @ 0x4C
	ds   1
	global	buf_pixel@row_octets
buf_pixel@row_octets:	; 4 bytes @ 0x4D
	ds   1
	global	nd_bus_fill@pattern
nd_bus_fill@pattern:	; 1 bytes @ 0x4E
	ds   1
	global	nd_bus_fill@pattern_octets
nd_bus_fill@pattern_octets:	; 1 bytes @ 0x4F
	ds   1
	global	nd_bus_fill@count
nd_bus_fill@count:	; 4 bytes @ 0x50
	ds   1
	global	buf_pixel@ly
buf_pixel@ly:	; 2 bytes @ 0x51
	ds   2
	global	buf_pixel@bits
buf_pixel@bits:	; 4 bytes @ 0x53
	ds   1
??_nd_bus_fill:	; 1 bytes @ 0x54
	ds   2
?_st77_fill_pixels:	; 1 bytes @ 0x56
	global	st77_fill_pixels@p
st77_fill_pixels@p:	; 2 bytes @ 0x56
	ds   2
	global	st77_fill_pixels@c
st77_fill_pixels@c:	; 4 bytes @ 0x58
	ds   4
	global	st77_fill_pixels@count
st77_fill_pixels@count:	; 4 bytes @ 0x5C
	ds   4
	global	st77_fill_pixels@px
st77_fill_pixels@px:	; 2 bytes @ 0x60
??_st77_fill_pixels:	; 1 bytes @ 0x60
	ds   2
?_nd_gfx_fill_rect:	; 1 bytes @ 0x62
?_nd_gfx_pixel:	; 1 bytes @ 0x62
	global	nd_gfx_pixel@g
nd_gfx_pixel@g:	; 2 bytes @ 0x62
	global	nd_gfx_fill_rect@g
nd_gfx_fill_rect@g:	; 2 bytes @ 0x62
	ds   2
	global	nd_gfx_pixel@x
nd_gfx_pixel@x:	; 2 bytes @ 0x64
	global	nd_gfx_fill_rect@x
nd_gfx_fill_rect@x:	; 2 bytes @ 0x64
	ds   2
	global	nd_gfx_pixel@y
nd_gfx_pixel@y:	; 2 bytes @ 0x66
	global	nd_gfx_fill_rect@y
nd_gfx_fill_rect@y:	; 2 bytes @ 0x66
	ds   2
	global	nd_gfx_fill_rect@w
nd_gfx_fill_rect@w:	; 2 bytes @ 0x68
	global	nd_gfx_pixel@c
nd_gfx_pixel@c:	; 4 bytes @ 0x68
	ds   2
	global	nd_gfx_fill_rect@h
nd_gfx_fill_rect@h:	; 2 bytes @ 0x6A
	ds   2
	global	nd_gfx_fill_rect@c
nd_gfx_fill_rect@c:	; 4 bytes @ 0x6C
??_nd_gfx_pixel:	; 1 bytes @ 0x6C
	ds   4
??_nd_gfx_fill_rect:	; 1 bytes @ 0x70
	ds   3
	global	nd_gfx_pixel@p
nd_gfx_pixel@p:	; 2 bytes @ 0x73
	ds   4
?_nd_gfx_fill_screen:	; 1 bytes @ 0x77
	global	nd_gfx_fill_screen@g
nd_gfx_fill_screen@g:	; 2 bytes @ 0x77
??_loop:	; 1 bytes @ 0x77
??_draw_scaled:	; 1 bytes @ 0x77
	ds   2
	global	nd_gfx_fill_screen@c
nd_gfx_fill_screen@c:	; 4 bytes @ 0x79
	ds   1
??_nd_text_print:	; 1 bytes @ 0x7A
	ds   3
??_nd_gfx_fill_screen:	; 1 bytes @ 0x7D
??_setup:	; 1 bytes @ 0x7D
??_main:	; 1 bytes @ 0x7D
;!
;!Data Sizes:
;!    Strings     18
;!    Constant    833
;!    Data        0
;!    BSS         137
;!    Persistent  0
;!    Stack       0
;!
;!Auto Spaces:
;!    Space          Size  Autos    Used
;!    COMRAM          127    125     126
;!    BANK0           128     85     107
;!    BANK1           256     30     144
;!    BANK2           256      0       0
;!    BANK3           256      0       0
;!    BANK4           256      0       0
;!    BANK5           256      0       0

;!
;!Pointer List with Targets:
;!
;!    base@c	PTR struct . size(2) Largest target is 16
;!		 -> setup@cfg(BANK1[16]), 
;!
;!    buf_pixel@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    buf_pixel@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    buf_pixel@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    buf_pixel@g$panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    buf_pixel@g$panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    buf_pixel@g$panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    buf_pixel@g$panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    bus_clear@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    bus_clear@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    bus_clear@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    clipped@g	PTR const struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    clipped@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    clipped@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    draw_scaled@bits	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    draw_scaled@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    draw_scaled@t	PTR struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    draw_scaled@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    gfx$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    gfx$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    gfx$panel$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    gfx$panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    gfx$panel$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    gfx$panel$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    gfx$panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    gfx$panel$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    gfx$panel$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    gfx$panel$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    gfx$panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    gfx$panel$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    gfx$panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    gfx$panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    gfx$panel$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    glyph_of@f	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    glyph_of@f$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    glyph_of@f$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    i2c_begin@bus	PTR struct nd_bus size(2) Largest target is 0
;!
;!    i2c_begin@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    i2c_begin@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    i2c_cmd@bus	PTR struct nd_bus size(2) Largest target is 0
;!
;!    i2c_cmd@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    i2c_cmd@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    i2c_data@bus	PTR struct nd_bus size(2) Largest target is 0
;!
;!    i2c_data@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    i2c_data@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    i2c_data@data	PTR const unsigned char  size(2) Largest target is 0
;!
;!    i2c_end@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    i2c_end@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    i2c_fill@bus	PTR struct nd_bus size(2) Largest target is 0
;!
;!    i2c_fill@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    i2c_fill@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    i2c_fill@pattern	PTR const unsigned char  size(2) Largest target is 0
;!
;!    i2c_select@bus	PTR struct nd_bus size(2) Largest target is 0
;!
;!    I2C_VT$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    I2C_VT$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 1
;!		 -> i2c_begin(), par_begin(), spi_begin(), 
;!
;!    I2C_VT$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_cmd(), par_cmd(), spi_cmd(), 
;!
;!    I2C_VT$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_data(), par_data(), spi_data(), 
;!
;!    I2C_VT$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    I2C_VT$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 1
;!		 -> i2c_end(), par_end(), spi_end(), 
;!
;!    I2C_VT$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_fill(), par_fill(), spi_fill(), 
;!
;!    I2C_VT$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    I2C_VT$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    I2C_VT$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 1
;!		 -> i2c_select(), par_select(), spi_select(), 
;!
;!    I2C_VT$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    I2C_VT$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    I2C_VT$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    madctl_for@p	PTR const struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    madctl_for@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    madctl_for@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    madctl_for@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    madctl_for@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    mark_dirty@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    mark_dirty@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    mark_dirty@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_bus_backlight@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_backlight@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_begin@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_begin@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_begin@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_begin@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_begin@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_begin@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_begin@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_begin@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_begin@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_bus_cmd@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_cmd@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_cmd@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_cmd@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_cmd@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_cmd@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_cmd@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_cmd@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_cmd@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_bus_data@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_data@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_data@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_data@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_data@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_data@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_data@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_data@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_data@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_bus_data@data	PTR const unsigned char  size(1) Largest target is 4
;!		 -> nd_bus_data_u8@value(COMRAM[1]), st77_set_window@buf(COMRAM[4]), 
;!
;!    nd_bus_data_u8@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_end@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_end@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_end@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_end@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_end@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_end@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_end@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_end@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_bus_fill@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_fill@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_fill@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_fill@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_fill@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_fill@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_fill@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_fill@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_fill@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_bus_fill@pattern	PTR const unsigned char  size(1) Largest target is 2
;!		 -> st77_fill_pixels@px(COMRAM[2]), 
;!
;!    nd_bus_i2c_setup@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_i2c_setup@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_i2c_setup@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 1
;!		 -> i2c_begin(), par_begin(), spi_begin(), 
;!
;!    nd_bus_i2c_setup@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_cmd(), par_cmd(), spi_cmd(), 
;!
;!    nd_bus_i2c_setup@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_data(), par_data(), spi_data(), 
;!
;!    nd_bus_i2c_setup@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 1
;!		 -> i2c_end(), par_end(), spi_end(), 
;!
;!    nd_bus_i2c_setup@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_fill(), par_fill(), spi_fill(), 
;!
;!    nd_bus_i2c_setup@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 1
;!		 -> i2c_select(), par_select(), spi_select(), 
;!
;!    nd_bus_par_setup@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_par_setup@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_par_setup@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 1
;!		 -> i2c_begin(), par_begin(), spi_begin(), 
;!
;!    nd_bus_par_setup@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_cmd(), par_cmd(), spi_cmd(), 
;!
;!    nd_bus_par_setup@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_data(), par_data(), spi_data(), 
;!
;!    nd_bus_par_setup@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 1
;!		 -> i2c_end(), par_end(), spi_end(), 
;!
;!    nd_bus_par_setup@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_fill(), par_fill(), spi_fill(), 
;!
;!    nd_bus_par_setup@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 1
;!		 -> i2c_select(), par_select(), spi_select(), 
;!
;!    nd_bus_reset_pulse@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_reset_pulse@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_reset_pulse@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_select@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_select@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_select@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_select@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_select@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_select@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_select@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_select@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_bus_select@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_bus_spi_setup@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_bus_spi_setup@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_bus_spi_setup@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_bus_spi_setup@bus$vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 1
;!		 -> i2c_begin(), par_begin(), spi_begin(), 
;!
;!    nd_bus_spi_setup@bus$vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_cmd(), par_cmd(), spi_cmd(), 
;!
;!    nd_bus_spi_setup@bus$vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_data(), par_data(), spi_data(), 
;!
;!    nd_bus_spi_setup@bus$vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 1
;!		 -> i2c_end(), par_end(), spi_end(), 
;!
;!    nd_bus_spi_setup@bus$vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_fill(), par_fill(), spi_fill(), 
;!
;!    nd_bus_spi_setup@bus$vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 1
;!		 -> i2c_select(), par_select(), spi_select(), 
;!
;!    nd_bus_spi_setup@cfg	PTR const struct . size(2) Largest target is 14
;!		 -> setup@spi(BANK1[14]), 
;!
;!    nd_color_pack@out	PTR unsigned char  size(1) Largest target is 2
;!		 -> st77_fill_pixels@px(COMRAM[2]), NULL(NULL[0]), 
;!
;!    nd_color_pack_bits@out	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_font5x7$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    nd_font5x7$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_clear_clip@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    nd_gfx_clear_clip@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_clear_clip@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_fill_rect@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    nd_gfx_fill_rect@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_fill_rect@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_fill_rect@p	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_fill_rect@p$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_fill_rect@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_fill_rect@p$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_fill_rect@p$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_fill_rect@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_gfx_fill_rect@p$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_fill_rect@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_fill_rect@p$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_fill_rect@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_fill_rect@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_fill_rect@p$vt$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$vt$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$vt$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_fill_rect@p$vt$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$vt$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$vt$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$vt$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_fill_rect@p$vt$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_rect@p$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_fill_screen@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    nd_gfx_fill_screen@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_fill_screen@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_first_page@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_first_page@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_flush@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_flush@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_flush@p$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_flush@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_flush@p$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_flush@p$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_flush@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_gfx_flush@p$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_flush@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_flush@p$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_flush@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_flush@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_flush@p$vt$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$vt$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$vt$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_flush@p$vt$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$vt$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$vt$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$vt$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_flush@p$vt$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_flush@p$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@buffer	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_init@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    nd_gfx_init@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_init@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_init@g$panel$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_init@g$panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_init@g$panel$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_init@g$panel$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_init@g$panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_gfx_init@g$panel$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@g$panel$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_init@g$panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_init@g$panel$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_init@g$panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_init@g$panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_init@g$panel$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_init@panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_init@panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_init@panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_gfx_init@panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_init@panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_next_page@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_next_page@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_pixel@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    nd_gfx_pixel@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_pixel@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_pixel@p	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_pixel@p$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_pixel@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_pixel@p$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_pixel@p$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_pixel@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_gfx_pixel@p$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_pixel@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_pixel@p$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_pixel@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_pixel@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_pixel@p$vt$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$vt$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$vt$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_pixel@p$vt$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$vt$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$vt$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$vt$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_pixel@p$vt$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_pixel@p$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_set_clip@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_set_clip@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_set_rotation@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_set_rotation@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_gfx_set_rotation@g$panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_set_rotation@g$panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_gfx_set_rotation@g$panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_gfx_set_rotation@g$panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_set_rotation@g$panel$vt$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_set_rotation@g$panel$vt$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_set_rotation@g$panel$vt$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_gfx_set_rotation@g$panel$vt$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_set_rotation@g$panel$vt$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_set_rotation@g$panel$vt$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_gfx_set_rotation@g$panel$vt$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_gfx_set_rotation@g$panel$vt$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_hal_i2c_init@cfg	PTR const struct . size(2) Largest target is 0
;!
;!    nd_hal_i2c_write@cfg	PTR const struct . size(2) Largest target is 0
;!
;!    nd_hal_i2c_write@data	PTR const unsigned char  size(1) Largest target is 16
;!		 -> i2c_cmd@command(COMRAM[1]), i2c_fill@chunk(COMRAM[16]), 
;!
;!    nd_hal_par_init@cfg	PTR const struct . size(2) Largest target is 0
;!
;!    nd_hal_par_write@cfg	PTR const struct . size(2) Largest target is 0
;!
;!    nd_hal_par_write@data	PTR const unsigned char  size(1) Largest target is 4
;!		 -> nd_bus_data_u8@value(COMRAM[1]), par_cmd@command(COMRAM[1]), st77_fill_pixels@px(COMRAM[2]), st77_set_window@buf(COMRAM[4]), 
;!
;!    nd_hal_spi_fill@cfg	PTR const struct . size(2) Largest target is 0
;!
;!    nd_hal_spi_fill@pattern	PTR const unsigned char  size(1) Largest target is 2
;!		 -> st77_fill_pixels@px(COMRAM[2]), 
;!
;!    nd_hal_spi_init@cfg	PTR const struct . size(2) Largest target is 0
;!
;!    nd_hal_spi_write@cfg	PTR const struct . size(2) Largest target is 0
;!
;!    nd_hal_spi_write@data	PTR const unsigned char  size(1) Largest target is 4
;!		 -> nd_bus_data_u8@value(COMRAM[1]), spi_cmd@command(COMRAM[1]), st77_fill_pixels@px(COMRAM[2]), st77_set_window@buf(COMRAM[4]), 
;!
;!    nd_panel_apply_size@panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_panel_apply_size@panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_panel_apply_size@panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_panel_apply_size@panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_panel_apply_size@panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_panel_offsets@col	PTR short  size(1) Largest target is 2
;!		 -> st77_set_window@cs(COMRAM[2]), 
;!
;!    nd_panel_offsets@panel	PTR const struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_panel_offsets@panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_panel_offsets@panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_panel_offsets@panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_panel_offsets@panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_panel_offsets@row	PTR short  size(1) Largest target is 2
;!		 -> st77_set_window@rs(COMRAM[2]), 
;!
;!    nd_panel_run_init@panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_panel_run_init@panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_panel_run_init@panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_panel_run_init@panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_panel_run_init@panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_panel_run_init@seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_st7789_cfg_240x240@cfg	PTR struct . size(2) Largest target is 16
;!		 -> setup@cfg(BANK1[16]), 
;!
;!    nd_st7789_init@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_st7789_init@cfg	PTR const struct . size(2) Largest target is 16
;!		 -> setup@cfg(BANK1[16]), 
;!
;!    nd_st7789_init@panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_st77xx_begin@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_st77xx_begin@cfg	PTR const struct . size(2) Largest target is 16
;!		 -> setup@cfg(BANK1[16]), 
;!
;!    nd_st77xx_begin@init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_st77xx_begin@panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_st77xx_begin@panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_st77xx_begin@panel$bus$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_st77xx_begin@panel$bus$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_begin@panel$bus$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_begin@panel$bus$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_st77xx_begin@panel$bus$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_begin@panel$bus$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_st77xx_begin@panel$bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_st77xx_begin@panel$bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_st77xx_begin@panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    nd_st77xx_begin@panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_st77xx_begin@panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_st77xx_begin@panel$vt$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> st77_fill_pixels(), 
;!
;!    nd_st77xx_begin@panel$vt$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> NULL(), 
;!
;!    nd_st77xx_begin@panel$vt$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 1
;!		 -> st77_init(), 
;!
;!    nd_st77xx_begin@panel$vt$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_invert(), 
;!
;!    nd_st77xx_begin@panel$vt$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_rotation(), 
;!
;!    nd_st77xx_begin@panel$vt$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_sleep(), 
;!
;!    nd_st77xx_begin@panel$vt$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_window(), 
;!
;!    nd_st77xx_begin@panel$vt$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> st77_write_pixels(), 
;!
;!    nd_st77xx_vt$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_st77xx_vt$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_st77xx_vt$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> st77_fill_pixels(), 
;!
;!    nd_st77xx_vt$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> NULL(), 
;!
;!    nd_st77xx_vt$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    nd_st77xx_vt$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 1
;!		 -> st77_init(), 
;!
;!    nd_st77xx_vt$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    nd_st77xx_vt$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_invert(), 
;!
;!    nd_st77xx_vt$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_rotation(), 
;!
;!    nd_st77xx_vt$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_sleep(), 
;!
;!    nd_st77xx_vt$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    nd_st77xx_vt$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_window(), 
;!
;!    nd_st77xx_vt$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    nd_st77xx_vt$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> st77_write_pixels(), 
;!
;!    nd_text_char@f	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_char@f$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    nd_text_char@f$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_text_char@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    nd_text_char@g$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_text_char@g$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    nd_text_char@gl	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_text_char@t	PTR struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    nd_text_char@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_height@t	PTR const struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    nd_text_height@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_height@t$font$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    nd_text_height@t$font$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_text_init@font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_init@t	PTR struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    nd_text_init@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_init@t$font$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    nd_text_init@t$font$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    nd_text_print@g	PTR struct nd_gfx size(2) Largest target is 35
;!		 -> gfx(BANK1[35]), 
;!
;!    nd_text_print@s	PTR const unsigned char  size(2) Largest target is 12
;!		 -> STR_1(CODE[6]), STR_2(CODE[12]), 
;!
;!    nd_text_print@t	PTR struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    nd_text_set_color@t	PTR struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    nd_text_set_color@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_set_cursor@t	PTR struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    nd_text_set_cursor@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_set_size@t	PTR struct . size(1) Largest target is 18
;!		 -> txt(BANK0[18]), 
;!
;!    nd_text_set_size@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_width@t$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    nd_text_width@t$font$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    nd_text_width@t$font$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    panel$bus$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    panel$bus$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    panel$bus$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    panel$bus$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    panel$bus$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    panel$bus$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    panel$bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    panel$bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    par_begin@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    par_begin@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    par_begin@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    par_cmd@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    par_cmd@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    par_cmd@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    par_data@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    par_data@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    par_data@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    par_data@data	PTR const unsigned char  size(1) Largest target is 4
;!		 -> nd_bus_data_u8@value(COMRAM[1]), st77_set_window@buf(COMRAM[4]), 
;!
;!    par_end@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    par_end@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    par_fill@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    par_fill@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    par_fill@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    par_fill@pattern	PTR const unsigned char  size(1) Largest target is 2
;!		 -> st77_fill_pixels@px(COMRAM[2]), 
;!
;!    par_select@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    par_select@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    par_select@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    PAR_VT$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    PAR_VT$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 1
;!		 -> i2c_begin(), par_begin(), spi_begin(), 
;!
;!    PAR_VT$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_cmd(), par_cmd(), spi_cmd(), 
;!
;!    PAR_VT$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_data(), par_data(), spi_data(), 
;!
;!    PAR_VT$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    PAR_VT$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 1
;!		 -> i2c_end(), par_end(), spi_end(), 
;!
;!    PAR_VT$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_fill(), par_fill(), spi_fill(), 
;!
;!    PAR_VT$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    PAR_VT$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    PAR_VT$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 1
;!		 -> i2c_select(), par_select(), spi_select(), 
;!
;!    PAR_VT$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    PAR_VT$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    PAR_VT$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    S109nd_panel$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S109nd_panel$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    S109nd_panel$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    S109nd_panel$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    S117$1$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S117$2$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S117$2$1	PTR const unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    S117$3$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S117$4$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S117$7$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S117$7$1	PTR const unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    S117$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    S117$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    S117$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    S117$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    S117$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    S117$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    S117$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S117$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    S195nd_gfx$buf	PTR unsigned char  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    S195nd_gfx$panel	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S215$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    S215$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    S225$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    S33nd_bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    S33nd_bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    S3771$0$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S3771$1$0	PTR struct nd_panel size(2) Largest target is 0
;!
;!    S3771$2$0	PTR struct nd_panel size(2) Largest target is 0
;!
;!    S3771$2$1	PTR const unsigned char  size(2) Largest target is 0
;!
;!    S3771$3$0	PTR struct nd_panel size(2) Largest target is 0
;!
;!    S3771$4$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S3771$5$0	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    S3771$6$0	PTR struct nd_panel size(2) Largest target is 0
;!
;!    S3771$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> st77_fill_pixels(), 
;!
;!    S3771$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> NULL(), 
;!
;!    S3771$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 1
;!		 -> st77_init(), 
;!
;!    S3771$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_invert(), 
;!
;!    S3771$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_rotation(), 
;!
;!    S3771$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_sleep(), 
;!
;!    S3771$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 1
;!		 -> st77_set_window(), 
;!
;!    S3771$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> st77_write_pixels(), 
;!
;!    S39$0$0	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S39$1$0	PTR struct nd_bus size(2) Largest target is 0
;!
;!    S39$2$0	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S39$3$0	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S39$3$1	PTR const unsigned char  size(1) Largest target is 4
;!		 -> nd_bus_data_u8@value(COMRAM[1]), st77_set_window@buf(COMRAM[4]), 
;!
;!    S39$4$0	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S39$4$1	PTR const unsigned char  size(1) Largest target is 2
;!		 -> st77_fill_pixels@px(COMRAM[2]), 
;!
;!    S39$5$0	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S39$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    S39$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    S39$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    S39$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    S39$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    S39$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    S624$0$0	PTR struct nd_bus size(2) Largest target is 0
;!
;!    S624$1$0	PTR struct nd_bus size(2) Largest target is 0
;!
;!    S624$2$0	PTR struct nd_bus size(2) Largest target is 0
;!
;!    S624$3$0	PTR struct nd_bus size(2) Largest target is 0
;!
;!    S624$3$1	PTR const unsigned char  size(2) Largest target is 0
;!
;!    S624$4$0	PTR struct nd_bus size(2) Largest target is 0
;!
;!    S624$4$1	PTR const unsigned char  size(2) Largest target is 0
;!
;!    S624$5$0	PTR struct nd_bus size(2) Largest target is 0
;!
;!    S624$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 1
;!		 -> i2c_begin(), par_begin(), spi_begin(), 
;!
;!    S624$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_cmd(), par_cmd(), spi_cmd(), 
;!
;!    S624$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_data(), par_data(), spi_data(), 
;!
;!    S624$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 1
;!		 -> i2c_end(), par_end(), spi_end(), 
;!
;!    S624$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_fill(), par_fill(), spi_fill(), 
;!
;!    S624$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 1
;!		 -> i2c_select(), par_select(), spi_select(), 
;!
;!    sp__glyph_of	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    spi_begin@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    spi_begin@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    spi_begin@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    spi_cmd@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    spi_cmd@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    spi_cmd@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    spi_data@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    spi_data@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    spi_data@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    spi_data@data	PTR const unsigned char  size(1) Largest target is 4
;!		 -> nd_bus_data_u8@value(COMRAM[1]), st77_set_window@buf(COMRAM[4]), 
;!
;!    spi_end@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    spi_end@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    spi_fill@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    spi_fill@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    spi_fill@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    spi_fill@pattern	PTR const unsigned char  size(1) Largest target is 2
;!		 -> st77_fill_pixels@px(COMRAM[2]), 
;!
;!    spi_select@bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    spi_select@bus$user	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    spi_select@bus$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    SPI_VT$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    SPI_VT$begin	PTR FTN(PTR struct nd_bus,)enum E50 size(2) Largest target is 1
;!		 -> i2c_begin(), par_begin(), spi_begin(), 
;!
;!    SPI_VT$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$cmd	PTR FTN(PTR struct nd_bus,unsigned char ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_cmd(), par_cmd(), spi_cmd(), 
;!
;!    SPI_VT$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$data	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_data(), par_data(), spi_data(), 
;!
;!    SPI_VT$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    SPI_VT$end	PTR FTN(PTR struct nd_bus,)void  size(2) Largest target is 1
;!		 -> i2c_end(), par_end(), spi_end(), 
;!
;!    SPI_VT$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$fill	PTR FTN(PTR struct nd_bus,PTR const unsigned char ,unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 1
;!		 -> i2c_fill(), par_fill(), spi_fill(), 
;!
;!    SPI_VT$fill_pixels	PTR FTN(PTR struct nd_panel,unsigned long ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$flush	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$init	PTR FTN(PTR struct nd_panel,)enum E50 size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    SPI_VT$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 0
;!
;!    SPI_VT$select	PTR FTN(PTR struct nd_bus,unsigned char ,)void  size(2) Largest target is 1
;!		 -> i2c_select(), par_select(), spi_select(), 
;!
;!    SPI_VT$set_invert	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$set_rotation	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$set_sleep	PTR FTN(PTR struct nd_panel,unsigned char ,)enum E50 size(2) Largest target is 0
;!
;!    SPI_VT$set_window	PTR FTN(PTR struct nd_panel,short ,short ,short ,short ,)enum E50 size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    SPI_VT$write_pixels	PTR FTN(PTR struct nd_panel,PTR const unsigned char ,unsigned long ,)enum E50 size(2) Largest target is 0
;!
;!    st77_fill_pixels@p	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    st77_fill_pixels@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    st77_fill_pixels@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    st77_fill_pixels@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    st77_fill_pixels@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    st77_init@p	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    st77_init@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    st77_init@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    st77_init@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    st77_init@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    st77_set_invert@p	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    st77_set_invert@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    st77_set_invert@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    st77_set_invert@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    st77_set_invert@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    st77_set_rotation@p	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    st77_set_rotation@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    st77_set_rotation@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    st77_set_rotation@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    st77_set_rotation@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    st77_set_sleep@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    st77_set_sleep@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    st77_set_sleep@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    st77_set_sleep@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    st77_set_window@p	PTR struct nd_panel size(2) Largest target is 29
;!		 -> panel(BANK1[29]), 
;!
;!    st77_set_window@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    st77_set_window@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    st77_set_window@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    st77_set_window@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    st77_write_pixels@p$bus	PTR struct nd_bus size(2) Largest target is 50
;!		 -> bus(BANK1[50]), 
;!
;!    st77_write_pixels@p$init_seq	PTR const unsigned char  size(2) Largest target is 81
;!		 -> ST7789_INIT(CODE[81]), 
;!
;!    st77_write_pixels@p$state	PTR void  size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!
;!    st77_write_pixels@p$vt	PTR const struct . size(2) Largest target is 16
;!		 -> I2C_VT(CODE[12]), nd_st77xx_vt(CODE[16]), PAR_VT(CODE[12]), SPI_VT(CODE[12]), 
;!
;!    txt$font	PTR const struct . size(2) Largest target is 11
;!		 -> nd_font5x7(CODE[11]), 
;!
;!    txt$font$bitmap	PTR const unsigned char  size(2) Largest target is 665
;!		 -> FONT5X7_BITS(CODE[665]), 
;!
;!    txt$font$glyphs	PTR const struct . size(2) Largest target is 0
;!		 -> NULL(NULL[0]), 
;!


;!
;!Critical Paths under _main in COMRAM
;!
;!    _setup->_nd_gfx_fill_screen
;!    _nd_text_char->_draw_scaled
;!    _draw_scaled->_nd_gfx_fill_rect
;!    _nd_gfx_pixel->_st77_fill_pixels
;!    _nd_st7789_init->_nd_st77xx_begin
;!    _nd_st77xx_begin->_st77_init
;!    _st77_init->_nd_panel_run_init
;!    _st77_set_rotation->_nd_bus_data_u8
;!    _nd_panel_run_init->_nd_bus_data_u8
;!    _nd_bus_data_u8->_nd_bus_data
;!    _nd_bus_reset_pulse->_nd_hal_gpio_write
;!    _nd_st7789_cfg_240x240->_base
;!    _nd_gfx_init->_nd_gfx_buffer_octets
;!    _nd_gfx_buffer_octets->___lmul
;!    _nd_gfx_fill_screen->_nd_gfx_fill_rect
;!    _nd_bus_spi_setup->_bus_clear
;!    _nd_bus_select->_par_select
;!    _nd_bus_select->_spi_select
;!    _spi_select->_nd_hal_gpio_write
;!    _par_select->_nd_hal_gpio_write
;!    _nd_bus_begin->_i2c_begin
;!    _nd_bus_begin->_par_begin
;!    _nd_bus_begin->_spi_begin
;!    _spi_begin->_nd_hal_spi_init
;!    _nd_hal_spi_init->_nd_hal_gpio_config
;!    _nd_hal_spi_init->_nd_hal_gpio_write
;!    _loop->_nd_gfx_fill_rect
;!    _nd_hal_delay_ms->_nd_hal_delay_us
;!    _nd_gfx_fill_rect->_st77_fill_pixels
;!    _st77_set_window->_nd_bus_data
;!    _nd_bus_data->_par_data
;!    _nd_bus_data->_spi_data
;!    _spi_data->_nd_hal_spi_write
;!    _nd_bus_cmd->_par_cmd
;!    _nd_bus_cmd->_spi_cmd
;!    _spi_cmd->_nd_hal_spi_write
;!    _st77_fill_pixels->_nd_bus_fill
;!    _nd_bus_fill->_i2c_fill
;!    _spi_fill->_nd_hal_spi_fill
;!    _nd_hal_spi_fill->_nd_hal_spi_write
;!    _nd_hal_spi_write->_nd_hal_gpio_write
;!    _buf_pixel->_nd_color_pack
;!    _buf_pixel->_nd_color_pack_bits
;!    _nd_color_pack_bits->_nd_color_to_gray2
;!    _nd_color_to_mono->_nd_color_luma
;!    _nd_color_to_gray4->_nd_color_luma
;!    _nd_color_to_gray2->_nd_color_luma
;!    _nd_color_pack->_nd_color_to_gray8
;!    _nd_color_to_gray8->_nd_color_luma
;!    ___lmul->___lldiv
;!
;!Critical Paths under _main in BANK0
;!
;!    _setup->_nd_text_print
;!    _nd_text_print->_nd_text_char
;!    _nd_text_char->_draw_scaled
;!    _draw_scaled->_nd_gfx_fill_rect
;!    _nd_gfx_fill_screen->_nd_gfx_fill_rect
;!    _loop->_nd_gfx_fill_rect
;!
;!Critical Paths under _main in BANK1
;!
;!    _main->_setup
;!
;!Critical Paths under _main in BANK2
;!
;!    None.
;!
;!Critical Paths under _main in BANK3
;!
;!    None.
;!
;!Critical Paths under _main in BANK4
;!
;!    None.
;!
;!Critical Paths under _main in BANK5
;!
;!    None.

;;
;;Main: autosize = 0, tempsize = 0, incstack = 0, save=0
;;

;!
;!Call Graph Tables:
;!
;! ---------------------------------------------------------------------------------
;! (Depth) Function   	        Calls       Base Space   Used Autos Params    Refs
;! ---------------------------------------------------------------------------------
;! (0) _main                                                 0     0      0  123864
;!                               _loop
;!                              _setup
;! ---------------------------------------------------------------------------------
;! (1) _setup                                               30    30      0  100249
;!                                              0 BANK1     30    30      0
;!                       _nd_bus_begin
;!                      _nd_bus_select
;!                   _nd_bus_spi_setup
;!                 _nd_gfx_fill_screen
;!                        _nd_gfx_init
;!              _nd_st7789_cfg_240x240
;!                     _nd_st7789_init
;!                       _nd_text_init
;!                      _nd_text_print
;!                  _nd_text_set_color
;!                 _nd_text_set_cursor
;!                   _nd_text_set_size
;! ---------------------------------------------------------------------------------
;! (2) _nd_text_set_size                                     7     4      3     309
;!                                              0 COMRAM     7     4      3
;! ---------------------------------------------------------------------------------
;! (2) _nd_text_set_cursor                                   5     0      5     173
;!                                              0 COMRAM     5     0      5
;! ---------------------------------------------------------------------------------
;! (2) _nd_text_set_color                                   10     0     10     241
;!                                              0 COMRAM    10     0     10
;! ---------------------------------------------------------------------------------
;! (2) _nd_text_print                                        5     0      5   51373
;!                                             80 BANK0      5     0      5
;!                       _nd_text_char
;! ---------------------------------------------------------------------------------
;! (3) _nd_text_char                                        43    39      4   51135
;!                                             37 BANK0     43    39      4
;!                            ___awdiv
;!                        _draw_scaled
;!                           _glyph_of
;!                     _nd_text_height
;! ---------------------------------------------------------------------------------
;! (4) _nd_text_height                                       5     3      2     133
;!                                              0 COMRAM     5     3      2
;! ---------------------------------------------------------------------------------
;! (4) _glyph_of                                            15    12      3     285
;!                                              0 COMRAM    15    12      3
;! ---------------------------------------------------------------------------------
;! (4) _draw_scaled                                         26    15     11   47567
;!                                            119 COMRAM     3     3      0
;!                                             14 BANK0     23    12     11
;!                            ___awdiv
;!                   _nd_gfx_fill_rect
;!                       _nd_gfx_pixel
;! ---------------------------------------------------------------------------------
;! (5) _nd_gfx_pixel                                        19     9     10   22142
;!                                             98 COMRAM    19     9     10
;!                          _buf_pixel
;!                            _clipped
;!                         _mark_dirty
;!                   _st77_fill_pixels *
;!                    _st77_set_window *
;! ---------------------------------------------------------------------------------
;! (6) _clipped                                             14     8      6     356
;!                                              0 COMRAM    14     8      6
;! ---------------------------------------------------------------------------------
;! (5) ___awdiv                                              8     4      4     457
;!                                              0 COMRAM     8     4      4
;! ---------------------------------------------------------------------------------
;! (2) _nd_text_init                                         3     0      3     347
;!                                              0 COMRAM     3     0      3
;! ---------------------------------------------------------------------------------
;! (2) _nd_st7789_init                                       6     0      6   15630
;!                                             66 COMRAM     6     0      6
;!                    _nd_st77xx_begin
;! ---------------------------------------------------------------------------------
;! (3) _nd_st77xx_begin                                      8     0      8   15528
;!                                             58 COMRAM     8     0      8
;!                _nd_panel_apply_size
;!                          _st77_init
;! ---------------------------------------------------------------------------------
;! (4) _st77_init                                            3     1      2   14893
;!                                             55 COMRAM     3     1      2
;!                 _nd_bus_reset_pulse
;!                  _nd_panel_run_init
;!                    _st77_set_invert
;!                  _st77_set_rotation
;! ---------------------------------------------------------------------------------
;! (5) _st77_set_rotation                                    5     2      3    5590
;!                                             40 COMRAM     5     2      3
;!                         _madctl_for
;!                         _nd_bus_cmd
;!                     _nd_bus_data_u8
;! ---------------------------------------------------------------------------------
;! (6) _madctl_for                                           5     2      3     145
;!                                              0 COMRAM     5     2      3
;! ---------------------------------------------------------------------------------
;! (5) _st77_set_invert                                      5     2      3    2527
;!                                             40 COMRAM     5     2      3
;!                         _nd_bus_cmd
;! ---------------------------------------------------------------------------------
;! (5) _nd_panel_run_init                                   15    11      4    5815
;!                                             40 COMRAM    15    11      4
;!                         _nd_bus_cmd
;!                     _nd_bus_data_u8
;!                    _nd_hal_delay_ms
;! ---------------------------------------------------------------------------------
;! (6) _nd_bus_data_u8                                       3     0      3    2456
;!                                             37 COMRAM     3     0      3
;!                         _madctl_for (ARG)
;!                        _nd_bus_data
;! ---------------------------------------------------------------------------------
;! (5) _nd_bus_reset_pulse                                   4     2      2     642
;!                                              6 COMRAM     4     2      2
;!                    _nd_hal_delay_ms
;!                  _nd_hal_gpio_write
;! ---------------------------------------------------------------------------------
;! (4) _nd_panel_apply_size                                  2     0      2     189
;!                                              0 COMRAM     2     0      2
;! ---------------------------------------------------------------------------------
;! (2) _nd_st7789_cfg_240x240                                2     0      2     378
;!                                              2 COMRAM     2     0      2
;!                               _base
;! ---------------------------------------------------------------------------------
;! (3) _base                                                 2     0      2     189
;!                                              0 COMRAM     2     0      2
;! ---------------------------------------------------------------------------------
;! (2) _nd_gfx_init                                         21     8     13    1987
;!                                             51 COMRAM    21     8     13
;!               _nd_gfx_buffer_octets
;!                  _nd_gfx_clear_clip
;! ---------------------------------------------------------------------------------
;! (3) _nd_gfx_clear_clip                                    2     0      2     220
;!                                              0 COMRAM     2     0      2
;! ---------------------------------------------------------------------------------
;! (3) _nd_gfx_buffer_octets                                26    19      7     649
;!                                             25 COMRAM    26    19      7
;!                             ___lmul
;! ---------------------------------------------------------------------------------
;! (2) _nd_gfx_fill_screen                                   6     0      6   23693
;!                                            119 COMRAM     6     0      6
;!                   _nd_gfx_fill_rect
;! ---------------------------------------------------------------------------------
;! (2) _nd_bus_spi_setup                                    10     0     10     545
;!                                              2 COMRAM    10     0     10
;!                          _bus_clear
;! ---------------------------------------------------------------------------------
;! (3) _bus_clear                                            2     0      2     127
;!                                              0 COMRAM     2     0      2
;! ---------------------------------------------------------------------------------
;! (2) _nd_bus_select                                        5     2      3    1155
;!                                             11 COMRAM     5     2      3
;!                         _i2c_select *
;!                         _par_select *
;!                         _spi_select *
;! ---------------------------------------------------------------------------------
;! (3) _spi_select                                           5     2      3     494
;!                                              6 COMRAM     5     2      3
;!                  _nd_hal_gpio_write
;! ---------------------------------------------------------------------------------
;! (3) _par_select                                           5     2      3     500
;!                                              6 COMRAM     5     2      3
;!                  _nd_hal_gpio_write
;! ---------------------------------------------------------------------------------
;! (3) _i2c_select                                           3     0      3       0
;!                                              6 COMRAM     3     0      3
;! ---------------------------------------------------------------------------------
;! (2) _nd_bus_begin                                         4     2      2    4034
;!                                             14 COMRAM     4     2      2
;!                          _i2c_begin *
;!                          _par_begin *
;!                          _spi_begin *
;! ---------------------------------------------------------------------------------
;! (3) _spi_begin                                            4     2      2    2028
;!                                             10 COMRAM     4     2      2
;!                 _nd_hal_gpio_config
;!                  _nd_hal_gpio_write
;!                    _nd_hal_spi_init
;! ---------------------------------------------------------------------------------
;! (4) _nd_hal_spi_init                                      4     2      2     907
;!                                              6 COMRAM     4     2      2
;!                 _nd_hal_gpio_config
;!                  _nd_hal_gpio_write
;! ---------------------------------------------------------------------------------
;! (3) _par_begin                                            4     2      2    1034
;!                                             10 COMRAM     4     2      2
;!                 _nd_hal_gpio_config
;!                  _nd_hal_gpio_write
;!                    _nd_hal_par_init
;! ---------------------------------------------------------------------------------
;! (4) _nd_hal_par_init                                      2     0      2       3
;!                                              0 COMRAM     2     0      2
;! ---------------------------------------------------------------------------------
;! (3) _i2c_begin                                            4     2      2     845
;!                                             10 COMRAM     4     2      2
;!                 _nd_hal_gpio_config
;!                  _nd_hal_gpio_write
;!                    _nd_hal_i2c_init
;! ---------------------------------------------------------------------------------
;! (4) _nd_hal_i2c_init                                      2     0      2       3
;!                                              0 COMRAM     2     0      2
;! ---------------------------------------------------------------------------------
;! (5) _nd_hal_gpio_config                                   6     3      3     317
;!                                              0 COMRAM     6     3      3
;! ---------------------------------------------------------------------------------
;! (1) _loop                                                 0     0      0   23615
;!                   _nd_gfx_fill_rect
;!                    _nd_hal_delay_ms
;! ---------------------------------------------------------------------------------
;! (6) _nd_hal_delay_ms                                      2     0      2      83
;!                                              2 COMRAM     2     0      2
;!                    _nd_hal_delay_us
;! ---------------------------------------------------------------------------------
;! (7) _nd_hal_delay_us                                      2     0      2      34
;!                                              0 COMRAM     2     0      2
;! ---------------------------------------------------------------------------------
;! (5) _nd_gfx_fill_rect                                    35    21     14   23532
;!                                             98 COMRAM    21     7     14
;!                                              0 BANK0     14    14      0
;!                             ___lmul
;!                          _buf_pixel
;!                         _mark_dirty
;!                   _st77_fill_pixels *
;!                    _st77_set_window *
;! ---------------------------------------------------------------------------------
;! (6) _st77_set_window                                     29    19     10    7185
;!                                             37 COMRAM    29    19     10
;!                         _nd_bus_cmd
;!                        _nd_bus_data
;!                   _nd_panel_offsets
;! ---------------------------------------------------------------------------------
;! (7) _nd_panel_offsets                                    16    12      4    1081
;!                                              0 COMRAM    16    12      4
;! ---------------------------------------------------------------------------------
;! (7) _nd_bus_data                                          9     2      7    2379
;!                                             28 COMRAM     9     2      7
;!                           _i2c_data *
;!                           _par_data *
;!                           _spi_data *
;! ---------------------------------------------------------------------------------
;! (8) _spi_data                                            10     2      8    1405
;!                                             19 COMRAM     9     2      7
;!                  _nd_hal_gpio_write
;!                   _nd_hal_spi_write
;! ---------------------------------------------------------------------------------
;! (8) _par_data                                            10     2      8     592
;!                                             19 COMRAM     9     2      7
;!                  _nd_hal_gpio_write
;!                   _nd_hal_par_write
;! ---------------------------------------------------------------------------------
;! (8) _i2c_data                                             8     0      8     129
;!                                             19 COMRAM     7     0      7
;!                   _nd_hal_i2c_write
;! ---------------------------------------------------------------------------------
;! (7) _nd_bus_cmd                                           5     2      3    2422
;!                                             25 COMRAM     5     2      3
;!                            _i2c_cmd *
;!                            _par_cmd *
;!                            _spi_cmd *
;! ---------------------------------------------------------------------------------
;! (8) _spi_cmd                                              6     3      3    1473
;!                                             19 COMRAM     6     3      3
;!                  _nd_hal_gpio_write
;!                   _nd_hal_spi_write
;! ---------------------------------------------------------------------------------
;! (8) _par_cmd                                              6     3      3     654
;!                                             19 COMRAM     6     3      3
;!                  _nd_hal_gpio_write
;!                   _nd_hal_par_write
;! ---------------------------------------------------------------------------------
;! (8) _i2c_cmd                                              3     0      3      98
;!                                             19 COMRAM     3     0      3
;!                   _nd_hal_i2c_write
;! ---------------------------------------------------------------------------------
;! (6) _st77_fill_pixels                                    12     2     10    6898
;!                                             86 COMRAM    12     2     10
;!                        _nd_bus_fill
;!                      _nd_color_pack
;! ---------------------------------------------------------------------------------
;! (7) _nd_bus_fill                                         10     2      8    4815
;!                                             76 COMRAM    10     2      8
;!                           _i2c_fill *
;!                           _par_fill *
;!                           _spi_fill *
;! ---------------------------------------------------------------------------------
;! (8) _spi_fill                                            11     2      9    1674
;!                                             32 COMRAM    10     2      8
;!                  _nd_hal_gpio_write
;!                    _nd_hal_spi_fill
;! ---------------------------------------------------------------------------------
;! (9) _nd_hal_spi_fill                                     13     5      8    1087
;!                                             19 COMRAM    13     5      8
;!                   _nd_hal_spi_write
;! ---------------------------------------------------------------------------------
;! (9) _nd_hal_spi_write                                    13     6      7     849
;!                                              6 COMRAM    13     6      7
;!                  _nd_hal_gpio_write
;! ---------------------------------------------------------------------------------
;! (8) _par_fill                                            16     7      9     728
;!                                             32 COMRAM    15     7      8
;!                  _nd_hal_gpio_write
;!                   _nd_hal_par_write
;! ---------------------------------------------------------------------------------
;! (9) _nd_hal_par_write                                     7     0      7      27
;!                                              0 COMRAM     7     0      7
;! ---------------------------------------------------------------------------------
;! (10) _nd_hal_gpio_write                                   6     3      3     401
;!                                              0 COMRAM     6     3      3
;! ---------------------------------------------------------------------------------
;! (8) _i2c_fill                                            45    36      9    2153
;!                                             32 COMRAM    44    36      8
;!                            ___lbdiv
;!                            ___lbmod
;!                            ___lldiv
;!                             ___lmul
;!                            ___lwdiv
;!                   _nd_hal_i2c_write
;! ---------------------------------------------------------------------------------
;! (9) _nd_hal_i2c_write                                     8     0      8      36
;!                                              0 COMRAM     8     0      8
;! ---------------------------------------------------------------------------------
;! (9) ___lbmod                                              4     3      1     254
;!                                              0 COMRAM     4     3      1
;! ---------------------------------------------------------------------------------
;! (9) ___lbdiv                                              4     3      1     266
;!                                              0 COMRAM     4     3      1
;! ---------------------------------------------------------------------------------
;! (6) _mark_dirty                                          27    17     10    1511
;!                                              0 COMRAM    27    17     10
;! ---------------------------------------------------------------------------------
;! (6) _buf_pixel                                           36    26     10    5328
;!                                             51 COMRAM    36    26     10
;!                            ___lldiv
;!                             ___lmul
;!                      _nd_color_pack
;!                 _nd_color_pack_bits
;! ---------------------------------------------------------------------------------
;! (7) _nd_color_pack_bits                                  27    16     11    2252
;!                                             24 COMRAM    27    16     11
;!                            ___lldiv
;!                            ___llmod
;!                            ___lwdiv
;!                  _nd_color_to_gray2
;!                  _nd_color_to_gray4
;!                   _nd_color_to_mono
;! ---------------------------------------------------------------------------------
;! (8) _nd_color_to_mono                                     5     1      4     247
;!                                             18 COMRAM     5     1      4
;!                      _nd_color_luma
;! ---------------------------------------------------------------------------------
;! (8) _nd_color_to_gray4                                    5     1      4     247
;!                                             18 COMRAM     5     1      4
;!                      _nd_color_luma
;! ---------------------------------------------------------------------------------
;! (8) _nd_color_to_gray2                                    6     2      4     247
;!                                             18 COMRAM     6     2      4
;!                      _nd_color_luma
;! ---------------------------------------------------------------------------------
;! (9) ___lwdiv                                              7     3      4     253
;!                                              0 COMRAM     7     3      4
;! ---------------------------------------------------------------------------------
;! (8) ___llmod                                              9     1      8     238
;!                                              0 COMRAM     9     1      8
;! ---------------------------------------------------------------------------------
;! (9) ___lldiv                                             13     5      8     259
;!                                              0 COMRAM    13     5      8
;! ---------------------------------------------------------------------------------
;! (7) _nd_color_pack                                       29    18     11    1816
;!                                             22 COMRAM    29    18     11
;!                  _nd_color_to_gray8
;!                 _nd_color_to_rgb332
;!                 _nd_color_to_rgb565
;! ---------------------------------------------------------------------------------
;! (8) _nd_color_to_rgb565                                  12     8      4     102
;!                                              0 COMRAM    12     8      4
;! ---------------------------------------------------------------------------------
;! (8) _nd_color_to_rgb332                                   7     3      4     102
;!                                              0 COMRAM     7     3      4
;! ---------------------------------------------------------------------------------
;! (8) _nd_color_to_gray8                                    4     0      4     247
;!                                             18 COMRAM     4     0      4
;!                      _nd_color_luma
;! ---------------------------------------------------------------------------------
;! (9) _nd_color_luma                                       18    14      4     213
;!                                              0 COMRAM    18    14      4
;! ---------------------------------------------------------------------------------
;! (9) ___lmul                                              12     4      8     184
;!                                             13 COMRAM    12     4      8
;!                            ___lldiv (ARG)
;! ---------------------------------------------------------------------------------
;! Estimated maximum stack depth 10
;! ---------------------------------------------------------------------------------
;!
;! Call Graph Graphs:
;!
;! _main (ROOT)
;!   _loop
;!     _nd_gfx_fill_rect
;!       ___lmul
;!         ___lldiv (ARG)
;!       _buf_pixel
;!         ___lldiv
;!         ___lmul
;!         _nd_color_pack
;!           _nd_color_to_gray8
;!             _nd_color_luma
;!           _nd_color_to_rgb332
;!           _nd_color_to_rgb565
;!         _nd_color_pack_bits
;!           ___lldiv
;!           ___llmod
;!           ___lwdiv
;!           _nd_color_to_gray2
;!             _nd_color_luma
;!           _nd_color_to_gray4
;!             _nd_color_luma
;!           _nd_color_to_mono
;!             _nd_color_luma
;!       _mark_dirty
;!       _st77_fill_pixels *
;!         _nd_bus_fill
;!           _i2c_fill *
;!             ___lbdiv
;!             ___lbmod
;!             ___lldiv
;!             ___lmul
;!             ___lwdiv
;!             _nd_hal_i2c_write
;!           _par_fill *
;!             _nd_hal_gpio_write
;!             _nd_hal_par_write
;!           _spi_fill *
;!             _nd_hal_gpio_write
;!             _nd_hal_spi_fill
;!               _nd_hal_spi_write
;!                 _nd_hal_gpio_write
;!         _nd_color_pack
;!       _st77_set_window *
;!         _nd_bus_cmd
;!           _i2c_cmd *
;!             _nd_hal_i2c_write
;!           _par_cmd *
;!             _nd_hal_gpio_write
;!             _nd_hal_par_write
;!           _spi_cmd *
;!             _nd_hal_gpio_write
;!             _nd_hal_spi_write
;!         _nd_bus_data
;!           _i2c_data *
;!             _nd_hal_i2c_write
;!           _par_data *
;!             _nd_hal_gpio_write
;!             _nd_hal_par_write
;!           _spi_data *
;!             _nd_hal_gpio_write
;!             _nd_hal_spi_write
;!         _nd_panel_offsets
;!     _nd_hal_delay_ms
;!       _nd_hal_delay_us
;!   _setup
;!     _nd_bus_begin
;!       _i2c_begin *
;!         _nd_hal_gpio_config
;!         _nd_hal_gpio_write
;!         _nd_hal_i2c_init
;!       _par_begin *
;!         _nd_hal_gpio_config
;!         _nd_hal_gpio_write
;!         _nd_hal_par_init
;!       _spi_begin *
;!         _nd_hal_gpio_config
;!         _nd_hal_gpio_write
;!         _nd_hal_spi_init
;!           _nd_hal_gpio_config
;!           _nd_hal_gpio_write
;!     _nd_bus_select
;!       _i2c_select *
;!       _par_select *
;!         _nd_hal_gpio_write
;!       _spi_select *
;!         _nd_hal_gpio_write
;!     _nd_bus_spi_setup
;!       _bus_clear
;!     _nd_gfx_fill_screen
;!       _nd_gfx_fill_rect
;!     _nd_gfx_init
;!       _nd_gfx_buffer_octets
;!         ___lmul
;!       _nd_gfx_clear_clip
;!     _nd_st7789_cfg_240x240
;!       _base
;!     _nd_st7789_init
;!       _nd_st77xx_begin
;!         _nd_panel_apply_size
;!         _st77_init
;!           _nd_bus_reset_pulse
;!             _nd_hal_delay_ms
;!             _nd_hal_gpio_write
;!           _nd_panel_run_init
;!             _nd_bus_cmd
;!             _nd_bus_data_u8
;!               _madctl_for (ARG)
;!               _nd_bus_data (ARG)
;!             _nd_hal_delay_ms
;!           _st77_set_invert
;!             _nd_bus_cmd
;!           _st77_set_rotation
;!             _madctl_for
;!             _nd_bus_cmd
;!             _nd_bus_data_u8
;!     _nd_text_init
;!     _nd_text_print
;!       _nd_text_char
;!         ___awdiv
;!         _draw_scaled
;!           ___awdiv
;!           _nd_gfx_fill_rect
;!           _nd_gfx_pixel
;!             _buf_pixel
;!             _clipped
;!             _mark_dirty
;!             _st77_fill_pixels *
;!             _st77_set_window *
;!         _glyph_of
;!         _nd_text_height
;!     _nd_text_set_color
;!     _nd_text_set_cursor
;!     _nd_text_set_size
;!

;!Address spaces:

;!Name               Size   Autos  Total    Usage
;!BIGRAM            1535      0       0      0.0%
;!BITBANK5           256      0       0      0.0%
;!BANK5              256      0       0      0.0%
;!BITBANK4           256      0       0      0.0%
;!BANK4              256      0       0      0.0%
;!BITBANK3           256      0       0      0.0%
;!BANK3              256      0       0      0.0%
;!BITBANK2           256      0       0      0.0%
;!BANK2              256      0       0      0.0%
;!BITBANK1           256      0       0      0.0%
;!BANK1              256     30     144     56.2%
;!BITBANK0           128      0       0      0.0%
;!BANK0              128     85     107     83.6%
;!BITCOMRAM          127      0       0      0.0%
;!COMRAM             127    125     126     99.2%
;!BITBIGSFRh         126      0       0      0.0%
;!BITBIGSFRl           1      0       0      0.0%
;!STACK                0      0       0      0.0%
;!DATA                 0      0     377      0.0%

	global	_main

;; *************** function _main *****************
;; Defined at:
;;		line 35 in file "../../src/compat/NiusDuino.c"
;; Parameters:    Size  Location     Type
;;		None
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  2  183[None  ] int 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         0       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         0       0       0       0       0       0       0
;;Total ram usage:        0 bytes
;; Hardware stack levels required when called: 11
;; This function calls:
;;		_loop
;;		_setup
;; This function is called by:
;;		Startup code after reset
;; This function uses a non-reentrant model
;;
psect	text0,class=CODE,space=0,reloc=2,group=0
	file	"../../src/compat/NiusDuino.c"
	line	35
global __ptext0
__ptext0:
psect	text0
	file	"../../src/compat/NiusDuino.c"
	line	35
	
_main:
;incstack = 0
	callstack 20
	line	37
	
l6138:
	call	_setup	;wreg free
	line	38
	
l184:
	call	_loop	;wreg free
	goto	l184
	global	start
	goto	start
	callstack 0
	line	42
GLOBAL	__end_of_main
	__end_of_main:
	signat	_main,90
	global	_setup

;; *************** function _setup *****************
;; Defined at:
;;		line 36 in file "demo.c"
;; Parameters:    Size  Location     Type
;;		None
;; Auto vars:     Size  Location     Type
;;  cfg            16    0[BANK1 ] struct .
;;  spi            14   16[BANK1 ] struct .
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 3F/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         0       0       0       0       0       0       0
;;      Locals:         0       0      30       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         0       0      30       0       0       0       0
;;Total ram usage:       30 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 10
;; This function calls:
;;		_nd_bus_begin
;;		_nd_bus_select
;;		_nd_bus_spi_setup
;;		_nd_gfx_fill_screen
;;		_nd_gfx_init
;;		_nd_st7789_cfg_240x240
;;		_nd_st7789_init
;;		_nd_text_init
;;		_nd_text_print
;;		_nd_text_set_color
;;		_nd_text_set_cursor
;;		_nd_text_set_size
;; This function is called by:
;;		_main
;; This function uses a non-reentrant model
;;
psect	text1,class=CODE,space=0,reloc=2,group=0
	file	"demo.c"
	line	36
global __ptext1
__ptext1:
psect	text1
	file	"demo.c"
	line	36
	
_setup:
;incstack = 0
	callstack 20
	line	41
	
l6088:
	movlw	high(0)
	movlb	1	; () banked
	movwf	((setup@spi+1))&0ffh
	movlw	low(0)
	movwf	((setup@spi))&0ffh
	line	42
	movlw	high(01h)
	movwf	(1+(setup@spi+02h))&0ffh
	movlw	low(01h)
	movwf	(0+(setup@spi+02h))&0ffh
	line	43
	
l6090:; BSR set to: 1

	setf	(0+(setup@spi+04h))&0ffh
	setf	(1+(setup@spi+04h))&0ffh
	line	44
	movlw	high(02h)
	movwf	(1+(setup@spi+06h))&0ffh
	movlw	low(02h)
	movwf	(0+(setup@spi+06h))&0ffh
	line	45
	movlw	low(0)
	movwf	(0+(setup@spi+08h))&0ffh
	movlw	high(0)
	movwf	(1+(setup@spi+08h))&0ffh
	movlw	low highword(0)
	movwf	(2+(setup@spi+08h))&0ffh
	movlw	high highword(0)
	movwf	(3+(setup@spi+08h))&0ffh
	line	46
	
l6092:; BSR set to: 1

	clrf	(0+(setup@spi+0Ch))&0ffh
	line	47
	
l6094:; BSR set to: 1

	clrf	(0+(setup@spi+0Dh))&0ffh
	line	49
	
l6096:; BSR set to: 1

		movlw	low(_bus)
	movwf	((c:nd_bus_spi_setup@bus))^00h,c
	movlw	high(_bus)
	movwf	((c:nd_bus_spi_setup@bus+1))^00h,c

		movlw	low(setup@spi)
	movwf	((c:nd_bus_spi_setup@cfg))^00h,c
	movlw	high(setup@spi)
	movwf	((c:nd_bus_spi_setup@cfg+1))^00h,c

	movlw	high(03h)
	movwf	((c:nd_bus_spi_setup@dc+1))^00h,c
	movlw	low(03h)
	movwf	((c:nd_bus_spi_setup@dc))^00h,c
	movlw	high(04h)
	movwf	((c:nd_bus_spi_setup@rst+1))^00h,c
	movlw	low(04h)
	movwf	((c:nd_bus_spi_setup@rst))^00h,c
	movlw	high(-1)
	movwf	((c:nd_bus_spi_setup@bl+1))^00h,c
	setf	((c:nd_bus_spi_setup@bl))^00h,c
	call	_nd_bus_spi_setup	;wreg free
	line	50
	
l6098:; BSR set to: 1

		movlw	low(_bus)
	movwf	((c:nd_bus_begin@bus))^00h,c
	movlw	high(_bus)
	movwf	((c:nd_bus_begin@bus+1))^00h,c

	call	_nd_bus_begin	;wreg free
	line	51
	
l6100:
		movlw	low(_bus)
	movwf	((c:nd_bus_select@bus))^00h,c
	movlw	high(_bus)
	movwf	((c:nd_bus_select@bus+1))^00h,c

	movlw	low(01h)
	movwf	((c:nd_bus_select@selected))^00h,c
	call	_nd_bus_select	;wreg free
	line	53
	
l6102:
		movlw	low(setup@cfg)
	movwf	((c:nd_st7789_cfg_240x240@cfg))^00h,c
	movlw	high(setup@cfg)
	movwf	((c:nd_st7789_cfg_240x240@cfg+1))^00h,c

	call	_nd_st7789_cfg_240x240	;wreg free
	line	54
	
l6104:
		movlw	low(_panel)
	movwf	((c:nd_st7789_init@panel))^00h,c
	movlw	high(_panel)
	movwf	((c:nd_st7789_init@panel+1))^00h,c

		movlw	low(_bus)
	movwf	((c:nd_st7789_init@bus))^00h,c
	movlw	high(_bus)
	movwf	((c:nd_st7789_init@bus+1))^00h,c

		movlw	low(setup@cfg)
	movwf	((c:nd_st7789_init@cfg))^00h,c
	movlw	high(setup@cfg)
	movwf	((c:nd_st7789_init@cfg+1))^00h,c

	call	_nd_st7789_init	;wreg free
	iorlw	0
	btfsc	status,2
	goto	u7151
	goto	u7150
u7151:
	goto	l6106
u7150:
	line	55
	
l42:
	goto	l42
	line	63
	
l6106:
		movlw	low(_gfx)
	movwf	((c:nd_gfx_init@g))^00h,c
	movlw	high(_gfx)
	movwf	((c:nd_gfx_init@g+1))^00h,c

		movlw	low(_panel)
	movwf	((c:nd_gfx_init@panel))^00h,c
	movlw	high(_panel)
	movwf	((c:nd_gfx_init@panel+1))^00h,c

	movlw	low(0)
	movwf	((c:nd_gfx_init@mode))^00h,c
		movlw	low(0)
	movwf	((c:nd_gfx_init@buffer))^00h,c
	movlw	high(0)
	movwf	((c:nd_gfx_init@buffer+1))^00h,c

	movlw	low(0)
	movwf	((c:nd_gfx_init@buffer_octets))^00h,c
	movlw	high(0)
	movwf	((c:nd_gfx_init@buffer_octets+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_gfx_init@buffer_octets+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_gfx_init@buffer_octets+3))^00h,c
	movlw	high(0)
	movwf	((c:nd_gfx_init@page_h+1))^00h,c
	movlw	low(0)
	movwf	((c:nd_gfx_init@page_h))^00h,c
	call	_nd_gfx_init	;wreg free
	line	65
	
l6108:
		movlw	low(_gfx)
	movwf	((c:nd_gfx_fill_screen@g))^00h,c
	movlw	high(_gfx)
	movwf	((c:nd_gfx_fill_screen@g+1))^00h,c

	movlw	low(0)
	movwf	((c:nd_gfx_fill_screen@c))^00h,c
	movlw	high(0)
	movwf	((c:nd_gfx_fill_screen@c+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_gfx_fill_screen@c+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_gfx_fill_screen@c+3))^00h,c
	call	_nd_gfx_fill_screen	;wreg free
	line	67
	
l6110:
		movlw	low(_txt)
	movwf	((c:nd_text_init@t))^00h,c

		movlw	low(_nd_font5x7)
	movwf	((c:nd_text_init@font))^00h,c
	movlw	high(_nd_font5x7)
	movwf	((c:nd_text_init@font+1))^00h,c

	call	_nd_text_init	;wreg free
	line	68
	
l6112:
		movlw	low(_txt)
	movwf	((c:nd_text_set_color@t))^00h,c

	movlw	low(0FFFFFFh)
	movwf	((c:nd_text_set_color@fg))^00h,c
	movlw	high(0FFFFFFh)
	movwf	((c:nd_text_set_color@fg+1))^00h,c
	movlw	low highword(0FFFFFFh)
	movwf	((c:nd_text_set_color@fg+2))^00h,c
	movlw	high highword(0FFFFFFh)
	movwf	((c:nd_text_set_color@fg+3))^00h,c
	movlw	low(0)
	movwf	((c:nd_text_set_color@bg))^00h,c
	movlw	high(0)
	movwf	((c:nd_text_set_color@bg+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_text_set_color@bg+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_text_set_color@bg+3))^00h,c
	movlw	low(0)
	movwf	((c:nd_text_set_color@has_bg))^00h,c
	call	_nd_text_set_color	;wreg free
	line	69
	
l6114:
		movlw	low(_txt)
	movwf	((c:nd_text_set_size@t))^00h,c

	movlw	low(02h)
	movwf	((c:nd_text_set_size@sx))^00h,c
	movlw	low(02h)
	movwf	((c:nd_text_set_size@sy))^00h,c
	call	_nd_text_set_size	;wreg free
	line	70
	
l6116:
		movlw	low(_txt)
	movwf	((c:nd_text_set_cursor@t))^00h,c

	movlw	high(0Ah)
	movwf	((c:nd_text_set_cursor@x+1))^00h,c
	movlw	low(0Ah)
	movwf	((c:nd_text_set_cursor@x))^00h,c
	movlw	high(014h)
	movwf	((c:nd_text_set_cursor@y+1))^00h,c
	movlw	low(014h)
	movwf	((c:nd_text_set_cursor@y))^00h,c
	call	_nd_text_set_cursor	;wreg free
	line	71
	
l6118:
		movlw	low(_gfx)
	movlb	0	; () banked
	movwf	((nd_text_print@g))&0ffh
	movlw	high(_gfx)
	movwf	((nd_text_print@g+1))&0ffh

		movlw	low(_txt)
	movwf	((nd_text_print@t))&0ffh

		movlw	low(STR_1)
	movwf	((nd_text_print@s))&0ffh
	movlw	high(STR_1)
	movwf	((nd_text_print@s+1))&0ffh

	call	_nd_text_print	;wreg free
	line	73
	
l6120:; BSR set to: 0

		movlw	low(_txt)
	movwf	((c:nd_text_set_size@t))^00h,c

	movlw	low(01h)
	movwf	((c:nd_text_set_size@sx))^00h,c
	movlw	low(01h)
	movwf	((c:nd_text_set_size@sy))^00h,c
	call	_nd_text_set_size	;wreg free
	line	74
	
l6122:
		movlw	low(_txt)
	movwf	((c:nd_text_set_color@t))^00h,c

	movlw	low(0FFFFh)
	movwf	((c:nd_text_set_color@fg))^00h,c
	movlw	high(0FFFFh)
	movwf	((c:nd_text_set_color@fg+1))^00h,c
	movlw	low highword(0FFFFh)
	movwf	((c:nd_text_set_color@fg+2))^00h,c
	movlw	high highword(0FFFFh)
	movwf	((c:nd_text_set_color@fg+3))^00h,c
	movlw	low(0)
	movwf	((c:nd_text_set_color@bg))^00h,c
	movlw	high(0)
	movwf	((c:nd_text_set_color@bg+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_text_set_color@bg+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_text_set_color@bg+3))^00h,c
	movlw	low(0)
	movwf	((c:nd_text_set_color@has_bg))^00h,c
	call	_nd_text_set_color	;wreg free
	line	75
	
l6124:
		movlw	low(_txt)
	movwf	((c:nd_text_set_cursor@t))^00h,c

	movlw	high(0Ah)
	movwf	((c:nd_text_set_cursor@x+1))^00h,c
	movlw	low(0Ah)
	movwf	((c:nd_text_set_cursor@x))^00h,c
	movlw	high(032h)
	movwf	((c:nd_text_set_cursor@y+1))^00h,c
	movlw	low(032h)
	movwf	((c:nd_text_set_cursor@y))^00h,c
	call	_nd_text_set_cursor	;wreg free
	line	76
	
l6126:
		movlw	low(_gfx)
	movlb	0	; () banked
	movwf	((nd_text_print@g))&0ffh
	movlw	high(_gfx)
	movwf	((nd_text_print@g+1))&0ffh

		movlw	low(_txt)
	movwf	((nd_text_print@t))&0ffh

		movlw	low(STR_2)
	movwf	((nd_text_print@s))&0ffh
	movlw	high(STR_2)
	movwf	((nd_text_print@s+1))&0ffh

	call	_nd_text_print	;wreg free
	line	77
	
l44:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_setup
	__end_of_setup:
	signat	_setup,89
	global	_nd_text_set_size

;; *************** function _nd_text_set_size *****************
;; Defined at:
;;		line 39 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  t               1    0[COMRAM] PTR struct .
;;		 -> txt(18), 
;;  sx              1    1[COMRAM] unsigned char 
;;  sy              1    2[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         4       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         7       0       0       0       0       0       0
;;Total ram usage:        7 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text2,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_text.c"
	line	39
global __ptext2
__ptext2:
psect	text2
	file	"../../src/core/nd_text.c"
	line	39
	
_nd_text_set_size:; BSR set to: 0

;incstack = 0
	callstack 29
	line	41
	
l6054:
	movf	((c:nd_text_set_size@t))^00h,c,w
	btfss	status,2
	goto	u7071
	goto	u7070
u7071:
	goto	l6058
u7070:
	goto	l873
	line	44
	
l6058:
	movf	((c:nd_text_set_size@sx))^00h,c,w
	btfss	status,2
	goto	u7081
	goto	u7080
u7081:
	goto	l875
u7080:
	
l6060:
	movlw	high(01h)
	movwf	((c:_nd_text_set_size$3557+1))^00h,c
	movlw	low(01h)
	movwf	((c:_nd_text_set_size$3557))^00h,c
	goto	l6062
	
l875:
	movff	(c:nd_text_set_size@sx),(c:_nd_text_set_size$3557)
	clrf	((c:_nd_text_set_size$3557+1))^00h,c
	
l6062:
	movf	((c:nd_text_set_size@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movff	(c:_nd_text_set_size$3557),indf2

	line	45
	
l6064:
	movf	((c:nd_text_set_size@sy))^00h,c,w
	btfss	status,2
	goto	u7091
	goto	u7090
u7091:
	goto	l879
u7090:
	
l6066:
	movlw	high(01h)
	movwf	((c:_nd_text_set_size$3558+1))^00h,c
	movlw	low(01h)
	movwf	((c:_nd_text_set_size$3558))^00h,c
	goto	l6068
	
l879:
	movff	(c:nd_text_set_size@sy),(c:_nd_text_set_size$3558)
	clrf	((c:_nd_text_set_size$3558+1))^00h,c
	
l6068:
	movf	((c:nd_text_set_size@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	movff	(c:_nd_text_set_size$3558),indf2

	line	46
	
l873:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_text_set_size
	__end_of_nd_text_set_size:
	signat	_nd_text_set_size,12409
	global	_nd_text_set_cursor

;; *************** function _nd_text_set_cursor *****************
;; Defined at:
;;		line 24 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  t               1    0[COMRAM] PTR struct .
;;		 -> txt(18), 
;;  x               2    1[COMRAM] short 
;;  y               2    3[COMRAM] short 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         5       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text3,class=CODE,space=0,reloc=2,group=0
	line	24
global __ptext3
__ptext3:
psect	text3
	file	"../../src/core/nd_text.c"
	line	24
	
_nd_text_set_cursor:
;incstack = 0
	callstack 29
	line	26
	
l6070:
	movf	((c:nd_text_set_cursor@t))^00h,c,w
	btfss	status,2
	goto	u7101
	goto	u7100
u7101:
	goto	l6074
u7100:
	goto	l865
	line	27
	
l6074:
	movf	((c:nd_text_set_cursor@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	(c:nd_text_set_cursor@x),postinc2
	movff	(c:nd_text_set_cursor@x+1),postdec2
	line	28
	movf	((c:nd_text_set_cursor@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	(c:nd_text_set_cursor@y),postinc2
	movff	(c:nd_text_set_cursor@y+1),postdec2
	line	29
	
l865:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_text_set_cursor
	__end_of_nd_text_set_cursor:
	signat	_nd_text_set_cursor,12409
	global	_nd_text_set_color

;; *************** function _nd_text_set_color *****************
;; Defined at:
;;		line 31 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  t               1    0[COMRAM] PTR struct .
;;		 -> txt(18), 
;;  fg              4    1[COMRAM] unsigned long 
;;  bg              4    5[COMRAM] unsigned long 
;;  has_bg          1    9[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        10       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        10       0       0       0       0       0       0
;;Total ram usage:       10 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text4,class=CODE,space=0,reloc=2,group=0
	line	31
global __ptext4
__ptext4:
psect	text4
	file	"../../src/core/nd_text.c"
	line	31
	
_nd_text_set_color:
;incstack = 0
	callstack 29
	line	33
	
l6048:
	movf	((c:nd_text_set_color@t))^00h,c,w
	btfss	status,2
	goto	u7061
	goto	u7060
u7061:
	goto	l6052
u7060:
	goto	l869
	line	34
	
l6052:
	movf	((c:nd_text_set_color@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(06h)
	addwf	fsr2l

	movff	(c:nd_text_set_color@fg),postinc2
	movff	(c:nd_text_set_color@fg+1),postinc2
	movff	(c:nd_text_set_color@fg+2),postinc2
	movff	(c:nd_text_set_color@fg+3),postinc2

	line	35
	movf	((c:nd_text_set_color@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Ah)
	addwf	fsr2l

	movff	(c:nd_text_set_color@bg),postinc2
	movff	(c:nd_text_set_color@bg+1),postinc2
	movff	(c:nd_text_set_color@bg+2),postinc2
	movff	(c:nd_text_set_color@bg+3),postinc2

	line	36
	movf	((c:nd_text_set_color@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Eh)
	addwf	fsr2l

	movff	(c:nd_text_set_color@has_bg),indf2

	line	37
	
l869:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_text_set_color
	__end_of_nd_text_set_color:
	signat	_nd_text_set_color,16505
	global	_nd_text_print

;; *************** function _nd_text_print *****************
;; Defined at:
;;		line 174 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  g               2   80[BANK0 ] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  t               1   82[BANK0 ] PTR struct .
;;		 -> txt(18), 
;;  s               2   83[BANK0 ] PTR const unsigned char 
;;		 -> STR_2(12), STR_1(6), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         0       5       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         0       5       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 9
;; This function calls:
;;		_nd_text_char
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text5,class=CODE,space=0,reloc=2,group=0
	line	174
global __ptext5
__ptext5:
psect	text5
	file	"../../src/core/nd_text.c"
	line	174
	
_nd_text_print:
;incstack = 0
	callstack 20
	line	176
	
l6076:; BSR set to: 0

	movf	((nd_text_print@g))&0ffh,w
iorwf	((nd_text_print@g+1))&0ffh,w
	btfsc	status,2
	goto	u7111
	goto	u7110

u7111:
	goto	l941
u7110:
	
l6078:; BSR set to: 0

	movf	((nd_text_print@t))&0ffh,w
	btfsc	status,2
	goto	u7121
	goto	u7120
u7121:
	goto	l941
u7120:
	
l6080:; BSR set to: 0

	movf	((nd_text_print@s))&0ffh,w
iorwf	((nd_text_print@s+1))&0ffh,w
	btfss	status,2
	goto	u7131
	goto	u7130

u7131:
	goto	l6086
u7130:
	goto	l941
	line	177
	
l6082:; BSR set to: 0

		movff	(nd_text_print@g),(nd_text_char@g)
	movff	(nd_text_print@g+1),(nd_text_char@g+1)

		movff	(nd_text_print@t),(nd_text_char@t)

	movff	(nd_text_print@s),tblptrl
	movff	(nd_text_print@s+1),tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(nd_text_char@ch)
	call	_nd_text_char	;wreg free
	
l6084:; BSR set to: 0

	infsnz	((nd_text_print@s))&0ffh
	incf	((nd_text_print@s+1))&0ffh
	
l6086:; BSR set to: 0

	movff	(nd_text_print@s),tblptrl
	movff	(nd_text_print@s+1),tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w
	iorlw	0
	btfss	status,2
	goto	u7141
	goto	u7140
u7141:
	goto	l6082
u7140:
	line	178
	
l941:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_text_print
	__end_of_nd_text_print:
	signat	_nd_text_print,12409
	global	_nd_text_char

;; *************** function _nd_text_char *****************
;; Defined at:
;;		line 104 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  g               2   37[BANK0 ] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  t               1   39[BANK0 ] PTR struct .
;;		 -> txt(18), 
;;  ch              1   40[BANK0 ] unsigned char 
;; Auto vars:     Size  Location     Type
;;  off             2   64[BANK0 ] unsigned short 
;;  gh              1   73[BANK0 ] unsigned char 
;;  gw              1   72[BANK0 ] unsigned char 
;;  yo              1   67[BANK0 ] char 
;;  xo              1   66[BANK0 ] char 
;;  gl              2   76[BANK0 ] PTR const struct .
;;		 -> NULL(0), 
;;  cell_octets     2   62[BANK0 ] unsigned short 
;;  f               2   78[BANK0 ] PTR const struct .
;;		 -> nd_font5x7(11), 
;;  advance         2   74[BANK0 ] short 
;; Return value:  Size  Location     Type
;;                  2   37[BANK0 ] short 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         0       4       0       0       0       0       0
;;      Locals:         0      18       0       0       0       0       0
;;      Temps:          0      21       0       0       0       0       0
;;      Totals:         0      43       0       0       0       0       0
;;Total ram usage:       43 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 8
;; This function calls:
;;		___awdiv
;;		_draw_scaled
;;		_glyph_of
;;		_nd_text_height
;; This function is called by:
;;		_nd_text_print
;; This function uses a non-reentrant model
;;
psect	text6,class=CODE,space=0,reloc=2,group=0
	line	104
global __ptext6
__ptext6:
psect	text6
	file	"../../src/core/nd_text.c"
	line	104
	
_nd_text_char:; BSR set to: 0

;incstack = 0
	callstack 20
	line	109
	
l5806:; BSR set to: 0

	movf	((nd_text_char@g))&0ffh,w
iorwf	((nd_text_char@g+1))&0ffh,w
	btfsc	status,2
	goto	u6651
	goto	u6650

u6651:
	goto	l916
u6650:
	
l5808:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	btfsc	status,2
	goto	u6661
	goto	u6660
u6661:
	goto	l916
u6660:
	
l5810:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u6671
	goto	u6670

u6671:
	goto	l5812
u6670:
	goto	l916
	line	110
	
l5812:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movff	postinc2,(nd_text_char@f)
	movff	postdec2,(nd_text_char@f+1)
	line	112
	
l5814:; BSR set to: 0

		movlw	10
	xorwf	((nd_text_char@ch))&0ffh,w
	btfss	status,2
	goto	u6681
	goto	u6680

u6681:
	goto	l5826
u6680:
	line	113
	
l5816:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+0+0
	movff	postdec2,??_nd_text_char+0+0+1
		movff	(nd_text_char@t),(c:nd_text_height@t)

	call	_nd_text_height	;wreg free
	movf	(??_nd_text_char+0+0)&0ffh,w
	addwf	(0+?_nd_text_height)^00h,c,w
	movwf	(??_nd_text_char+2+0)&0ffh
	movf	(??_nd_text_char+0+1)&0ffh,w
	addwfc	(1+?_nd_text_height)^00h,c,w
	movwf	1+(??_nd_text_char+2+0)&0ffh
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	??_nd_text_char+2+0,postinc2
	movff	??_nd_text_char+2+1,postdec2

	line	114
	
l5818:; BSR set to: 0

	movf	((nd_text_char@g))&0ffh,w
iorwf	((nd_text_char@g+1))&0ffh,w
	btfss	status,2
	goto	u6691
	goto	u6690

u6691:
	goto	l5822
u6690:
	
l5820:; BSR set to: 0

	movlw	high(0)
	movwf	((_nd_text_char$3680+1))&0ffh
	movlw	low(0)
	movwf	((_nd_text_char$3680))&0ffh
	goto	l921
	
l5822:; BSR set to: 0

	lfsr	2,012h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movff	postinc2,(_nd_text_char$3680)
	movff	postdec2,(_nd_text_char$3680+1)
	
l921:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	(_nd_text_char$3680),postinc2
	movff	(_nd_text_char$3680+1),postdec2
	goto	l916
	line	117
	
l5826:; BSR set to: 0

		movlw	13
	xorwf	((nd_text_char@ch))&0ffh,w
	btfss	status,2
	goto	u6701
	goto	u6700

u6701:
	goto	l5836
u6700:
	line	118
	
l5828:; BSR set to: 0

	movf	((nd_text_char@g))&0ffh,w
iorwf	((nd_text_char@g+1))&0ffh,w
	btfss	status,2
	goto	u6711
	goto	u6710

u6711:
	goto	l5832
u6710:
	
l5830:; BSR set to: 0

	movlw	high(0)
	movwf	((_nd_text_char$3681+1))&0ffh
	movlw	low(0)
	movwf	((_nd_text_char$3681))&0ffh
	goto	l926
	
l5832:; BSR set to: 0

	lfsr	2,012h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movff	postinc2,(_nd_text_char$3681)
	movff	postdec2,(_nd_text_char$3681+1)
	
l926:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	(_nd_text_char$3681),postinc2
	movff	(_nd_text_char$3681+1),postdec2
	goto	l916
	line	122
	
l5836:; BSR set to: 0

	movff	(nd_text_char@f),tblptrl
	movff	(nd_text_char@f+1),tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w
	iorlw	0
	btfss	status,2
	goto	u6721
	goto	u6720
u6721:
	goto	l5856
u6720:
	line	124
	
l5838:; BSR set to: 0

	movlw	01h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+0+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+0+0+1)&0ffh
	movff	??_nd_text_char+0+0,tblptrl
	movff	??_nd_text_char+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
		tblrd	*+
	movf	tablat,w
	subwf	((nd_text_char@ch))&0ffh,w
	btfss	status,0
	goto	u6731
	goto	u6730

u6731:
	goto	l916
u6730:
	
l5840:; BSR set to: 0

	movlw	02h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+0+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+0+0+1)&0ffh
	movff	??_nd_text_char+0+0,tblptrl
	movff	??_nd_text_char+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
		movf	((nd_text_char@ch))&0ffh,w
	tblrd	*+
	subwf	tablat,w
	btfsc	status,0
	goto	u6741
	goto	u6740

u6741:
	goto	l5842
u6740:
	goto	l916
	line	126
	
l5842:; BSR set to: 0

	movlw	04h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+0+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+0+0+1)&0ffh
	movff	??_nd_text_char+0+0,tblptrl
	movff	??_nd_text_char+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w
	movwf	(??_nd_text_char+2+0)&0ffh
	clrf	(??_nd_text_char+2+0+1)&0ffh

	movlw	03h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+4+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+4+0+1)&0ffh
	movff	??_nd_text_char+4+0,tblptrl
	movff	??_nd_text_char+4+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,??_nd_text_char+6+0
	movlw	low(07h)
	addwf	(??_nd_text_char+6+0)&0ffh,w
	movwf	((c:___awdiv@dividend))^00h,c
	clrf	1+((c:___awdiv@dividend))^00h,c
	movlw	high(07h)
	addwfc	1+((c:___awdiv@dividend))^00h,c
	movlw	high(08h)
	movwf	((c:___awdiv@divisor+1))^00h,c
	movlw	low(08h)
	movwf	((c:___awdiv@divisor))^00h,c
	call	___awdiv	;wreg free
	movf	(??_nd_text_char+2+0)&0ffh,w
	mulwf	(0+?___awdiv)&0ffh
	movff	prodl,??_nd_text_char+7+0
	movff	prodh,??_nd_text_char+7+0+1
	mulwf	(1+?___awdiv)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+7+0+1)&0ffh,f
	movf	(??_nd_text_char+2+1)&0ffh,w
	mulwf	(0+?___awdiv)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+7+0+1)&0ffh,f
	movff	??_nd_text_char+7+0,(nd_text_char@cell_octets)
	movff	??_nd_text_char+7+1,(nd_text_char@cell_octets+1)
	line	127
	
l5844:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_nd_text_char+0+0)&0ffh
	movlw	05h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+1+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+1+0+1)&0ffh
	movff	??_nd_text_char+1+0,tblptrl
	movff	??_nd_text_char+1+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w

	mulwf	((??_nd_text_char+0+0))&0ffh
	movff	prodl,(nd_text_char@advance)
	movff	prodh,(nd_text_char@advance+1)
	line	129
	
l5846:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(011h)
	addwf	fsr2l

	movf	indf2,w
	btfsc	status,2
	goto	u6751
	goto	u6750
u6751:
	goto	l5854
u6750:
	
l5848:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+0+0
	movff	postdec2,??_nd_text_char+0+0+1
	movf	((nd_text_char@advance))&0ffh,w
	addwf	(??_nd_text_char+0+0)&0ffh
	movf	((nd_text_char@advance+1))&0ffh,w
	addwfc	(??_nd_text_char+0+1)&0ffh
	lfsr	2,016h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movff	postinc2,??_nd_text_char+2+0
	movff	postdec2,??_nd_text_char+2+0+1
	lfsr	2,012h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movff	postinc2,??_nd_text_char+4+0
	movff	postdec2,??_nd_text_char+4+0+1
	movf	(??_nd_text_char+2+0)&0ffh,w
	addwf	(??_nd_text_char+4+0)&0ffh,w
	movwf	(??_nd_text_char+6+0)&0ffh
	movf	(??_nd_text_char+2+1)&0ffh,w
	addwfc	(??_nd_text_char+4+1)&0ffh,w
	movwf	1+(??_nd_text_char+6+0)&0ffh
		movf	(??_nd_text_char+0+0)&0ffh,w
	subwf	(??_nd_text_char+6+0)&0ffh,w
	movf	(??_nd_text_char+6+1)&0ffh,w
	xorlw	80h
	movwf	(??_nd_text_char+8+0)&0ffh
	movf	(??_nd_text_char+0+1)&0ffh,w
	xorlw	80h
	subwfb	(??_nd_text_char+8+0)&0ffh,w
	btfsc	status,0
	goto	u6761
	goto	u6760

u6761:
	goto	l5854
u6760:
	line	131
	
l5850:; BSR set to: 0

	lfsr	2,012h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr1l
	clrf	fsr1h
	movlw	low(02h)
	addwf	fsr1l

	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	132
	
l5852:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+0+0
	movff	postdec2,??_nd_text_char+0+0+1
		movff	(nd_text_char@t),(c:nd_text_height@t)

	call	_nd_text_height	;wreg free
	movf	(??_nd_text_char+0+0)&0ffh,w
	addwf	(0+?_nd_text_height)^00h,c,w
	movwf	(??_nd_text_char+2+0)&0ffh
	movf	(??_nd_text_char+0+1)&0ffh,w
	addwfc	(1+?_nd_text_height)^00h,c,w
	movwf	1+(??_nd_text_char+2+0)&0ffh
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	??_nd_text_char+2+0,postinc2
	movff	??_nd_text_char+2+1,postdec2

	line	135
	
l5854:; BSR set to: 0

		movff	(nd_text_char@g),(draw_scaled@g)
	movff	(nd_text_char@g+1),(draw_scaled@g+1)

		movff	(nd_text_char@t),(draw_scaled@t)

	movlw	01h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+0+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+0+0+1)&0ffh
	movff	??_nd_text_char+0+0,tblptrl
	movff	??_nd_text_char+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w

	movff	(nd_text_char@ch),??_nd_text_char+2+0
	clrf	(??_nd_text_char+2+0+1)&0ffh
	subwf	(??_nd_text_char+2+0)&0ffh
	movlw	0
	subwfb	(??_nd_text_char+2+1)&0ffh
	movf	((nd_text_char@cell_octets))&0ffh,w
	mulwf	(??_nd_text_char+2+0)&0ffh
	movff	prodl,??_nd_text_char+4+0
	movff	prodh,??_nd_text_char+4+0+1
	mulwf	(??_nd_text_char+2+1)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+4+0+1)&0ffh,f
	movf	((nd_text_char@cell_octets+1))&0ffh,w
	mulwf	(??_nd_text_char+2+0)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+4+0+1)&0ffh,f
	movlw	07h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+6+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+6+0+1)&0ffh
	movff	??_nd_text_char+6+0,tblptrl
	movff	??_nd_text_char+6+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	movf	(??_nd_text_char+4+0)&0ffh,w
	tblrd	*+
	addwf	tablat,w
	movwf	((draw_scaled@bits))&0ffh
	movf	(??_nd_text_char+4+1)&0ffh,w
	tblrd	*+
	addwfc	tablat,w
	movwf	1+((draw_scaled@bits))&0ffh
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	postinc2,(draw_scaled@x0)
	movff	postdec2,(draw_scaled@x0+1)
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	postinc2,(draw_scaled@y0)
	movff	postdec2,(draw_scaled@y0+1)
	movlw	03h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+8+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+8+0+1)&0ffh
	movff	??_nd_text_char+8+0,tblptrl
	movff	??_nd_text_char+8+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(draw_scaled@w)
	movlw	04h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+10+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+10+0+1)&0ffh
	movff	??_nd_text_char+10+0,tblptrl
	movff	??_nd_text_char+10+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(draw_scaled@h)
	call	_draw_scaled	;wreg free
	line	137
	goto	l5888
	line	138
	
l5856:; BSR set to: 0

		movff	(nd_text_char@f),(c:glyph_of@f)
	movff	(nd_text_char@f+1),(c:glyph_of@f+1)

	movff	(nd_text_char@ch),(c:glyph_of@ch)
	call	_glyph_of	;wreg free
	movff	0+?_glyph_of,(nd_text_char@gl)
	movff	1+?_glyph_of,(nd_text_char@gl+1)
	line	139
	
l5858:; BSR set to: 0

	movf	((nd_text_char@gl))&0ffh,w
iorwf	((nd_text_char@gl+1))&0ffh,w
	btfss	status,2
	goto	u6771
	goto	u6770

u6771:
	goto	l5862
u6770:
	goto	l916
	line	141
	
l5862:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_nd_text_char+0+0)&0ffh
	lfsr	2,06h
	movf	((nd_text_char@gl))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@gl+1))&0ffh,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	(??_nd_text_char+1+0)&0ffh
	movf	((??_nd_text_char+1+0))&0ffh,w
	mulwf	((??_nd_text_char+0+0))&0ffh
	movff	prodl,(nd_text_char@advance)
	movff	prodh,(nd_text_char@advance+1)
	line	143
	
l5864:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(011h)
	addwf	fsr2l

	movf	indf2,w
	btfsc	status,2
	goto	u6781
	goto	u6780
u6781:
	goto	l5872
u6780:
	
l5866:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+0+0
	movff	postdec2,??_nd_text_char+0+0+1
	movf	((nd_text_char@advance))&0ffh,w
	addwf	(??_nd_text_char+0+0)&0ffh
	movf	((nd_text_char@advance+1))&0ffh,w
	addwfc	(??_nd_text_char+0+1)&0ffh
	lfsr	2,016h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movff	postinc2,??_nd_text_char+2+0
	movff	postdec2,??_nd_text_char+2+0+1
	lfsr	2,012h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movff	postinc2,??_nd_text_char+4+0
	movff	postdec2,??_nd_text_char+4+0+1
	movf	(??_nd_text_char+2+0)&0ffh,w
	addwf	(??_nd_text_char+4+0)&0ffh,w
	movwf	(??_nd_text_char+6+0)&0ffh
	movf	(??_nd_text_char+2+1)&0ffh,w
	addwfc	(??_nd_text_char+4+1)&0ffh,w
	movwf	1+(??_nd_text_char+6+0)&0ffh
		movf	(??_nd_text_char+0+0)&0ffh,w
	subwf	(??_nd_text_char+6+0)&0ffh,w
	movf	(??_nd_text_char+6+1)&0ffh,w
	xorlw	80h
	movwf	(??_nd_text_char+8+0)&0ffh
	movf	(??_nd_text_char+0+1)&0ffh,w
	xorlw	80h
	subwfb	(??_nd_text_char+8+0)&0ffh,w
	btfsc	status,0
	goto	u6791
	goto	u6790

u6791:
	goto	l5872
u6790:
	line	145
	
l5868:; BSR set to: 0

	lfsr	2,012h
	movf	((nd_text_char@g))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@g+1))&0ffh,w
	addwfc	fsr2h
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr1l
	clrf	fsr1h
	movlw	low(02h)
	addwf	fsr1l

	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	146
	
l5870:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+0+0
	movff	postdec2,??_nd_text_char+0+0+1
		movff	(nd_text_char@t),(c:nd_text_height@t)

	call	_nd_text_height	;wreg free
	movf	(??_nd_text_char+0+0)&0ffh,w
	addwf	(0+?_nd_text_height)^00h,c,w
	movwf	(??_nd_text_char+2+0)&0ffh
	movf	(??_nd_text_char+0+1)&0ffh,w
	addwfc	(1+?_nd_text_height)^00h,c,w
	movwf	1+(??_nd_text_char+2+0)&0ffh
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	??_nd_text_char+2+0,postinc2
	movff	??_nd_text_char+2+1,postdec2

	line	155
	
l5872:; BSR set to: 0

	lfsr	2,04h
	movf	((nd_text_char@gl))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@gl+1))&0ffh,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((nd_text_char@xo))&0ffh
	line	156
	
l5874:; BSR set to: 0

	lfsr	2,05h
	movf	((nd_text_char@gl))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@gl+1))&0ffh,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((nd_text_char@yo))&0ffh
	line	157
	
l5876:; BSR set to: 0

	lfsr	2,02h
	movf	((nd_text_char@gl))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@gl+1))&0ffh,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((nd_text_char@gw))&0ffh
	line	158
	
l5878:; BSR set to: 0

	lfsr	2,03h
	movf	((nd_text_char@gl))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@gl+1))&0ffh,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((nd_text_char@gh))&0ffh
	line	159
	
l5880:; BSR set to: 0

	lfsr	2,01h
	movf	((nd_text_char@gl))&0ffh,w
	addwf	fsr2l
	movf	((nd_text_char@gl+1))&0ffh,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	(??_nd_text_char+0+0)&0ffh
	movf	((??_nd_text_char+0+0))&0ffh,w
	movwf	(??_nd_text_char+1+0+1)&0ffh
	clrf	(??_nd_text_char+1+0)&0ffh
	movff	(nd_text_char@gl),fsr2l
	movff	(nd_text_char@gl+1),fsr2h
	movf	indf2,w
	movwf	(??_nd_text_char+3+0)&0ffh
	movf	((??_nd_text_char+3+0))&0ffh,w
	iorwf	(??_nd_text_char+1+0)&0ffh,w
	movwf	((nd_text_char@off))&0ffh
	movf	(??_nd_text_char+1+1)&0ffh,w
	movwf	1+((nd_text_char@off))&0ffh
	line	162
	
l5882:; BSR set to: 0

	movf	((nd_text_char@gw))&0ffh,w
	btfsc	status,2
	goto	u6801
	goto	u6800
u6801:
	goto	l5888
u6800:
	
l5884:; BSR set to: 0

	movf	((nd_text_char@gh))&0ffh,w
	btfsc	status,2
	goto	u6811
	goto	u6810
u6811:
	goto	l5888
u6810:
	line	163
	
l5886:; BSR set to: 0

		movff	(nd_text_char@g),(draw_scaled@g)
	movff	(nd_text_char@g+1),(draw_scaled@g+1)

		movff	(nd_text_char@t),(draw_scaled@t)

	movlw	07h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+0+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+0+0+1)&0ffh
	movff	??_nd_text_char+0+0,tblptrl
	movff	??_nd_text_char+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	movf	((nd_text_char@off))&0ffh,w
	tblrd	*+
	addwf	tablat,w
	movwf	((draw_scaled@bits))&0ffh
	movf	((nd_text_char@off+1))&0ffh,w
	tblrd	*+
	addwfc	tablat,w
	movwf	1+((draw_scaled@bits))&0ffh
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+2+0
	movff	postdec2,??_nd_text_char+2+0+1
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_nd_text_char+4+0)&0ffh
	clrf	(??_nd_text_char+4+0+1)&0ffh

	movff	(nd_text_char@xo),??_nd_text_char+6+0
	clrf	(??_nd_text_char+6+0+1)&0ffh
	btfsc	(??_nd_text_char+6+0)&0ffh,7
	decf	(??_nd_text_char+6+0+1)&0ffh
	movf	(??_nd_text_char+4+0)&0ffh,w
	mulwf	(??_nd_text_char+6+0)&0ffh
	movff	prodl,??_nd_text_char+8+0
	movff	prodh,??_nd_text_char+8+0+1
	mulwf	(??_nd_text_char+6+1)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+8+0+1)&0ffh,f
	movf	(??_nd_text_char+4+1)&0ffh,w
	mulwf	(??_nd_text_char+6+0)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+8+0+1)&0ffh,f
	movf	(??_nd_text_char+2+0)&0ffh,w
	addwf	(??_nd_text_char+8+0)&0ffh,w
	movwf	((draw_scaled@x0))&0ffh
	movf	(??_nd_text_char+2+1)&0ffh,w
	addwfc	(??_nd_text_char+8+1)&0ffh,w
	movwf	1+((draw_scaled@x0))&0ffh
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+10+0
	movff	postdec2,??_nd_text_char+10+0+1
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_nd_text_char+12+0)&0ffh
	clrf	(??_nd_text_char+12+0+1)&0ffh

	movlw	06h
	addwf	((nd_text_char@f))&0ffh,w
	movwf	(??_nd_text_char+14+0)&0ffh
	movlw	0
	addwfc	((nd_text_char@f+1))&0ffh,w
	movwf	(??_nd_text_char+14+0+1)&0ffh
	movff	??_nd_text_char+14+0,tblptrl
	movff	??_nd_text_char+14+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,??_nd_text_char+16+0
	movf	(??_nd_text_char+16+0)&0ffh,w
	addwf	((nd_text_char@yo))&0ffh,w
	movwf	(??_nd_text_char+17+0)&0ffh
	clrf	wreg
	btfsc	status,0
	incf	wreg
	btfsc	(??_nd_text_char+16+0)&0ffh,7
	decf	wreg
	btfsc	((nd_text_char@yo))&0ffh,7
	decf	wreg
	movwf	1+(??_nd_text_char+17+0)&0ffh
	
	movf	(??_nd_text_char+12+0)&0ffh,w
	mulwf	(??_nd_text_char+17+0)&0ffh
	movff	prodl,??_nd_text_char+19+0
	movff	prodh,??_nd_text_char+19+0+1
	mulwf	(??_nd_text_char+17+1)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+19+0+1)&0ffh,f
	movf	(??_nd_text_char+12+1)&0ffh,w
	mulwf	(??_nd_text_char+17+0)&0ffh
	movf	(prodl),c,w
	addwf	(??_nd_text_char+19+0+1)&0ffh,f
	movf	(??_nd_text_char+10+0)&0ffh,w
	addwf	(??_nd_text_char+19+0)&0ffh,w
	movwf	((draw_scaled@y0))&0ffh
	movf	(??_nd_text_char+10+1)&0ffh,w
	addwfc	(??_nd_text_char+19+1)&0ffh,w
	movwf	1+((draw_scaled@y0))&0ffh
	movff	(nd_text_char@gw),(draw_scaled@w)
	movff	(nd_text_char@gh),(draw_scaled@h)
	call	_draw_scaled	;wreg free
	line	170
	
l5888:; BSR set to: 0

	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	postinc2,??_nd_text_char+0+0
	movff	postdec2,??_nd_text_char+0+0+1
	movf	((nd_text_char@advance))&0ffh,w
	addwf	(??_nd_text_char+0+0)&0ffh
	movf	((nd_text_char@advance+1))&0ffh,w
	addwfc	(??_nd_text_char+0+1)&0ffh
	movf	((nd_text_char@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	??_nd_text_char+0+0,postinc2
	movff	??_nd_text_char+0+1,postdec2

	line	172
	
l916:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_text_char
	__end_of_nd_text_char:
	signat	_nd_text_char,12410
	global	_nd_text_height

;; *************** function _nd_text_height *****************
;; Defined at:
;;		line 48 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  t               1    0[COMRAM] PTR const struct .
;;		 -> txt(18), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  2    0[COMRAM] short 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, tblptrl, tblptrh, tblptru, prodl, prodh
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 3F/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          3       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_text_char
;; This function uses a non-reentrant model
;;
psect	text7,class=CODE,space=0,reloc=2,group=0
	line	48
global __ptext7
__ptext7:
psect	text7
	file	"../../src/core/nd_text.c"
	line	48
	
_nd_text_height:; BSR set to: 0

;incstack = 0
	callstack 27
	line	50
	
l5616:; BSR set to: 0

	movf	((c:nd_text_height@t))^00h,c,w
	btfsc	status,2
	goto	u6271
	goto	u6270
u6271:
	goto	l5620
u6270:
	
l5618:; BSR set to: 0

	movf	((c:nd_text_height@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u6281
	goto	u6280

u6281:
	goto	l5624
u6280:
	
l5620:; BSR set to: 0

	movlw	high(0)
	movwf	((c:?_nd_text_height+1))^00h,c
	movlw	low(0)
	movwf	((c:?_nd_text_height))^00h,c
	goto	l887
	line	51
	
l5624:; BSR set to: 0

	movf	((c:nd_text_height@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_nd_text_height+0+0)^00h,c
	movf	((c:nd_text_height@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	postinc2,??_nd_text_height+1+0
	movff	postdec2,??_nd_text_height+1+0+1
	movlw	04h
	addwf	(??_nd_text_height+1+0)^00h,c
	movlw	0
	addwfc	(??_nd_text_height+1+1)^00h,c
	movff	??_nd_text_height+1+0,tblptrl
	movff	??_nd_text_height+1+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w

	mulwf	((??_nd_text_height+0+0))^00h,c
	movff	prodl,(c:?_nd_text_height)
	movff	prodh,(c:?_nd_text_height+1)
	line	52
	
l887:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_text_height
	__end_of_nd_text_height:
	signat	_nd_text_height,4218
	global	_glyph_of

;; *************** function _glyph_of *****************
;; Defined at:
;;		line 63 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  f               2    0[COMRAM] PTR const struct .
;;		 -> nd_font5x7(11), 
;;  ch              1    2[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  2    0[COMRAM] PTR const struct .
;; Registers used:
;;		wreg, status,2, status,0, tblptrl, tblptrh, tblptru, prodl, prodh
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 3F/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:         12       0       0       0       0       0       0
;;      Totals:        15       0       0       0       0       0       0
;;Total ram usage:       15 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_text_char
;; This function uses a non-reentrant model
;;
psect	text8,class=CODE,space=0,reloc=2,group=0
	line	63
global __ptext8
__ptext8:
psect	text8
	file	"../../src/core/nd_text.c"
	line	63
	
_glyph_of:; BSR set to: 0

;incstack = 0
	callstack 27
	line	65
	
l5628:; BSR set to: 0

	movf	((c:glyph_of@f))^00h,c,w
iorwf	((c:glyph_of@f+1))^00h,c,w
	btfsc	status,2
	goto	u6291
	goto	u6290

u6291:
	goto	l5634
u6290:
	
l5630:; BSR set to: 0

	movlw	01h
	addwf	((c:glyph_of@f))^00h,c,w
	movwf	(??_glyph_of+0+0)^00h,c
	movlw	0
	addwfc	((c:glyph_of@f+1))^00h,c,w
	movwf	(??_glyph_of+0+0+1)^00h,c
	movff	??_glyph_of+0+0,tblptrl
	movff	??_glyph_of+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
		tblrd	*+
	movf	tablat,w
	subwf	((c:glyph_of@ch))^00h,c,w
	btfss	status,0
	goto	u6301
	goto	u6300

u6301:
	goto	l5634
u6300:
	
l5632:; BSR set to: 0

	movlw	02h
	addwf	((c:glyph_of@f))^00h,c,w
	movwf	(??_glyph_of+0+0)^00h,c
	movlw	0
	addwfc	((c:glyph_of@f+1))^00h,c,w
	movwf	(??_glyph_of+0+0+1)^00h,c
	movff	??_glyph_of+0+0,tblptrl
	movff	??_glyph_of+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
		movf	((c:glyph_of@ch))^00h,c,w
	tblrd	*+
	subwf	tablat,w
	btfsc	status,0
	goto	u6311
	goto	u6310

u6311:
	goto	l5638
u6310:
	
l5634:; BSR set to: 0

		movlw	low(0)
	movwf	((c:?_glyph_of))^00h,c
	movlw	high(0)
	movwf	((c:?_glyph_of+1))^00h,c

	goto	l893
	line	66
	
l5638:; BSR set to: 0

	movff	(c:glyph_of@f),tblptrl
	movff	(c:glyph_of@f+1),tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w
	decf	wreg
	btfsc	status,2
	goto	u6321
	goto	u6320
u6321:
	goto	l5644
u6320:
	goto	l5634
	line	67
	
l5644:; BSR set to: 0

	movlw	01h
	addwf	((c:glyph_of@f))^00h,c,w
	movwf	(??_glyph_of+0+0)^00h,c
	movlw	0
	addwfc	((c:glyph_of@f+1))^00h,c,w
	movwf	(??_glyph_of+0+0+1)^00h,c
	movff	??_glyph_of+0+0,tblptrl
	movff	??_glyph_of+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movf	tablat,w
	movwf	(??_glyph_of+2+0)^00h,c
	clrf	(??_glyph_of+2+0+1)^00h,c

	movlw	low(-7)
	mulwf	(??_glyph_of+2+0)^00h,c
	movff	prodl,??_glyph_of+4+0
	movff	prodh,??_glyph_of+4+0+1
	mulwf	(??_glyph_of+2+1)^00h,c
	movf	(prodl),c,w
	addwf	(??_glyph_of+4+0+1)^00h,c,f
	movlw	high(-7)
	mulwf	(??_glyph_of+2+0)^00h,c
	movf	(prodl),c,w
	addwf	(??_glyph_of+4+0+1)^00h,c,f
	movf	((c:glyph_of@ch))^00h,c,w
	mullw	07h
	movff	prodl,??_glyph_of+6+0
	movff	prodh,??_glyph_of+6+0+1
	movlw	09h
	addwf	((c:glyph_of@f))^00h,c,w
	movwf	(??_glyph_of+8+0)^00h,c
	movlw	0
	addwfc	((c:glyph_of@f+1))^00h,c,w
	movwf	(??_glyph_of+8+0+1)^00h,c
	movff	??_glyph_of+8+0,tblptrl
	movff	??_glyph_of+8+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	movf	(??_glyph_of+6+0)^00h,c,w
	tblrd	*+
	addwf	tablat,w
	movwf	(??_glyph_of+10+0)^00h,c
	movf	(??_glyph_of+6+1)^00h,c,w
	tblrd	*+
	addwfc	tablat,w
	movwf	1+(??_glyph_of+10+0)^00h,c
	movf	(??_glyph_of+4+0)^00h,c,w
	addwf	(??_glyph_of+10+0)^00h,c,w
	movwf	((c:?_glyph_of))^00h,c
	movf	(??_glyph_of+4+1)^00h,c,w
	addwfc	(??_glyph_of+10+1)^00h,c,w
	movwf	1+((c:?_glyph_of))^00h,c
	line	68
	
l893:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_glyph_of
	__end_of_glyph_of:
	signat	_glyph_of,8314
	global	_draw_scaled

;; *************** function _draw_scaled *****************
;; Defined at:
;;		line 74 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  g               2   14[BANK0 ] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  t               1   16[BANK0 ] PTR struct .
;;		 -> txt(18), 
;;  bits            2   17[BANK0 ] PTR const unsigned char 
;;		 -> FONT5X7_BITS(665), 
;;  x0              2   19[BANK0 ] short 
;;  y0              2   21[BANK0 ] short 
;;  w               1   23[BANK0 ] unsigned char 
;;  h               1   24[BANK0 ] unsigned char 
;; Auto vars:     Size  Location     Type
;;  py              2   34[BANK0 ] short 
;;  px              2   32[BANK0 ] short 
;;  idx             2   27[BANK0 ] unsigned short 
;;  on              1   30[BANK0 ] unsigned char 
;;  octet           1   29[BANK0 ] unsigned char 
;;  row_octets      2   25[BANK0 ] unsigned short 
;;  col             1   36[BANK0 ] unsigned char 
;;  row             1   31[BANK0 ] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         0      11       0       0       0       0       0
;;      Locals:         0      12       0       0       0       0       0
;;      Temps:          3       0       0       0       0       0       0
;;      Totals:         3      23       0       0       0       0       0
;;Total ram usage:       26 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 7
;; This function calls:
;;		___awdiv
;;		_nd_gfx_fill_rect
;;		_nd_gfx_pixel
;; This function is called by:
;;		_nd_text_char
;; This function uses a non-reentrant model
;;
psect	text9,class=CODE,space=0,reloc=2,group=0
	line	74
global __ptext9
__ptext9:
psect	text9
	file	"../../src/core/nd_text.c"
	line	74
	
_draw_scaled:; BSR set to: 0

;incstack = 0
	callstack 20
	line	79
	
l5648:; BSR set to: 0

	movlw	low(07h)
	addwf	((draw_scaled@w))&0ffh,w
	movwf	((c:___awdiv@dividend))^00h,c
	clrf	1+((c:___awdiv@dividend))^00h,c
	movlw	high(07h)
	addwfc	1+((c:___awdiv@dividend))^00h,c
	movlw	high(08h)
	movwf	((c:___awdiv@divisor+1))^00h,c
	movlw	low(08h)
	movwf	((c:___awdiv@divisor))^00h,c
	call	___awdiv	;wreg free
	movff	0+?___awdiv,(draw_scaled@row_octets)
	movff	1+?___awdiv,(draw_scaled@row_octets+1)
	line	81
	
l5650:; BSR set to: 0

	clrf	((draw_scaled@row))&0ffh
	goto	l5688
	
l898:; BSR set to: 0

	line	82
	clrf	((draw_scaled@col))&0ffh
	goto	l5684
	line	83
	
l5652:; BSR set to: 0

	movff	(draw_scaled@col),??_draw_scaled+0+0
	bcf	status,0
	rrcf	(??_draw_scaled+0+0)^00h,c
	bcf	status,0
	rrcf	(??_draw_scaled+0+0)^00h,c
	bcf	status,0
	rrcf	(??_draw_scaled+0+0)^00h,c

	movf	((draw_scaled@row))&0ffh,w
	mulwf	((draw_scaled@row_octets))&0ffh
	movff	prodl,??_draw_scaled+1+0
	movff	prodh,??_draw_scaled+1+0+1
	mulwf	((draw_scaled@row_octets+1))&0ffh
	movf	(prodl),c,w
	addwf	(??_draw_scaled+1+0+1)^00h,c,f
	movf	(??_draw_scaled+0+0)^00h,c,w
	addwf	(??_draw_scaled+1+0)^00h,c,w
	movwf	((draw_scaled@idx))&0ffh
	movlw	0
	addwfc	(??_draw_scaled+1+1)^00h,c,w
	movwf	1+((draw_scaled@idx))&0ffh
	line	84
	
l5654:; BSR set to: 0

	movf	((draw_scaled@idx))&0ffh,w
	addwf	((draw_scaled@bits))&0ffh,w
	movwf	(??_draw_scaled+0+0)^00h,c
	movf	((draw_scaled@idx+1))&0ffh,w
	addwfc	((draw_scaled@bits+1))&0ffh,w
	movwf	(??_draw_scaled+0+0+1)^00h,c
	movff	??_draw_scaled+0+0,tblptrl
	movff	??_draw_scaled+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(draw_scaled@octet)
	line	85
	
l5656:; BSR set to: 0

	movff	(draw_scaled@col),??_draw_scaled+0+0
	movlw	07h
	andwf	(??_draw_scaled+0+0)^00h,c
	movf	(??_draw_scaled+0+0)^00h,c,w
	sublw	low(07h)
	movwf	(??_draw_scaled+1+0)^00h,c
	movff	(draw_scaled@octet),??_draw_scaled+2+0
	incf	((??_draw_scaled+1+0))^00h,c
	goto	u6334
u6335:
	bcf	status,0
	rrcf	(??_draw_scaled+2+0)^00h,c
u6334:
	decfsz	((??_draw_scaled+1+0))^00h,c
	goto	u6335
	movf	(??_draw_scaled+2+0)^00h,c,w
	andlw	low(01h)
	movlb	0	; () banked
	movwf	((draw_scaled@on))&0ffh
	line	86
	
l5658:; BSR set to: 0

	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_draw_scaled+0+0)^00h,c
	movf	((draw_scaled@col))&0ffh,w
	mulwf	((??_draw_scaled+0+0))^00h,c
	movff	prodl,??_draw_scaled+1+0
	movff	prodh,??_draw_scaled+1+0+1
	movf	((draw_scaled@x0))&0ffh,w
	addwf	(??_draw_scaled+1+0)^00h,c,w
	movwf	((draw_scaled@px))&0ffh
	movf	((draw_scaled@x0+1))&0ffh,w
	addwfc	(??_draw_scaled+1+1)^00h,c,w
	movwf	1+((draw_scaled@px))&0ffh
	line	87
	
l5660:; BSR set to: 0

	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_draw_scaled+0+0)^00h,c
	movf	((draw_scaled@row))&0ffh,w
	mulwf	((??_draw_scaled+0+0))^00h,c
	movff	prodl,??_draw_scaled+1+0
	movff	prodh,??_draw_scaled+1+0+1
	movf	((draw_scaled@y0))&0ffh,w
	addwf	(??_draw_scaled+1+0)^00h,c,w
	movwf	((draw_scaled@py))&0ffh
	movf	((draw_scaled@y0+1))&0ffh,w
	addwfc	(??_draw_scaled+1+1)^00h,c,w
	movwf	1+((draw_scaled@py))&0ffh
	line	89
	
l5662:; BSR set to: 0

	movf	((draw_scaled@on))&0ffh,w
	btfsc	status,2
	goto	u6341
	goto	u6340
u6341:
	goto	l5672
u6340:
	line	90
	
l5664:; BSR set to: 0

	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	decf	postinc2,w
	btfss	status,2
	goto	u6351
	goto	u6350

u6351:
	goto	l5670
u6350:
	
l5666:; BSR set to: 0

	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	decf	postinc2,w
	btfss	status,2
	goto	u6361
	goto	u6360

u6361:
	goto	l5670
u6360:
	line	91
	
l5668:; BSR set to: 0

		movff	(draw_scaled@g),(c:nd_gfx_pixel@g)
	movff	(draw_scaled@g+1),(c:nd_gfx_pixel@g+1)

	movff	(draw_scaled@px),(c:nd_gfx_pixel@x)
	movff	(draw_scaled@px+1),(c:nd_gfx_pixel@x+1)
	movff	(draw_scaled@py),(c:nd_gfx_pixel@y)
	movff	(draw_scaled@py+1),(c:nd_gfx_pixel@y+1)
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(06h)
	addwf	fsr2l

	movff	postinc2,(c:nd_gfx_pixel@c)
	movff	postinc2,(c:nd_gfx_pixel@c+1)
	movff	postinc2,(c:nd_gfx_pixel@c+2)
	movff	postinc2,(c:nd_gfx_pixel@c+3)
	call	_nd_gfx_pixel	;wreg free
	goto	l5682
	line	93
	
l5670:; BSR set to: 0

		movff	(draw_scaled@g),(c:nd_gfx_fill_rect@g)
	movff	(draw_scaled@g+1),(c:nd_gfx_fill_rect@g+1)

	movff	(draw_scaled@px),(c:nd_gfx_fill_rect@x)
	movff	(draw_scaled@px+1),(c:nd_gfx_fill_rect@x+1)
	movff	(draw_scaled@py),(c:nd_gfx_fill_rect@y)
	movff	(draw_scaled@py+1),(c:nd_gfx_fill_rect@y+1)
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_draw_scaled+0+0)^00h,c
	movf	((??_draw_scaled+0+0))^00h,c,w
	movwf	((c:nd_gfx_fill_rect@w))^00h,c
	clrf	((c:nd_gfx_fill_rect@w+1))^00h,c
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_draw_scaled+1+0)^00h,c
	movf	((??_draw_scaled+1+0))^00h,c,w
	movwf	((c:nd_gfx_fill_rect@h))^00h,c
	clrf	((c:nd_gfx_fill_rect@h+1))^00h,c
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(06h)
	addwf	fsr2l

	movff	postinc2,(c:nd_gfx_fill_rect@c)
	movff	postinc2,(c:nd_gfx_fill_rect@c+1)
	movff	postinc2,(c:nd_gfx_fill_rect@c+2)
	movff	postinc2,(c:nd_gfx_fill_rect@c+3)
	call	_nd_gfx_fill_rect	;wreg free
	goto	l5682
	line	94
	
l5672:; BSR set to: 0

	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Eh)
	addwf	fsr2l

	movf	indf2,w
	btfsc	status,2
	goto	u6371
	goto	u6370
u6371:
	goto	l5682
u6370:
	line	95
	
l5674:; BSR set to: 0

	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	decf	postinc2,w
	btfss	status,2
	goto	u6381
	goto	u6380

u6381:
	goto	l5680
u6380:
	
l5676:; BSR set to: 0

	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	decf	postinc2,w
	btfss	status,2
	goto	u6391
	goto	u6390

u6391:
	goto	l5680
u6390:
	line	96
	
l5678:; BSR set to: 0

		movff	(draw_scaled@g),(c:nd_gfx_pixel@g)
	movff	(draw_scaled@g+1),(c:nd_gfx_pixel@g+1)

	movff	(draw_scaled@px),(c:nd_gfx_pixel@x)
	movff	(draw_scaled@px+1),(c:nd_gfx_pixel@x+1)
	movff	(draw_scaled@py),(c:nd_gfx_pixel@y)
	movff	(draw_scaled@py+1),(c:nd_gfx_pixel@y+1)
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Ah)
	addwf	fsr2l

	movff	postinc2,(c:nd_gfx_pixel@c)
	movff	postinc2,(c:nd_gfx_pixel@c+1)
	movff	postinc2,(c:nd_gfx_pixel@c+2)
	movff	postinc2,(c:nd_gfx_pixel@c+3)
	call	_nd_gfx_pixel	;wreg free
	goto	l5682
	line	98
	
l5680:; BSR set to: 0

		movff	(draw_scaled@g),(c:nd_gfx_fill_rect@g)
	movff	(draw_scaled@g+1),(c:nd_gfx_fill_rect@g+1)

	movff	(draw_scaled@px),(c:nd_gfx_fill_rect@x)
	movff	(draw_scaled@px+1),(c:nd_gfx_fill_rect@x+1)
	movff	(draw_scaled@py),(c:nd_gfx_fill_rect@y)
	movff	(draw_scaled@py+1),(c:nd_gfx_fill_rect@y+1)
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_draw_scaled+0+0)^00h,c
	movf	((??_draw_scaled+0+0))^00h,c,w
	movwf	((c:nd_gfx_fill_rect@w))^00h,c
	clrf	((c:nd_gfx_fill_rect@w+1))^00h,c
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	movf	indf2,w
	movwf	(??_draw_scaled+1+0)^00h,c
	movf	((??_draw_scaled+1+0))^00h,c,w
	movwf	((c:nd_gfx_fill_rect@h))^00h,c
	clrf	((c:nd_gfx_fill_rect@h+1))^00h,c
	movf	((draw_scaled@t))&0ffh,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Ah)
	addwf	fsr2l

	movff	postinc2,(c:nd_gfx_fill_rect@c)
	movff	postinc2,(c:nd_gfx_fill_rect@c+1)
	movff	postinc2,(c:nd_gfx_fill_rect@c+2)
	movff	postinc2,(c:nd_gfx_fill_rect@c+3)
	call	_nd_gfx_fill_rect	;wreg free
	line	100
	
l5682:
	movlb	0	; () banked
	incf	((draw_scaled@col))&0ffh
	
l5684:; BSR set to: 0

		movf	((draw_scaled@w))&0ffh,w
	subwf	((draw_scaled@col))&0ffh,w
	btfss	status,0
	goto	u6401
	goto	u6400

u6401:
	goto	l5652
u6400:
	line	101
	
l5686:; BSR set to: 0

	incf	((draw_scaled@row))&0ffh
	
l5688:; BSR set to: 0

		movf	((draw_scaled@h))&0ffh,w
	subwf	((draw_scaled@row))&0ffh,w
	btfss	status,0
	goto	u6411
	goto	u6410

u6411:
	goto	l898
u6410:
	line	102
	
l910:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_draw_scaled
	__end_of_draw_scaled:
	signat	_draw_scaled,28793
	global	_nd_gfx_pixel

;; *************** function _nd_gfx_pixel *****************
;; Defined at:
;;		line 160 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2   98[COMRAM] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  x               2  100[COMRAM] short 
;;  y               2  102[COMRAM] short 
;;  c               4  104[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  p               2  115[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        10       0       0       0       0       0       0
;;      Locals:         2       0       0       0       0       0       0
;;      Temps:          7       0       0       0       0       0       0
;;      Totals:        19       0       0       0       0       0       0
;;Total ram usage:       19 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 6
;; This function calls:
;;		_buf_pixel
;;		_clipped
;;		_mark_dirty
;;		_st77_fill_pixels
;;		_st77_set_window
;; This function is called by:
;;		_draw_scaled
;; This function uses a non-reentrant model
;;
psect	text10,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_gfx.c"
	line	160
global __ptext10
__ptext10:
psect	text10
	file	"../../src/core/nd_gfx.c"
	line	160
	
_nd_gfx_pixel:; BSR set to: 0

;incstack = 0
	callstack 20
	line	162
	
l5478:; BSR set to: 0

	movf	((c:nd_gfx_pixel@g))^00h,c,w
iorwf	((c:nd_gfx_pixel@g+1))^00h,c,w
	btfss	status,2
	goto	u6051
	goto	u6050

u6051:
	goto	l5482
u6050:
	goto	l594
	line	163
	
l5482:; BSR set to: 0

		movff	(c:nd_gfx_pixel@g),(c:clipped@g)
	movff	(c:nd_gfx_pixel@g+1),(c:clipped@g+1)

	movff	(c:nd_gfx_pixel@x),(c:clipped@x)
	movff	(c:nd_gfx_pixel@x+1),(c:clipped@x+1)
	movff	(c:nd_gfx_pixel@y),(c:clipped@y)
	movff	(c:nd_gfx_pixel@y+1),(c:clipped@y+1)
	call	_clipped	;wreg free
	iorlw	0
	btfsc	status,2
	goto	u6061
	goto	u6060
u6061:
	goto	l5486
u6060:
	goto	l594
	line	165
	
l5486:; BSR set to: 0

	lfsr	2,02h
	movf	((c:nd_gfx_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	decf	postinc2,w
	btfss	status,2
	goto	u6071
	goto	u6070

u6071:
	goto	l5492
u6070:
	line	168
	
l5488:; BSR set to: 0

	lfsr	2,0Eh
	movf	((c:nd_gfx_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_pixel@g+1))^00h,c,w
	addwfc	fsr2h
		movf	postinc2,w
	subwf	((c:nd_gfx_pixel@y))^00h,c,w
	movf	((c:nd_gfx_pixel@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_pixel+2+0)^00h,c
	movf	postinc2,w
	xorlw	80h
	subwfb	(??_nd_gfx_pixel+2+0)^00h,c,w
	btfss	status,0
	goto	u6081
	goto	u6080

u6081:
	goto	l594
u6080:
	
l5490:; BSR set to: 0

	lfsr	2,010h
	movf	((c:nd_gfx_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_pixel+0+0
	movff	postdec2,??_nd_gfx_pixel+0+0+1
	lfsr	2,0Eh
	movf	((c:nd_gfx_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_pixel+2+0
	movff	postdec2,??_nd_gfx_pixel+2+0+1
	movf	(??_nd_gfx_pixel+0+0)^00h,c,w
	addwf	(??_nd_gfx_pixel+2+0)^00h,c,w
	movwf	(??_nd_gfx_pixel+4+0)^00h,c
	movf	(??_nd_gfx_pixel+0+1)^00h,c,w
	addwfc	(??_nd_gfx_pixel+2+1)^00h,c,w
	movwf	1+(??_nd_gfx_pixel+4+0)^00h,c
		movf	(??_nd_gfx_pixel+4+0)^00h,c,w
	subwf	((c:nd_gfx_pixel@y))^00h,c,w
	movf	((c:nd_gfx_pixel@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_pixel+6+0)^00h,c
	movf	(??_nd_gfx_pixel+4+1)^00h,c,w
	xorlw	80h
	subwfb	(??_nd_gfx_pixel+6+0)^00h,c,w
	btfss	status,0
	goto	u6091
	goto	u6090

u6091:
	goto	l5492
u6090:
	goto	l594
	line	171
	
l5492:; BSR set to: 0

	lfsr	2,02h
	movf	((c:nd_gfx_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	btfss	status,2
	goto	u6101
	goto	u6100
u6101:
	goto	l5506
u6100:
	line	172
	
l5494:; BSR set to: 0

	movff	(c:nd_gfx_pixel@g),fsr2l
	movff	(c:nd_gfx_pixel@g+1),fsr2h
	movff	postinc2,(c:nd_gfx_pixel@p)
	movff	postdec2,(c:nd_gfx_pixel@p+1)
	line	173
	
l5496:; BSR set to: 0

	movff	(c:nd_gfx_pixel@p),fsr2l
	movff	(c:nd_gfx_pixel@p+1),fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u6111
	goto	u6110

u6111:
	goto	l5500
u6110:
	goto	l594
	line	174
	
l5500:; BSR set to: 0

		movff	(c:nd_gfx_pixel@p),(c:st77_set_window@p)
	movff	(c:nd_gfx_pixel@p+1),(c:st77_set_window@p+1)

	movff	(c:nd_gfx_pixel@x),(c:st77_set_window@x)
	movff	(c:nd_gfx_pixel@x+1),(c:st77_set_window@x+1)
	movff	(c:nd_gfx_pixel@y),(c:st77_set_window@y)
	movff	(c:nd_gfx_pixel@y+1),(c:st77_set_window@y+1)
	movlw	high(01h)
	movwf	((c:st77_set_window@w+1))^00h,c
	movlw	low(01h)
	movwf	((c:st77_set_window@w))^00h,c
	movlw	high(01h)
	movwf	((c:st77_set_window@h+1))^00h,c
	movlw	low(01h)
	movwf	((c:st77_set_window@h))^00h,c
	movff	(c:nd_gfx_pixel@p),fsr2l
	movff	(c:nd_gfx_pixel@p+1),fsr2h
	movff	postinc2,??_nd_gfx_pixel+0+0
	movff	postdec2,??_nd_gfx_pixel+0+0+1
	movlw	02h
	addwf	(??_nd_gfx_pixel+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_gfx_pixel+0+1)^00h,c
	movff	??_nd_gfx_pixel+0+0,tblptrl
	movff	??_nd_gfx_pixel+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u6128
	goto	u6129
u6128:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u6129:
	line	175
	
l5502:
		movff	(c:nd_gfx_pixel@p),(c:st77_fill_pixels@p)
	movff	(c:nd_gfx_pixel@p+1),(c:st77_fill_pixels@p+1)

	movff	(c:nd_gfx_pixel@c),(c:st77_fill_pixels@c)
	movff	(c:nd_gfx_pixel@c+1),(c:st77_fill_pixels@c+1)
	movff	(c:nd_gfx_pixel@c+2),(c:st77_fill_pixels@c+2)
	movff	(c:nd_gfx_pixel@c+3),(c:st77_fill_pixels@c+3)
	movlw	low(01h)
	movwf	((c:st77_fill_pixels@count))^00h,c
	movlw	high(01h)
	movwf	((c:st77_fill_pixels@count+1))^00h,c
	movlw	low highword(01h)
	movwf	((c:st77_fill_pixels@count+2))^00h,c
	movlw	high highword(01h)
	movwf	((c:st77_fill_pixels@count+3))^00h,c
	movff	(c:nd_gfx_pixel@p),fsr2l
	movff	(c:nd_gfx_pixel@p+1),fsr2h
	movff	postinc2,??_nd_gfx_pixel+0+0
	movff	postdec2,??_nd_gfx_pixel+0+0+1
	movlw	06h
	addwf	(??_nd_gfx_pixel+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_gfx_pixel+0+1)^00h,c
	movff	??_nd_gfx_pixel+0+0,tblptrl
	movff	??_nd_gfx_pixel+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u6138
	goto	u6139
u6138:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u6139:
	goto	l594
	line	179
	
l5506:; BSR set to: 0

		movff	(c:nd_gfx_pixel@g),(c:buf_pixel@g)
	movff	(c:nd_gfx_pixel@g+1),(c:buf_pixel@g+1)

	movff	(c:nd_gfx_pixel@x),(c:buf_pixel@x)
	movff	(c:nd_gfx_pixel@x+1),(c:buf_pixel@x+1)
	movff	(c:nd_gfx_pixel@y),(c:buf_pixel@y)
	movff	(c:nd_gfx_pixel@y+1),(c:buf_pixel@y+1)
	movff	(c:nd_gfx_pixel@c),(c:buf_pixel@c)
	movff	(c:nd_gfx_pixel@c+1),(c:buf_pixel@c+1)
	movff	(c:nd_gfx_pixel@c+2),(c:buf_pixel@c+2)
	movff	(c:nd_gfx_pixel@c+3),(c:buf_pixel@c+3)
	call	_buf_pixel	;wreg free
	line	180
	
l5508:
		movff	(c:nd_gfx_pixel@g),(c:mark_dirty@g)
	movff	(c:nd_gfx_pixel@g+1),(c:mark_dirty@g+1)

	movff	(c:nd_gfx_pixel@x),(c:mark_dirty@x)
	movff	(c:nd_gfx_pixel@x+1),(c:mark_dirty@x+1)
	movff	(c:nd_gfx_pixel@y),(c:mark_dirty@y)
	movff	(c:nd_gfx_pixel@y+1),(c:mark_dirty@y+1)
	movlw	high(01h)
	movwf	((c:mark_dirty@w+1))^00h,c
	movlw	low(01h)
	movwf	((c:mark_dirty@w))^00h,c
	movlw	high(01h)
	movwf	((c:mark_dirty@h+1))^00h,c
	movlw	low(01h)
	movwf	((c:mark_dirty@h))^00h,c
	call	_mark_dirty	;wreg free
	line	181
	
l594:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_gfx_pixel
	__end_of_nd_gfx_pixel:
	signat	_nd_gfx_pixel,16505
	global	_clipped

;; *************** function _clipped *****************
;; Defined at:
;;		line 137 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2    0[COMRAM] PTR const struct nd_gfx
;;		 -> gfx(35), 
;;  x               2    2[COMRAM] short 
;;  y               2    4[COMRAM] short 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 3F/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         6       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          7       0       0       0       0       0       0
;;      Totals:        14       0       0       0       0       0       0
;;Total ram usage:       14 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_gfx_pixel
;; This function uses a non-reentrant model
;;
psect	text11,class=CODE,space=0,reloc=2,group=0
	line	137
global __ptext11
__ptext11:
psect	text11
	file	"../../src/core/nd_gfx.c"
	line	137
	
_clipped:
;incstack = 0
	callstack 25
	line	139
	
l5212:; BSR set to: 0

	movlw	low(01h)
	movwf	((c:_clipped$2616))^00h,c
	
l5214:; BSR set to: 0

	lfsr	2,012h
	movf	((c:clipped@g))^00h,c,w
	addwf	fsr2l
	movf	((c:clipped@g+1))^00h,c,w
	addwfc	fsr2h
		movf	postinc2,w
	subwf	((c:clipped@x))^00h,c,w
	movf	((c:clipped@x+1))^00h,c,w
	xorlw	80h
	movwf	(??_clipped+2+0)^00h,c
	movf	postinc2,w
	xorlw	80h
	subwfb	(??_clipped+2+0)^00h,c,w
	btfss	status,0
	goto	u5571
	goto	u5570

u5571:
	goto	l5224
u5570:
	
l5216:; BSR set to: 0

	lfsr	2,014h
	movf	((c:clipped@g))^00h,c,w
	addwf	fsr2l
	movf	((c:clipped@g+1))^00h,c,w
	addwfc	fsr2h
		movf	postinc2,w
	subwf	((c:clipped@y))^00h,c,w
	movf	((c:clipped@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_clipped+2+0)^00h,c
	movf	postinc2,w
	xorlw	80h
	subwfb	(??_clipped+2+0)^00h,c,w
	btfss	status,0
	goto	u5581
	goto	u5580

u5581:
	goto	l5224
u5580:
	
l5218:; BSR set to: 0

	lfsr	2,016h
	movf	((c:clipped@g))^00h,c,w
	addwf	fsr2l
	movf	((c:clipped@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_clipped+0+0
	movff	postdec2,??_clipped+0+0+1
	lfsr	2,012h
	movf	((c:clipped@g))^00h,c,w
	addwf	fsr2l
	movf	((c:clipped@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_clipped+2+0
	movff	postdec2,??_clipped+2+0+1
	movf	(??_clipped+0+0)^00h,c,w
	addwf	(??_clipped+2+0)^00h,c,w
	movwf	(??_clipped+4+0)^00h,c
	movf	(??_clipped+0+1)^00h,c,w
	addwfc	(??_clipped+2+1)^00h,c,w
	movwf	1+(??_clipped+4+0)^00h,c
		movf	(??_clipped+4+0)^00h,c,w
	subwf	((c:clipped@x))^00h,c,w
	movf	((c:clipped@x+1))^00h,c,w
	xorlw	80h
	movwf	(??_clipped+6+0)^00h,c
	movf	(??_clipped+4+1)^00h,c,w
	xorlw	80h
	subwfb	(??_clipped+6+0)^00h,c,w
	btfsc	status,0
	goto	u5591
	goto	u5590

u5591:
	goto	l5224
u5590:
	
l5220:; BSR set to: 0

	lfsr	2,018h
	movf	((c:clipped@g))^00h,c,w
	addwf	fsr2l
	movf	((c:clipped@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_clipped+0+0
	movff	postdec2,??_clipped+0+0+1
	lfsr	2,014h
	movf	((c:clipped@g))^00h,c,w
	addwf	fsr2l
	movf	((c:clipped@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_clipped+2+0
	movff	postdec2,??_clipped+2+0+1
	movf	(??_clipped+0+0)^00h,c,w
	addwf	(??_clipped+2+0)^00h,c,w
	movwf	(??_clipped+4+0)^00h,c
	movf	(??_clipped+0+1)^00h,c,w
	addwfc	(??_clipped+2+1)^00h,c,w
	movwf	1+(??_clipped+4+0)^00h,c
		movf	(??_clipped+4+0)^00h,c,w
	subwf	((c:clipped@y))^00h,c,w
	movf	((c:clipped@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_clipped+6+0)^00h,c
	movf	(??_clipped+4+1)^00h,c,w
	xorlw	80h
	subwfb	(??_clipped+6+0)^00h,c,w
	btfsc	status,0
	goto	u5601
	goto	u5600

u5601:
	goto	l5224
u5600:
	
l5222:; BSR set to: 0

	clrf	((c:_clipped$2616))^00h,c
	
l5224:; BSR set to: 0

	movf	((c:_clipped$2616))^00h,c,w
	line	142
	
l581:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_clipped
	__end_of_clipped:
	signat	_clipped,12409
	global	___awdiv

;; *************** function ___awdiv *****************
;; Defined at:
;;		line 7 in file "C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\awdiv.c"
;; Parameters:    Size  Location     Type
;;  dividend        2    0[COMRAM] int 
;;  divisor         2    2[COMRAM] int 
;; Auto vars:     Size  Location     Type
;;  quotient        2    6[COMRAM] int 
;;  sign            1    5[COMRAM] unsigned char 
;;  counter         1    4[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  2    0[COMRAM] int 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 3F/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         4       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         8       0       0       0       0       0       0
;;Total ram usage:        8 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_draw_scaled
;;		_nd_text_char
;; This function uses a non-reentrant model
;;
psect	text12,class=CODE,space=0,reloc=2,group=1
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\awdiv.c"
	line	7
global __ptext12
__ptext12:
psect	text12
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\awdiv.c"
	line	7
	
___awdiv:; BSR set to: 0

;incstack = 0
	callstack 26
	line	13
	
l5540:; BSR set to: 0

	clrf	((c:___awdiv@sign))^00h,c
	line	14
	
l5542:; BSR set to: 0

	btfsc	((c:___awdiv@divisor+1))^00h,c,7
	goto	u6180
	goto	u6181

u6181:
	goto	l5548
u6180:
	line	15
	
l5544:; BSR set to: 0

	negf	((c:___awdiv@divisor))^00h,c
	comf	((c:___awdiv@divisor+1))^00h,c
	btfsc	status,0
	incf	((c:___awdiv@divisor+1))^00h,c
	line	16
	
l5546:; BSR set to: 0

	movlw	low(01h)
	movwf	((c:___awdiv@sign))^00h,c
	line	18
	
l5548:; BSR set to: 0

	btfsc	((c:___awdiv@dividend+1))^00h,c,7
	goto	u6190
	goto	u6191

u6191:
	goto	l5554
u6190:
	line	19
	
l5550:; BSR set to: 0

	negf	((c:___awdiv@dividend))^00h,c
	comf	((c:___awdiv@dividend+1))^00h,c
	btfsc	status,0
	incf	((c:___awdiv@dividend+1))^00h,c
	line	20
	
l5552:; BSR set to: 0

	movlw	(01h)&0ffh
	xorwf	((c:___awdiv@sign))^00h,c
	line	22
	
l5554:; BSR set to: 0

	movlw	high(0)
	movwf	((c:___awdiv@quotient+1))^00h,c
	movlw	low(0)
	movwf	((c:___awdiv@quotient))^00h,c
	line	23
	
l5556:; BSR set to: 0

	movf	((c:___awdiv@divisor))^00h,c,w
iorwf	((c:___awdiv@divisor+1))^00h,c,w
	btfsc	status,2
	goto	u6201
	goto	u6200

u6201:
	goto	l5576
u6200:
	line	24
	
l5558:; BSR set to: 0

	movlw	low(01h)
	movwf	((c:___awdiv@counter))^00h,c
	line	25
	goto	l5562
	line	26
	
l5560:; BSR set to: 0

	bcf	status,0
	rlcf	((c:___awdiv@divisor))^00h,c
	rlcf	((c:___awdiv@divisor+1))^00h,c
	line	27
	incf	((c:___awdiv@counter))^00h,c
	line	25
	
l5562:; BSR set to: 0

	
	btfss	((c:___awdiv@divisor+1))^00h,c,(15)&7
	goto	u6211
	goto	u6210
u6211:
	goto	l5560
u6210:
	line	30
	
l5564:; BSR set to: 0

	bcf	status,0
	rlcf	((c:___awdiv@quotient))^00h,c
	rlcf	((c:___awdiv@quotient+1))^00h,c
	line	31
	
l5566:; BSR set to: 0

		movf	((c:___awdiv@divisor))^00h,c,w
	subwf	((c:___awdiv@dividend))^00h,c,w
	movf	((c:___awdiv@divisor+1))^00h,c,w
	subwfb	((c:___awdiv@dividend+1))^00h,c,w
	btfss	status,0
	goto	u6221
	goto	u6220

u6221:
	goto	l5572
u6220:
	line	32
	
l5568:; BSR set to: 0

	movf	((c:___awdiv@divisor))^00h,c,w
	subwf	((c:___awdiv@dividend))^00h,c
	movf	((c:___awdiv@divisor+1))^00h,c,w
	subwfb	((c:___awdiv@dividend+1))^00h,c

	line	33
	
l5570:; BSR set to: 0

	bsf	(0+(0/8)+(c:___awdiv@quotient))^00h,c,(0)&7
	line	35
	
l5572:; BSR set to: 0

	bcf	status,0
	rrcf	((c:___awdiv@divisor+1))^00h,c
	rrcf	((c:___awdiv@divisor))^00h,c
	line	36
	
l5574:; BSR set to: 0

	decfsz	((c:___awdiv@counter))^00h,c
	
	goto	l5564
	line	38
	
l5576:; BSR set to: 0

	movf	((c:___awdiv@sign))^00h,c,w
	btfsc	status,2
	goto	u6231
	goto	u6230
u6231:
	goto	l5580
u6230:
	line	39
	
l5578:; BSR set to: 0

	negf	((c:___awdiv@quotient))^00h,c
	comf	((c:___awdiv@quotient+1))^00h,c
	btfsc	status,0
	incf	((c:___awdiv@quotient+1))^00h,c
	line	40
	
l5580:; BSR set to: 0

	movff	(c:___awdiv@quotient),(c:?___awdiv)
	movff	(c:___awdiv@quotient+1),(c:?___awdiv+1)
	line	41
	
l1310:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of___awdiv
	__end_of___awdiv:
	signat	___awdiv,8314
	global	_nd_text_init

;; *************** function _nd_text_init *****************
;; Defined at:
;;		line 10 in file "../../src/core/nd_text.c"
;; Parameters:    Size  Location     Type
;;  t               1    0[COMRAM] PTR struct .
;;		 -> txt(18), 
;;  font            2    1[COMRAM] PTR const struct .
;;		 -> nd_font5x7(11), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         3       0       0       0       0       0       0
;;Total ram usage:        3 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text13,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_text.c"
	line	10
global __ptext13
__ptext13:
psect	text13
	file	"../../src/core/nd_text.c"
	line	10
	
_nd_text_init:; BSR set to: 0

;incstack = 0
	callstack 29
	line	12
	
l6026:
	movf	((c:nd_text_init@t))^00h,c,w
	btfss	status,2
	goto	u7051
	goto	u7050
u7051:
	goto	l6030
u7050:
	goto	l861
	line	13
	
l6030:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_text_init@font),postinc2
	movff	(c:nd_text_init@font+1),postdec2
	line	14
	
l6032:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	clrf	postinc2
	clrf	postdec2
	line	15
	
l6034:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(04h)
	addwf	fsr2l

	clrf	postinc2
	clrf	postdec2
	line	16
	
l6036:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(06h)
	addwf	fsr2l

	movlw	low(0FFFFFFh)
	movwf	postinc2,c
	movlw	high(0FFFFFFh)
	movwf	postinc2,c
	movlw	low highword(0FFFFFFh)
	movwf	postinc2,c
	movlw	high highword(0FFFFFFh)
	movwf	postdec2,c

	line	17
	
l6038:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Ah)
	addwf	fsr2l

	clrf	postinc2,c
	clrf	postinc2,c
	clrf	postinc2,c
	clrf	postdec2,c

	line	18
	
l6040:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Eh)
	addwf	fsr2l

	clrf	indf2
	line	19
	
l6042:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(0Fh)
	addwf	fsr2l

	movlw	low(01h)
	movwf	indf2
	line	20
	
l6044:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(010h)
	addwf	fsr2l

	movlw	low(01h)
	movwf	indf2
	line	21
	
l6046:
	movf	((c:nd_text_init@t))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(011h)
	addwf	fsr2l

	movlw	low(01h)
	movwf	indf2
	line	22
	
l861:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_text_init
	__end_of_nd_text_init:
	signat	_nd_text_init,8313
	global	_nd_st7789_init

;; *************** function _nd_st7789_init *****************
;; Defined at:
;;		line 69 in file "../../src/panels/color/nd_st7789.c"
;; Parameters:    Size  Location     Type
;;  panel           2   66[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  bus             2   68[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  cfg             2   70[COMRAM] PTR const struct .
;;		 -> setup@cfg(16), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         6       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         6       0       0       0       0       0       0
;;Total ram usage:        6 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 8
;; This function calls:
;;		_nd_st77xx_begin
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text14,class=CODE,space=0,reloc=2,group=0
	file	"../../src/panels/color/nd_st7789.c"
	line	69
global __ptext14
__ptext14:
psect	text14
	file	"../../src/panels/color/nd_st7789.c"
	line	69
	
_nd_st7789_init:
;incstack = 0
	callstack 21
	line	71
	
l5970:
		movff	(c:nd_st7789_init@panel),(c:nd_st77xx_begin@panel)
	movff	(c:nd_st7789_init@panel+1),(c:nd_st77xx_begin@panel+1)

		movff	(c:nd_st7789_init@bus),(c:nd_st77xx_begin@bus)
	movff	(c:nd_st7789_init@bus+1),(c:nd_st77xx_begin@bus+1)

		movff	(c:nd_st7789_init@cfg),(c:nd_st77xx_begin@cfg)
	movff	(c:nd_st7789_init@cfg+1),(c:nd_st77xx_begin@cfg+1)

		movlw	low(_ST7789_INIT)
	movwf	((c:nd_st77xx_begin@init_seq))^00h,c
	movlw	high(_ST7789_INIT)
	movwf	((c:nd_st77xx_begin@init_seq+1))^00h,c

	call	_nd_st77xx_begin	;wreg free
	line	72
	
l1053:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_st7789_init
	__end_of_nd_st7789_init:
	signat	_nd_st7789_init,12409
	global	_nd_st77xx_begin

;; *************** function _nd_st77xx_begin *****************
;; Defined at:
;;		line 139 in file "../../src/panels/color/nd_st77xx.c"
;; Parameters:    Size  Location     Type
;;  panel           2   58[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  bus             2   60[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  cfg             2   62[COMRAM] PTR const struct .
;;		 -> setup@cfg(16), 
;;  init_seq        2   64[COMRAM] PTR const unsigned char 
;;		 -> ST7789_INIT(81), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         8       0       0       0       0       0       0
;;Total ram usage:        8 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 7
;; This function calls:
;;		_nd_panel_apply_size
;;		_st77_init
;; This function is called by:
;;		_nd_st7789_init
;; This function uses a non-reentrant model
;;
psect	text15,class=CODE,space=0,reloc=2,group=0
	file	"../../src/panels/color/nd_st77xx.c"
	line	139
global __ptext15
__ptext15:
psect	text15
	file	"../../src/panels/color/nd_st77xx.c"
	line	139
	
_nd_st77xx_begin:
;incstack = 0
	callstack 21
	line	142
	
l5892:
	movf	((c:nd_st77xx_begin@panel))^00h,c,w
iorwf	((c:nd_st77xx_begin@panel+1))^00h,c,w
	btfsc	status,2
	goto	u6821
	goto	u6820

u6821:
	goto	l5900
u6820:
	
l5894:
	movf	((c:nd_st77xx_begin@bus))^00h,c,w
iorwf	((c:nd_st77xx_begin@bus+1))^00h,c,w
	btfsc	status,2
	goto	u6831
	goto	u6830

u6831:
	goto	l5900
u6830:
	
l5896:
	movf	((c:nd_st77xx_begin@cfg))^00h,c,w
iorwf	((c:nd_st77xx_begin@cfg+1))^00h,c,w
	btfsc	status,2
	goto	u6841
	goto	u6840

u6841:
	goto	l5900
u6840:
	
l5898:
	movf	((c:nd_st77xx_begin@init_seq))^00h,c,w
iorwf	((c:nd_st77xx_begin@init_seq+1))^00h,c,w
	btfss	status,2
	goto	u6851
	goto	u6850

u6851:
	goto	l5904
u6850:
	
l5900:
	movlw	(-1)&0ffh
	goto	l1046
	line	144
	
l5904:
	movff	(c:nd_st77xx_begin@panel),fsr2l
	movff	(c:nd_st77xx_begin@panel+1),fsr2h
	movlw	low(_nd_st77xx_vt)
	movwf	postinc2,c
	movlw	high(_nd_st77xx_vt)
	movwf	postdec2,c
	line	145
	
l5906:
	lfsr	2,02h
	movf	((c:nd_st77xx_begin@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_st77xx_begin@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_st77xx_begin@bus),postinc2
	movff	(c:nd_st77xx_begin@bus+1),postdec2
	line	146
	
l5908:
	movff	(c:nd_st77xx_begin@cfg),fsr2l
	movff	(c:nd_st77xx_begin@cfg+1),fsr2h
	lfsr	1,04h
	movf	((c:nd_st77xx_begin@panel))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_st77xx_begin@panel+1))^00h,c,w
	addwfc	fsr1h
	movlw	16-1
u6861:
	movff	plusw2,plusw1
	decf	wreg
	bc	u6861

	line	147
	
l5910:
	lfsr	2,014h
	movf	((c:nd_st77xx_begin@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_st77xx_begin@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_st77xx_begin@init_seq),postinc2
	movff	(c:nd_st77xx_begin@init_seq+1),postdec2
	line	148
	
l5912:
	lfsr	2,01Bh
	movf	((c:nd_st77xx_begin@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_st77xx_begin@panel+1))^00h,c,w
	addwfc	fsr2h
	clrf	postinc2
	clrf	postdec2
	line	149
	
l5914:
		movff	(c:nd_st77xx_begin@panel),(c:nd_panel_apply_size@panel)
	movff	(c:nd_st77xx_begin@panel+1),(c:nd_panel_apply_size@panel+1)

	call	_nd_panel_apply_size	;wreg free
	line	151
	
l5916:
		movff	(c:nd_st77xx_begin@panel),(c:st77_init@p)
	movff	(c:nd_st77xx_begin@panel+1),(c:st77_init@p+1)

	call	_st77_init	;wreg free
	line	152
	
l1046:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_st77xx_begin
	__end_of_nd_st77xx_begin:
	signat	_nd_st77xx_begin,16505
	global	_st77_init

;; *************** function _st77_init *****************
;; Defined at:
;;		line 111 in file "../../src/panels/color/nd_st77xx.c"
;; Parameters:    Size  Location     Type
;;  p               2   55[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;; Auto vars:     Size  Location     Type
;;  r               1   57[COMRAM] enum E50
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         3       0       0       0       0       0       0
;;Total ram usage:        3 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 6
;; This function calls:
;;		_nd_bus_reset_pulse
;;		_nd_panel_run_init
;;		_st77_set_invert
;;		_st77_set_rotation
;; This function is called by:
;;		_nd_st77xx_begin
;; This function uses a non-reentrant model
;;
psect	text16,class=CODE,space=0,reloc=2,group=0
	line	111
global __ptext16
__ptext16:
psect	text16
	file	"../../src/panels/color/nd_st77xx.c"
	line	111
	
_st77_init:
;incstack = 0
	callstack 21
	line	115
	
l5690:
	lfsr	2,02h
	movf	((c:st77_init@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_init@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_reset_pulse@bus)
	movff	postdec2,(c:nd_bus_reset_pulse@bus+1)
	call	_nd_bus_reset_pulse	;wreg free
	line	117
	
l5692:
		movff	(c:st77_init@p),(c:nd_panel_run_init@panel)
	movff	(c:st77_init@p+1),(c:nd_panel_run_init@panel+1)

	lfsr	2,014h
	movf	((c:st77_init@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_init@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_panel_run_init@seq)
	movff	postdec2,(c:nd_panel_run_init@seq+1)
	call	_nd_panel_run_init	;wreg free
	movwf	((c:st77_init@r))^00h,c
	line	118
	
l5694:
	movf	((c:st77_init@r))^00h,c,w
	btfsc	status,2
	goto	u6421
	goto	u6420
u6421:
	goto	l5700
u6420:
	
l5696:
	movf	((c:st77_init@r))^00h,c,w
	goto	l1037
	line	122
	
l5700:
		movff	(c:st77_init@p),(c:st77_set_invert@p)
	movff	(c:st77_init@p+1),(c:st77_set_invert@p+1)

	lfsr	2,010h
	movf	((c:st77_init@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_init@p+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((c:st77_set_invert@on))^00h,c
	call	_st77_set_invert	;wreg free
	movwf	((c:st77_init@r))^00h,c
	line	123
	
l5702:
	movf	((c:st77_init@r))^00h,c,w
	btfsc	status,2
	goto	u6431
	goto	u6430
u6431:
	goto	l5708
u6430:
	goto	l5696
	line	125
	
l5708:
		movff	(c:st77_init@p),(c:st77_set_rotation@p)
	movff	(c:st77_init@p+1),(c:st77_set_rotation@p+1)

	movlw	low(0)
	movwf	((c:st77_set_rotation@rotation))^00h,c
	call	_st77_set_rotation	;wreg free
	line	126
	
l1037:
	return	;funcret
	callstack 0
GLOBAL	__end_of_st77_init
	__end_of_st77_init:
	signat	_st77_init,4217
	global	_st77_set_rotation
	global	_st77_set_invert

;; *************** function _st77_set_invert *****************
;; Defined at:
;;		line 97 in file "../../src/panels/color/nd_st77xx.c"
;; Parameters:    Size  Location     Type
;;  p               2   40[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  on              1   42[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         2       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 4
;; This function calls:
;;		_nd_bus_cmd
;; This function is called by:
;;		_st77_init
;; This function uses a non-reentrant model
;;
psect	text17,class=CODE,space=0,reloc=2,group=0
	line	97
global __ptext17
__ptext17:
psect	text17
	file	"../../src/panels/color/nd_st77xx.c"
	line	97
	
_st77_set_invert:
;incstack = 0
	callstack 22
	line	99
	
l5530:
	movf	((c:st77_set_invert@on))^00h,c,w
	btfss	status,2
	goto	u6171
	goto	u6170
u6171:
	goto	l5534
u6170:
	
l5532:
	movlw	high(020h)
	movwf	((c:_st77_set_invert$4123+1))^00h,c
	movlw	low(020h)
	movwf	((c:_st77_set_invert$4123))^00h,c
	goto	l5536
	
l5534:
	movlw	high(021h)
	movwf	((c:_st77_set_invert$4123+1))^00h,c
	movlw	low(021h)
	movwf	((c:_st77_set_invert$4123))^00h,c
	
l5536:
	lfsr	2,02h
	movf	((c:st77_set_invert@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_invert@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_cmd@bus)
	movff	postdec2,(c:nd_bus_cmd@bus+1)
	movff	(c:_st77_set_invert$4123),(c:nd_bus_cmd@command)
	call	_nd_bus_cmd	;wreg free
	line	100
	
l1026:
	return	;funcret
	callstack 0
GLOBAL	__end_of_st77_set_invert
	__end_of_st77_set_invert:
	signat	_st77_set_invert,8313

;; *************** function _st77_set_rotation *****************
;; Defined at:
;;		line 78 in file "../../src/panels/color/nd_st77xx.c"
;; Parameters:    Size  Location     Type
;;  p               2   40[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  rotation        1   42[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  r               1   44[COMRAM] enum E50
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          1       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 5
;; This function calls:
;;		_madctl_for
;;		_nd_bus_cmd
;;		_nd_bus_data_u8
;; This function is called by:
;;		_st77_init
;; This function uses a non-reentrant model
;;
psect	text18,class=CODE,space=0,reloc=2,group=0
	line	78
global __ptext18
__ptext18:
psect	text18
	file	"../../src/panels/color/nd_st77xx.c"
	line	78
	
_st77_set_rotation:
;incstack = 0
	callstack 21
	line	82
	
l5510:
	lfsr	2,016h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	movf	((c:st77_set_rotation@rotation))^00h,c,w
	andlw	low(03h)
	movwf	indf2,c

	line	84
	lfsr	2,016h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	decf	postinc2,w
	btfsc	status,2
	goto	u6141
	goto	u6140

u6141:
	goto	l5514
u6140:
	
l5512:
	lfsr	2,016h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	movlw	3
	xorwf	postinc2,w
	btfss	status,2
	goto	u6151
	goto	u6150

u6151:
	goto	l5516
u6150:
	line	85
	
l5514:
	lfsr	2,06h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,017h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr1l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	86
	lfsr	2,04h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,019h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr1l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	87
	goto	l5518
	line	88
	
l5516:
	lfsr	2,04h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,017h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr1l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	89
	lfsr	2,06h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,019h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr1l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	92
	
l5518:
	lfsr	2,02h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_cmd@bus)
	movff	postdec2,(c:nd_bus_cmd@bus+1)
	movlw	low(036h)
	movwf	((c:nd_bus_cmd@command))^00h,c
	call	_nd_bus_cmd	;wreg free
	movwf	((c:st77_set_rotation@r))^00h,c
	line	93
	
l5520:
	movf	((c:st77_set_rotation@r))^00h,c,w
	btfsc	status,2
	goto	u6161
	goto	u6160
u6161:
	goto	l5526
u6160:
	
l5522:
	movf	((c:st77_set_rotation@r))^00h,c,w
	goto	l1019
	line	94
	
l5526:
	lfsr	2,02h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_data_u8@bus)
	movff	postdec2,(c:nd_bus_data_u8@bus+1)
		movff	(c:st77_set_rotation@p),(c:madctl_for@p)
	movff	(c:st77_set_rotation@p+1),(c:madctl_for@p+1)

	lfsr	2,016h
	movf	((c:st77_set_rotation@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_rotation@p+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((c:madctl_for@rotation))^00h,c
	call	_madctl_for	;wreg free
	movwf	((c:nd_bus_data_u8@value))^00h,c
	call	_nd_bus_data_u8	;wreg free
	line	95
	
l1019:
	return	;funcret
	callstack 0
GLOBAL	__end_of_st77_set_rotation
	__end_of_st77_set_rotation:
	signat	_st77_set_rotation,8313
	global	_madctl_for

;; *************** function _madctl_for *****************
;; Defined at:
;;		line 11 in file "../../src/panels/color/nd_st77xx.c"
;; Parameters:    Size  Location     Type
;;  p               2    0[COMRAM] PTR const struct nd_pane
;;		 -> panel(29), 
;;  rotation        1    2[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  m               1    4[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          1       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_st77_set_rotation
;; This function uses a non-reentrant model
;;
psect	text19,class=CODE,space=0,reloc=2,group=0
	line	11
global __ptext19
__ptext19:
psect	text19
	file	"../../src/panels/color/nd_st77xx.c"
	line	11
	
_madctl_for:
;incstack = 0
	callstack 25
	line	13
	
l5248:
	lfsr	2,012h
	movf	((c:madctl_for@p))^00h,c,w
	addwf	fsr2l
	movf	((c:madctl_for@p+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((c:madctl_for@m))^00h,c
	line	21
	goto	l5258
	line	22
	
l5250:
	movlw	(0A0h)&0ffh
	iorwf	((c:madctl_for@m))^00h,c
	goto	l5260
	line	23
	
l5252:
	movlw	(0C0h)&0ffh
	iorwf	((c:madctl_for@m))^00h,c
	goto	l5260
	line	24
	
l5254:
	movlw	(060h)&0ffh
	iorwf	((c:madctl_for@m))^00h,c
	goto	l5260
	line	26
	
l5258:
	movf	((c:madctl_for@rotation))^00h,c,w
	; Switch size 1, requested type "simple"
; Number of cases is 3, Range of values is 1 to 3
; switch strategies available:
; Name         Instructions Cycles
; simple_byte           10     6 (average)
;	Chosen strategy is simple_byte

	xorlw	1^0	; case 1
	skipnz
	goto	l5250
	xorlw	2^1	; case 2
	skipnz
	goto	l5252
	xorlw	3^2	; case 3
	skipnz
	goto	l5254
	goto	l5260

	line	28
	
l5260:
	lfsr	2,011h
	movf	((c:madctl_for@p))^00h,c,w
	addwf	fsr2l
	movf	((c:madctl_for@p+1))^00h,c,w
	addwfc	fsr2h
	decf	postinc2,w
	btfss	status,2
	goto	u5661
	goto	u5660

u5661:
	goto	l5264
u5660:
	
l5262:
	bsf	(0+(3/8)+(c:madctl_for@m))^00h,c,(3)&7
	line	29
	
l5264:
	movf	((c:madctl_for@m))^00h,c,w
	line	30
	
l998:
	return	;funcret
	callstack 0
GLOBAL	__end_of_madctl_for
	__end_of_madctl_for:
	signat	_madctl_for,8313
	global	_nd_panel_run_init

;; *************** function _nd_panel_run_init *****************
;; Defined at:
;;		line 10 in file "../../src/core/nd_panel.c"
;; Parameters:    Size  Location     Type
;;  panel           2   40[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  seq             2   42[COMRAM] PTR const unsigned char 
;;		 -> ST7789_INIT(81), 
;; Auto vars:     Size  Location     Type
;;  ms              1   50[COMRAM] unsigned char 
;;  r               1   52[COMRAM] enum E50
;;  argc            1   51[COMRAM] unsigned char 
;;  has_delay       1   47[COMRAM] unsigned char 
;;  cmd             1   46[COMRAM] unsigned char 
;;  i               2   53[COMRAM] unsigned short 
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         9       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:        15       0       0       0       0       0       0
;;Total ram usage:       15 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 5
;; This function calls:
;;		_nd_bus_cmd
;;		_nd_bus_data_u8
;;		_nd_hal_delay_ms
;; This function is called by:
;;		_st77_init
;; This function uses a non-reentrant model
;;
psect	text20,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_panel.c"
	line	10
global __ptext20
__ptext20:
psect	text20
	file	"../../src/core/nd_panel.c"
	line	10
	
_nd_panel_run_init:
;incstack = 0
	callstack 21
	line	12
	
l5416:
	movlw	high(0)
	movwf	((c:nd_panel_run_init@i+1))^00h,c
	movlw	low(0)
	movwf	((c:nd_panel_run_init@i))^00h,c
	line	14
	
l5418:
	movf	((c:nd_panel_run_init@panel))^00h,c,w
iorwf	((c:nd_panel_run_init@panel+1))^00h,c,w
	btfsc	status,2
	goto	u5961
	goto	u5960

u5961:
	goto	l5424
u5960:
	
l5420:
	lfsr	2,02h
	movf	((c:nd_panel_run_init@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_run_init@panel+1))^00h,c,w
	addwfc	fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfsc	status,2
	goto	u5971
	goto	u5970

u5971:
	goto	l5424
u5970:
	
l5422:
	movf	((c:nd_panel_run_init@seq))^00h,c,w
iorwf	((c:nd_panel_run_init@seq+1))^00h,c,w
	btfss	status,2
	goto	u5981
	goto	u5980

u5981:
	goto	l5428
u5980:
	
l5424:
	movlw	(-1)&0ffh
	goto	l395
	line	17
	
l5428:
	movf	((c:nd_panel_run_init@i))^00h,c,w
	addwf	((c:nd_panel_run_init@seq))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0)^00h,c
	movf	((c:nd_panel_run_init@i+1))^00h,c,w
	addwfc	((c:nd_panel_run_init@seq+1))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0+1)^00h,c
	movff	??_nd_panel_run_init+0+0,tblptrl
	movff	??_nd_panel_run_init+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(c:nd_panel_run_init@cmd)
	
l5430:
	infsnz	((c:nd_panel_run_init@i))^00h,c
	incf	((c:nd_panel_run_init@i+1))^00h,c
	line	22
	
l5432:
	movf	((c:nd_panel_run_init@i))^00h,c,w
	addwf	((c:nd_panel_run_init@seq))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0)^00h,c
	movf	((c:nd_panel_run_init@i+1))^00h,c,w
	addwfc	((c:nd_panel_run_init@seq+1))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0+1)^00h,c
	movff	??_nd_panel_run_init+0+0,tblptrl
	movff	??_nd_panel_run_init+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(c:nd_panel_run_init@argc)
	infsnz	((c:nd_panel_run_init@i))^00h,c
	incf	((c:nd_panel_run_init@i+1))^00h,c
	line	30
	
l5434:
		incf	((c:nd_panel_run_init@argc))^00h,c,w
	btfss	status,2
	goto	u5991
	goto	u5990

u5991:
	goto	l5438
u5990:
	goto	l5474
	line	32
	
l5438:
	movf	((c:nd_panel_run_init@argc))^00h,c,w
	andlw	low(080h)
	movwf	((c:nd_panel_run_init@has_delay))^00h,c
	line	33
	movf	((c:nd_panel_run_init@argc))^00h,c,w
	andlw	low(07Fh)
	movwf	((c:nd_panel_run_init@argc))^00h,c
	line	35
	
l5440:
	lfsr	2,02h
	movf	((c:nd_panel_run_init@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_run_init@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_cmd@bus)
	movff	postdec2,(c:nd_bus_cmd@bus+1)
	movff	(c:nd_panel_run_init@cmd),(c:nd_bus_cmd@command)
	call	_nd_bus_cmd	;wreg free
	movwf	((c:nd_panel_run_init@r))^00h,c
	line	36
	
l5442:
	movf	((c:nd_panel_run_init@r))^00h,c,w
	btfsc	status,2
	goto	u6001
	goto	u6000
u6001:
	goto	l5458
u6000:
	
l5444:
	movf	((c:nd_panel_run_init@r))^00h,c,w
	goto	l395
	line	46
	
l5448:
	lfsr	2,02h
	movf	((c:nd_panel_run_init@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_run_init@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_data_u8@bus)
	movff	postdec2,(c:nd_bus_data_u8@bus+1)
	movf	((c:nd_panel_run_init@i))^00h,c,w
	addwf	((c:nd_panel_run_init@seq))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0)^00h,c
	movf	((c:nd_panel_run_init@i+1))^00h,c,w
	addwfc	((c:nd_panel_run_init@seq+1))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0+1)^00h,c
	movff	??_nd_panel_run_init+0+0,tblptrl
	movff	??_nd_panel_run_init+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(c:nd_bus_data_u8@value)
	call	_nd_bus_data_u8	;wreg free
	movwf	((c:nd_panel_run_init@r))^00h,c
	
l5450:
	infsnz	((c:nd_panel_run_init@i))^00h,c
	incf	((c:nd_panel_run_init@i+1))^00h,c
	line	47
	
l5452:
	movf	((c:nd_panel_run_init@r))^00h,c,w
	btfsc	status,2
	goto	u6011
	goto	u6010
u6011:
	goto	l5458
u6010:
	goto	l5444
	line	45
	
l5458:
	decf	((c:nd_panel_run_init@argc))^00h,c
		incf	((c:nd_panel_run_init@argc))^00h,c,w
	btfss	status,2
	goto	u6021
	goto	u6020

u6021:
	goto	l5448
u6020:
	line	50
	
l5460:
	movf	((c:nd_panel_run_init@has_delay))^00h,c,w
	btfsc	status,2
	goto	u6031
	goto	u6030
u6031:
	goto	l5428
u6030:
	line	51
	
l5462:
	movf	((c:nd_panel_run_init@i))^00h,c,w
	addwf	((c:nd_panel_run_init@seq))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0)^00h,c
	movf	((c:nd_panel_run_init@i+1))^00h,c,w
	addwfc	((c:nd_panel_run_init@seq+1))^00h,c,w
	movwf	(??_nd_panel_run_init+0+0+1)^00h,c
	movff	??_nd_panel_run_init+0+0,tblptrl
	movff	??_nd_panel_run_init+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	tblrd	*
	
	movff	tablat,(c:nd_panel_run_init@ms)
	
l5464:
	infsnz	((c:nd_panel_run_init@i))^00h,c
	incf	((c:nd_panel_run_init@i+1))^00h,c
	line	52
	
l5466:
		incf	((c:nd_panel_run_init@ms))^00h,c,w
	btfsc	status,2
	goto	u6041
	goto	u6040

u6041:
	goto	l5470
u6040:
	
l5468:
	movff	(c:nd_panel_run_init@ms),(c:_nd_panel_run_init$1943)
	clrf	((c:_nd_panel_run_init$1943+1))^00h,c
	goto	l5472
	
l5470:
	movlw	high(01F4h)
	movwf	((c:_nd_panel_run_init$1943+1))^00h,c
	movlw	low(01F4h)
	movwf	((c:_nd_panel_run_init$1943))^00h,c
	
l5472:
	movff	(c:_nd_panel_run_init$1943),(c:nd_hal_delay_ms@ms)
	movff	(c:_nd_panel_run_init$1943+1),(c:nd_hal_delay_ms@ms+1)
	call	_nd_hal_delay_ms	;wreg free
	goto	l5428
	line	55
	
l5474:
	movlw	(0)&0ffh
	line	56
	
l395:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_panel_run_init
	__end_of_nd_panel_run_init:
	signat	_nd_panel_run_init,8313
	global	_nd_bus_data_u8

;; *************** function _nd_bus_data_u8 *****************
;; Defined at:
;;		line 308 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   37[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  value           1   39[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         3       0       0       0       0       0       0
;;Total ram usage:        3 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 4
;; This function calls:
;;		_nd_bus_data
;; This function is called by:
;;		_nd_panel_run_init
;;		_st77_set_rotation
;; This function uses a non-reentrant model
;;
psect	text21,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_bus.c"
	line	308
global __ptext21
__ptext21:
psect	text21
	file	"../../src/core/nd_bus.c"
	line	308
	
_nd_bus_data_u8:
;incstack = 0
	callstack 21
	line	310
	
l5176:
		movff	(c:nd_bus_data_u8@bus),(c:nd_bus_data@bus)
	movff	(c:nd_bus_data_u8@bus+1),(c:nd_bus_data@bus+1)

		movlw	low(nd_bus_data_u8@value)
	movwf	((c:nd_bus_data@data))^00h,c

	movlw	low(01h)
	movwf	((c:nd_bus_data@octets))^00h,c
	movlw	high(01h)
	movwf	((c:nd_bus_data@octets+1))^00h,c
	movlw	low highword(01h)
	movwf	((c:nd_bus_data@octets+2))^00h,c
	movlw	high highword(01h)
	movwf	((c:nd_bus_data@octets+3))^00h,c
	call	_nd_bus_data	;wreg free
	line	311
	
l360:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_data_u8
	__end_of_nd_bus_data_u8:
	signat	_nd_bus_data_u8,8313
	global	_nd_bus_reset_pulse

;; *************** function _nd_bus_reset_pulse *****************
;; Defined at:
;;		line 326 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2    6[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_nd_hal_delay_ms
;;		_nd_hal_gpio_write
;; This function is called by:
;;		_st77_init
;; This function uses a non-reentrant model
;;
psect	text22,class=CODE,space=0,reloc=2,group=0
	line	326
global __ptext22
__ptext22:
psect	text22
	file	"../../src/core/nd_bus.c"
	line	326
	
_nd_bus_reset_pulse:
;incstack = 0
	callstack 24
	line	328
	
l5402:
	movf	((c:nd_bus_reset_pulse@bus))^00h,c,w
iorwf	((c:nd_bus_reset_pulse@bus+1))^00h,c,w
	btfsc	status,2
	goto	u5941
	goto	u5940

u5941:
	goto	l377
u5940:
	
l5404:
	lfsr	2,05h
	movf	((c:nd_bus_reset_pulse@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_reset_pulse@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5951
incf	postinc2,w
	btfss	status,2
	goto	u5951
	goto	u5950

u5951:
	goto	l5406
u5950:
	goto	l377
	line	338
	
l5406:
	lfsr	2,05h
	movf	((c:nd_bus_reset_pulse@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_reset_pulse@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	339
	
l5408:
	movlw	high(0Ah)
	movwf	((c:nd_hal_delay_ms@ms+1))^00h,c
	movlw	low(0Ah)
	movwf	((c:nd_hal_delay_ms@ms))^00h,c
	call	_nd_hal_delay_ms	;wreg free
	line	340
	
l5410:
	lfsr	2,05h
	movf	((c:nd_bus_reset_pulse@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_reset_pulse@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	341
	movlw	high(0Ah)
	movwf	((c:nd_hal_delay_ms@ms+1))^00h,c
	movlw	low(0Ah)
	movwf	((c:nd_hal_delay_ms@ms))^00h,c
	call	_nd_hal_delay_ms	;wreg free
	line	342
	
l5412:
	lfsr	2,05h
	movf	((c:nd_bus_reset_pulse@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_reset_pulse@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	343
	
l5414:
	movlw	high(078h)
	movwf	((c:nd_hal_delay_ms@ms+1))^00h,c
	movlw	low(078h)
	movwf	((c:nd_hal_delay_ms@ms))^00h,c
	call	_nd_hal_delay_ms	;wreg free
	line	344
	
l377:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_reset_pulse
	__end_of_nd_bus_reset_pulse:
	signat	_nd_bus_reset_pulse,4217
	global	_nd_panel_apply_size

;; *************** function _nd_panel_apply_size *****************
;; Defined at:
;;		line 58 in file "../../src/core/nd_panel.c"
;; Parameters:    Size  Location     Type
;;  panel           2    0[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_st77xx_begin
;; This function uses a non-reentrant model
;;
psect	text23,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_panel.c"
	line	58
global __ptext23
__ptext23:
psect	text23
	file	"../../src/core/nd_panel.c"
	line	58
	
_nd_panel_apply_size:
;incstack = 0
	callstack 27
	line	60
	
l5608:
	movf	((c:nd_panel_apply_size@panel))^00h,c,w
iorwf	((c:nd_panel_apply_size@panel+1))^00h,c,w
	btfss	status,2
	goto	u6261
	goto	u6260

u6261:
	goto	l5612
u6260:
	goto	l412
	line	61
	
l5612:
	lfsr	2,04h
	movf	((c:nd_panel_apply_size@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_apply_size@panel+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,017h
	movf	((c:nd_panel_apply_size@panel))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_panel_apply_size@panel+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	62
	lfsr	2,06h
	movf	((c:nd_panel_apply_size@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_apply_size@panel+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,019h
	movf	((c:nd_panel_apply_size@panel))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_panel_apply_size@panel+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	63
	
l5614:
	lfsr	2,016h
	movf	((c:nd_panel_apply_size@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_apply_size@panel+1))^00h,c,w
	addwfc	fsr2h
	clrf	indf2
	line	64
	
l412:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_panel_apply_size
	__end_of_nd_panel_apply_size:
	signat	_nd_panel_apply_size,4217
	global	_nd_st7789_cfg_240x240

;; *************** function _nd_st7789_cfg_240x240 *****************
;; Defined at:
;;		line 108 in file "../../src/panels/color/nd_st7789.c"
;; Parameters:    Size  Location     Type
;;  cfg             2    2[COMRAM] PTR struct .
;;		 -> setup@cfg(16), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_base
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text24,class=CODE,space=0,reloc=2,group=0
	file	"../../src/panels/color/nd_st7789.c"
	line	108
global __ptext24
__ptext24:
psect	text24
	file	"../../src/panels/color/nd_st7789.c"
	line	108
	
_nd_st7789_cfg_240x240:
;incstack = 0
	callstack 28
	line	112
	
l5956:
	movf	((c:nd_st7789_cfg_240x240@cfg))^00h,c,w
iorwf	((c:nd_st7789_cfg_240x240@cfg+1))^00h,c,w
	btfss	status,2
	goto	u6961
	goto	u6960

u6961:
	goto	l5960
u6960:
	goto	l1068
	line	113
	
l5960:
		movff	(c:nd_st7789_cfg_240x240@cfg),(c:base@c)
	movff	(c:nd_st7789_cfg_240x240@cfg+1),(c:base@c+1)

	call	_base	;wreg free
	line	114
	
l5962:
	movff	(c:nd_st7789_cfg_240x240@cfg),fsr2l
	movff	(c:nd_st7789_cfg_240x240@cfg+1),fsr2h
	movlw	low(0F0h)
	movwf	postinc2,c
	movlw	high(0F0h)
	movwf	postdec2,c
	
l5964:
	lfsr	2,02h
	movf	((c:nd_st7789_cfg_240x240@cfg))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_st7789_cfg_240x240@cfg+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(0F0h)
	movwf	postinc2,c
	movlw	high(0F0h)
	movwf	postdec2,c
	line	115
	
l5966:
	lfsr	2,08h
	movf	((c:nd_st7789_cfg_240x240@cfg))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_st7789_cfg_240x240@cfg+1))^00h,c,w
	addwfc	fsr2h
	clrf	postinc2
	clrf	postdec2
	
l5968:
	lfsr	2,0Ah
	movf	((c:nd_st7789_cfg_240x240@cfg))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_st7789_cfg_240x240@cfg+1))^00h,c,w
	addwfc	fsr2h
	clrf	postinc2
	clrf	postdec2
	line	116
	
l1068:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_st7789_cfg_240x240
	__end_of_nd_st7789_cfg_240x240:
	signat	_nd_st7789_cfg_240x240,4217
	global	_base

;; *************** function _base *****************
;; Defined at:
;;		line 78 in file "../../src/panels/color/nd_st7789.c"
;; Parameters:    Size  Location     Type
;;  c               2    0[COMRAM] PTR struct .
;;		 -> setup@cfg(16), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_st7789_cfg_240x240
;; This function uses a non-reentrant model
;;
psect	text25,class=CODE,space=0,reloc=2,group=0
	line	78
global __ptext25
__ptext25:
psect	text25
	file	"../../src/panels/color/nd_st7789.c"
	line	78
	
_base:
;incstack = 0
	callstack 28
	line	82
	
l5920:
	lfsr	2,04h
	movf	((c:base@c))^00h,c,w
	addwf	fsr2l
	movf	((c:base@c+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(0F0h)
	movwf	postinc2,c
	movlw	high(0F0h)
	movwf	postdec2,c
	line	83
	lfsr	2,06h
	movf	((c:base@c))^00h,c,w
	addwf	fsr2l
	movf	((c:base@c+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(0140h)
	movwf	postinc2,c
	movlw	high(0140h)
	movwf	postdec2,c
	line	84
	lfsr	2,0Fh
	movf	((c:base@c))^00h,c,w
	addwf	fsr2l
	movf	((c:base@c+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(05h)
	movwf	indf2
	line	85
	lfsr	2,0Dh
	movf	((c:base@c))^00h,c,w
	addwf	fsr2l
	movf	((c:base@c+1))^00h,c,w
	addwfc	fsr2h
	clrf	indf2
	line	86
	lfsr	2,0Eh
	movf	((c:base@c))^00h,c,w
	addwf	fsr2l
	movf	((c:base@c+1))^00h,c,w
	addwfc	fsr2h
	clrf	indf2
	line	87
	lfsr	2,0Ch
	movf	((c:base@c))^00h,c,w
	addwf	fsr2l
	movf	((c:base@c+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(01h)
	movwf	indf2
	line	88
	
l1056:
	return	;funcret
	callstack 0
GLOBAL	__end_of_base
	__end_of_base:
	signat	_base,4217
	global	_nd_gfx_init

;; *************** function _nd_gfx_init *****************
;; Defined at:
;;		line 40 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2   51[COMRAM] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  panel           2   53[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  mode            1   55[COMRAM] unsigned char 
;;  buffer          2   56[COMRAM] PTR unsigned char 
;;		 -> NULL(0), 
;;  buffer_octet    4   58[COMRAM] unsigned long 
;;  page_h          2   62[COMRAM] short 
;; Auto vars:     Size  Location     Type
;;  need            4   64[COMRAM] unsigned long 
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        13       0       0       0       0       0       0
;;      Locals:         8       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        21       0       0       0       0       0       0
;;Total ram usage:       21 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_nd_gfx_buffer_octets
;;		_nd_gfx_clear_clip
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text26,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_gfx.c"
	line	40
global __ptext26
__ptext26:
psect	text26
	file	"../../src/core/nd_gfx.c"
	line	40
	
_nd_gfx_init:
;incstack = 0
	callstack 27
	line	45
	
l5974:
	movf	((c:nd_gfx_init@g))^00h,c,w
iorwf	((c:nd_gfx_init@g+1))^00h,c,w
	btfsc	status,2
	goto	u6971
	goto	u6970

u6971:
	goto	l514
u6970:
	
l5976:
	movf	((c:nd_gfx_init@panel))^00h,c,w
iorwf	((c:nd_gfx_init@panel+1))^00h,c,w
	btfss	status,2
	goto	u6981
	goto	u6980

u6981:
	goto	l5978
u6980:
	goto	l514
	line	47
	
l5978:
	movff	(c:nd_gfx_init@g),fsr2l
	movff	(c:nd_gfx_init@g+1),fsr2h
	movff	(c:nd_gfx_init@panel),postinc2
	movff	(c:nd_gfx_init@panel+1),postdec2
	line	48
	
l5980:
	lfsr	2,02h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_gfx_init@mode),indf2

	line	49
	
l5982:
	lfsr	2,013h
	movf	((c:nd_gfx_init@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@panel+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,03h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr1h
	movff	indf2,indf1
	line	50
	
l5984:
	lfsr	2,017h
	movf	((c:nd_gfx_init@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@panel+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,0Ah
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	51
	
l5986:
	lfsr	2,019h
	movf	((c:nd_gfx_init@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@panel+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,0Ch
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	52
	
l5988:
	lfsr	2,04h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_gfx_init@buffer),postinc2
	movff	(c:nd_gfx_init@buffer+1),postdec2
	line	53
	
l5990:
	lfsr	2,06h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_gfx_init@buffer_octets),postinc2
	movff	(c:nd_gfx_init@buffer_octets+1),postinc2
	movff	(c:nd_gfx_init@buffer_octets+2),postinc2
	movff	(c:nd_gfx_init@buffer_octets+3),postinc2

	line	54
	
l5992:
	lfsr	2,0Eh
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	clrf	postinc2
	clrf	postdec2
	line	55
	
l5994:
		decf	((c:nd_gfx_init@mode))^00h,c,w
	btfsc	status,2
	goto	u6991
	goto	u6990

u6991:
	goto	l5998
u6990:
	
l5996:
	lfsr	2,0Ch
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:_nd_gfx_init$2436)
	movff	postdec2,(c:_nd_gfx_init$2436+1)
	goto	l6002
	
l5998:
	btfsc	((c:nd_gfx_init@page_h+1))^00h,c,7
	goto	u7000
	movf	((c:nd_gfx_init@page_h+1))^00h,c,w
	bnz	u7001
	decf	((c:nd_gfx_init@page_h))^00h,c,w
	btfsc	status,0
	goto	u7001
	goto	u7000

u7001:
	goto	l520
u7000:
	
l6000:
	movlw	high(08h)
	movwf	((c:_nd_gfx_init$2437+1))^00h,c
	movlw	low(08h)
	movwf	((c:_nd_gfx_init$2437))^00h,c
	goto	l522
	
l520:
	movff	(c:nd_gfx_init@page_h),(c:_nd_gfx_init$2437)
	movff	(c:nd_gfx_init@page_h+1),(c:_nd_gfx_init$2437+1)
	
l522:
	movff	(c:_nd_gfx_init$2437),(c:_nd_gfx_init$2436)
	movff	(c:_nd_gfx_init$2437+1),(c:_nd_gfx_init$2436+1)
	
l6002:
	lfsr	2,010h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:_nd_gfx_init$2436),postinc2
	movff	(c:_nd_gfx_init$2436+1),postdec2
	line	56
	lfsr	2,022h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	clrf	indf2
	line	58
	
l6004:
	movf	((c:nd_gfx_init@mode))^00h,c,w
	btfsc	status,2
	goto	u7011
	goto	u7010
u7011:
	goto	l6016
u7010:
	line	59
	
l6006:
	movf	((c:nd_gfx_init@buffer))^00h,c,w
iorwf	((c:nd_gfx_init@buffer+1))^00h,c,w
	btfss	status,2
	goto	u7021
	goto	u7020

u7021:
	goto	l6010
u7020:
	goto	l514
	line	60
	
l6010:
	lfsr	2,0Ah
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_buffer_octets@w)
	movff	postdec2,(c:nd_gfx_buffer_octets@w+1)
	lfsr	2,0Ch
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_buffer_octets@h)
	movff	postdec2,(c:nd_gfx_buffer_octets@h+1)
	lfsr	2,03h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((c:nd_gfx_buffer_octets@fmt))^00h,c
	lfsr	2,010h
	movf	((c:nd_gfx_init@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_init@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_buffer_octets@page_h)
	movff	postdec2,(c:nd_gfx_buffer_octets@page_h+1)
	movf	((c:nd_gfx_init@mode))^00h,c,w
	
	call	_nd_gfx_buffer_octets
	movff	0+?_nd_gfx_buffer_octets,(c:nd_gfx_init@need)
	movff	1+?_nd_gfx_buffer_octets,(c:nd_gfx_init@need+1)
	movff	2+?_nd_gfx_buffer_octets,(c:nd_gfx_init@need+2)
	movff	3+?_nd_gfx_buffer_octets,(c:nd_gfx_init@need+3)
	
	line	63
	
l6012:
		movf	((c:nd_gfx_init@need))^00h,c,w
	subwf	((c:nd_gfx_init@buffer_octets))^00h,c,w
	movf	((c:nd_gfx_init@need+1))^00h,c,w
	subwfb	((c:nd_gfx_init@buffer_octets+1))^00h,c,w
	movf	((c:nd_gfx_init@need+2))^00h,c,w
	subwfb	((c:nd_gfx_init@buffer_octets+2))^00h,c,w
	movf	((c:nd_gfx_init@need+3))^00h,c,w
	subwfb	((c:nd_gfx_init@buffer_octets+3))^00h,c,w
	btfsc	status,0
	goto	u7031
	goto	u7030

u7031:
	goto	l6016
u7030:
	goto	l514
	line	66
	
l6016:
		movff	(c:nd_gfx_init@g),(c:nd_gfx_clear_clip@g)
	movff	(c:nd_gfx_init@g+1),(c:nd_gfx_clear_clip@g+1)

	call	_nd_gfx_clear_clip	;wreg free
	line	68
	
l514:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_gfx_init
	__end_of_nd_gfx_init:
	signat	_nd_gfx_init,24697
	global	_nd_gfx_clear_clip

;; *************** function _nd_gfx_clear_clip *****************
;; Defined at:
;;		line 80 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2    0[COMRAM] PTR struct nd_gfx
;;		 -> gfx(35), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_gfx_init
;; This function uses a non-reentrant model
;;
psect	text27,class=CODE,space=0,reloc=2,group=0
	line	80
global __ptext27
__ptext27:
psect	text27
	file	"../../src/core/nd_gfx.c"
	line	80
	
_nd_gfx_clear_clip:
;incstack = 0
	callstack 28
	line	82
	
l5796:
	movf	((c:nd_gfx_clear_clip@g))^00h,c,w
iorwf	((c:nd_gfx_clear_clip@g+1))^00h,c,w
	btfss	status,2
	goto	u6641
	goto	u6640

u6641:
	goto	l5800
u6640:
	goto	l536
	line	83
	
l5800:
	lfsr	2,012h
	movf	((c:nd_gfx_clear_clip@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_clear_clip@g+1))^00h,c,w
	addwfc	fsr2h
	clrf	postinc2
	clrf	postdec2
	line	84
	lfsr	2,014h
	movf	((c:nd_gfx_clear_clip@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_clear_clip@g+1))^00h,c,w
	addwfc	fsr2h
	clrf	postinc2
	clrf	postdec2
	line	85
	
l5802:
	lfsr	2,0Ah
	movf	((c:nd_gfx_clear_clip@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_clear_clip@g+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,016h
	movf	((c:nd_gfx_clear_clip@g))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_gfx_clear_clip@g+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	86
	
l5804:
	lfsr	2,0Ch
	movf	((c:nd_gfx_clear_clip@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_clear_clip@g+1))^00h,c,w
	addwfc	fsr2h
	lfsr	1,018h
	movf	((c:nd_gfx_clear_clip@g))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_gfx_clear_clip@g+1))^00h,c,w
	addwfc	fsr1h
	movff	postinc2,postinc1
	movff	postdec2,postdec1
	line	87
	
l536:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_gfx_clear_clip
	__end_of_nd_gfx_clear_clip:
	signat	_nd_gfx_clear_clip,4217
	global	_nd_gfx_buffer_octets

;; *************** function _nd_gfx_buffer_octets *****************
;; Defined at:
;;		line 14 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  mode            1    wreg     unsigned char 
;;  w               2   25[COMRAM] short 
;;  h               2   27[COMRAM] short 
;;  fmt             1   29[COMRAM] unsigned char 
;;  page_h          2   30[COMRAM] short 
;; Auto vars:     Size  Location     Type
;;  mode            1   50[COMRAM] unsigned char 
;;  rows            4   44[COMRAM] unsigned long 
;;  row_octets      4   40[COMRAM] unsigned long 
;;  bits            4   36[COMRAM] unsigned long 
;; Return value:  Size  Location     Type
;;                  4   25[COMRAM] unsigned long 
;; Registers used:
;;		wreg, status,2, status,0, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         7       0       0       0       0       0       0
;;      Locals:        15       0       0       0       0       0       0
;;      Temps:          4       0       0       0       0       0       0
;;      Totals:        26       0       0       0       0       0       0
;;Total ram usage:       26 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		___lmul
;; This function is called by:
;;		_nd_gfx_init
;; This function uses a non-reentrant model
;;
psect	text28,class=CODE,space=0,reloc=2,group=0
	line	14
global __ptext28
__ptext28:
psect	text28
	file	"../../src/core/nd_gfx.c"
	line	14
	
_nd_gfx_buffer_octets:
;incstack = 0
	callstack 27
	movwf	((c:nd_gfx_buffer_octets@mode))^00h,c
	line	19
	
l5764:
	movf	((c:nd_gfx_buffer_octets@mode))^00h,c,w
	btfss	status,2
	goto	u6581
	goto	u6580
u6581:
	goto	l5770
u6580:
	
l5766:
	movlw	low(0)
	movwf	((c:?_nd_gfx_buffer_octets))^00h,c
	movlw	high(0)
	movwf	((c:?_nd_gfx_buffer_octets+1))^00h,c
	movlw	low highword(0)
	movwf	((c:?_nd_gfx_buffer_octets+2))^00h,c
	movlw	high highword(0)
	movwf	((c:?_nd_gfx_buffer_octets+3))^00h,c
	goto	l497
	line	20
	
l5770:
	btfsc	((c:nd_gfx_buffer_octets@w+1))^00h,c,7
	goto	u6591
	movf	((c:nd_gfx_buffer_octets@w+1))^00h,c,w
	bnz	u6590
	decf	((c:nd_gfx_buffer_octets@w))^00h,c,w
	btfss	status,0
	goto	u6591
	goto	u6590

u6591:
	goto	l5766
u6590:
	
l5772:
	btfsc	((c:nd_gfx_buffer_octets@h+1))^00h,c,7
	goto	u6600
	movf	((c:nd_gfx_buffer_octets@h+1))^00h,c,w
	bnz	u6601
	decf	((c:nd_gfx_buffer_octets@h))^00h,c,w
	btfsc	status,0
	goto	u6601
	goto	u6600

u6601:
	goto	l5778
u6600:
	goto	l5766
	line	22
	
l5778:
		decf	((c:nd_gfx_buffer_octets@mode))^00h,c,w
	btfsc	status,2
	goto	u6611
	goto	u6610

u6611:
	goto	l5782
u6610:
	
l5780:
	movff	(c:nd_gfx_buffer_octets@h),(c:nd_gfx_buffer_octets@rows)
	movff	(c:nd_gfx_buffer_octets@h+1),(c:nd_gfx_buffer_octets@rows+1)
	movlw	0
	btfsc	((c:nd_gfx_buffer_octets@rows+1))^00h,c,7
	movlw	-1
	movwf	((c:nd_gfx_buffer_octets@rows+2))^00h,c
	movwf	((c:nd_gfx_buffer_octets@rows+3))^00h,c
	goto	l5788
	
l5782:
	btfsc	((c:nd_gfx_buffer_octets@page_h+1))^00h,c,7
	goto	u6620
	movf	((c:nd_gfx_buffer_octets@page_h+1))^00h,c,w
	bnz	u6621
	decf	((c:nd_gfx_buffer_octets@page_h))^00h,c,w
	btfsc	status,0
	goto	u6621
	goto	u6620

u6621:
	goto	l506
u6620:
	
l5784:
	movlw	high(08h)
	movwf	((c:_nd_gfx_buffer_octets$2293+1))^00h,c
	movlw	low(08h)
	movwf	((c:_nd_gfx_buffer_octets$2293))^00h,c
	goto	l5786
	
l506:
	movff	(c:nd_gfx_buffer_octets@page_h),(c:_nd_gfx_buffer_octets$2293)
	movff	(c:nd_gfx_buffer_octets@page_h+1),(c:_nd_gfx_buffer_octets$2293+1)
	
l5786:
	movff	(c:_nd_gfx_buffer_octets$2293),(c:nd_gfx_buffer_octets@rows)
	movff	(c:_nd_gfx_buffer_octets$2293+1),(c:nd_gfx_buffer_octets@rows+1)
	movlw	0
	btfsc	((c:nd_gfx_buffer_octets@rows+1))^00h,c,7
	movlw	-1
	movwf	((c:nd_gfx_buffer_octets@rows+2))^00h,c
	movwf	((c:nd_gfx_buffer_octets@rows+3))^00h,c
	line	24
	
l5788:
	movf	((c:nd_gfx_buffer_octets@fmt))^00h,c,w
	andlw	low(07h)
	movwf	(??_nd_gfx_buffer_octets+0+0)^00h,c
	clrf	(??_nd_gfx_buffer_octets+0+0+1)^00h,c

	movlw	low((_nd_pixfmt_bits))
	addwf	(??_nd_gfx_buffer_octets+0+0)^00h,c,w
	movwf	tblptrl
	movlw	high((_nd_pixfmt_bits))
	addwfc	(??_nd_gfx_buffer_octets+0+1)^00h,c,w
	movwf	tblptrh
	if	0	;There are less than 3 active tblptr bytes
	clrf	tblptru
	global __mediumconst
movlw	low highword(__mediumconst)
	addwfc	tblptru,f
	endif
	tblrd	*
	
	movf	tablat,w

	movwf	((c:nd_gfx_buffer_octets@bits))^00h,c
	clrf	((c:nd_gfx_buffer_octets@bits+1))^00h,c
	clrf	((c:nd_gfx_buffer_octets@bits+2))^00h,c
	clrf	((c:nd_gfx_buffer_octets@bits+3))^00h,c

	line	32
	
l5790:
	movff	(c:nd_gfx_buffer_octets@w),(c:___lmul@multiplier)
	movff	(c:nd_gfx_buffer_octets@w+1),(c:___lmul@multiplier+1)
	movlw	0
	btfsc	((c:___lmul@multiplier+1))^00h,c,7
	movlw	-1
	movwf	((c:___lmul@multiplier+2))^00h,c
	movwf	((c:___lmul@multiplier+3))^00h,c
	movff	(c:nd_gfx_buffer_octets@bits),(c:___lmul@multiplicand)
	movff	(c:nd_gfx_buffer_octets@bits+1),(c:___lmul@multiplicand+1)
	movff	(c:nd_gfx_buffer_octets@bits+2),(c:___lmul@multiplicand+2)
	movff	(c:nd_gfx_buffer_octets@bits+3),(c:___lmul@multiplicand+3)
	call	___lmul	;wreg free
	movlw	07h
	addwf	(0+?___lmul)^00h,c,w
	movwf	(??_nd_gfx_buffer_octets+0+0)^00h,c
	movlw	0
	addwfc	(1+?___lmul)^00h,c,w
	movwf	1+(??_nd_gfx_buffer_octets+0+0)^00h,c
	
	movlw	0
	addwfc	(2+?___lmul)^00h,c,w
	movwf	2+(??_nd_gfx_buffer_octets+0+0)^00h,c
	
	movlw	0
	addwfc	(3+?___lmul)^00h,c,w
	movwf	3+(??_nd_gfx_buffer_octets+0+0)^00h,c
	movlw	03h+1
	goto	u6630
u6635:
	bcf	status,0
	rrcf	(??_nd_gfx_buffer_octets+0+3)^00h,c
	rrcf	(??_nd_gfx_buffer_octets+0+2)^00h,c
	rrcf	(??_nd_gfx_buffer_octets+0+1)^00h,c
	rrcf	(??_nd_gfx_buffer_octets+0+0)^00h,c
u6630:
	decfsz	wreg
	goto	u6635
	movff	??_nd_gfx_buffer_octets+0+0,(c:nd_gfx_buffer_octets@row_octets)
	movff	??_nd_gfx_buffer_octets+0+1,(c:nd_gfx_buffer_octets@row_octets+1)
	movff	??_nd_gfx_buffer_octets+0+2,(c:nd_gfx_buffer_octets@row_octets+2)
	movff	??_nd_gfx_buffer_octets+0+3,(c:nd_gfx_buffer_octets@row_octets+3)
	line	33
	
l5792:
	movff	(c:nd_gfx_buffer_octets@row_octets),(c:___lmul@multiplier)
	movff	(c:nd_gfx_buffer_octets@row_octets+1),(c:___lmul@multiplier+1)
	movff	(c:nd_gfx_buffer_octets@row_octets+2),(c:___lmul@multiplier+2)
	movff	(c:nd_gfx_buffer_octets@row_octets+3),(c:___lmul@multiplier+3)
	movff	(c:nd_gfx_buffer_octets@rows),(c:___lmul@multiplicand)
	movff	(c:nd_gfx_buffer_octets@rows+1),(c:___lmul@multiplicand+1)
	movff	(c:nd_gfx_buffer_octets@rows+2),(c:___lmul@multiplicand+2)
	movff	(c:nd_gfx_buffer_octets@rows+3),(c:___lmul@multiplicand+3)
	call	___lmul	;wreg free
	movff	0+?___lmul,(c:?_nd_gfx_buffer_octets)
	movff	1+?___lmul,(c:?_nd_gfx_buffer_octets+1)
	movff	2+?___lmul,(c:?_nd_gfx_buffer_octets+2)
	movff	3+?___lmul,(c:?_nd_gfx_buffer_octets+3)
	
	line	34
	
l497:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_gfx_buffer_octets
	__end_of_nd_gfx_buffer_octets:
	signat	_nd_gfx_buffer_octets,20604
	global	_nd_gfx_fill_screen

;; *************** function _nd_gfx_fill_screen *****************
;; Defined at:
;;		line 230 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2  119[COMRAM] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  c               4  121[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         6       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         6       0       0       0       0       0       0
;;Total ram usage:        6 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 7
;; This function calls:
;;		_nd_gfx_fill_rect
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text29,class=CODE,space=0,reloc=2,group=0
	line	230
global __ptext29
__ptext29:
psect	text29
	file	"../../src/core/nd_gfx.c"
	line	230
	
_nd_gfx_fill_screen:
;incstack = 0
	callstack 22
	line	232
	
l6020:
	movf	((c:nd_gfx_fill_screen@g))^00h,c,w
iorwf	((c:nd_gfx_fill_screen@g+1))^00h,c,w
	btfss	status,2
	goto	u7041
	goto	u7040

u7041:
	goto	l6024
u7040:
	goto	l630
	line	233
	
l6024:
		movff	(c:nd_gfx_fill_screen@g),(c:nd_gfx_fill_rect@g)
	movff	(c:nd_gfx_fill_screen@g+1),(c:nd_gfx_fill_rect@g+1)

	movlw	high(0)
	movwf	((c:nd_gfx_fill_rect@x+1))^00h,c
	movlw	low(0)
	movwf	((c:nd_gfx_fill_rect@x))^00h,c
	movlw	high(0)
	movwf	((c:nd_gfx_fill_rect@y+1))^00h,c
	movlw	low(0)
	movwf	((c:nd_gfx_fill_rect@y))^00h,c
	lfsr	2,0Ah
	movf	((c:nd_gfx_fill_screen@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_screen@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_fill_rect@w)
	movff	postdec2,(c:nd_gfx_fill_rect@w+1)
	lfsr	2,0Ch
	movf	((c:nd_gfx_fill_screen@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_screen@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_fill_rect@h)
	movff	postdec2,(c:nd_gfx_fill_rect@h+1)
	movff	(c:nd_gfx_fill_screen@c),(c:nd_gfx_fill_rect@c)
	movff	(c:nd_gfx_fill_screen@c+1),(c:nd_gfx_fill_rect@c+1)
	movff	(c:nd_gfx_fill_screen@c+2),(c:nd_gfx_fill_rect@c+2)
	movff	(c:nd_gfx_fill_screen@c+3),(c:nd_gfx_fill_rect@c+3)
	call	_nd_gfx_fill_rect	;wreg free
	line	234
	
l630:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_gfx_fill_screen
	__end_of_nd_gfx_fill_screen:
	signat	_nd_gfx_fill_screen,8313
	global	_nd_bus_spi_setup

;; *************** function _nd_bus_spi_setup *****************
;; Defined at:
;;		line 240 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2    2[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  cfg             2    4[COMRAM] PTR const struct .
;;		 -> setup@spi(14), 
;;  dc              2    6[COMRAM] short 
;;  rst             2    8[COMRAM] short 
;;  bl              2   10[COMRAM] short 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 3F/1
;;		On exit  : 3F/1
;;		Unchanged: 3F/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        10       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        10       0       0       0       0       0       0
;;Total ram usage:       10 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_bus_clear
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text30,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_bus.c"
	line	240
global __ptext30
__ptext30:
psect	text30
	file	"../../src/core/nd_bus.c"
	line	240
	
_nd_bus_spi_setup:
;incstack = 0
	callstack 28
	line	243
	
l5922:; BSR set to: 1

	movf	((c:nd_bus_spi_setup@bus))^00h,c,w
iorwf	((c:nd_bus_spi_setup@bus+1))^00h,c,w
	btfsc	status,2
	goto	u6871
	goto	u6870

u6871:
	goto	l317
u6870:
	
l5924:; BSR set to: 1

	movf	((c:nd_bus_spi_setup@cfg))^00h,c,w
iorwf	((c:nd_bus_spi_setup@cfg+1))^00h,c,w
	btfss	status,2
	goto	u6881
	goto	u6880

u6881:
	goto	l5926
u6880:
	goto	l317
	line	244
	
l5926:; BSR set to: 1

		movff	(c:nd_bus_spi_setup@bus),(c:bus_clear@bus)
	movff	(c:nd_bus_spi_setup@bus+1),(c:bus_clear@bus+1)

	call	_bus_clear	;wreg free
	line	245
	
l5928:; BSR set to: 1

	movff	(c:nd_bus_spi_setup@bus),fsr2l
	movff	(c:nd_bus_spi_setup@bus+1),fsr2h
	movlw	low(_SPI_VT)
	movwf	postinc2,c
	movlw	high(_SPI_VT)
	movwf	postdec2,c
	line	246
	
l5930:; BSR set to: 1

	lfsr	2,02h
	movf	((c:nd_bus_spi_setup@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_spi_setup@bus+1))^00h,c,w
	addwfc	fsr2h
	clrf	indf2
	line	247
	
l5932:; BSR set to: 1

	movff	(c:nd_bus_spi_setup@cfg),fsr2l
	movff	(c:nd_bus_spi_setup@cfg+1),fsr2h
	lfsr	1,09h
	movf	((c:nd_bus_spi_setup@bus))^00h,c,w
	addwf	fsr1l
	movf	((c:nd_bus_spi_setup@bus+1))^00h,c,w
	addwfc	fsr1h
	movlw	14-1
u6891:
	movff	plusw2,plusw1
	decf	wreg
	bc	u6891

	line	248
	
l5934:; BSR set to: 1

	lfsr	2,03h
	movf	((c:nd_bus_spi_setup@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_spi_setup@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_bus_spi_setup@dc),postinc2
	movff	(c:nd_bus_spi_setup@dc+1),postdec2
	line	249
	
l5936:; BSR set to: 1

	lfsr	2,05h
	movf	((c:nd_bus_spi_setup@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_spi_setup@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_bus_spi_setup@rst),postinc2
	movff	(c:nd_bus_spi_setup@rst+1),postdec2
	line	250
	
l5938:; BSR set to: 1

	lfsr	2,07h
	movf	((c:nd_bus_spi_setup@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_bus_spi_setup@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:nd_bus_spi_setup@bl),postinc2
	movff	(c:nd_bus_spi_setup@bl+1),postdec2
	line	252
	
l317:; BSR set to: 1

	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_spi_setup
	__end_of_nd_bus_spi_setup:
	signat	_nd_bus_spi_setup,20601
	global	_bus_clear

;; *************** function _bus_clear *****************
;; Defined at:
;;		line 232 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2    0[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 3F/1
;;		On exit  : 3F/1
;;		Unchanged: 3F/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_bus_spi_setup
;; This function uses a non-reentrant model
;;
psect	text31,class=CODE,space=0,reloc=2,group=0
	line	232
global __ptext31
__ptext31:
psect	text31
	file	"../../src/core/nd_bus.c"
	line	232
	
_bus_clear:; BSR set to: 1

;incstack = 0
	callstack 28
	line	234
	
l5762:; BSR set to: 1

	lfsr	2,03h
	movf	((c:bus_clear@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:bus_clear@bus+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(-1)
	movwf	postinc2,c
	movlw	high(-1)
	movwf	postdec2,c
	line	235
	lfsr	2,05h
	movf	((c:bus_clear@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:bus_clear@bus+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(-1)
	movwf	postinc2,c
	movlw	high(-1)
	movwf	postdec2,c
	line	236
	lfsr	2,07h
	movf	((c:bus_clear@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:bus_clear@bus+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(-1)
	movwf	postinc2,c
	movlw	high(-1)
	movwf	postdec2,c
	line	237
	lfsr	2,030h
	movf	((c:bus_clear@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:bus_clear@bus+1))^00h,c,w
	addwfc	fsr2h
	clrf	postinc2
	clrf	postdec2
	line	238
	
l311:; BSR set to: 1

	return	;funcret
	callstack 0
GLOBAL	__end_of_bus_clear
	__end_of_bus_clear:
	signat	_bus_clear,4217
	global	_nd_bus_select

;; *************** function _nd_bus_select *****************
;; Defined at:
;;		line 321 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   11[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  selected        1   13[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_i2c_select
;;		_par_select
;;		_spi_select
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text32,class=CODE,space=0,reloc=2,group=0
	line	321
global __ptext32
__ptext32:
psect	text32
	file	"../../src/core/nd_bus.c"
	line	321
	
_nd_bus_select:; BSR set to: 1

;incstack = 0
	callstack 27
	line	323
	
l5950:
	movf	((c:nd_bus_select@bus))^00h,c,w
iorwf	((c:nd_bus_select@bus+1))^00h,c,w
	btfsc	status,2
	goto	u6931
	goto	u6930

u6931:
	goto	l371
u6930:
	
l5952:
	movff	(c:nd_bus_select@bus),fsr2l
	movff	(c:nd_bus_select@bus+1),fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfsc	status,2
	goto	u6941
	goto	u6940

u6941:
	goto	l371
u6940:
	
l5954:
		movff	(c:nd_bus_select@bus),(c:par_select@bus)
	movff	(c:nd_bus_select@bus+1),(c:par_select@bus+1)

	movff	(c:nd_bus_select@selected),(c:par_select@selected)
	movff	(c:nd_bus_select@bus),fsr2l
	movff	(c:nd_bus_select@bus+1),fsr2h
	movff	postinc2,??_nd_bus_select+0+0
	movff	postdec2,??_nd_bus_select+0+0+1
	movlw	0Ah
	addwf	(??_nd_bus_select+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_bus_select+0+1)^00h,c
	movff	??_nd_bus_select+0+0,tblptrl
	movff	??_nd_bus_select+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u6958
	goto	u6959
u6958:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u6959:
	line	324
	
l371:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_select
	__end_of_nd_bus_select:
	signat	_nd_bus_select,8313
	global	_spi_select
	global	_i2c_select
	global	_par_select

;; *************** function _par_select *****************
;; Defined at:
;;		line 186 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2    6[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  selected        1    8[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_write
;; This function is called by:
;;		_nd_bus_select
;; This function uses a non-reentrant model
;;
psect	text33,class=CODE,space=0,reloc=2,group=0
	line	186
global __ptext33
__ptext33:
psect	text33
	file	"../../src/core/nd_bus.c"
	line	186
	
_par_select:
;incstack = 0
	callstack 27
	line	188
	
l5758:
	lfsr	2,02Dh
	movf	((c:par_select@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_select@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6550
incf	postinc2,w
	btfsc	status,2
	goto	u6551
	goto	u6550

u6551:
	goto	l289
u6550:
	line	189
	
l5760:
	lfsr	2,02Dh
	movf	((c:par_select@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_select@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movf	((c:par_select@selected))^00h,c,w
	btfsc	status,2
	goto	u6561
	goto	u6560
u6561:
	movlw	1
	goto	u6570
u6560:
	movlw	0
u6570:
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	190
	
l289:
	return	;funcret
	callstack 0
GLOBAL	__end_of_par_select
	__end_of_par_select:
	signat	_par_select,8313

;; *************** function _i2c_select *****************
;; Defined at:
;;		line 109 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2    6[COMRAM] PTR struct nd_bus
;;  selected        1    8[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		None
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         3       0       0       0       0       0       0
;;Total ram usage:        3 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_bus_select
;; This function uses a non-reentrant model
;;
psect	text34,class=CODE,space=0,reloc=2,group=0
	line	109
global __ptext34
__ptext34:
psect	text34
	file	"../../src/core/nd_bus.c"
	line	109
	
_i2c_select:
;incstack = 0
	callstack 28
	line	113
	
l251:
	return	;funcret
	callstack 0
GLOBAL	__end_of_i2c_select
	__end_of_i2c_select:
	signat	_i2c_select,8313

;; *************** function _spi_select *****************
;; Defined at:
;;		line 40 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2    6[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  selected        1    8[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_write
;; This function is called by:
;;		_nd_bus_select
;; This function uses a non-reentrant model
;;
psect	text35,class=CODE,space=0,reloc=2,group=0
	line	40
global __ptext35
__ptext35:
psect	text35
	file	"../../src/core/nd_bus.c"
	line	40
	
_spi_select:
;incstack = 0
	callstack 27
	line	48
	
l5730:
	lfsr	2,0Fh
	movf	((c:spi_select@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_select@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6480
incf	postinc2,w
	btfsc	status,2
	goto	u6481
	goto	u6480

u6481:
	goto	l226
u6480:
	line	49
	
l5732:
	lfsr	2,0Fh
	movf	((c:spi_select@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_select@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movf	((c:spi_select@selected))^00h,c,w
	btfsc	status,2
	goto	u6491
	goto	u6490
u6491:
	movlw	1
	goto	u6500
u6490:
	movlw	0
u6500:
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	50
	
l226:
	return	;funcret
	callstack 0
GLOBAL	__end_of_spi_select
	__end_of_spi_select:
	signat	_spi_select,8313
	global	_nd_bus_begin

;; *************** function _nd_bus_begin *****************
;; Defined at:
;;		line 284 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   14[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 3F/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 3
;; This function calls:
;;		_i2c_begin
;;		_par_begin
;;		_spi_begin
;; This function is called by:
;;		_setup
;; This function uses a non-reentrant model
;;
psect	text36,class=CODE,space=0,reloc=2,group=0
	line	284
global __ptext36
__ptext36:
psect	text36
	file	"../../src/core/nd_bus.c"
	line	284
	
_nd_bus_begin:
;incstack = 0
	callstack 26
	line	286
	
l5942:; BSR set to: 1

	movf	((c:nd_bus_begin@bus))^00h,c,w
iorwf	((c:nd_bus_begin@bus+1))^00h,c,w
	btfsc	status,2
	goto	u6901
	goto	u6900

u6901:
	goto	l340
u6900:
	
l5944:; BSR set to: 1

	movff	(c:nd_bus_begin@bus),fsr2l
	movff	(c:nd_bus_begin@bus+1),fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u6911
	goto	u6910

u6911:
	goto	l5946
u6910:
	goto	l340
	line	287
	
l5946:; BSR set to: 1

;	Return value of _nd_bus_begin is never used
		movff	(c:nd_bus_begin@bus),(c:par_begin@bus)
	movff	(c:nd_bus_begin@bus+1),(c:par_begin@bus+1)

	movff	(c:nd_bus_begin@bus),fsr2l
	movff	(c:nd_bus_begin@bus+1),fsr2h
	movff	postinc2,tblptrl
	movff	postdec2,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u6928
	goto	u6929
u6928:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u6929:
	line	288
	
l340:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_begin
	__end_of_nd_bus_begin:
	signat	_nd_bus_begin,4217
	global	_spi_begin
	global	_i2c_begin
	global	_par_begin

;; *************** function _par_begin *****************
;; Defined at:
;;		line 164 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   10[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 3E/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_config
;;		_nd_hal_gpio_write
;;		_nd_hal_par_init
;; This function is called by:
;;		_nd_bus_begin
;; This function uses a non-reentrant model
;;
psect	text37,class=CODE,space=0,reloc=2,group=0
	line	164
global __ptext37
__ptext37:
psect	text37
	file	"../../src/core/nd_bus.c"
	line	164
	
_par_begin:
;incstack = 0
	callstack 27
	line	166
	
l5742:
	lfsr	2,03h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6520
incf	postinc2,w
	btfsc	status,2
	goto	u6521
	goto	u6520

u6521:
	goto	l5746
u6520:
	line	167
	
l5744:
	lfsr	2,03h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	168
	lfsr	2,03h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	170
	
l5746:
	lfsr	2,05h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6530
incf	postinc2,w
	btfsc	status,2
	goto	u6531
	goto	u6530

u6531:
	goto	l5750
u6530:
	line	171
	
l5748:
	lfsr	2,05h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	172
	lfsr	2,05h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	174
	
l5750:
	lfsr	2,07h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6540
incf	postinc2,w
	btfsc	status,2
	goto	u6541
	goto	u6540

u6541:
	goto	l5754
u6540:
	line	175
	
l5752:
	lfsr	2,07h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	176
	lfsr	2,07h
	movf	((c:par_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	178
	
l5754:
	movlw	low(09h)
	addwf	((c:par_begin@bus))^00h,c,w
	movwf	((c:nd_hal_par_init@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:par_begin@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_par_init@cfg))^00h,c
	call	_nd_hal_par_init	;wreg free
	line	179
	
l282:
	return	;funcret
	callstack 0
GLOBAL	__end_of_par_begin
	__end_of_par_begin:
	signat	_par_begin,4217

;; *************** function _i2c_begin *****************
;; Defined at:
;;		line 95 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   10[COMRAM] PTR struct nd_bus
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 3E/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_config
;;		_nd_hal_gpio_write
;;		_nd_hal_i2c_init
;; This function is called by:
;;		_nd_bus_begin
;; This function uses a non-reentrant model
;;
psect	text38,class=CODE,space=0,reloc=2,group=0
	line	95
global __ptext38
__ptext38:
psect	text38
	file	"../../src/core/nd_bus.c"
	line	95
	
_i2c_begin:
;incstack = 0
	callstack 27
	line	97
	
l5734:
	lfsr	2,05h
	movf	((c:i2c_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:i2c_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6510
incf	postinc2,w
	btfsc	status,2
	goto	u6511
	goto	u6510

u6511:
	goto	l5738
u6510:
	line	98
	
l5736:
	lfsr	2,05h
	movf	((c:i2c_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:i2c_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	99
	lfsr	2,05h
	movf	((c:i2c_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:i2c_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	101
	
l5738:
	movlw	low(09h)
	addwf	((c:i2c_begin@bus))^00h,c,w
	movwf	((c:nd_hal_i2c_init@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:i2c_begin@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_i2c_init@cfg))^00h,c
	call	_nd_hal_i2c_init	;wreg free
	line	102
	
l245:
	return	;funcret
	callstack 0
GLOBAL	__end_of_i2c_begin
	__end_of_i2c_begin:
	signat	_i2c_begin,4217

;; *************** function _spi_begin *****************
;; Defined at:
;;		line 14 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   10[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 3E/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_nd_hal_gpio_config
;;		_nd_hal_gpio_write
;;		_nd_hal_spi_init
;; This function is called by:
;;		_nd_bus_begin
;; This function uses a non-reentrant model
;;
psect	text39,class=CODE,space=0,reloc=2,group=0
	line	14
global __ptext39
__ptext39:
psect	text39
	file	"../../src/core/nd_bus.c"
	line	14
	
_spi_begin:
;incstack = 0
	callstack 26
	line	16
	
l5712:
	lfsr	2,03h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6440
incf	postinc2,w
	btfsc	status,2
	goto	u6441
	goto	u6440

u6441:
	goto	l5716
u6440:
	line	17
	
l5714:
	lfsr	2,03h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	18
	lfsr	2,03h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	20
	
l5716:
	lfsr	2,05h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6450
incf	postinc2,w
	btfsc	status,2
	goto	u6451
	goto	u6450

u6451:
	goto	l5720
u6450:
	line	21
	
l5718:
	lfsr	2,05h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	22
	lfsr	2,05h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	24
	
l5720:
	lfsr	2,07h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6460
incf	postinc2,w
	btfsc	status,2
	goto	u6461
	goto	u6460

u6461:
	goto	l5724
u6460:
	line	25
	
l5722:
	lfsr	2,07h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	26
	lfsr	2,07h
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	28
	
l5724:
	lfsr	2,0Fh
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6470
incf	postinc2,w
	btfsc	status,2
	goto	u6471
	goto	u6470

u6471:
	goto	l218
u6470:
	line	29
	
l5726:
	lfsr	2,0Fh
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	30
	lfsr	2,0Fh
	movf	((c:spi_begin@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_begin@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	31
	
l218:
	line	32
	movlw	low(09h)
	addwf	((c:spi_begin@bus))^00h,c,w
	movwf	((c:nd_hal_spi_init@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:spi_begin@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_spi_init@cfg))^00h,c
	call	_nd_hal_spi_init	;wreg free
	line	33
	
l219:
	return	;funcret
	callstack 0
GLOBAL	__end_of_spi_begin
	__end_of_spi_begin:
	signat	_spi_begin,4217
	global	_nd_hal_spi_init

;; *************** function _nd_hal_spi_init *****************
;; Defined at:
;;		line 125 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  cfg             2    6[COMRAM] PTR const struct .
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_config
;;		_nd_hal_gpio_write
;; This function is called by:
;;		_spi_begin
;; This function uses a non-reentrant model
;;
psect	text40,class=CODE,space=0,reloc=2,group=0
	file	"nd_hal_pic.c"
	line	125
global __ptext40
__ptext40:
psect	text40
	file	"nd_hal_pic.c"
	line	125
	
_nd_hal_spi_init:
;incstack = 0
	callstack 26
	line	127
	
l5584:
	movf	((c:nd_hal_spi_init@cfg))^00h,c,w
iorwf	((c:nd_hal_spi_init@cfg+1))^00h,c,w
	btfss	status,2
	goto	u6241
	goto	u6240

u6241:
	goto	l5590
u6240:
	
l5586:
	movlw	(-1)&0ffh
	goto	l110
	line	128
	
l5590:
	movff	(c:nd_hal_spi_init@cfg),fsr2l
	movff	(c:nd_hal_spi_init@cfg+1),fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	129
	lfsr	2,02h
	movf	((c:nd_hal_spi_init@cfg))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_hal_spi_init@cfg+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(02h)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	line	130
	
l5592:
	lfsr	2,04h
	movf	((c:nd_hal_spi_init@cfg))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_hal_spi_init@cfg+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u6250
incf	postinc2,w
	btfsc	status,2
	goto	u6251
	goto	u6250

u6251:
	goto	l111
u6250:
	
l5594:
	lfsr	2,04h
	movf	((c:nd_hal_spi_init@cfg))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_hal_spi_init@cfg+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_config@pin)
	movff	postdec2,(c:nd_hal_gpio_config@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_config@mode))^00h,c
	call	_nd_hal_gpio_config	;wreg free
	
l111:
	line	131
	movff	(c:nd_hal_spi_init@cfg),fsr2l
	movff	(c:nd_hal_spi_init@cfg+1),fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	132
	
l5596:
	movlw	(0)&0ffh
	line	133
	
l110:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_spi_init
	__end_of_nd_hal_spi_init:
	signat	_nd_hal_spi_init,4217
	global	_nd_hal_par_init

;; *************** function _nd_hal_par_init *****************
;; Defined at:
;;		line 201 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  cfg             2    0[COMRAM] PTR const struct .
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_par_begin
;; This function uses a non-reentrant model
;;
psect	text41,class=CODE,space=0,reloc=2,group=0
	line	201
global __ptext41
__ptext41:
psect	text41
	file	"nd_hal_pic.c"
	line	201
	
_nd_hal_par_init:
;incstack = 0
	callstack 27
	
l5604:
	movlw	(-4)&0ffh
	
l159:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_par_init
	__end_of_nd_hal_par_init:
	signat	_nd_hal_par_init,4217
	global	_nd_hal_i2c_init

;; *************** function _nd_hal_i2c_init *****************
;; Defined at:
;;		line 193 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  cfg             2    0[COMRAM] PTR const struct .
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_i2c_begin
;; This function uses a non-reentrant model
;;
psect	text42,class=CODE,space=0,reloc=2,group=0
	line	193
global __ptext42
__ptext42:
psect	text42
	file	"nd_hal_pic.c"
	line	193
	
_nd_hal_i2c_init:
;incstack = 0
	callstack 27
	
l5600:
	movlw	(-4)&0ffh
	
l147:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_i2c_init
	__end_of_nd_hal_i2c_init:
	signat	_nd_hal_i2c_init,4217
	global	_nd_hal_gpio_config

;; *************** function _nd_hal_gpio_config *****************
;; Defined at:
;;		line 41 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  pin             2    0[COMRAM] short 
;;  mode            1    2[COMRAM] enum E60
;; Auto vars:     Size  Location     Type
;;  mask            1    5[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         6       0       0       0       0       0       0
;;Total ram usage:        6 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_hal_spi_init
;;		_spi_begin
;;		_i2c_begin
;;		_par_begin
;; This function uses a non-reentrant model
;;
psect	text43,class=CODE,space=0,reloc=2,group=0
	line	41
global __ptext43
__ptext43:
psect	text43
	file	"nd_hal_pic.c"
	line	41
	
_nd_hal_gpio_config:
;incstack = 0
	callstack 26
	line	44
	
l5388:
	movff	(c:nd_hal_gpio_config@pin),??_nd_hal_gpio_config+0+0
	movlw	07h
	andwf	(??_nd_hal_gpio_config+0+0)^00h,c
	movlw	(01h)&0ffh
	movwf	(??_nd_hal_gpio_config+1+0)^00h,c
	incf	(??_nd_hal_gpio_config+0+0)^00h,c
	goto	u5904
u5905:
	bcf	status,0
	rlcf	((??_nd_hal_gpio_config+1+0))^00h,c
u5904:
	decfsz	(??_nd_hal_gpio_config+0+0)^00h,c
	goto	u5905
	movf	((??_nd_hal_gpio_config+1+0))^00h,c,w
	movwf	((c:nd_hal_gpio_config@mask))^00h,c
	line	50
		movlw	2
	xorwf	((c:nd_hal_gpio_config@mode))^00h,c,w
	btfss	status,2
	goto	u5911
	goto	u5910

u5911:
	goto	l5396
u5910:
	line	51
	
l5390:
	movff	(c:nd_hal_gpio_config@pin),??_nd_hal_gpio_config+0+0
	movff	(c:nd_hal_gpio_config@pin+1),??_nd_hal_gpio_config+0+0+1
	rlcf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_config+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_config+0+0)^00h,c
	rlcf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_config+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_config+0+0)^00h,c
	rlcf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_config+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_config+0+0)^00h,c
	movf	(??_nd_hal_gpio_config+0+0)^00h,c,w
iorwf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	btfss	status,2
	goto	u5921
	goto	u5920

u5921:
	goto	l5394
u5920:
	
l5392:
	movf	((c:nd_hal_gpio_config@mask))^00h,c,w
	xorlw	0ffh
	andwf	((c:3987))^0f00h,c	;volatile
	goto	l75
	line	52
	
l5394:
	movf	((c:nd_hal_gpio_config@mask))^00h,c,w
	xorlw	0ffh
	andwf	((c:3988))^0f00h,c	;volatile
	goto	l75
	line	54
	
l5396:
	movff	(c:nd_hal_gpio_config@pin),??_nd_hal_gpio_config+0+0
	movff	(c:nd_hal_gpio_config@pin+1),??_nd_hal_gpio_config+0+0+1
	rlcf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_config+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_config+0+0)^00h,c
	rlcf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_config+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_config+0+0)^00h,c
	rlcf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_config+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_config+0+0)^00h,c
	movf	(??_nd_hal_gpio_config+0+0)^00h,c,w
iorwf	(??_nd_hal_gpio_config+0+1)^00h,c,w
	btfss	status,2
	goto	u5931
	goto	u5930

u5931:
	goto	l5400
u5930:
	
l5398:
	movf	((c:nd_hal_gpio_config@mask))^00h,c,w	;volatile
	iorwf	((c:3987))^0f00h,c	;volatile
	goto	l75
	line	55
	
l5400:
	movf	((c:nd_hal_gpio_config@mask))^00h,c,w	;volatile
	iorwf	((c:3988))^0f00h,c	;volatile
	line	60
	
l75:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_gpio_config
	__end_of_nd_hal_gpio_config:
	signat	_nd_hal_gpio_config,8313
	global	_loop

;; *************** function _loop *****************
;; Defined at:
;;		line 79 in file "demo.c"
;; Parameters:    Size  Location     Type
;;		None
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         0       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         0       0       0       0       0       0       0
;;Total ram usage:        0 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 7
;; This function calls:
;;		_nd_gfx_fill_rect
;;		_nd_hal_delay_ms
;; This function is called by:
;;		_main
;; This function uses a non-reentrant model
;;
psect	text44,class=CODE,space=0,reloc=2,group=0
	file	"demo.c"
	line	79
global __ptext44
__ptext44:
psect	text44
	file	"demo.c"
	line	79
	
_loop:
;incstack = 0
	callstack 23
	line	84
	
l6128:
		movlw	low(_gfx)
	movwf	((c:nd_gfx_fill_rect@g))^00h,c
	movlw	high(_gfx)
	movwf	((c:nd_gfx_fill_rect@g+1))^00h,c

	movlw	high(0Ah)
	movwf	((c:nd_gfx_fill_rect@x+1))^00h,c
	movlw	low(0Ah)
	movwf	((c:nd_gfx_fill_rect@x))^00h,c
	movlw	high(050h)
	movwf	((c:nd_gfx_fill_rect@y+1))^00h,c
	movlw	low(050h)
	movwf	((c:nd_gfx_fill_rect@y))^00h,c
	movff	(c:loop@n),(c:nd_gfx_fill_rect@w)
	clrf	((c:nd_gfx_fill_rect@w+1))^00h,c
	movlw	high(0Ch)
	movwf	((c:nd_gfx_fill_rect@h+1))^00h,c
	movlw	low(0Ch)
	movwf	((c:nd_gfx_fill_rect@h))^00h,c
	movlw	low(0FF0000h)
	movwf	((c:nd_gfx_fill_rect@c))^00h,c
	movlw	high(0FF0000h)
	movwf	((c:nd_gfx_fill_rect@c+1))^00h,c
	movlw	low highword(0FF0000h)
	movwf	((c:nd_gfx_fill_rect@c+2))^00h,c
	movlw	high highword(0FF0000h)
	movwf	((c:nd_gfx_fill_rect@c+3))^00h,c
	call	_nd_gfx_fill_rect	;wreg free
	line	85
	
l6130:
	incf	((c:loop@n))^00h,c
		movlw	065h-1
	cpfsgt	((c:loop@n))^00h,c
	goto	u7161
	goto	u7160

u7161:
	goto	l6136
u7160:
	line	86
	
l6132:
	clrf	((c:loop@n))^00h,c
	line	87
	
l6134:
		movlw	low(_gfx)
	movwf	((c:nd_gfx_fill_rect@g))^00h,c
	movlw	high(_gfx)
	movwf	((c:nd_gfx_fill_rect@g+1))^00h,c

	movlw	high(0Ah)
	movwf	((c:nd_gfx_fill_rect@x+1))^00h,c
	movlw	low(0Ah)
	movwf	((c:nd_gfx_fill_rect@x))^00h,c
	movlw	high(050h)
	movwf	((c:nd_gfx_fill_rect@y+1))^00h,c
	movlw	low(050h)
	movwf	((c:nd_gfx_fill_rect@y))^00h,c
	movlw	high(064h)
	movwf	((c:nd_gfx_fill_rect@w+1))^00h,c
	movlw	low(064h)
	movwf	((c:nd_gfx_fill_rect@w))^00h,c
	movlw	high(0Ch)
	movwf	((c:nd_gfx_fill_rect@h+1))^00h,c
	movlw	low(0Ch)
	movwf	((c:nd_gfx_fill_rect@h))^00h,c
	movlw	low(0)
	movwf	((c:nd_gfx_fill_rect@c))^00h,c
	movlw	high(0)
	movwf	((c:nd_gfx_fill_rect@c+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_gfx_fill_rect@c+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_gfx_fill_rect@c+3))^00h,c
	call	_nd_gfx_fill_rect	;wreg free
	line	89
	
l6136:
	movlw	high(032h)
	movwf	((c:nd_hal_delay_ms@ms+1))^00h,c
	movlw	low(032h)
	movwf	((c:nd_hal_delay_ms@ms))^00h,c
	call	_nd_hal_delay_ms	;wreg free
	line	90
	
l50:
	return	;funcret
	callstack 0
GLOBAL	__end_of_loop
	__end_of_loop:
	signat	_loop,89
	global	_nd_hal_delay_ms

;; *************** function _nd_hal_delay_ms *****************
;; Defined at:
;;		line 110 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  ms              2    2[COMRAM] unsigned short 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_delay_us
;; This function is called by:
;;		_loop
;;		_nd_bus_reset_pulse
;;		_nd_panel_run_init
;;		_st77_set_sleep
;; This function uses a non-reentrant model
;;
psect	text45,class=CODE,space=0,reloc=2,group=0
	file	"nd_hal_pic.c"
	line	110
global __ptext45
__ptext45:
psect	text45
	file	"nd_hal_pic.c"
	line	110
	
_nd_hal_delay_ms:
;incstack = 0
	callstack 24
	line	112
	
l5168:
	goto	l5174
	
l5170:
	movlw	high(03E8h)
	movwf	((c:nd_hal_delay_us@us+1))^00h,c
	movlw	low(03E8h)
	movwf	((c:nd_hal_delay_us@us))^00h,c
	call	_nd_hal_delay_us	;wreg free
	
l5172:
	movlw	low(01h)
	movlb	0	; () banked
	addwf	((_g_ticks))&0ffh
	movlw	0
	addwfc	((_g_ticks+1))&0ffh
	addwfc	((_g_ticks+2))&0ffh
	addwfc	((_g_ticks+3))&0ffh
	
l5174:
	decf	((c:nd_hal_delay_ms@ms))^00h,c
	btfss	status,0
	decf	((c:nd_hal_delay_ms@ms+1))^00h,c
		incf	((c:nd_hal_delay_ms@ms))^00h,c,w
	bnz	u5481
	incf	((c:nd_hal_delay_ms@ms+1))^00h,c,w
	btfss	status,2
	goto	u5481
	goto	u5480

u5481:
	goto	l5170
u5480:
	line	113
	
l103:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_delay_ms
	__end_of_nd_hal_delay_ms:
	signat	_nd_hal_delay_ms,4217
	global	_nd_hal_delay_us

;; *************** function _nd_hal_delay_us *****************
;; Defined at:
;;		line 99 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  us              2    0[COMRAM] unsigned short 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         2       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         2       0       0       0       0       0       0
;;Total ram usage:        2 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_hal_delay_ms
;; This function uses a non-reentrant model
;;
psect	text46,class=CODE,space=0,reloc=2,group=0
	line	99
global __ptext46
__ptext46:
psect	text46
	file	"nd_hal_pic.c"
	line	99
	
_nd_hal_delay_us:
;incstack = 0
	callstack 24
	line	104
	
l5020:
	goto	l5022
	
l95:
		asmopt push
	asmopt off
	nop2	;2 cycle nop
	asmopt pop

	
l5022:
	decf	((c:nd_hal_delay_us@us))^00h,c
	btfss	status,0
	decf	((c:nd_hal_delay_us@us+1))^00h,c
		incf	((c:nd_hal_delay_us@us))^00h,c,w
	bnz	u5271
	incf	((c:nd_hal_delay_us@us+1))^00h,c,w
	btfss	status,2
	goto	u5271
	goto	u5270

u5271:
	goto	l95
u5270:
	line	108
	
l97:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_delay_us
	__end_of_nd_hal_delay_us:
	signat	_nd_hal_delay_us,4217
	global	_nd_gfx_fill_rect

;; *************** function _nd_gfx_fill_rect *****************
;; Defined at:
;;		line 187 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2   98[COMRAM] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  x               2  100[COMRAM] short 
;;  y               2  102[COMRAM] short 
;;  w               2  104[COMRAM] short 
;;  h               2  106[COMRAM] short 
;;  c               4  108[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  p               2    8[BANK0 ] PTR struct nd_panel
;;		 -> panel(29), 
;;  y1              2   12[BANK0 ] short 
;;  x1              2   10[BANK0 ] short 
;;  ix              2    6[BANK0 ] short 
;;  iy              2    4[BANK0 ] short 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr0l, fsr0h, fsr1l, fsr1h, fsr1l, fsr1h, fsr2l, fsr2h, bsr, status,2, status,0, pcl, pclath, pclatu, btemp, btemp+1, btemp+2, btemp+3, btemp+4, btemp+5, btemp+6, btemp+7, btemp+8, btemp+9, btemp+10, btemp+11, btemp+12, btemp+13, btemp+14, btemp+15, btemp+16, btemp+17, btemp+18, btemp+19, btemp+20, btemp+21, btemp+22, btemp+23, btemp+24, btemp+25, btemp+26, btemp+27, btemp+28, btemp+29, btemp+30, btemp+31, tosl, structret, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        14       0       0       0       0       0       0
;;      Locals:         0      14       0       0       0       0       0
;;      Temps:          7       0       0       0       0       0       0
;;      Totals:        21      14       0       0       0       0       0
;;Total ram usage:       35 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 6
;; This function calls:
;;		___lmul
;;		_buf_pixel
;;		_mark_dirty
;;		_st77_fill_pixels
;;		_st77_set_window
;; This function is called by:
;;		_loop
;;		_nd_gfx_fill_screen
;;		_draw_scaled
;; This function uses a non-reentrant model
;;
psect	text47,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_gfx.c"
	line	187
global __ptext47
__ptext47:
psect	text47
	file	"../../src/core/nd_gfx.c"
	line	187
	
_nd_gfx_fill_rect:
;incstack = 0
	callstack 20
	line	192
	
l5326:
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
iorwf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	btfsc	status,2
	goto	u5711
	goto	u5710

u5711:
	goto	l607
u5710:
	
l5328:
	btfsc	((c:nd_gfx_fill_rect@w+1))^00h,c,7
	goto	u5721
	movf	((c:nd_gfx_fill_rect@w+1))^00h,c,w
	bnz	u5720
	decf	((c:nd_gfx_fill_rect@w))^00h,c,w
	btfss	status,0
	goto	u5721
	goto	u5720

u5721:
	goto	l607
u5720:
	
l5330:
	btfsc	((c:nd_gfx_fill_rect@h+1))^00h,c,7
	goto	u5730
	movf	((c:nd_gfx_fill_rect@h+1))^00h,c,w
	bnz	u5731
	decf	((c:nd_gfx_fill_rect@h))^00h,c,w
	btfsc	status,0
	goto	u5731
	goto	u5730

u5731:
	goto	l5332
u5730:
	goto	l607
	line	196
	
l5332:
	movf	((c:nd_gfx_fill_rect@w))^00h,c,w
	addwf	((c:nd_gfx_fill_rect@x))^00h,c,w
	movlb	0	; () banked
	movwf	((nd_gfx_fill_rect@x1))&0ffh
	movf	((c:nd_gfx_fill_rect@w+1))^00h,c,w
	addwfc	((c:nd_gfx_fill_rect@x+1))^00h,c,w
	movwf	1+((nd_gfx_fill_rect@x1))&0ffh
	line	197
	movf	((c:nd_gfx_fill_rect@h))^00h,c,w
	addwf	((c:nd_gfx_fill_rect@y))^00h,c,w
	movwf	((nd_gfx_fill_rect@y1))&0ffh
	movf	((c:nd_gfx_fill_rect@h+1))^00h,c,w
	addwfc	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	movwf	1+((nd_gfx_fill_rect@y1))&0ffh
	line	198
	
l5334:; BSR set to: 0

	lfsr	2,012h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
		movf	postinc2,w
	subwf	((c:nd_gfx_fill_rect@x))^00h,c,w
	movf	((c:nd_gfx_fill_rect@x+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+2+0)^00h,c
	movf	postinc2,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	btfsc	status,0
	goto	u5741
	goto	u5740

u5741:
	goto	l608
u5740:
	
l5336:; BSR set to: 0

	lfsr	2,012h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_fill_rect@x)
	movff	postdec2,(c:nd_gfx_fill_rect@x+1)
	
l608:; BSR set to: 0

	line	199
	lfsr	2,014h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
		movf	postinc2,w
	subwf	((c:nd_gfx_fill_rect@y))^00h,c,w
	movf	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+2+0)^00h,c
	movf	postinc2,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	btfsc	status,0
	goto	u5751
	goto	u5750

u5751:
	goto	l609
u5750:
	
l5338:; BSR set to: 0

	lfsr	2,014h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_fill_rect@y)
	movff	postdec2,(c:nd_gfx_fill_rect@y+1)
	
l609:; BSR set to: 0

	line	200
	lfsr	2,016h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	lfsr	2,012h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+2+0
	movff	postdec2,??_nd_gfx_fill_rect+2+0+1
	movf	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	addwf	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	movwf	(??_nd_gfx_fill_rect+4+0)^00h,c
	movf	(??_nd_gfx_fill_rect+0+1)^00h,c,w
	addwfc	(??_nd_gfx_fill_rect+2+1)^00h,c,w
	movwf	1+(??_nd_gfx_fill_rect+4+0)^00h,c
		movf	((nd_gfx_fill_rect@x1))&0ffh,w
	subwf	(??_nd_gfx_fill_rect+4+0)^00h,c,w
	movf	(??_nd_gfx_fill_rect+4+1)^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+6+0)^00h,c
	movf	((nd_gfx_fill_rect@x1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+6+0)^00h,c,w
	btfsc	status,0
	goto	u5761
	goto	u5760

u5761:
	goto	l610
u5760:
	
l5340:; BSR set to: 0

	lfsr	2,016h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	lfsr	2,012h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+2+0
	movff	postdec2,??_nd_gfx_fill_rect+2+0+1
	movf	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	addwf	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	movwf	((nd_gfx_fill_rect@x1))&0ffh
	movf	(??_nd_gfx_fill_rect+0+1)^00h,c,w
	addwfc	(??_nd_gfx_fill_rect+2+1)^00h,c,w
	movwf	1+((nd_gfx_fill_rect@x1))&0ffh
	
l610:; BSR set to: 0

	line	201
	lfsr	2,018h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	lfsr	2,014h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+2+0
	movff	postdec2,??_nd_gfx_fill_rect+2+0+1
	movf	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	addwf	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	movwf	(??_nd_gfx_fill_rect+4+0)^00h,c
	movf	(??_nd_gfx_fill_rect+0+1)^00h,c,w
	addwfc	(??_nd_gfx_fill_rect+2+1)^00h,c,w
	movwf	1+(??_nd_gfx_fill_rect+4+0)^00h,c
		movf	((nd_gfx_fill_rect@y1))&0ffh,w
	subwf	(??_nd_gfx_fill_rect+4+0)^00h,c,w
	movf	(??_nd_gfx_fill_rect+4+1)^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+6+0)^00h,c
	movf	((nd_gfx_fill_rect@y1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+6+0)^00h,c,w
	btfsc	status,0
	goto	u5771
	goto	u5770

u5771:
	goto	l5344
u5770:
	
l5342:; BSR set to: 0

	lfsr	2,018h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	lfsr	2,014h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+2+0
	movff	postdec2,??_nd_gfx_fill_rect+2+0+1
	movf	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	addwf	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	movwf	((nd_gfx_fill_rect@y1))&0ffh
	movf	(??_nd_gfx_fill_rect+0+1)^00h,c,w
	addwfc	(??_nd_gfx_fill_rect+2+1)^00h,c,w
	movwf	1+((nd_gfx_fill_rect@y1))&0ffh
	line	202
	
l5344:; BSR set to: 0

		movf	((nd_gfx_fill_rect@x1))&0ffh,w
	subwf	((c:nd_gfx_fill_rect@x))^00h,c,w
	movf	((c:nd_gfx_fill_rect@x+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movf	((nd_gfx_fill_rect@x1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	btfsc	status,0
	goto	u5781
	goto	u5780

u5781:
	goto	l607
u5780:
	
l5346:; BSR set to: 0

		movf	((nd_gfx_fill_rect@y1))&0ffh,w
	subwf	((c:nd_gfx_fill_rect@y))^00h,c,w
	movf	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movf	((nd_gfx_fill_rect@y1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	btfss	status,0
	goto	u5791
	goto	u5790

u5791:
	goto	l5348
u5790:
	goto	l607
	line	204
	
l5348:; BSR set to: 0

	lfsr	2,02h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	decf	postinc2,w
	btfss	status,2
	goto	u5801
	goto	u5800

u5801:
	goto	l5360
u5800:
	line	205
	
l5350:; BSR set to: 0

	lfsr	2,0Eh
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
		movf	postinc2,w
	subwf	((c:nd_gfx_fill_rect@y))^00h,c,w
	movf	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+2+0)^00h,c
	movf	postinc2,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	btfsc	status,0
	goto	u5811
	goto	u5810

u5811:
	goto	l616
u5810:
	
l5352:; BSR set to: 0

	lfsr	2,0Eh
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_gfx_fill_rect@y)
	movff	postdec2,(c:nd_gfx_fill_rect@y+1)
	
l616:; BSR set to: 0

	line	206
	lfsr	2,010h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	lfsr	2,0Eh
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+2+0
	movff	postdec2,??_nd_gfx_fill_rect+2+0+1
	movf	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	addwf	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	movwf	(??_nd_gfx_fill_rect+4+0)^00h,c
	movf	(??_nd_gfx_fill_rect+0+1)^00h,c,w
	addwfc	(??_nd_gfx_fill_rect+2+1)^00h,c,w
	movwf	1+(??_nd_gfx_fill_rect+4+0)^00h,c
		movf	((nd_gfx_fill_rect@y1))&0ffh,w
	subwf	(??_nd_gfx_fill_rect+4+0)^00h,c,w
	movf	(??_nd_gfx_fill_rect+4+1)^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+6+0)^00h,c
	movf	((nd_gfx_fill_rect@y1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+6+0)^00h,c,w
	btfsc	status,0
	goto	u5821
	goto	u5820

u5821:
	goto	l5356
u5820:
	
l5354:; BSR set to: 0

	lfsr	2,010h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	lfsr	2,0Eh
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+2+0
	movff	postdec2,??_nd_gfx_fill_rect+2+0+1
	movf	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	addwf	(??_nd_gfx_fill_rect+2+0)^00h,c,w
	movwf	((nd_gfx_fill_rect@y1))&0ffh
	movf	(??_nd_gfx_fill_rect+0+1)^00h,c,w
	addwfc	(??_nd_gfx_fill_rect+2+1)^00h,c,w
	movwf	1+((nd_gfx_fill_rect@y1))&0ffh
	line	207
	
l5356:; BSR set to: 0

		movf	((nd_gfx_fill_rect@y1))&0ffh,w
	subwf	((c:nd_gfx_fill_rect@y))^00h,c,w
	movf	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movf	((nd_gfx_fill_rect@y1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	btfss	status,0
	goto	u5831
	goto	u5830

u5831:
	goto	l5360
u5830:
	goto	l607
	line	210
	
l5360:; BSR set to: 0

	lfsr	2,02h
	movf	((c:nd_gfx_fill_rect@g))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_gfx_fill_rect@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	btfss	status,2
	goto	u5841
	goto	u5840
u5841:
	goto	l619
u5840:
	line	211
	
l5362:; BSR set to: 0

	movff	(c:nd_gfx_fill_rect@g),fsr2l
	movff	(c:nd_gfx_fill_rect@g+1),fsr2h
	movff	postinc2,(nd_gfx_fill_rect@p)
	movff	postdec2,(nd_gfx_fill_rect@p+1)
	line	212
	
l5364:; BSR set to: 0

	movff	(nd_gfx_fill_rect@p),fsr2l
	movff	(nd_gfx_fill_rect@p+1),fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u5851
	goto	u5850

u5851:
	goto	l5368
u5850:
	goto	l607
	line	218
	
l5368:; BSR set to: 0

		movff	(nd_gfx_fill_rect@p),(c:st77_set_window@p)
	movff	(nd_gfx_fill_rect@p+1),(c:st77_set_window@p+1)

	movff	(c:nd_gfx_fill_rect@x),(c:st77_set_window@x)
	movff	(c:nd_gfx_fill_rect@x+1),(c:st77_set_window@x+1)
	movff	(c:nd_gfx_fill_rect@y),(c:st77_set_window@y)
	movff	(c:nd_gfx_fill_rect@y+1),(c:st77_set_window@y+1)
	movf	((c:nd_gfx_fill_rect@x))^00h,c,w
	subwf	((nd_gfx_fill_rect@x1))&0ffh,w
	movwf	((c:st77_set_window@w))^00h,c
	movf	((c:nd_gfx_fill_rect@x+1))^00h,c,w
	subwfb	((nd_gfx_fill_rect@x1+1))&0ffh,w
	movwf	1+((c:st77_set_window@w))^00h,c
	movf	((c:nd_gfx_fill_rect@y))^00h,c,w
	subwf	((nd_gfx_fill_rect@y1))&0ffh,w
	movwf	((c:st77_set_window@h))^00h,c
	movf	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	subwfb	((nd_gfx_fill_rect@y1+1))&0ffh,w
	movwf	1+((c:st77_set_window@h))^00h,c
	movff	(nd_gfx_fill_rect@p),fsr2l
	movff	(nd_gfx_fill_rect@p+1),fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	movlw	02h
	addwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_gfx_fill_rect+0+1)^00h,c
	movff	??_nd_gfx_fill_rect+0+0,tblptrl
	movff	??_nd_gfx_fill_rect+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u5868
	goto	u5869
u5868:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u5869:
	line	219
	
l5370:
	movf	((c:nd_gfx_fill_rect@x))^00h,c,w
	movlb	0	; () banked
	subwf	((nd_gfx_fill_rect@x1))&0ffh,w
	movwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movf	((c:nd_gfx_fill_rect@x+1))^00h,c,w
	subwfb	((nd_gfx_fill_rect@x1+1))&0ffh,w
	movwf	(??_nd_gfx_fill_rect+0+0+1)^00h,c
	movff	??_nd_gfx_fill_rect+0+0,(c:___lmul@multiplier)
	movff	??_nd_gfx_fill_rect+0+1,(c:___lmul@multiplier+1)
	movlw	0
	btfsc	((c:___lmul@multiplier+1))^00h,c,7
	movlw	-1
	movwf	((c:___lmul@multiplier+2))^00h,c
	movwf	((c:___lmul@multiplier+3))^00h,c
	movf	((c:nd_gfx_fill_rect@y))^00h,c,w
	subwf	((nd_gfx_fill_rect@y1))&0ffh,w
	movwf	(??_nd_gfx_fill_rect+2+0)^00h,c
	movf	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	subwfb	((nd_gfx_fill_rect@y1+1))&0ffh,w
	movwf	(??_nd_gfx_fill_rect+2+0+1)^00h,c
	movff	??_nd_gfx_fill_rect+2+0,(c:___lmul@multiplicand)
	movff	??_nd_gfx_fill_rect+2+1,(c:___lmul@multiplicand+1)
	movlw	0
	btfsc	((c:___lmul@multiplicand+1))^00h,c,7
	movlw	-1
	movwf	((c:___lmul@multiplicand+2))^00h,c
	movwf	((c:___lmul@multiplicand+3))^00h,c
	call	___lmul	;wreg free
	movff	0+?___lmul,(_nd_gfx_fill_rect$5636)
	movff	1+?___lmul,(_nd_gfx_fill_rect$5636+1)
	movff	2+?___lmul,(_nd_gfx_fill_rect$5636+2)
	movff	3+?___lmul,(_nd_gfx_fill_rect$5636+3)
	
	
l5372:
		movff	(nd_gfx_fill_rect@p),(c:st77_fill_pixels@p)
	movff	(nd_gfx_fill_rect@p+1),(c:st77_fill_pixels@p+1)

	movff	(c:nd_gfx_fill_rect@c),(c:st77_fill_pixels@c)
	movff	(c:nd_gfx_fill_rect@c+1),(c:st77_fill_pixels@c+1)
	movff	(c:nd_gfx_fill_rect@c+2),(c:st77_fill_pixels@c+2)
	movff	(c:nd_gfx_fill_rect@c+3),(c:st77_fill_pixels@c+3)
	movff	(_nd_gfx_fill_rect$5636),(c:st77_fill_pixels@count)
	movff	(_nd_gfx_fill_rect$5636+1),(c:st77_fill_pixels@count+1)
	movff	(_nd_gfx_fill_rect$5636+2),(c:st77_fill_pixels@count+2)
	movff	(_nd_gfx_fill_rect$5636+3),(c:st77_fill_pixels@count+3)
	movff	(nd_gfx_fill_rect@p),fsr2l
	movff	(nd_gfx_fill_rect@p+1),fsr2h
	movff	postinc2,??_nd_gfx_fill_rect+0+0
	movff	postdec2,??_nd_gfx_fill_rect+0+0+1
	movlw	06h
	addwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_gfx_fill_rect+0+1)^00h,c
	movff	??_nd_gfx_fill_rect+0+0,tblptrl
	movff	??_nd_gfx_fill_rect+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u5878
	goto	u5879
u5878:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u5879:
	goto	l607
	line	221
	
l619:; BSR set to: 0

	line	223
	movff	(c:nd_gfx_fill_rect@y),(nd_gfx_fill_rect@iy)
	movff	(c:nd_gfx_fill_rect@y+1),(nd_gfx_fill_rect@iy+1)
	goto	l5384
	
l622:; BSR set to: 0

	line	224
	movff	(c:nd_gfx_fill_rect@x),(nd_gfx_fill_rect@ix)
	movff	(c:nd_gfx_fill_rect@x+1),(nd_gfx_fill_rect@ix+1)
	goto	l5380
	line	225
	
l5376:; BSR set to: 0

		movff	(c:nd_gfx_fill_rect@g),(c:buf_pixel@g)
	movff	(c:nd_gfx_fill_rect@g+1),(c:buf_pixel@g+1)

	movff	(nd_gfx_fill_rect@ix),(c:buf_pixel@x)
	movff	(nd_gfx_fill_rect@ix+1),(c:buf_pixel@x+1)
	movff	(nd_gfx_fill_rect@iy),(c:buf_pixel@y)
	movff	(nd_gfx_fill_rect@iy+1),(c:buf_pixel@y+1)
	movff	(c:nd_gfx_fill_rect@c),(c:buf_pixel@c)
	movff	(c:nd_gfx_fill_rect@c+1),(c:buf_pixel@c+1)
	movff	(c:nd_gfx_fill_rect@c+2),(c:buf_pixel@c+2)
	movff	(c:nd_gfx_fill_rect@c+3),(c:buf_pixel@c+3)
	call	_buf_pixel	;wreg free
	
l5378:
	movlb	0	; () banked
	infsnz	((nd_gfx_fill_rect@ix))&0ffh
	incf	((nd_gfx_fill_rect@ix+1))&0ffh
	
l5380:; BSR set to: 0

		movf	((nd_gfx_fill_rect@x1))&0ffh,w
	subwf	((nd_gfx_fill_rect@ix))&0ffh,w
	movf	((nd_gfx_fill_rect@ix+1))&0ffh,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movf	((nd_gfx_fill_rect@x1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	btfss	status,0
	goto	u5881
	goto	u5880

u5881:
	goto	l5376
u5880:
	
l5382:; BSR set to: 0

	infsnz	((nd_gfx_fill_rect@iy))&0ffh
	incf	((nd_gfx_fill_rect@iy+1))&0ffh
	
l5384:; BSR set to: 0

		movf	((nd_gfx_fill_rect@y1))&0ffh,w
	subwf	((nd_gfx_fill_rect@iy))&0ffh,w
	movf	((nd_gfx_fill_rect@iy+1))&0ffh,w
	xorlw	80h
	movwf	(??_nd_gfx_fill_rect+0+0)^00h,c
	movf	((nd_gfx_fill_rect@y1+1))&0ffh,w
	xorlw	80h
	subwfb	(??_nd_gfx_fill_rect+0+0)^00h,c,w
	btfss	status,0
	goto	u5891
	goto	u5890

u5891:
	goto	l622
u5890:
	line	227
	
l5386:; BSR set to: 0

		movff	(c:nd_gfx_fill_rect@g),(c:mark_dirty@g)
	movff	(c:nd_gfx_fill_rect@g+1),(c:mark_dirty@g+1)

	movff	(c:nd_gfx_fill_rect@x),(c:mark_dirty@x)
	movff	(c:nd_gfx_fill_rect@x+1),(c:mark_dirty@x+1)
	movff	(c:nd_gfx_fill_rect@y),(c:mark_dirty@y)
	movff	(c:nd_gfx_fill_rect@y+1),(c:mark_dirty@y+1)
	movf	((c:nd_gfx_fill_rect@x))^00h,c,w
	subwf	((nd_gfx_fill_rect@x1))&0ffh,w
	movwf	((c:mark_dirty@w))^00h,c
	movf	((c:nd_gfx_fill_rect@x+1))^00h,c,w
	subwfb	((nd_gfx_fill_rect@x1+1))&0ffh,w
	movwf	1+((c:mark_dirty@w))^00h,c
	movf	((c:nd_gfx_fill_rect@y))^00h,c,w
	subwf	((nd_gfx_fill_rect@y1))&0ffh,w
	movwf	((c:mark_dirty@h))^00h,c
	movf	((c:nd_gfx_fill_rect@y+1))^00h,c,w
	subwfb	((nd_gfx_fill_rect@y1+1))&0ffh,w
	movwf	1+((c:mark_dirty@h))^00h,c
	call	_mark_dirty	;wreg free
	line	228
	
l607:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_gfx_fill_rect
	__end_of_nd_gfx_fill_rect:
	signat	_nd_gfx_fill_rect,24697
	global	_st77_set_window

;; *************** function _st77_set_window *****************
;; Defined at:
;;		line 32 in file "../../src/panels/color/nd_st77xx.c"
;; Parameters:    Size  Location     Type
;;  p               2   37[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  x               2   39[COMRAM] short 
;;  y               2   41[COMRAM] short 
;;  w               2   43[COMRAM] short 
;;  h               2   45[COMRAM] short 
;; Auto vars:     Size  Location     Type
;;  buf             4   53[COMRAM] unsigned char [4]
;;  rs              2   63[COMRAM] short 
;;  cs              2   61[COMRAM] short 
;;  y0              2   59[COMRAM] short 
;;  x0              2   57[COMRAM] short 
;;  y1              2   51[COMRAM] short 
;;  x1              2   49[COMRAM] short 
;;  r               1   65[COMRAM] enum E50
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        10       0       0       0       0       0       0
;;      Locals:        17       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:        29       0       0       0       0       0       0
;;Total ram usage:       29 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 4
;; This function calls:
;;		_nd_bus_cmd
;;		_nd_bus_data
;;		_nd_panel_offsets
;; This function is called by:
;;		_nd_gfx_fill_rect
;;		_nd_gfx_pixel
;; This function uses a non-reentrant model
;;
psect	text48,class=CODE,space=0,reloc=2,group=0
	file	"../../src/panels/color/nd_st77xx.c"
	line	32
global __ptext48
__ptext48:
psect	text48
	file	"../../src/panels/color/nd_st77xx.c"
	line	32
	
_st77_set_window:
;incstack = 0
	callstack 21
	line	39
	
l5268:; BSR set to: 0

		movff	(c:st77_set_window@p),(c:nd_panel_offsets@panel)
	movff	(c:st77_set_window@p+1),(c:nd_panel_offsets@panel+1)

		movlw	low(st77_set_window@cs)
	movwf	((c:nd_panel_offsets@col))^00h,c

		movlw	low(st77_set_window@rs)
	movwf	((c:nd_panel_offsets@row))^00h,c

	call	_nd_panel_offsets	;wreg free
	line	41
	
l5270:; BSR set to: 0

	movf	((c:st77_set_window@cs))^00h,c,w
	addwf	((c:st77_set_window@x))^00h,c,w
	movwf	((c:st77_set_window@x0))^00h,c
	movf	((c:st77_set_window@cs+1))^00h,c,w
	addwfc	((c:st77_set_window@x+1))^00h,c,w
	movwf	1+((c:st77_set_window@x0))^00h,c
	line	42
	
l5272:; BSR set to: 0

	movf	((c:st77_set_window@rs))^00h,c,w
	addwf	((c:st77_set_window@y))^00h,c,w
	movwf	((c:st77_set_window@y0))^00h,c
	movf	((c:st77_set_window@rs+1))^00h,c,w
	addwfc	((c:st77_set_window@y+1))^00h,c,w
	movwf	1+((c:st77_set_window@y0))^00h,c
	line	45
	
l5274:; BSR set to: 0

	movf	((c:st77_set_window@w))^00h,c,w
	addwf	((c:st77_set_window@x0))^00h,c,w
	movwf	(??_st77_set_window+0+0)^00h,c
	movf	((c:st77_set_window@w+1))^00h,c,w
	addwfc	((c:st77_set_window@x0+1))^00h,c,w
	movwf	(??_st77_set_window+0+0+1)^00h,c
	movlw	low(-1)
	addwf	(??_st77_set_window+0+0)^00h,c,w
	movwf	((c:st77_set_window@x1))^00h,c
	movlw	high(-1)
	addwfc	(??_st77_set_window+0+1)^00h,c,w
	movwf	1+((c:st77_set_window@x1))^00h,c
	line	46
	
l5276:; BSR set to: 0

	movf	((c:st77_set_window@h))^00h,c,w
	addwf	((c:st77_set_window@y0))^00h,c,w
	movwf	(??_st77_set_window+0+0)^00h,c
	movf	((c:st77_set_window@h+1))^00h,c,w
	addwfc	((c:st77_set_window@y0+1))^00h,c,w
	movwf	(??_st77_set_window+0+0+1)^00h,c
	movlw	low(-1)
	addwf	(??_st77_set_window+0+0)^00h,c,w
	movwf	((c:st77_set_window@y1))^00h,c
	movlw	high(-1)
	addwfc	(??_st77_set_window+0+1)^00h,c,w
	movwf	1+((c:st77_set_window@y1))^00h,c
	line	48
	
l5278:; BSR set to: 0

	movf	((c:st77_set_window@x0+1))^00h,c,w
	movwf	((c:st77_set_window@buf))^00h,c
	line	49
	
l5280:; BSR set to: 0

	movff	(c:st77_set_window@x0),0+((c:st77_set_window@buf)+01h)
	line	50
	
l5282:; BSR set to: 0

	movf	((c:st77_set_window@x1+1))^00h,c,w
	movwf	(0+((c:st77_set_window@buf)+02h))^00h,c
	line	51
	
l5284:; BSR set to: 0

	movff	(c:st77_set_window@x1),0+((c:st77_set_window@buf)+03h)
	line	52
	
l5286:; BSR set to: 0

	lfsr	2,02h
	movf	((c:st77_set_window@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_window@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_cmd@bus)
	movff	postdec2,(c:nd_bus_cmd@bus+1)
	movlw	low(02Ah)
	movwf	((c:nd_bus_cmd@command))^00h,c
	call	_nd_bus_cmd	;wreg free
	movwf	((c:st77_set_window@r))^00h,c
	
l5288:
	movf	((c:st77_set_window@r))^00h,c,w
	btfsc	status,2
	goto	u5671
	goto	u5670
u5671:
	goto	l5292
u5670:
	goto	l1002
	line	53
	
l5292:
	lfsr	2,02h
	movf	((c:st77_set_window@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_window@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_data@bus)
	movff	postdec2,(c:nd_bus_data@bus+1)
		movlw	low(st77_set_window@buf)
	movwf	((c:nd_bus_data@data))^00h,c

	movlw	low(04h)
	movwf	((c:nd_bus_data@octets))^00h,c
	movlw	high(04h)
	movwf	((c:nd_bus_data@octets+1))^00h,c
	movlw	low highword(04h)
	movwf	((c:nd_bus_data@octets+2))^00h,c
	movlw	high highword(04h)
	movwf	((c:nd_bus_data@octets+3))^00h,c
	call	_nd_bus_data	;wreg free
	movwf	((c:st77_set_window@r))^00h,c
	
l5294:
	movf	((c:st77_set_window@r))^00h,c,w
	btfsc	status,2
	goto	u5681
	goto	u5680
u5681:
	goto	l5298
u5680:
	goto	l1002
	line	55
	
l5298:
	movf	((c:st77_set_window@y0+1))^00h,c,w
	movwf	((c:st77_set_window@buf))^00h,c
	line	56
	
l5300:
	movff	(c:st77_set_window@y0),0+((c:st77_set_window@buf)+01h)
	line	57
	movf	((c:st77_set_window@y1+1))^00h,c,w
	movwf	(0+((c:st77_set_window@buf)+02h))^00h,c
	line	58
	
l5302:
	movff	(c:st77_set_window@y1),0+((c:st77_set_window@buf)+03h)
	line	59
	
l5304:
	lfsr	2,02h
	movf	((c:st77_set_window@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_window@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_cmd@bus)
	movff	postdec2,(c:nd_bus_cmd@bus+1)
	movlw	low(02Bh)
	movwf	((c:nd_bus_cmd@command))^00h,c
	call	_nd_bus_cmd	;wreg free
	movwf	((c:st77_set_window@r))^00h,c
	
l5306:
	movf	((c:st77_set_window@r))^00h,c,w
	btfsc	status,2
	goto	u5691
	goto	u5690
u5691:
	goto	l5310
u5690:
	goto	l1002
	line	60
	
l5310:
	lfsr	2,02h
	movf	((c:st77_set_window@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_window@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_data@bus)
	movff	postdec2,(c:nd_bus_data@bus+1)
		movlw	low(st77_set_window@buf)
	movwf	((c:nd_bus_data@data))^00h,c

	movlw	low(04h)
	movwf	((c:nd_bus_data@octets))^00h,c
	movlw	high(04h)
	movwf	((c:nd_bus_data@octets+1))^00h,c
	movlw	low highword(04h)
	movwf	((c:nd_bus_data@octets+2))^00h,c
	movlw	high highword(04h)
	movwf	((c:nd_bus_data@octets+3))^00h,c
	call	_nd_bus_data	;wreg free
	movwf	((c:st77_set_window@r))^00h,c
	
l5312:
	movf	((c:st77_set_window@r))^00h,c,w
	btfsc	status,2
	goto	u5701
	goto	u5700
u5701:
	goto	l5316
u5700:
	goto	l1002
	line	62
	
l5316:
;	Return value of _st77_set_window is never used
	lfsr	2,02h
	movf	((c:st77_set_window@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_set_window@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_cmd@bus)
	movff	postdec2,(c:nd_bus_cmd@bus+1)
	movlw	low(02Ch)
	movwf	((c:nd_bus_cmd@command))^00h,c
	call	_nd_bus_cmd	;wreg free
	line	63
	
l1002:
	return	;funcret
	callstack 0
GLOBAL	__end_of_st77_set_window
	__end_of_st77_set_window:
	signat	_st77_set_window,20601
	global	_nd_panel_offsets

;; *************** function _nd_panel_offsets *****************
;; Defined at:
;;		line 66 in file "../../src/core/nd_panel.c"
;; Parameters:    Size  Location     Type
;;  panel           2    0[COMRAM] PTR const struct nd_pane
;;		 -> panel(29), 
;;  col             1    2[COMRAM] PTR short 
;;		 -> st77_set_window@cs(2), 
;;  row             1    3[COMRAM] PTR short 
;;		 -> st77_set_window@rs(2), 
;; Auto vars:     Size  Location     Type
;;  rs              2   14[COMRAM] short 
;;  cs              2   12[COMRAM] short 
;;  spare_y         2   10[COMRAM] short 
;;  spare_x         2    8[COMRAM] short 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 3F/0
;;		On exit  : 3F/0
;;		Unchanged: 3F/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         8       0       0       0       0       0       0
;;      Temps:          4       0       0       0       0       0       0
;;      Totals:        16       0       0       0       0       0       0
;;Total ram usage:       16 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_st77_set_window
;; This function uses a non-reentrant model
;;
psect	text49,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_panel.c"
	line	66
global __ptext49
__ptext49:
psect	text49
	file	"../../src/core/nd_panel.c"
	line	66
	
_nd_panel_offsets:
;incstack = 0
	callstack 24
	line	70
	
l5072:; BSR set to: 0

	movf	((c:nd_panel_offsets@panel))^00h,c,w
iorwf	((c:nd_panel_offsets@panel+1))^00h,c,w
	btfsc	status,2
	goto	u5391
	goto	u5390

u5391:
	goto	l418
u5390:
	
l5074:; BSR set to: 0

	movf	((c:nd_panel_offsets@col))^00h,c,w
	btfsc	status,2
	goto	u5401
	goto	u5400
u5401:
	goto	l418
u5400:
	
l5076:; BSR set to: 0

	movf	((c:nd_panel_offsets@row))^00h,c,w
	btfss	status,2
	goto	u5411
	goto	u5410
u5411:
	goto	l5078
u5410:
	goto	l418
	line	72
	
l5078:; BSR set to: 0

	lfsr	2,0Ch
	movf	((c:nd_panel_offsets@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_offsets@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_panel_offsets@cs)
	movff	postdec2,(c:nd_panel_offsets@cs+1)
	line	73
	lfsr	2,0Eh
	movf	((c:nd_panel_offsets@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_offsets@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_panel_offsets@rs)
	movff	postdec2,(c:nd_panel_offsets@rs+1)
	line	88
	lfsr	2,08h
	movf	((c:nd_panel_offsets@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_offsets@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_panel_offsets+0+0
	movff	postdec2,??_nd_panel_offsets+0+0+1
	lfsr	2,04h
	movf	((c:nd_panel_offsets@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_offsets@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_panel_offsets+2+0
	movff	postdec2,??_nd_panel_offsets+2+0+1
	comf	(??_nd_panel_offsets+2+0)^00h,c
	comf	(??_nd_panel_offsets+2+1)^00h,c
	infsnz	(??_nd_panel_offsets+2+0)^00h,c
	incf	(??_nd_panel_offsets+2+1)^00h,c
	movf	((c:nd_panel_offsets@cs))^00h,c,w
	subwf	(??_nd_panel_offsets+2+0)^00h,c
	movf	((c:nd_panel_offsets@cs+1))^00h,c,w
	subwfb	(??_nd_panel_offsets+2+1)^00h,c
	movf	(??_nd_panel_offsets+0+0)^00h,c,w
	addwf	(??_nd_panel_offsets+2+0)^00h,c,w
	movwf	((c:nd_panel_offsets@spare_x))^00h,c
	movf	(??_nd_panel_offsets+0+1)^00h,c,w
	addwfc	(??_nd_panel_offsets+2+1)^00h,c,w
	movwf	1+((c:nd_panel_offsets@spare_x))^00h,c
	line	89
	lfsr	2,0Ah
	movf	((c:nd_panel_offsets@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_offsets@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_panel_offsets+0+0
	movff	postdec2,??_nd_panel_offsets+0+0+1
	lfsr	2,06h
	movf	((c:nd_panel_offsets@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_offsets@panel+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_nd_panel_offsets+2+0
	movff	postdec2,??_nd_panel_offsets+2+0+1
	comf	(??_nd_panel_offsets+2+0)^00h,c
	comf	(??_nd_panel_offsets+2+1)^00h,c
	infsnz	(??_nd_panel_offsets+2+0)^00h,c
	incf	(??_nd_panel_offsets+2+1)^00h,c
	movf	((c:nd_panel_offsets@rs))^00h,c,w
	subwf	(??_nd_panel_offsets+2+0)^00h,c
	movf	((c:nd_panel_offsets@rs+1))^00h,c,w
	subwfb	(??_nd_panel_offsets+2+1)^00h,c
	movf	(??_nd_panel_offsets+0+0)^00h,c,w
	addwf	(??_nd_panel_offsets+2+0)^00h,c,w
	movwf	((c:nd_panel_offsets@spare_y))^00h,c
	movf	(??_nd_panel_offsets+0+1)^00h,c,w
	addwfc	(??_nd_panel_offsets+2+1)^00h,c,w
	movwf	1+((c:nd_panel_offsets@spare_y))^00h,c
	line	90
	
l5080:; BSR set to: 0

	btfsc	((c:nd_panel_offsets@spare_x+1))^00h,c,7
	goto	u5420
	goto	u5421

u5421:
	goto	l5084
u5420:
	
l5082:; BSR set to: 0

	movlw	high(0)
	movwf	((c:nd_panel_offsets@spare_x+1))^00h,c
	movlw	low(0)
	movwf	((c:nd_panel_offsets@spare_x))^00h,c
	line	91
	
l5084:; BSR set to: 0

	btfsc	((c:nd_panel_offsets@spare_y+1))^00h,c,7
	goto	u5430
	goto	u5431

u5431:
	goto	l5100
u5430:
	
l5086:; BSR set to: 0

	movlw	high(0)
	movwf	((c:nd_panel_offsets@spare_y+1))^00h,c
	movlw	low(0)
	movwf	((c:nd_panel_offsets@spare_y))^00h,c
	goto	l5100
	line	94
	
l5088:; BSR set to: 0

	movf	((c:nd_panel_offsets@col))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@cs),postinc2
	movff	(c:nd_panel_offsets@cs+1),postdec2
	movf	((c:nd_panel_offsets@row))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@rs),postinc2
	movff	(c:nd_panel_offsets@rs+1),postdec2
	goto	l418
	line	95
	
l5090:; BSR set to: 0

	movf	((c:nd_panel_offsets@col))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@rs),postinc2
	movff	(c:nd_panel_offsets@rs+1),postdec2
	movf	((c:nd_panel_offsets@row))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@spare_x),postinc2
	movff	(c:nd_panel_offsets@spare_x+1),postdec2
	goto	l418
	line	96
	
l5092:; BSR set to: 0

	movf	((c:nd_panel_offsets@col))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@spare_x),postinc2
	movff	(c:nd_panel_offsets@spare_x+1),postdec2
	movf	((c:nd_panel_offsets@row))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@spare_y),postinc2
	movff	(c:nd_panel_offsets@spare_y+1),postdec2
	goto	l418
	line	97
	
l5094:; BSR set to: 0

	movf	((c:nd_panel_offsets@col))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@spare_y),postinc2
	movff	(c:nd_panel_offsets@spare_y+1),postdec2
	movf	((c:nd_panel_offsets@row))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_panel_offsets@cs),postinc2
	movff	(c:nd_panel_offsets@cs+1),postdec2
	goto	l418
	line	99
	
l5100:; BSR set to: 0

	lfsr	2,016h
	movf	((c:nd_panel_offsets@panel))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_panel_offsets@panel+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	; Switch size 1, requested type "simple"
; Number of cases is 4, Range of values is 0 to 3
; switch strategies available:
; Name         Instructions Cycles
; simple_byte           13     7 (average)
;	Chosen strategy is simple_byte

	xorlw	0^0	; case 0
	skipnz
	goto	l5088
	xorlw	1^0	; case 1
	skipnz
	goto	l5090
	xorlw	2^1	; case 2
	skipnz
	goto	l5092
	xorlw	3^2	; case 3
	skipnz
	goto	l5094
	goto	l5088

	line	100
	
l418:; BSR set to: 0

	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_panel_offsets
	__end_of_nd_panel_offsets:
	signat	_nd_panel_offsets,12409
	global	_nd_bus_data

;; *************** function _nd_bus_data *****************
;; Defined at:
;;		line 301 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   28[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  data            1   30[COMRAM] PTR const unsigned char 
;;		 -> st77_set_window@buf(4), nd_bus_data_u8@value(1), 
;;  octets          4   31[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         7       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         9       0       0       0       0       0       0
;;Total ram usage:        9 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 3
;; This function calls:
;;		_i2c_data
;;		_par_data
;;		_spi_data
;; This function is called by:
;;		_nd_bus_data_u8
;;		_st77_set_window
;;		_st77_write_pixels
;; This function uses a non-reentrant model
;;
psect	text50,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_bus.c"
	line	301
global __ptext50
__ptext50:
psect	text50
	file	"../../src/core/nd_bus.c"
	line	301
	
_nd_bus_data:; BSR set to: 0

;incstack = 0
	callstack 21
	line	303
	
l5036:
	movf	((c:nd_bus_data@bus))^00h,c,w
iorwf	((c:nd_bus_data@bus+1))^00h,c,w
	btfsc	status,2
	goto	u5311
	goto	u5310

u5311:
	goto	l5040
u5310:
	
l5038:
	movff	(c:nd_bus_data@bus),fsr2l
	movff	(c:nd_bus_data@bus+1),fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u5321
	goto	u5320

u5321:
	goto	l5044
u5320:
	
l5040:
	movlw	(-1)&0ffh
	goto	l356
	line	304
	
l5044:
	movf	((c:nd_bus_data@octets))^00h,c,w
iorwf	((c:nd_bus_data@octets+1))^00h,c,w
iorwf	((c:nd_bus_data@octets+2))^00h,c,w
iorwf	((c:nd_bus_data@octets+3))^00h,c,w
	btfss	status,2
	goto	u5331
	goto	u5330

u5331:
	goto	l5050
u5330:
	
l5046:
	movlw	(0)&0ffh
	goto	l356
	line	305
	
l5050:
		movff	(c:nd_bus_data@bus),(c:par_data@bus)
	movff	(c:nd_bus_data@bus+1),(c:par_data@bus+1)

		movff	(c:nd_bus_data@data),(c:par_data@data)

	movff	(c:nd_bus_data@octets),(c:par_data@octets)
	movff	(c:nd_bus_data@octets+1),(c:par_data@octets+1)
	movff	(c:nd_bus_data@octets+2),(c:par_data@octets+2)
	movff	(c:nd_bus_data@octets+3),(c:par_data@octets+3)
	movff	(c:nd_bus_data@bus),fsr2l
	movff	(c:nd_bus_data@bus+1),fsr2h
	movff	postinc2,??_nd_bus_data+0+0
	movff	postdec2,??_nd_bus_data+0+0+1
	movlw	06h
	addwf	(??_nd_bus_data+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_bus_data+0+1)^00h,c
	movff	??_nd_bus_data+0+0,tblptrl
	movff	??_nd_bus_data+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u5348
	goto	u5349
u5348:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u5349:
	line	306
	
l356:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_data
	__end_of_nd_bus_data:
	signat	_nd_bus_data,12409
	global	_spi_data
	global	_i2c_data
	global	_par_data

;; *************** function _par_data *****************
;; Defined at:
;;		line 203 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   19[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  data            1   21[COMRAM] PTR const unsigned char 
;;		 -> st77_set_window@buf(4), nd_bus_data_u8@value(1), 
;;  octets          4   22[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         7       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         9       0       0       0       0       0       0
;;Total ram usage:        9 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_write
;;		_nd_hal_par_write
;; This function is called by:
;;		_nd_bus_data
;; This function uses a non-reentrant model
;;
psect	text51,class=CODE,space=0,reloc=2,group=0
	line	203
global __ptext51
__ptext51:
psect	text51
	file	"../../src/core/nd_bus.c"
	line	203
	
_par_data:
;incstack = 0
	callstack 22
	line	205
	
l4952:
	lfsr	2,03h
	movf	((c:par_data@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_data@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5160
incf	postinc2,w
	btfsc	status,2
	goto	u5161
	goto	u5160

u5161:
	goto	l4956
u5160:
	line	206
	
l4954:
	lfsr	2,03h
	movf	((c:par_data@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_data@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	207
	
l4956:
	movlw	low(09h)
	addwf	((c:par_data@bus))^00h,c,w
	movwf	((c:nd_hal_par_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:par_data@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_par_write@cfg))^00h,c
		movff	(c:par_data@data),(c:nd_hal_par_write@data)

	movff	(c:par_data@octets),(c:nd_hal_par_write@octets)
	movff	(c:par_data@octets+1),(c:nd_hal_par_write@octets+1)
	movff	(c:par_data@octets+2),(c:nd_hal_par_write@octets+2)
	movff	(c:par_data@octets+3),(c:nd_hal_par_write@octets+3)
	call	_nd_hal_par_write	;wreg free
	line	208
	
l298:
	return	;funcret
	callstack 0
GLOBAL	__end_of_par_data
	__end_of_par_data:
	signat	_par_data,12409

;; *************** function _i2c_data *****************
;; Defined at:
;;		line 120 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   19[COMRAM] PTR struct nd_bus
;;  data            2   21[COMRAM] PTR const unsigned char 
;;  octets          4   23[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         7       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         7       0       0       0       0       0       0
;;Total ram usage:        7 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_i2c_write
;; This function is called by:
;;		_nd_bus_data
;; This function uses a non-reentrant model
;;
psect	text52,class=CODE,space=0,reloc=2,group=0
	line	120
global __ptext52
__ptext52:
psect	text52
	file	"../../src/core/nd_bus.c"
	line	120
	
_i2c_data:
;incstack = 0
	callstack 22
	line	122
	
l4894:
	movlw	low(09h)
	addwf	((c:i2c_data@bus))^00h,c,w
	movwf	((c:nd_hal_i2c_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:i2c_data@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_i2c_write@cfg))^00h,c
	movlw	low(040h)
	movwf	((c:nd_hal_i2c_write@prefix))^00h,c
		movff	(c:i2c_data@data),(c:nd_hal_i2c_write@data)

	movff	(c:i2c_data@octets),(c:nd_hal_i2c_write@octets)
	movff	(c:i2c_data@octets+1),(c:nd_hal_i2c_write@octets+1)
	movff	(c:i2c_data@octets+2),(c:nd_hal_i2c_write@octets+2)
	movff	(c:i2c_data@octets+3),(c:nd_hal_i2c_write@octets+3)
	call	_nd_hal_i2c_write	;wreg free
	line	123
	
l257:
	return	;funcret
	callstack 0
GLOBAL	__end_of_i2c_data
	__end_of_i2c_data:
	signat	_i2c_data,12409

;; *************** function _spi_data *****************
;; Defined at:
;;		line 63 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   19[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  data            1   21[COMRAM] PTR const unsigned char 
;;		 -> st77_set_window@buf(4), nd_bus_data_u8@value(1), 
;;  octets          4   22[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         7       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         9       0       0       0       0       0       0
;;Total ram usage:        9 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_nd_hal_gpio_write
;;		_nd_hal_spi_write
;; This function is called by:
;;		_nd_bus_data
;; This function uses a non-reentrant model
;;
psect	text53,class=CODE,space=0,reloc=2,group=0
	line	63
global __ptext53
__ptext53:
psect	text53
	file	"../../src/core/nd_bus.c"
	line	63
	
_spi_data:
;incstack = 0
	callstack 21
	line	65
	
l4878:
	lfsr	2,03h
	movf	((c:spi_data@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_data@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5060
incf	postinc2,w
	btfsc	status,2
	goto	u5061
	goto	u5060

u5061:
	goto	l234
u5060:
	line	66
	
l4880:
	lfsr	2,03h
	movf	((c:spi_data@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_data@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	
l234:
	line	67
	movlw	low(09h)
	addwf	((c:spi_data@bus))^00h,c,w
	movwf	((c:nd_hal_spi_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:spi_data@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_spi_write@cfg))^00h,c
		movff	(c:spi_data@data),(c:nd_hal_spi_write@data)

	movff	(c:spi_data@octets),(c:nd_hal_spi_write@octets)
	movff	(c:spi_data@octets+1),(c:nd_hal_spi_write@octets+1)
	movff	(c:spi_data@octets+2),(c:nd_hal_spi_write@octets+2)
	movff	(c:spi_data@octets+3),(c:nd_hal_spi_write@octets+3)
	call	_nd_hal_spi_write	;wreg free
	line	68
	
l235:
	return	;funcret
	callstack 0
GLOBAL	__end_of_spi_data
	__end_of_spi_data:
	signat	_spi_data,12409
	global	_nd_bus_cmd

;; *************** function _nd_bus_cmd *****************
;; Defined at:
;;		line 295 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   25[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  command         1   27[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 3
;; This function calls:
;;		_i2c_cmd
;;		_par_cmd
;;		_spi_cmd
;; This function is called by:
;;		_nd_panel_run_init
;;		_st77_set_window
;;		_st77_set_rotation
;;		_st77_set_invert
;;		_st77_set_sleep
;; This function uses a non-reentrant model
;;
psect	text54,class=CODE,space=0,reloc=2,group=0
	line	295
global __ptext54
__ptext54:
psect	text54
	file	"../../src/core/nd_bus.c"
	line	295
	
_nd_bus_cmd:
;incstack = 0
	callstack 21
	line	297
	
l5024:
	movf	((c:nd_bus_cmd@bus))^00h,c,w
iorwf	((c:nd_bus_cmd@bus+1))^00h,c,w
	btfsc	status,2
	goto	u5281
	goto	u5280

u5281:
	goto	l5028
u5280:
	
l5026:
	movff	(c:nd_bus_cmd@bus),fsr2l
	movff	(c:nd_bus_cmd@bus+1),fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u5291
	goto	u5290

u5291:
	goto	l5032
u5290:
	
l5028:
	movlw	(-1)&0ffh
	goto	l350
	line	298
	
l5032:
		movff	(c:nd_bus_cmd@bus),(c:par_cmd@bus)
	movff	(c:nd_bus_cmd@bus+1),(c:par_cmd@bus+1)

	movff	(c:nd_bus_cmd@command),(c:par_cmd@command)
	movff	(c:nd_bus_cmd@bus),fsr2l
	movff	(c:nd_bus_cmd@bus+1),fsr2h
	movff	postinc2,??_nd_bus_cmd+0+0
	movff	postdec2,??_nd_bus_cmd+0+0+1
	movlw	04h
	addwf	(??_nd_bus_cmd+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_bus_cmd+0+1)^00h,c
	movff	??_nd_bus_cmd+0+0,tblptrl
	movff	??_nd_bus_cmd+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u5308
	goto	u5309
u5308:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u5309:
	line	299
	
l350:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_cmd
	__end_of_nd_bus_cmd:
	signat	_nd_bus_cmd,8313
	global	_spi_cmd
	global	_i2c_cmd
	global	_par_cmd

;; *************** function _par_cmd *****************
;; Defined at:
;;		line 192 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   19[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  command         1   21[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  r               1   24[COMRAM] enum E50
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         6       0       0       0       0       0       0
;;Total ram usage:        6 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_write
;;		_nd_hal_par_write
;; This function is called by:
;;		_nd_bus_cmd
;; This function uses a non-reentrant model
;;
psect	text55,class=CODE,space=0,reloc=2,group=0
	line	192
global __ptext55
__ptext55:
psect	text55
	file	"../../src/core/nd_bus.c"
	line	192
	
_par_cmd:
;incstack = 0
	callstack 22
	line	195
	
l4938:
	lfsr	2,03h
	movf	((c:par_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5140
incf	postinc2,w
	btfsc	status,2
	goto	u5141
	goto	u5140

u5141:
	goto	l4942
u5140:
	line	196
	
l4940:
	lfsr	2,03h
	movf	((c:par_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	197
	
l4942:
	movlw	low(09h)
	addwf	((c:par_cmd@bus))^00h,c,w
	movwf	((c:nd_hal_par_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:par_cmd@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_par_write@cfg))^00h,c
		movlw	low(par_cmd@command)
	movwf	((c:nd_hal_par_write@data))^00h,c

	movlw	low(01h)
	movwf	((c:nd_hal_par_write@octets))^00h,c
	movlw	high(01h)
	movwf	((c:nd_hal_par_write@octets+1))^00h,c
	movlw	low highword(01h)
	movwf	((c:nd_hal_par_write@octets+2))^00h,c
	movlw	high highword(01h)
	movwf	((c:nd_hal_par_write@octets+3))^00h,c
	call	_nd_hal_par_write	;wreg free
	movwf	((c:par_cmd@r))^00h,c
	line	198
	
l4944:
	lfsr	2,03h
	movf	((c:par_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5150
incf	postinc2,w
	btfsc	status,2
	goto	u5151
	goto	u5150

u5151:
	goto	l4948
u5150:
	line	199
	
l4946:
	lfsr	2,03h
	movf	((c:par_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	200
	
l4948:
	movf	((c:par_cmd@r))^00h,c,w
	line	201
	
l294:
	return	;funcret
	callstack 0
GLOBAL	__end_of_par_cmd
	__end_of_par_cmd:
	signat	_par_cmd,8313

;; *************** function _i2c_cmd *****************
;; Defined at:
;;		line 115 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   19[COMRAM] PTR struct nd_bus
;;  command         1   21[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         3       0       0       0       0       0       0
;;Total ram usage:        3 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_i2c_write
;; This function is called by:
;;		_nd_bus_cmd
;; This function uses a non-reentrant model
;;
psect	text56,class=CODE,space=0,reloc=2,group=0
	line	115
global __ptext56
__ptext56:
psect	text56
	file	"../../src/core/nd_bus.c"
	line	115
	
_i2c_cmd:
;incstack = 0
	callstack 22
	line	117
	
l4890:
	movlw	low(09h)
	addwf	((c:i2c_cmd@bus))^00h,c,w
	movwf	((c:nd_hal_i2c_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:i2c_cmd@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_i2c_write@cfg))^00h,c
	movlw	low(0)
	movwf	((c:nd_hal_i2c_write@prefix))^00h,c
		movlw	low(i2c_cmd@command)
	movwf	((c:nd_hal_i2c_write@data))^00h,c

	movlw	low(01h)
	movwf	((c:nd_hal_i2c_write@octets))^00h,c
	movlw	high(01h)
	movwf	((c:nd_hal_i2c_write@octets+1))^00h,c
	movlw	low highword(01h)
	movwf	((c:nd_hal_i2c_write@octets+2))^00h,c
	movlw	high highword(01h)
	movwf	((c:nd_hal_i2c_write@octets+3))^00h,c
	call	_nd_hal_i2c_write	;wreg free
	line	118
	
l254:
	return	;funcret
	callstack 0
GLOBAL	__end_of_i2c_cmd
	__end_of_i2c_cmd:
	signat	_i2c_cmd,8313

;; *************** function _spi_cmd *****************
;; Defined at:
;;		line 52 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   19[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  command         1   21[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  r               1   24[COMRAM] enum E50
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         6       0       0       0       0       0       0
;;Total ram usage:        6 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_nd_hal_gpio_write
;;		_nd_hal_spi_write
;; This function is called by:
;;		_nd_bus_cmd
;; This function uses a non-reentrant model
;;
psect	text57,class=CODE,space=0,reloc=2,group=0
	line	52
global __ptext57
__ptext57:
psect	text57
	file	"../../src/core/nd_bus.c"
	line	52
	
_spi_cmd:
;incstack = 0
	callstack 21
	line	55
	
l4866:
	lfsr	2,03h
	movf	((c:spi_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5040
incf	postinc2,w
	btfsc	status,2
	goto	u5041
	goto	u5040

u5041:
	goto	l229
u5040:
	line	56
	
l4868:
	lfsr	2,03h
	movf	((c:spi_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	
l229:
	line	57
	movlw	low(09h)
	addwf	((c:spi_cmd@bus))^00h,c,w
	movwf	((c:nd_hal_spi_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:spi_cmd@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_spi_write@cfg))^00h,c
		movlw	low(spi_cmd@command)
	movwf	((c:nd_hal_spi_write@data))^00h,c

	movlw	low(01h)
	movwf	((c:nd_hal_spi_write@octets))^00h,c
	movlw	high(01h)
	movwf	((c:nd_hal_spi_write@octets+1))^00h,c
	movlw	low highword(01h)
	movwf	((c:nd_hal_spi_write@octets+2))^00h,c
	movlw	high highword(01h)
	movwf	((c:nd_hal_spi_write@octets+3))^00h,c
	call	_nd_hal_spi_write	;wreg free
	movwf	((c:spi_cmd@r))^00h,c
	line	58
	
l4870:
	lfsr	2,03h
	movf	((c:spi_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5050
incf	postinc2,w
	btfsc	status,2
	goto	u5051
	goto	u5050

u5051:
	goto	l4874
u5050:
	line	59
	
l4872:
	lfsr	2,03h
	movf	((c:spi_cmd@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_cmd@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	60
	
l4874:
	movf	((c:spi_cmd@r))^00h,c,w
	line	61
	
l231:
	return	;funcret
	callstack 0
GLOBAL	__end_of_spi_cmd
	__end_of_spi_cmd:
	signat	_spi_cmd,8313
	global	_st77_fill_pixels

;; *************** function _st77_fill_pixels *****************
;; Defined at:
;;		line 71 in file "../../src/panels/color/nd_st77xx.c"
;; Parameters:    Size  Location     Type
;;  p               2   86[COMRAM] PTR struct nd_panel
;;		 -> panel(29), 
;;  c               4   88[COMRAM] unsigned long 
;;  count           4   92[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  px              2   96[COMRAM] unsigned char [2]
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        10       0       0       0       0       0       0
;;      Locals:         2       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        12       0       0       0       0       0       0
;;Total ram usage:       12 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 5
;; This function calls:
;;		_nd_bus_fill
;;		_nd_color_pack
;; This function is called by:
;;		_nd_gfx_fill_rect
;;		_nd_gfx_pixel
;; This function uses a non-reentrant model
;;
psect	text58,class=CODE,space=0,reloc=2,group=0
	file	"../../src/panels/color/nd_st77xx.c"
	line	71
global __ptext58
__ptext58:
psect	text58
	file	"../../src/panels/color/nd_st77xx.c"
	line	71
	
_st77_fill_pixels:
;incstack = 0
	callstack 20
	line	74
	
l5320:
		movlw	low(st77_fill_pixels@px)
	movwf	((c:nd_color_pack@out))^00h,c

	movlw	low(0)
	movwf	((c:nd_color_pack@octet_index))^00h,c
	movlw	high(0)
	movwf	((c:nd_color_pack@octet_index+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_color_pack@octet_index+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_color_pack@octet_index+3))^00h,c
	movff	(c:st77_fill_pixels@c),(c:nd_color_pack@c)
	movff	(c:st77_fill_pixels@c+1),(c:nd_color_pack@c+1)
	movff	(c:st77_fill_pixels@c+2),(c:nd_color_pack@c+2)
	movff	(c:st77_fill_pixels@c+3),(c:nd_color_pack@c+3)
	movlw	low(05h)
	movwf	((c:nd_color_pack@fmt))^00h,c
	lfsr	2,011h
	movf	((c:st77_fill_pixels@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_fill_pixels@p+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((c:nd_color_pack@order))^00h,c
	call	_nd_color_pack	;wreg free
	line	75
	
l5322:
;	Return value of _st77_fill_pixels is never used
	lfsr	2,02h
	movf	((c:st77_fill_pixels@p))^00h,c,w
	addwf	fsr2l
	movf	((c:st77_fill_pixels@p+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_bus_fill@bus)
	movff	postdec2,(c:nd_bus_fill@bus+1)
		movlw	low(st77_fill_pixels@px)
	movwf	((c:nd_bus_fill@pattern))^00h,c

	movlw	low(02h)
	movwf	((c:nd_bus_fill@pattern_octets))^00h,c
	movff	(c:st77_fill_pixels@count),(c:nd_bus_fill@count)
	movff	(c:st77_fill_pixels@count+1),(c:nd_bus_fill@count+1)
	movff	(c:st77_fill_pixels@count+2),(c:nd_bus_fill@count+2)
	movff	(c:st77_fill_pixels@count+3),(c:nd_bus_fill@count+3)
	call	_nd_bus_fill	;wreg free
	line	76
	
l1011:
	return	;funcret
	callstack 0
GLOBAL	__end_of_st77_fill_pixels
	__end_of_st77_fill_pixels:
	signat	_st77_fill_pixels,12409
	global	_nd_bus_fill

;; *************** function _nd_bus_fill *****************
;; Defined at:
;;		line 313 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   76[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  pattern         1   78[COMRAM] PTR const unsigned char 
;;		 -> st77_fill_pixels@px(2), 
;;  pattern_octe    1   79[COMRAM] unsigned char 
;;  count           4   80[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, pcl, pclath, pclatu, tosl, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:        10       0       0       0       0       0       0
;;Total ram usage:       10 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 4
;; This function calls:
;;		_i2c_fill
;;		_par_fill
;;		_spi_fill
;; This function is called by:
;;		_st77_fill_pixels
;; This function uses a non-reentrant model
;;
psect	text59,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_bus.c"
	line	313
global __ptext59
__ptext59:
psect	text59
	file	"../../src/core/nd_bus.c"
	line	313
	
_nd_bus_fill:
;incstack = 0
	callstack 20
	line	316
	
l5054:
	movf	((c:nd_bus_fill@bus))^00h,c,w
iorwf	((c:nd_bus_fill@bus+1))^00h,c,w
	btfsc	status,2
	goto	u5351
	goto	u5350

u5351:
	goto	l5058
u5350:
	
l5056:
	movff	(c:nd_bus_fill@bus),fsr2l
	movff	(c:nd_bus_fill@bus+1),fsr2h
	movf	postinc2,w
iorwf	postinc2,w
	btfss	status,2
	goto	u5361
	goto	u5360

u5361:
	goto	l5062
u5360:
	
l5058:
	movlw	(-1)&0ffh
	goto	l366
	line	317
	
l5062:
	movf	((c:nd_bus_fill@count))^00h,c,w
iorwf	((c:nd_bus_fill@count+1))^00h,c,w
iorwf	((c:nd_bus_fill@count+2))^00h,c,w
iorwf	((c:nd_bus_fill@count+3))^00h,c,w
	btfss	status,2
	goto	u5371
	goto	u5370

u5371:
	goto	l5068
u5370:
	
l5064:
	movlw	(0)&0ffh
	goto	l366
	line	318
	
l5068:
		movff	(c:nd_bus_fill@bus),(c:par_fill@bus)
	movff	(c:nd_bus_fill@bus+1),(c:par_fill@bus+1)

		movff	(c:nd_bus_fill@pattern),(c:par_fill@pattern)

	movff	(c:nd_bus_fill@pattern_octets),(c:par_fill@pattern_octets)
	movff	(c:nd_bus_fill@count),(c:par_fill@count)
	movff	(c:nd_bus_fill@count+1),(c:par_fill@count+1)
	movff	(c:nd_bus_fill@count+2),(c:par_fill@count+2)
	movff	(c:nd_bus_fill@count+3),(c:par_fill@count+3)
	movff	(c:nd_bus_fill@bus),fsr2l
	movff	(c:nd_bus_fill@bus+1),fsr2h
	movff	postinc2,??_nd_bus_fill+0+0
	movff	postdec2,??_nd_bus_fill+0+0+1
	movlw	08h
	addwf	(??_nd_bus_fill+0+0)^00h,c
	movlw	0
	addwfc	(??_nd_bus_fill+0+1)^00h,c
	movff	??_nd_bus_fill+0+0,tblptrl
	movff	??_nd_bus_fill+0+1,tblptrh
	if	0	;tblptru may be non-zero
	clrf	tblptru
	endif
	if	0	;tblptru may be non-zero
	global __mediumconst
movlw	low highword(__mediumconst)
	movwf	tblptru
	endif
	call	u5388
	goto	u5389
u5388:
	push
	movwf	pclath
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl
	tblrd	*+
	
	movf	tablat,w
	movwf	tosl+1
	movf	tblptru,w
	movwf	tosl+2
	movf	pclath,w
	
	return	;indir
	u5389:
	line	319
	
l366:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_bus_fill
	__end_of_nd_bus_fill:
	signat	_nd_bus_fill,16505
	global	_spi_fill
	global	_i2c_fill
	global	_par_fill

;; *************** function _par_fill *****************
;; Defined at:
;;		line 210 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   32[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  pattern         1   34[COMRAM] PTR const unsigned char 
;;		 -> st77_fill_pixels@px(2), 
;;  pattern_octe    1   35[COMRAM] unsigned char 
;;  count           4   36[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  i               4   42[COMRAM] unsigned long 
;;  r               1   46[COMRAM] enum E50
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         5       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:        15       0       0       0       0       0       0
;;Total ram usage:       15 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_write
;;		_nd_hal_par_write
;; This function is called by:
;;		_nd_bus_fill
;; This function uses a non-reentrant model
;;
psect	text60,class=CODE,space=0,reloc=2,group=0
	line	210
global __ptext60
__ptext60:
psect	text60
	file	"../../src/core/nd_bus.c"
	line	210
	
_par_fill:
;incstack = 0
	callstack 22
	line	215
	
l4960:
	lfsr	2,03h
	movf	((c:par_fill@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_fill@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5170
incf	postinc2,w
	btfsc	status,2
	goto	u5171
	goto	u5170

u5171:
	goto	l4964
u5170:
	line	216
	
l4962:
	lfsr	2,03h
	movf	((c:par_fill@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:par_fill@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	217
	
l4964:
	movlw	low(0)
	movwf	((c:par_fill@i))^00h,c
	movlw	high(0)
	movwf	((c:par_fill@i+1))^00h,c
	movlw	low highword(0)
	movwf	((c:par_fill@i+2))^00h,c
	movlw	high highword(0)
	movwf	((c:par_fill@i+3))^00h,c
	goto	l302
	line	218
	
l4966:
	movlw	low(09h)
	addwf	((c:par_fill@bus))^00h,c,w
	movwf	((c:nd_hal_par_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:par_fill@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_par_write@cfg))^00h,c
		movff	(c:par_fill@pattern),(c:nd_hal_par_write@data)

	movf	((c:par_fill@pattern_octets))^00h,c,w
	movwf	((c:nd_hal_par_write@octets))^00h,c
	clrf	((c:nd_hal_par_write@octets+1))^00h,c
	clrf	((c:nd_hal_par_write@octets+2))^00h,c
	clrf	((c:nd_hal_par_write@octets+3))^00h,c

	call	_nd_hal_par_write	;wreg free
	movwf	((c:par_fill@r))^00h,c
	line	219
	
l4968:
	movf	((c:par_fill@r))^00h,c,w
	btfsc	status,2
	goto	u5181
	goto	u5180
u5181:
	goto	l4974
u5180:
	
l4970:
	movf	((c:par_fill@r))^00h,c,w
	goto	l305
	line	220
	
l4974:
	movlw	low(01h)
	addwf	((c:par_fill@i))^00h,c
	movlw	0
	addwfc	((c:par_fill@i+1))^00h,c
	addwfc	((c:par_fill@i+2))^00h,c
	addwfc	((c:par_fill@i+3))^00h,c
	
l302:
		movf	((c:par_fill@count))^00h,c,w
	subwf	((c:par_fill@i))^00h,c,w
	movf	((c:par_fill@count+1))^00h,c,w
	subwfb	((c:par_fill@i+1))^00h,c,w
	movf	((c:par_fill@count+2))^00h,c,w
	subwfb	((c:par_fill@i+2))^00h,c,w
	movf	((c:par_fill@count+3))^00h,c,w
	subwfb	((c:par_fill@i+3))^00h,c,w
	btfss	status,0
	goto	u5191
	goto	u5190

u5191:
	goto	l4966
u5190:
	line	221
	
l4976:
	movlw	(0)&0ffh
	line	222
	
l305:
	return	;funcret
	callstack 0
GLOBAL	__end_of_par_fill
	__end_of_par_fill:
	signat	_par_fill,16505

;; *************** function _i2c_fill *****************
;; Defined at:
;;		line 125 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   32[COMRAM] PTR struct nd_bus
;;  pattern         2   34[COMRAM] PTR const unsigned char 
;;  pattern_octe    1   36[COMRAM] unsigned char 
;;  count           4   37[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  this_octets     4   66[COMRAM] unsigned long 
;;  r               1   70[COMRAM] enum E50
;;  chunk          16   46[COMRAM] unsigned char [16]
;;  remaining       4   71[COMRAM] unsigned long 
;;  i               1   76[COMRAM] unsigned char 
;;  n               1   75[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:        31       0       0       0       0       0       0
;;      Temps:          5       0       0       0       0       0       0
;;      Totals:        44       0       0       0       0       0       0
;;Total ram usage:       44 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		___lbdiv
;;		___lbmod
;;		___lldiv
;;		___lmul
;;		___lwdiv
;;		_nd_hal_i2c_write
;; This function is called by:
;;		_nd_bus_fill
;; This function uses a non-reentrant model
;;
psect	text61,class=CODE,space=0,reloc=2,group=0
	line	125
global __ptext61
__ptext61:
psect	text61
	file	"../../src/core/nd_bus.c"
	line	125
	
_i2c_fill:
;incstack = 0
	callstack 22
	line	135
	
l4898:
	movff	(c:i2c_fill@count),(c:i2c_fill@remaining)
	movff	(c:i2c_fill@count+1),(c:i2c_fill@remaining+1)
	movff	(c:i2c_fill@count+2),(c:i2c_fill@remaining+2)
	movff	(c:i2c_fill@count+3),(c:i2c_fill@remaining+3)
	line	137
	
l4900:
	movf	((c:i2c_fill@pattern_octets))^00h,c,w
	btfsc	status,2
	goto	u5081
	goto	u5080
u5081:
	goto	l4904
u5080:
	
l4902:
		movlw	011h-1
	cpfsgt	((c:i2c_fill@pattern_octets))^00h,c
	goto	u5091
	goto	u5090

u5091:
	goto	l4908
u5090:
	line	138
	
l4904:
	movlw	(-1)&0ffh
	goto	l263
	line	140
	
l4908:
	movlw	high(010h)
	movwf	((c:___lwdiv@dividend+1))^00h,c
	movlw	low(010h)
	movwf	((c:___lwdiv@dividend))^00h,c
	movff	(c:i2c_fill@pattern_octets),(c:___lwdiv@divisor)
	clrf	((c:___lwdiv@divisor+1))^00h,c
	call	___lwdiv	;wreg free
	movf	(0+?___lwdiv)^00h,c,w
	mulwf	((c:i2c_fill@pattern_octets))^00h,c
	movff	prodl,(c:i2c_fill@n)
	line	141
	
l4910:
	clrf	((c:i2c_fill@i))^00h,c
	goto	l4916
	line	142
	
l4912:
	movff	(c:i2c_fill@pattern_octets),(c:___lbmod@divisor)
	movf	((c:i2c_fill@i))^00h,c,w
	
	call	___lbmod
	movwf	(??_i2c_fill+0+0)^00h,c
	movf	((??_i2c_fill+0+0))^00h,c,w
	addwf	((c:i2c_fill@pattern))^00h,c,w
	movwf	c:fsr2l
	movlw	0
	addwfc	((c:i2c_fill@pattern+1))^00h,c,w
	movwf	1+c:fsr2l
	movf	((c:i2c_fill@i))^00h,c,w
	addlw	low(i2c_fill@chunk)
	movwf	fsr1l
	clrf	fsr1h
	movff	indf2,indf1
	
l4914:
	incf	((c:i2c_fill@i))^00h,c
	
l4916:
		movf	((c:i2c_fill@n))^00h,c,w
	subwf	((c:i2c_fill@i))^00h,c,w
	btfss	status,0
	goto	u5101
	goto	u5100

u5101:
	goto	l4912
u5100:
	goto	l4932
	line	145
	
l4918:
	movff	(c:i2c_fill@pattern_octets),(c:___lbdiv@divisor)
	movf	((c:i2c_fill@n))^00h,c,w
	
	call	___lbdiv
	movwf	(??_i2c_fill+0+0)^00h,c
	movff	(??_i2c_fill+0+0),??_i2c_fill+1+0
	clrf	(??_i2c_fill+1+0+1)^00h,c
	clrf	(??_i2c_fill+1+0+2)^00h,c
	clrf	(??_i2c_fill+1+0+3)^00h,c
		movf	((c:i2c_fill@remaining))^00h,c,w
	subwf	(??_i2c_fill+1+0)^00h,c,w
	movf	((c:i2c_fill@remaining+1))^00h,c,w
	subwfb	(??_i2c_fill+1+1)^00h,c,w
	movf	((c:i2c_fill@remaining+2))^00h,c,w
	subwfb	(??_i2c_fill+1+2)^00h,c,w
	movf	((c:i2c_fill@remaining+3))^00h,c,w
	subwfb	(??_i2c_fill+1+3)^00h,c,w
	btfss	status,0
	goto	u5111
	goto	u5110

u5111:
	goto	l4922
u5110:
	
l4920:
	movff	(c:i2c_fill@remaining),(c:_i2c_fill$1057)
	movff	(c:i2c_fill@remaining+1),(c:_i2c_fill$1057+1)
	movff	(c:i2c_fill@remaining+2),(c:_i2c_fill$1057+2)
	movff	(c:i2c_fill@remaining+3),(c:_i2c_fill$1057+3)
	goto	l272
	
l4922:
	movff	(c:i2c_fill@pattern_octets),(c:___lbdiv@divisor)
	movf	((c:i2c_fill@n))^00h,c,w
	
	call	___lbdiv
	movwf	(??_i2c_fill+0+0)^00h,c
	movf	((??_i2c_fill+0+0))^00h,c,w
	movwf	((c:_i2c_fill$1057))^00h,c
	clrf	((c:_i2c_fill$1057+1))^00h,c
	clrf	((c:_i2c_fill$1057+2))^00h,c
	clrf	((c:_i2c_fill$1057+3))^00h,c

	
l272:
	movf	((c:i2c_fill@pattern_octets))^00h,c,w
	movwf	((c:___lmul@multiplier))^00h,c
	clrf	((c:___lmul@multiplier+1))^00h,c
	clrf	((c:___lmul@multiplier+2))^00h,c
	clrf	((c:___lmul@multiplier+3))^00h,c

	movff	(c:_i2c_fill$1057),(c:___lmul@multiplicand)
	movff	(c:_i2c_fill$1057+1),(c:___lmul@multiplicand+1)
	movff	(c:_i2c_fill$1057+2),(c:___lmul@multiplicand+2)
	movff	(c:_i2c_fill$1057+3),(c:___lmul@multiplicand+3)
	call	___lmul	;wreg free
	movff	0+?___lmul,(c:i2c_fill@this_octets)
	movff	1+?___lmul,(c:i2c_fill@this_octets+1)
	movff	2+?___lmul,(c:i2c_fill@this_octets+2)
	movff	3+?___lmul,(c:i2c_fill@this_octets+3)
	
	line	148
	movlw	low(09h)
	addwf	((c:i2c_fill@bus))^00h,c,w
	movwf	((c:nd_hal_i2c_write@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:i2c_fill@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_i2c_write@cfg))^00h,c
	movlw	low(040h)
	movwf	((c:nd_hal_i2c_write@prefix))^00h,c
		movlw	low(i2c_fill@chunk)
	movwf	((c:nd_hal_i2c_write@data))^00h,c

	movff	(c:i2c_fill@this_octets),(c:nd_hal_i2c_write@octets)
	movff	(c:i2c_fill@this_octets+1),(c:nd_hal_i2c_write@octets+1)
	movff	(c:i2c_fill@this_octets+2),(c:nd_hal_i2c_write@octets+2)
	movff	(c:i2c_fill@this_octets+3),(c:nd_hal_i2c_write@octets+3)
	call	_nd_hal_i2c_write	;wreg free
	movwf	((c:i2c_fill@r))^00h,c
	line	150
	
l4924:
	movf	((c:i2c_fill@r))^00h,c,w
	btfsc	status,2
	goto	u5121
	goto	u5120
u5121:
	goto	l4930
u5120:
	
l4926:
	movf	((c:i2c_fill@r))^00h,c,w
	goto	l263
	line	151
	
l4930:
	movff	(c:i2c_fill@this_octets),(c:___lldiv@dividend)
	movff	(c:i2c_fill@this_octets+1),(c:___lldiv@dividend+1)
	movff	(c:i2c_fill@this_octets+2),(c:___lldiv@dividend+2)
	movff	(c:i2c_fill@this_octets+3),(c:___lldiv@dividend+3)
	movf	((c:i2c_fill@pattern_octets))^00h,c,w
	movwf	((c:___lldiv@divisor))^00h,c
	clrf	((c:___lldiv@divisor+1))^00h,c
	clrf	((c:___lldiv@divisor+2))^00h,c
	clrf	((c:___lldiv@divisor+3))^00h,c

	call	___lldiv	;wreg free
	movf	(0+?___lldiv)^00h,c,w
	subwf	((c:i2c_fill@remaining))^00h,c
	movf	(1+?___lldiv)^00h,c,w
	subwfb	((c:i2c_fill@remaining+1))^00h,c
	movf	(2+?___lldiv)^00h,c,w
	subwfb	((c:i2c_fill@remaining+2))^00h,c
	movf	(3+?___lldiv)^00h,c,w
	subwfb	((c:i2c_fill@remaining+3))^00h,c

	line	144
	
l4932:
	movf	((c:i2c_fill@remaining))^00h,c,w
iorwf	((c:i2c_fill@remaining+1))^00h,c,w
iorwf	((c:i2c_fill@remaining+2))^00h,c,w
iorwf	((c:i2c_fill@remaining+3))^00h,c,w
	btfss	status,2
	goto	u5131
	goto	u5130

u5131:
	goto	l4918
u5130:
	line	153
	
l4934:
	movlw	(0)&0ffh
	line	154
	
l263:
	return	;funcret
	callstack 0
GLOBAL	__end_of_i2c_fill
	__end_of_i2c_fill:
	signat	_i2c_fill,16505

;; *************** function _spi_fill *****************
;; Defined at:
;;		line 70 in file "../../src/core/nd_bus.c"
;; Parameters:    Size  Location     Type
;;  bus             2   32[COMRAM] PTR struct nd_bus
;;		 -> bus(50), 
;;  pattern         1   34[COMRAM] PTR const unsigned char 
;;		 -> st77_fill_pixels@px(2), 
;;  pattern_octe    1   35[COMRAM] unsigned char 
;;  count           4   36[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:        10       0       0       0       0       0       0
;;Total ram usage:       10 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 3
;; This function calls:
;;		_nd_hal_gpio_write
;;		_nd_hal_spi_fill
;; This function is called by:
;;		_nd_bus_fill
;; This function uses a non-reentrant model
;;
psect	text62,class=CODE,space=0,reloc=2,group=0
	line	70
global __ptext62
__ptext62:
psect	text62
	file	"../../src/core/nd_bus.c"
	line	70
	
_spi_fill:
;incstack = 0
	callstack 20
	line	73
	
l4884:
	lfsr	2,03h
	movf	((c:spi_fill@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_fill@bus+1))^00h,c,w
	addwfc	fsr2h
	incf	postinc2,w
	bnz	u5070
incf	postinc2,w
	btfsc	status,2
	goto	u5071
	goto	u5070

u5071:
	goto	l238
u5070:
	line	74
	
l4886:
	lfsr	2,03h
	movf	((c:spi_fill@bus))^00h,c,w
	addwf	fsr2l
	movf	((c:spi_fill@bus+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	
l238:
	line	75
	movlw	low(09h)
	addwf	((c:spi_fill@bus))^00h,c,w
	movwf	((c:nd_hal_spi_fill@cfg))^00h,c
	movlw	high(09h)
	addwfc	((c:spi_fill@bus+1))^00h,c,w
	movwf	1+((c:nd_hal_spi_fill@cfg))^00h,c
		movff	(c:spi_fill@pattern),(c:nd_hal_spi_fill@pattern)

	movff	(c:spi_fill@pattern_octets),(c:nd_hal_spi_fill@pattern_octets)
	movff	(c:spi_fill@count),(c:nd_hal_spi_fill@count)
	movff	(c:spi_fill@count+1),(c:nd_hal_spi_fill@count+1)
	movff	(c:spi_fill@count+2),(c:nd_hal_spi_fill@count+2)
	movff	(c:spi_fill@count+3),(c:nd_hal_spi_fill@count+3)
	call	_nd_hal_spi_fill	;wreg free
	line	76
	
l239:
	return	;funcret
	callstack 0
GLOBAL	__end_of_spi_fill
	__end_of_spi_fill:
	signat	_spi_fill,16505
	global	_nd_hal_spi_fill

;; *************** function _nd_hal_spi_fill *****************
;; Defined at:
;;		line 156 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  cfg             2   19[COMRAM] PTR const struct .
;;  pattern         1   21[COMRAM] PTR const unsigned char 
;;		 -> st77_fill_pixels@px(2), 
;;  pattern_octe    1   22[COMRAM] unsigned char 
;;  count           4   23[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  r               1   31[COMRAM] enum E50
;;  n               4   27[COMRAM] unsigned long 
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         5       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        13       0       0       0       0       0       0
;;Total ram usage:       13 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_nd_hal_spi_write
;; This function is called by:
;;		_spi_fill
;; This function uses a non-reentrant model
;;
psect	text63,class=CODE,space=0,reloc=2,group=0
	file	"nd_hal_pic.c"
	line	156
global __ptext63
__ptext63:
psect	text63
	file	"nd_hal_pic.c"
	line	156
	
_nd_hal_spi_fill:
;incstack = 0
	callstack 20
	line	160
	
l4734:
	movlw	low(0)
	movwf	((c:nd_hal_spi_fill@n))^00h,c
	movlw	high(0)
	movwf	((c:nd_hal_spi_fill@n+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_hal_spi_fill@n+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_hal_spi_fill@n+3))^00h,c
	goto	l128
	line	161
	
l4736:
		movff	(c:nd_hal_spi_fill@cfg),(c:nd_hal_spi_write@cfg)
	movff	(c:nd_hal_spi_fill@cfg+1),(c:nd_hal_spi_write@cfg+1)

		movff	(c:nd_hal_spi_fill@pattern),(c:nd_hal_spi_write@data)

	movf	((c:nd_hal_spi_fill@pattern_octets))^00h,c,w
	movwf	((c:nd_hal_spi_write@octets))^00h,c
	clrf	((c:nd_hal_spi_write@octets+1))^00h,c
	clrf	((c:nd_hal_spi_write@octets+2))^00h,c
	clrf	((c:nd_hal_spi_write@octets+3))^00h,c

	call	_nd_hal_spi_write	;wreg free
	movwf	((c:nd_hal_spi_fill@r))^00h,c
	line	162
	
l4738:
	movf	((c:nd_hal_spi_fill@r))^00h,c,w
	btfsc	status,2
	goto	u4891
	goto	u4890
u4891:
	goto	l4744
u4890:
	
l4740:
	movf	((c:nd_hal_spi_fill@r))^00h,c,w
	goto	l131
	line	163
	
l4744:
	movlw	low(01h)
	addwf	((c:nd_hal_spi_fill@n))^00h,c
	movlw	0
	addwfc	((c:nd_hal_spi_fill@n+1))^00h,c
	addwfc	((c:nd_hal_spi_fill@n+2))^00h,c
	addwfc	((c:nd_hal_spi_fill@n+3))^00h,c
	
l128:
		movf	((c:nd_hal_spi_fill@count))^00h,c,w
	subwf	((c:nd_hal_spi_fill@n))^00h,c,w
	movf	((c:nd_hal_spi_fill@count+1))^00h,c,w
	subwfb	((c:nd_hal_spi_fill@n+1))^00h,c,w
	movf	((c:nd_hal_spi_fill@count+2))^00h,c,w
	subwfb	((c:nd_hal_spi_fill@n+2))^00h,c,w
	movf	((c:nd_hal_spi_fill@count+3))^00h,c,w
	subwfb	((c:nd_hal_spi_fill@n+3))^00h,c,w
	btfss	status,0
	goto	u4901
	goto	u4900

u4901:
	goto	l4736
u4900:
	line	164
	
l4746:
	movlw	(0)&0ffh
	line	165
	
l131:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_spi_fill
	__end_of_nd_hal_spi_fill:
	signat	_nd_hal_spi_fill,16505
	global	_nd_hal_spi_write

;; *************** function _nd_hal_spi_write *****************
;; Defined at:
;;		line 137 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  cfg             2    6[COMRAM] PTR const struct .
;;  data            1    8[COMRAM] PTR const unsigned char 
;;		 -> st77_fill_pixels@px(2), st77_set_window@buf(4), nd_bus_data_u8@value(1), spi_cmd@command(1), 
;;  octets          4    9[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  i               4   13[COMRAM] unsigned long 
;;  v               1   18[COMRAM] unsigned char 
;;  b               1   17[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         7       0       0       0       0       0       0
;;      Locals:         6       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        13       0       0       0       0       0       0
;;Total ram usage:       13 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_hal_gpio_write
;; This function is called by:
;;		_nd_hal_spi_fill
;;		_spi_cmd
;;		_spi_data
;; This function uses a non-reentrant model
;;
psect	text64,class=CODE,space=0,reloc=2,group=0
	line	137
global __ptext64
__ptext64:
psect	text64
	file	"nd_hal_pic.c"
	line	137
	
_nd_hal_spi_write:
;incstack = 0
	callstack 21
	line	142
	
l4702:
	movf	((c:nd_hal_spi_write@cfg))^00h,c,w
iorwf	((c:nd_hal_spi_write@cfg+1))^00h,c,w
	btfsc	status,2
	goto	u4831
	goto	u4830

u4831:
	goto	l4706
u4830:
	
l4704:
	movf	((c:nd_hal_spi_write@data))^00h,c,w
	btfss	status,2
	goto	u4841
	goto	u4840
u4841:
	goto	l4710
u4840:
	
l4706:
	movlw	(-1)&0ffh
	goto	l120
	line	144
	
l4710:
	movlw	low(0)
	movwf	((c:nd_hal_spi_write@i))^00h,c
	movlw	high(0)
	movwf	((c:nd_hal_spi_write@i+1))^00h,c
	movlw	low highword(0)
	movwf	((c:nd_hal_spi_write@i+2))^00h,c
	movlw	high highword(0)
	movwf	((c:nd_hal_spi_write@i+3))^00h,c
	goto	l121
	line	145
	
l4712:
	movf	((c:nd_hal_spi_write@data))^00h,c,w
	addwf	((c:nd_hal_spi_write@i))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movf	indf2,w
	movwf	((c:nd_hal_spi_write@v))^00h,c
	line	146
	
l4714:
	clrf	((c:nd_hal_spi_write@b))^00h,c
	line	147
	
l4720:
	lfsr	2,02h
	movf	((c:nd_hal_spi_write@cfg))^00h,c,w
	addwf	fsr2l
	movf	((c:nd_hal_spi_write@cfg+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	
	btfsc	((c:nd_hal_spi_write@v))^00h,c,(7)&7
	goto	u4851
	goto	u4850
u4851:
	movlw	1
	goto	u4860
u4850:
	movlw	0
u4860:
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	148
	movff	(c:nd_hal_spi_write@cfg),fsr2l
	movff	(c:nd_hal_spi_write@cfg+1),fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(01h)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	149
	movff	(c:nd_hal_spi_write@cfg),fsr2l
	movff	(c:nd_hal_spi_write@cfg+1),fsr2h
	movff	postinc2,(c:nd_hal_gpio_write@pin)
	movff	postdec2,(c:nd_hal_gpio_write@pin+1)
	movlw	low(0)
	movwf	((c:nd_hal_gpio_write@level))^00h,c
	call	_nd_hal_gpio_write	;wreg free
	line	150
	
l4722:
	movf	((c:nd_hal_spi_write@v))^00h,c,w
	addwf	((c:nd_hal_spi_write@v))^00h,c,w
	movwf	((c:nd_hal_spi_write@v))^00h,c
	line	151
	
l4724:
	incf	((c:nd_hal_spi_write@b))^00h,c
	
l4726:
		movlw	08h-1
	cpfsgt	((c:nd_hal_spi_write@b))^00h,c
	goto	u4871
	goto	u4870

u4871:
	goto	l4720
u4870:
	line	152
	
l4728:
	movlw	low(01h)
	addwf	((c:nd_hal_spi_write@i))^00h,c
	movlw	0
	addwfc	((c:nd_hal_spi_write@i+1))^00h,c
	addwfc	((c:nd_hal_spi_write@i+2))^00h,c
	addwfc	((c:nd_hal_spi_write@i+3))^00h,c
	
l121:
		movf	((c:nd_hal_spi_write@octets))^00h,c,w
	subwf	((c:nd_hal_spi_write@i))^00h,c,w
	movf	((c:nd_hal_spi_write@octets+1))^00h,c,w
	subwfb	((c:nd_hal_spi_write@i+1))^00h,c,w
	movf	((c:nd_hal_spi_write@octets+2))^00h,c,w
	subwfb	((c:nd_hal_spi_write@i+2))^00h,c,w
	movf	((c:nd_hal_spi_write@octets+3))^00h,c,w
	subwfb	((c:nd_hal_spi_write@i+3))^00h,c,w
	btfss	status,0
	goto	u4881
	goto	u4880

u4881:
	goto	l4712
u4880:
	line	153
	
l4730:
	movlw	(0)&0ffh
	line	154
	
l120:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_spi_write
	__end_of_nd_hal_spi_write:
	signat	_nd_hal_spi_write,12409
	global	_nd_hal_par_write

;; *************** function _nd_hal_par_write *****************
;; Defined at:
;;		line 203 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  cfg             2    0[COMRAM] PTR const struct .
;;  data            1    2[COMRAM] PTR const unsigned char 
;;		 -> st77_fill_pixels@px(2), st77_set_window@buf(4), nd_bus_data_u8@value(1), par_cmd@command(1), 
;;  octets          4    3[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         7       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         7       0       0       0       0       0       0
;;Total ram usage:        7 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_par_cmd
;;		_par_data
;;		_par_fill
;; This function uses a non-reentrant model
;;
psect	text65,class=CODE,space=0,reloc=2,group=0
	line	203
global __ptext65
__ptext65:
psect	text65
	file	"nd_hal_pic.c"
	line	203
	
_nd_hal_par_write:
;incstack = 0
	callstack 22
	line	204
	
l4754:
	movlw	(-4)&0ffh
	
l165:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_par_write
	__end_of_nd_hal_par_write:
	signat	_nd_hal_par_write,12409
	global	_nd_hal_gpio_write

;; *************** function _nd_hal_gpio_write *****************
;; Defined at:
;;		line 62 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  pin             2    0[COMRAM] short 
;;  level           1    2[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  mask            1    5[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         3       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         6       0       0       0       0       0       0
;;Total ram usage:        6 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_hal_spi_init
;;		_nd_hal_spi_write
;;		_spi_begin
;;		_spi_select
;;		_spi_cmd
;;		_spi_data
;;		_spi_fill
;;		_i2c_begin
;;		_par_begin
;;		_par_select
;;		_par_cmd
;;		_par_data
;;		_par_fill
;;		_nd_bus_reset_pulse
;; This function uses a non-reentrant model
;;
psect	text66,class=CODE,space=0,reloc=2,group=0
	line	62
global __ptext66
__ptext66:
psect	text66
	file	"nd_hal_pic.c"
	line	62
	
_nd_hal_gpio_write:
;incstack = 0
	callstack 21
	line	65
	
l4688:
	movff	(c:nd_hal_gpio_write@pin),??_nd_hal_gpio_write+0+0
	movlw	07h
	andwf	(??_nd_hal_gpio_write+0+0)^00h,c
	movlw	(01h)&0ffh
	movwf	(??_nd_hal_gpio_write+1+0)^00h,c
	incf	(??_nd_hal_gpio_write+0+0)^00h,c
	goto	u4794
u4795:
	bcf	status,0
	rlcf	((??_nd_hal_gpio_write+1+0))^00h,c
u4794:
	decfsz	(??_nd_hal_gpio_write+0+0)^00h,c
	goto	u4795
	movf	((??_nd_hal_gpio_write+1+0))^00h,c,w
	movwf	((c:nd_hal_gpio_write@mask))^00h,c
	line	73
	movff	(c:nd_hal_gpio_write@pin),??_nd_hal_gpio_write+0+0
	movff	(c:nd_hal_gpio_write@pin+1),??_nd_hal_gpio_write+0+0+1
	rlcf	(??_nd_hal_gpio_write+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_write+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_write+0+0)^00h,c
	rlcf	(??_nd_hal_gpio_write+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_write+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_write+0+0)^00h,c
	rlcf	(??_nd_hal_gpio_write+0+1)^00h,c,w
	rrcf	(??_nd_hal_gpio_write+0+1)^00h,c
	rrcf	(??_nd_hal_gpio_write+0+0)^00h,c
	movf	(??_nd_hal_gpio_write+0+0)^00h,c,w
iorwf	(??_nd_hal_gpio_write+0+1)^00h,c,w
	btfss	status,2
	goto	u4801
	goto	u4800

u4801:
	goto	l4696
u4800:
	
l4690:
	movf	((c:nd_hal_gpio_write@level))^00h,c,w
	btfsc	status,2
	goto	u4811
	goto	u4810
u4811:
	goto	l4694
u4810:
	
l4692:
	movf	((c:nd_hal_gpio_write@mask))^00h,c,w	;volatile
	iorwf	((c:3978))^0f00h,c	;volatile
	goto	l84
	
l4694:
	movf	((c:nd_hal_gpio_write@mask))^00h,c,w
	xorlw	0ffh
	andwf	((c:3978))^0f00h,c	;volatile
	goto	l84
	line	74
	
l4696:
	movf	((c:nd_hal_gpio_write@level))^00h,c,w
	btfsc	status,2
	goto	u4821
	goto	u4820
u4821:
	goto	l4700
u4820:
	
l4698:
	movf	((c:nd_hal_gpio_write@mask))^00h,c,w	;volatile
	iorwf	((c:3979))^0f00h,c	;volatile
	goto	l84
	
l4700:
	movf	((c:nd_hal_gpio_write@mask))^00h,c,w
	xorlw	0ffh
	andwf	((c:3979))^0f00h,c	;volatile
	line	78
	
l84:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_gpio_write
	__end_of_nd_hal_gpio_write:
	signat	_nd_hal_gpio_write,8313
	global	_nd_hal_i2c_write

;; *************** function _nd_hal_i2c_write *****************
;; Defined at:
;;		line 195 in file "nd_hal_pic.c"
;; Parameters:    Size  Location     Type
;;  cfg             2    0[COMRAM] PTR const struct .
;;  prefix          1    2[COMRAM] unsigned char 
;;  data            1    3[COMRAM] PTR const unsigned char 
;;		 -> i2c_fill@chunk(16), i2c_cmd@command(1), 
;;  octets          4    4[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      enum E50
;; Registers used:
;;		wreg
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         8       0       0       0       0       0       0
;;Total ram usage:        8 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_i2c_cmd
;;		_i2c_data
;;		_i2c_fill
;; This function uses a non-reentrant model
;;
psect	text67,class=CODE,space=0,reloc=2,group=0
	line	195
global __ptext67
__ptext67:
psect	text67
	file	"nd_hal_pic.c"
	line	195
	
_nd_hal_i2c_write:
;incstack = 0
	callstack 22
	line	197
	
l4750:
	movlw	(-4)&0ffh
	
l153:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_hal_i2c_write
	__end_of_nd_hal_i2c_write:
	signat	_nd_hal_i2c_write,16505
	global	___lbmod

;; *************** function ___lbmod *****************
;; Defined at:
;;		line 4 in file "C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lbmod.c"
;; Parameters:    Size  Location     Type
;;  dividend        1    wreg     unsigned char 
;;  divisor         1    0[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  dividend        1    1[COMRAM] unsigned char 
;;  rem             1    3[COMRAM] unsigned char 
;;  counter         1    2[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         1       0       0       0       0       0       0
;;      Locals:         3       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_i2c_fill
;; This function uses a non-reentrant model
;;
psect	text68,class=CODE,space=0,reloc=2,group=1
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lbmod.c"
	line	4
global __ptext68
__ptext68:
psect	text68
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lbmod.c"
	line	4
	
___lbmod:
;incstack = 0
	callstack 22
	movwf	((c:___lbmod@dividend))^00h,c
	line	9
	
l4826:
	movlw	low(08h)
	movwf	((c:___lbmod@counter))^00h,c
	line	10
	
l4828:
	clrf	((c:___lbmod@rem))^00h,c
	line	12
	
l4830:
	bcf	status,0
	rlcf	((c:___lbmod@dividend))^00h,c,w
	rlcf	((c:___lbmod@rem))^00h,c,w
	movwf	((c:___lbmod@rem))^00h,c
	line	13
	
l4832:
	bcf status,0
	rlcf	((c:___lbmod@dividend))^00h,c

	line	14
	
l4834:
		movf	((c:___lbmod@divisor))^00h,c,w
	subwf	((c:___lbmod@rem))^00h,c,w
	btfss	status,0
	goto	u5001
	goto	u5000

u5001:
	goto	l4838
u5000:
	line	15
	
l4836:
	movf	((c:___lbmod@divisor))^00h,c,w
	subwf	((c:___lbmod@rem))^00h,c
	line	16
	
l4838:
	decfsz	((c:___lbmod@counter))^00h,c
	
	goto	l4830
	line	17
	
l4840:
	movf	((c:___lbmod@rem))^00h,c,w
	line	18
	
l1491:
	return	;funcret
	callstack 0
GLOBAL	__end_of___lbmod
	__end_of___lbmod:
	signat	___lbmod,8313
	global	___lbdiv

;; *************** function ___lbdiv *****************
;; Defined at:
;;		line 4 in file "C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lbdiv.c"
;; Parameters:    Size  Location     Type
;;  dividend        1    wreg     unsigned char 
;;  divisor         1    0[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  dividend        1    1[COMRAM] unsigned char 
;;  quotient        1    3[COMRAM] unsigned char 
;;  counter         1    2[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         1       0       0       0       0       0       0
;;      Locals:         3       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_i2c_fill
;; This function uses a non-reentrant model
;;
psect	text69,class=CODE,space=0,reloc=2,group=1
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lbdiv.c"
	line	4
global __ptext69
__ptext69:
psect	text69
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lbdiv.c"
	line	4
	
___lbdiv:
;incstack = 0
	callstack 22
	movwf	((c:___lbdiv@dividend))^00h,c
	line	9
	
l4800:
	clrf	((c:___lbdiv@quotient))^00h,c
	line	10
	
l4802:
	movf	((c:___lbdiv@divisor))^00h,c,w
	btfsc	status,2
	goto	u4971
	goto	u4970
u4971:
	goto	l4822
u4970:
	line	11
	
l4804:
	movlw	low(01h)
	movwf	((c:___lbdiv@counter))^00h,c
	line	12
	goto	l4810
	line	13
	
l4806:
	bcf status,0
	rlcf	((c:___lbdiv@divisor))^00h,c

	line	14
	
l4808:
	incf	((c:___lbdiv@counter))^00h,c
	line	12
	
l4810:
	
	btfss	((c:___lbdiv@divisor))^00h,c,(7)&7
	goto	u4981
	goto	u4980
u4981:
	goto	l4806
u4980:
	line	17
	
l4812:
	bcf status,0
	rlcf	((c:___lbdiv@quotient))^00h,c

	line	18
		movf	((c:___lbdiv@divisor))^00h,c,w
	subwf	((c:___lbdiv@dividend))^00h,c,w
	btfss	status,0
	goto	u4991
	goto	u4990

u4991:
	goto	l4818
u4990:
	line	19
	
l4814:
	movf	((c:___lbdiv@divisor))^00h,c,w
	subwf	((c:___lbdiv@dividend))^00h,c
	line	20
	
l4816:
	bsf	(0+(0/8)+(c:___lbdiv@quotient))^00h,c,(0)&7
	line	22
	
l4818:
	bcf status,0
	rrcf	((c:___lbdiv@divisor))^00h,c

	line	23
	
l4820:
	decfsz	((c:___lbdiv@counter))^00h,c
	
	goto	l4812
	line	25
	
l4822:
	movf	((c:___lbdiv@quotient))^00h,c,w
	line	26
	
l1485:
	return	;funcret
	callstack 0
GLOBAL	__end_of___lbdiv
	__end_of___lbdiv:
	signat	___lbdiv,8313
	global	_mark_dirty

;; *************** function _mark_dirty *****************
;; Defined at:
;;		line 113 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2    0[COMRAM] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  x               2    2[COMRAM] short 
;;  y               2    4[COMRAM] short 
;;  w               2    6[COMRAM] short 
;;  h               2    8[COMRAM] short 
;; Auto vars:     Size  Location     Type
;;  y1              2   21[COMRAM] short 
;;  x1              2   19[COMRAM] short 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        10       0       0       0       0       0       0
;;      Locals:         8       0       0       0       0       0       0
;;      Temps:          9       0       0       0       0       0       0
;;      Totals:        27       0       0       0       0       0       0
;;Total ram usage:       27 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_gfx_pixel
;;		_nd_gfx_fill_rect
;; This function uses a non-reentrant model
;;
psect	text70,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_gfx.c"
	line	113
global __ptext70
__ptext70:
psect	text70
	file	"../../src/core/nd_gfx.c"
	line	113
	
_mark_dirty:
;incstack = 0
	callstack 25
	line	117
	
l5180:
	lfsr	2,02h
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	btfss	status,2
	goto	u5491
	goto	u5490
u5491:
	goto	l5184
u5490:
	goto	l556
	line	118
	
l5184:
	btfsc	((c:mark_dirty@w+1))^00h,c,7
	goto	u5501
	movf	((c:mark_dirty@w+1))^00h,c,w
	bnz	u5500
	decf	((c:mark_dirty@w))^00h,c,w
	btfss	status,0
	goto	u5501
	goto	u5500

u5501:
	goto	l556
u5500:
	
l5186:
	btfsc	((c:mark_dirty@h+1))^00h,c,7
	goto	u5510
	movf	((c:mark_dirty@h+1))^00h,c,w
	bnz	u5511
	decf	((c:mark_dirty@h))^00h,c,w
	btfsc	status,0
	goto	u5511
	goto	u5510

u5511:
	goto	l5188
u5510:
	goto	l556
	line	120
	
l5188:
	lfsr	2,022h
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	btfss	status,2
	goto	u5521
	goto	u5520
u5521:
	goto	l5194
u5520:
	line	121
	
l5190:
	lfsr	2,01Ah
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:mark_dirty@x),postinc2
	movff	(c:mark_dirty@x+1),postdec2
	lfsr	2,01Ch
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:mark_dirty@y),postinc2
	movff	(c:mark_dirty@y+1),postdec2
	lfsr	2,01Eh
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:mark_dirty@w),postinc2
	movff	(c:mark_dirty@w+1),postdec2
	lfsr	2,020h
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:mark_dirty@h),postinc2
	movff	(c:mark_dirty@h+1),postdec2
	line	122
	lfsr	2,022h
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movlw	low(01h)
	movwf	indf2
	goto	l556
	line	125
	
l5194:
	lfsr	2,01Eh
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+0+0
	movff	postdec2,??_mark_dirty+0+0+1
	lfsr	2,01Ah
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+2+0
	movff	postdec2,??_mark_dirty+2+0+1
	movf	(??_mark_dirty+0+0)^00h,c,w
	addwf	(??_mark_dirty+2+0)^00h,c,w
	movwf	(??_mark_dirty+4+0)^00h,c
	movf	(??_mark_dirty+0+1)^00h,c,w
	addwfc	(??_mark_dirty+2+1)^00h,c,w
	movwf	1+(??_mark_dirty+4+0)^00h,c
	movf	((c:mark_dirty@w))^00h,c,w
	addwf	((c:mark_dirty@x))^00h,c,w
	movwf	(??_mark_dirty+6+0)^00h,c
	movf	((c:mark_dirty@w+1))^00h,c,w
	addwfc	((c:mark_dirty@x+1))^00h,c,w
	movwf	(??_mark_dirty+6+0+1)^00h,c
		movf	(??_mark_dirty+4+0)^00h,c,w
	subwf	(??_mark_dirty+6+0)^00h,c,w
	movf	(??_mark_dirty+6+1)^00h,c,w
	xorlw	80h
	movwf	(??_mark_dirty+8+0)^00h,c
	movf	(??_mark_dirty+4+1)^00h,c,w
	xorlw	80h
	subwfb	(??_mark_dirty+8+0)^00h,c,w
	btfss	status,0
	goto	u5531
	goto	u5530

u5531:
	goto	l5198
u5530:
	
l5196:
	movf	((c:mark_dirty@w))^00h,c,w
	addwf	((c:mark_dirty@x))^00h,c,w
	movwf	((c:mark_dirty@x1))^00h,c
	movf	((c:mark_dirty@w+1))^00h,c,w
	addwfc	((c:mark_dirty@x+1))^00h,c,w
	movwf	1+((c:mark_dirty@x1))^00h,c
	goto	l564
	
l5198:
	lfsr	2,01Eh
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+0+0
	movff	postdec2,??_mark_dirty+0+0+1
	lfsr	2,01Ah
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+2+0
	movff	postdec2,??_mark_dirty+2+0+1
	movf	(??_mark_dirty+0+0)^00h,c,w
	addwf	(??_mark_dirty+2+0)^00h,c,w
	movwf	((c:mark_dirty@x1))^00h,c
	movf	(??_mark_dirty+0+1)^00h,c,w
	addwfc	(??_mark_dirty+2+1)^00h,c,w
	movwf	1+((c:mark_dirty@x1))^00h,c
	
l564:
	line	126
	lfsr	2,020h
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+0+0
	movff	postdec2,??_mark_dirty+0+0+1
	lfsr	2,01Ch
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+2+0
	movff	postdec2,??_mark_dirty+2+0+1
	movf	(??_mark_dirty+0+0)^00h,c,w
	addwf	(??_mark_dirty+2+0)^00h,c,w
	movwf	(??_mark_dirty+4+0)^00h,c
	movf	(??_mark_dirty+0+1)^00h,c,w
	addwfc	(??_mark_dirty+2+1)^00h,c,w
	movwf	1+(??_mark_dirty+4+0)^00h,c
	movf	((c:mark_dirty@h))^00h,c,w
	addwf	((c:mark_dirty@y))^00h,c,w
	movwf	(??_mark_dirty+6+0)^00h,c
	movf	((c:mark_dirty@h+1))^00h,c,w
	addwfc	((c:mark_dirty@y+1))^00h,c,w
	movwf	(??_mark_dirty+6+0+1)^00h,c
		movf	(??_mark_dirty+4+0)^00h,c,w
	subwf	(??_mark_dirty+6+0)^00h,c,w
	movf	(??_mark_dirty+6+1)^00h,c,w
	xorlw	80h
	movwf	(??_mark_dirty+8+0)^00h,c
	movf	(??_mark_dirty+4+1)^00h,c,w
	xorlw	80h
	subwfb	(??_mark_dirty+8+0)^00h,c,w
	btfss	status,0
	goto	u5541
	goto	u5540

u5541:
	goto	l5202
u5540:
	
l5200:
	movf	((c:mark_dirty@h))^00h,c,w
	addwf	((c:mark_dirty@y))^00h,c,w
	movwf	((c:mark_dirty@y1))^00h,c
	movf	((c:mark_dirty@h+1))^00h,c,w
	addwfc	((c:mark_dirty@y+1))^00h,c,w
	movwf	1+((c:mark_dirty@y1))^00h,c
	goto	l568
	
l5202:
	lfsr	2,020h
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+0+0
	movff	postdec2,??_mark_dirty+0+0+1
	lfsr	2,01Ch
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+2+0
	movff	postdec2,??_mark_dirty+2+0+1
	movf	(??_mark_dirty+0+0)^00h,c,w
	addwf	(??_mark_dirty+2+0)^00h,c,w
	movwf	((c:mark_dirty@y1))^00h,c
	movf	(??_mark_dirty+0+1)^00h,c,w
	addwfc	(??_mark_dirty+2+1)^00h,c,w
	movwf	1+((c:mark_dirty@y1))^00h,c
	
l568:
	line	127
	lfsr	2,01Ah
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
		movf	((c:mark_dirty@x))^00h,c,w
	subwf	postinc2,w
	movf	postinc2,w
	xorlw	80h
	movwf	(??_mark_dirty+2+0)^00h,c
	movf	((c:mark_dirty@x+1))^00h,c,w
	xorlw	80h
	subwfb	(??_mark_dirty+2+0)^00h,c,w
	btfss	status,0
	goto	u5551
	goto	u5550

u5551:
	goto	l5206
u5550:
	
l5204:
	movff	(c:mark_dirty@x),(c:_mark_dirty$2586)
	movff	(c:mark_dirty@x+1),(c:_mark_dirty$2586+1)
	goto	l572
	
l5206:
	lfsr	2,01Ah
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:_mark_dirty$2586)
	movff	postdec2,(c:_mark_dirty$2586+1)
	
l572:
	lfsr	2,01Ah
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:_mark_dirty$2586),postinc2
	movff	(c:_mark_dirty$2586+1),postdec2
	line	128
	lfsr	2,01Ch
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
		movf	((c:mark_dirty@y))^00h,c,w
	subwf	postinc2,w
	movf	postinc2,w
	xorlw	80h
	movwf	(??_mark_dirty+2+0)^00h,c
	movf	((c:mark_dirty@y+1))^00h,c,w
	xorlw	80h
	subwfb	(??_mark_dirty+2+0)^00h,c,w
	btfss	status,0
	goto	u5561
	goto	u5560

u5561:
	goto	l5210
u5560:
	
l5208:
	movff	(c:mark_dirty@y),(c:_mark_dirty$2587)
	movff	(c:mark_dirty@y+1),(c:_mark_dirty$2587+1)
	goto	l576
	
l5210:
	lfsr	2,01Ch
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:_mark_dirty$2587)
	movff	postdec2,(c:_mark_dirty$2587+1)
	
l576:
	lfsr	2,01Ch
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	(c:_mark_dirty$2587),postinc2
	movff	(c:_mark_dirty$2587+1),postdec2
	line	129
	lfsr	2,01Ah
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+0+0
	movff	postdec2,??_mark_dirty+0+0+1
	movf	(??_mark_dirty+0+0)^00h,c,w
	subwf	((c:mark_dirty@x1))^00h,c,w
	movwf	(??_mark_dirty+2+0)^00h,c
	movf	(??_mark_dirty+0+1)^00h,c,w
	subwfb	((c:mark_dirty@x1+1))^00h,c,w
	movwf	1+(??_mark_dirty+2+0)^00h,c
	lfsr	2,01Eh
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	??_mark_dirty+2+0,postinc2
	movff	??_mark_dirty+2+1,postdec2

	line	130
	lfsr	2,01Ch
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_mark_dirty+0+0
	movff	postdec2,??_mark_dirty+0+0+1
	movf	(??_mark_dirty+0+0)^00h,c,w
	subwf	((c:mark_dirty@y1))^00h,c,w
	movwf	(??_mark_dirty+2+0)^00h,c
	movf	(??_mark_dirty+0+1)^00h,c,w
	subwfb	((c:mark_dirty@y1+1))^00h,c,w
	movwf	1+(??_mark_dirty+2+0)^00h,c
	lfsr	2,020h
	movf	((c:mark_dirty@g))^00h,c,w
	addwf	fsr2l
	movf	((c:mark_dirty@g+1))^00h,c,w
	addwfc	fsr2h
	movff	??_mark_dirty+2+0,postinc2
	movff	??_mark_dirty+2+1,postdec2

	line	131
	
l556:
	return	;funcret
	callstack 0
GLOBAL	__end_of_mark_dirty
	__end_of_mark_dirty:
	signat	_mark_dirty,20601
	global	_buf_pixel

;; *************** function _buf_pixel *****************
;; Defined at:
;;		line 144 in file "../../src/core/nd_gfx.c"
;; Parameters:    Size  Location     Type
;;  g               2   51[COMRAM] PTR struct nd_gfx
;;		 -> gfx(35), 
;;  x               2   53[COMRAM] short 
;;  y               2   55[COMRAM] short 
;;  c               4   57[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  pix             4   73[COMRAM] unsigned long 
;;  idx             4   69[COMRAM] unsigned long 
;;  bits            4   83[COMRAM] unsigned long 
;;  row_octets      4   77[COMRAM] unsigned long 
;;  ly              2   81[COMRAM] short 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr1l, fsr1h, fsr2l, fsr2h, status,2, status,0, tblptrl, tblptrh, tblptru, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        10       0       0       0       0       0       0
;;      Locals:        18       0       0       0       0       0       0
;;      Temps:          8       0       0       0       0       0       0
;;      Totals:        36       0       0       0       0       0       0
;;Total ram usage:       36 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 3
;; This function calls:
;;		___lldiv
;;		___lmul
;;		_nd_color_pack
;;		_nd_color_pack_bits
;; This function is called by:
;;		_nd_gfx_pixel
;;		_nd_gfx_fill_rect
;; This function uses a non-reentrant model
;;
psect	text71,class=CODE,space=0,reloc=2,group=0
	line	144
global __ptext71
__ptext71:
psect	text71
	file	"../../src/core/nd_gfx.c"
	line	144
	
_buf_pixel:
;incstack = 0
	callstack 22
	line	146
	
l5228:
	lfsr	2,03h
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	andlw	low(07h)
	movwf	(??_buf_pixel+0+0)^00h,c
	clrf	(??_buf_pixel+0+0+1)^00h,c

	movlw	low((_nd_pixfmt_bits))
	addwf	(??_buf_pixel+0+0)^00h,c,w
	movwf	tblptrl
	movlw	high((_nd_pixfmt_bits))
	addwfc	(??_buf_pixel+0+1)^00h,c,w
	movwf	tblptrh
	if	0	;There are less than 3 active tblptr bytes
	clrf	tblptru
	global __mediumconst
movlw	low highword(__mediumconst)
	addwfc	tblptru,f
	endif
	tblrd	*
	
	movf	tablat,w

	movwf	((c:buf_pixel@bits))^00h,c
	clrf	((c:buf_pixel@bits+1))^00h,c
	clrf	((c:buf_pixel@bits+2))^00h,c
	clrf	((c:buf_pixel@bits+3))^00h,c

	line	147
	
l5230:
	lfsr	2,0Ah
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:___lmul@multiplier)
	movff	postdec2,(c:___lmul@multiplier+1)
	movlw	0
	btfsc	((c:___lmul@multiplier+1))^00h,c,7
	movlw	-1
	movwf	((c:___lmul@multiplier+2))^00h,c
	movwf	((c:___lmul@multiplier+3))^00h,c
	movff	(c:buf_pixel@bits),(c:___lmul@multiplicand)
	movff	(c:buf_pixel@bits+1),(c:___lmul@multiplicand+1)
	movff	(c:buf_pixel@bits+2),(c:___lmul@multiplicand+2)
	movff	(c:buf_pixel@bits+3),(c:___lmul@multiplicand+3)
	call	___lmul	;wreg free
	movlw	07h
	addwf	(0+?___lmul)^00h,c,w
	movwf	(??_buf_pixel+0+0)^00h,c
	movlw	0
	addwfc	(1+?___lmul)^00h,c,w
	movwf	1+(??_buf_pixel+0+0)^00h,c
	
	movlw	0
	addwfc	(2+?___lmul)^00h,c,w
	movwf	2+(??_buf_pixel+0+0)^00h,c
	
	movlw	0
	addwfc	(3+?___lmul)^00h,c,w
	movwf	3+(??_buf_pixel+0+0)^00h,c
	movlw	03h+1
	goto	u5610
u5615:
	bcf	status,0
	rrcf	(??_buf_pixel+0+3)^00h,c
	rrcf	(??_buf_pixel+0+2)^00h,c
	rrcf	(??_buf_pixel+0+1)^00h,c
	rrcf	(??_buf_pixel+0+0)^00h,c
u5610:
	decfsz	wreg
	goto	u5615
	movff	??_buf_pixel+0+0,(c:buf_pixel@row_octets)
	movff	??_buf_pixel+0+1,(c:buf_pixel@row_octets+1)
	movff	??_buf_pixel+0+2,(c:buf_pixel@row_octets+2)
	movff	??_buf_pixel+0+3,(c:buf_pixel@row_octets+3)
	line	148
	
l5232:
	lfsr	2,02h
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	decf	postinc2,w
	btfsc	status,2
	goto	u5621
	goto	u5620

u5621:
	goto	l5236
u5620:
	
l5234:
	movff	(c:buf_pixel@y),(c:buf_pixel@ly)
	movff	(c:buf_pixel@y+1),(c:buf_pixel@ly+1)
	goto	l5238
	
l5236:
	lfsr	2,0Eh
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,??_buf_pixel+0+0
	movff	postdec2,??_buf_pixel+0+0+1
	movf	(??_buf_pixel+0+0)^00h,c,w
	subwf	((c:buf_pixel@y))^00h,c,w
	movwf	((c:buf_pixel@ly))^00h,c
	movf	(??_buf_pixel+0+1)^00h,c,w
	subwfb	((c:buf_pixel@y+1))^00h,c,w
	movwf	1+((c:buf_pixel@ly))^00h,c
	line	150
	
l5238:
		movf	((c:buf_pixel@bits+3))^00h,c,w
	iorwf	((c:buf_pixel@bits+2))^00h,c,w
	iorwf	((c:buf_pixel@bits+1))^00h,c,w
	bnz	u5630
	movlw	8
	subwf	 ((c:buf_pixel@bits))^00h,c,w
	btfss	status,0
	goto	u5631
	goto	u5630

u5631:
	goto	l5244
u5630:
	line	151
	
l5240:
	movff	(c:buf_pixel@ly),(c:___lmul@multiplier)
	movff	(c:buf_pixel@ly+1),(c:___lmul@multiplier+1)
	movlw	0
	btfsc	((c:___lmul@multiplier+1))^00h,c,7
	movlw	-1
	movwf	((c:___lmul@multiplier+2))^00h,c
	movwf	((c:___lmul@multiplier+3))^00h,c
	movff	(c:buf_pixel@row_octets),(c:___lmul@multiplicand)
	movff	(c:buf_pixel@row_octets+1),(c:___lmul@multiplicand+1)
	movff	(c:buf_pixel@row_octets+2),(c:___lmul@multiplicand+2)
	movff	(c:buf_pixel@row_octets+3),(c:___lmul@multiplicand+3)
	call	___lmul	;wreg free
	movff	0+?___lmul,??_buf_pixel+0+0
	movff	1+?___lmul,??_buf_pixel+0+0+1
	movff	2+?___lmul,??_buf_pixel+0+0+2
	movff	3+?___lmul,??_buf_pixel+0+0+3
	
	movff	(c:buf_pixel@x),(c:___lmul@multiplier)
	movff	(c:buf_pixel@x+1),(c:___lmul@multiplier+1)
	movlw	0
	btfsc	((c:___lmul@multiplier+1))^00h,c,7
	movlw	-1
	movwf	((c:___lmul@multiplier+2))^00h,c
	movwf	((c:___lmul@multiplier+3))^00h,c
	movff	(c:buf_pixel@bits),(c:___lmul@multiplicand)
	movff	(c:buf_pixel@bits+1),(c:___lmul@multiplicand+1)
	movff	(c:buf_pixel@bits+2),(c:___lmul@multiplicand+2)
	movff	(c:buf_pixel@bits+3),(c:___lmul@multiplicand+3)
	call	___lmul	;wreg free
	movlw	03h+1
	goto	u5640
u5645:
	bcf	status,0
	rrcf	(3+?___lmul)^00h,c
	rrcf	(2+?___lmul)^00h,c
	rrcf	(1+?___lmul)^00h,c
	rrcf	(0+?___lmul)^00h,c
u5640:
	decfsz	wreg
	goto	u5645
	movf	(0+?___lmul)^00h,c,w
	addwf	(??_buf_pixel+0+0)^00h,c,w
	movwf	((c:buf_pixel@idx))^00h,c
	movf	(1+?___lmul)^00h,c,w
	addwfc	(??_buf_pixel+0+1)^00h,c,w
	movwf	1+((c:buf_pixel@idx))^00h,c
	
	movf	(2+?___lmul)^00h,c,w
	addwfc	(??_buf_pixel+0+2)^00h,c,w
	movwf	2+((c:buf_pixel@idx))^00h,c
	
	movf	(3+?___lmul)^00h,c,w
	addwfc	(??_buf_pixel+0+3)^00h,c,w
	movwf	3+((c:buf_pixel@idx))^00h,c
	line	152
	
l5242:
	lfsr	2,04h
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movff	indf2,(c:nd_color_pack@out)
	
	movff	(c:buf_pixel@idx),(c:nd_color_pack@octet_index)
	movff	(c:buf_pixel@idx+1),(c:nd_color_pack@octet_index+1)
	movff	(c:buf_pixel@idx+2),(c:nd_color_pack@octet_index+2)
	movff	(c:buf_pixel@idx+3),(c:nd_color_pack@octet_index+3)
	movff	(c:buf_pixel@c),(c:nd_color_pack@c)
	movff	(c:buf_pixel@c+1),(c:nd_color_pack@c+1)
	movff	(c:buf_pixel@c+2),(c:nd_color_pack@c+2)
	movff	(c:buf_pixel@c+3),(c:nd_color_pack@c+3)
	lfsr	2,03h
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((c:nd_color_pack@fmt))^00h,c
	movff	(c:buf_pixel@g),fsr2l
	movff	(c:buf_pixel@g+1),fsr2h
	lfsr	1,011h
	movf	postinc2,w
	addwf	fsr1l,f
	movf	postdec2,w
	addwfc	fsr1h,f
	movf	indf1,w
	movwf	((c:nd_color_pack@order))^00h,c
	call	_nd_color_pack	;wreg free
	line	153
	goto	l590
	line	155
	
l5244:
	movff	(c:buf_pixel@x),??_buf_pixel+0+0
	movff	(c:buf_pixel@x+1),??_buf_pixel+0+0+1
	movlw	0
	btfsc	(??_buf_pixel+0+0+1)^00h,c,7
	movlw	255
	movwf	(??_buf_pixel+0+0+2)^00h,c
	movwf	(??_buf_pixel+0+0+3)^00h,c
	movff	(c:buf_pixel@ly),(c:___lmul@multiplier)
	movff	(c:buf_pixel@ly+1),(c:___lmul@multiplier+1)
	movlw	0
	btfsc	((c:___lmul@multiplier+1))^00h,c,7
	movlw	-1
	movwf	((c:___lmul@multiplier+2))^00h,c
	movwf	((c:___lmul@multiplier+3))^00h,c
	movff	(c:buf_pixel@bits),(c:___lldiv@divisor)
	movff	(c:buf_pixel@bits+1),(c:___lldiv@divisor+1)
	movff	(c:buf_pixel@bits+2),(c:___lldiv@divisor+2)
	movff	(c:buf_pixel@bits+3),(c:___lldiv@divisor+3)
	movff	(c:buf_pixel@row_octets),??_buf_pixel+4+0
	movff	(c:buf_pixel@row_octets+1),??_buf_pixel+4+0+1
	movff	(c:buf_pixel@row_octets+2),??_buf_pixel+4+0+2
	movff	(c:buf_pixel@row_octets+3),??_buf_pixel+4+0+3
	movlw	03h
u5655:
	bcf	status,0
	rlcf	(??_buf_pixel+4+0)^00h,c
	rlcf	(??_buf_pixel+4+1)^00h,c
	rlcf	(??_buf_pixel+4+2)^00h,c
	rlcf	(??_buf_pixel+4+3)^00h,c
	decfsz	wreg
	goto	u5655
	movff	??_buf_pixel+4+0,(c:___lldiv@dividend)
	movff	??_buf_pixel+4+1,(c:___lldiv@dividend+1)
	movff	??_buf_pixel+4+2,(c:___lldiv@dividend+2)
	movff	??_buf_pixel+4+3,(c:___lldiv@dividend+3)
	call	___lldiv	;wreg free
	movff	0+?___lldiv,(c:___lmul@multiplicand)
	movff	1+?___lldiv,(c:___lmul@multiplicand+1)
	movff	2+?___lldiv,(c:___lmul@multiplicand+2)
	movff	3+?___lldiv,(c:___lmul@multiplicand+3)
	
	call	___lmul	;wreg free
	movf	(??_buf_pixel+0+0)^00h,c,w
	addwf	(0+?___lmul)^00h,c,w
	movwf	((c:buf_pixel@pix))^00h,c
	movf	(??_buf_pixel+0+1)^00h,c,w
	addwfc	(1+?___lmul)^00h,c,w
	movwf	1+((c:buf_pixel@pix))^00h,c
	
	movf	(??_buf_pixel+0+2)^00h,c,w
	addwfc	(2+?___lmul)^00h,c,w
	movwf	2+((c:buf_pixel@pix))^00h,c
	
	movf	(??_buf_pixel+0+3)^00h,c,w
	addwfc	(3+?___lmul)^00h,c,w
	movwf	3+((c:buf_pixel@pix))^00h,c
	line	156
	
l5246:
	lfsr	2,04h
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movff	postinc2,(c:nd_color_pack_bits@out)
	movff	postdec2,(c:nd_color_pack_bits@out+1)
	movff	(c:buf_pixel@pix),(c:nd_color_pack_bits@pixel_index)
	movff	(c:buf_pixel@pix+1),(c:nd_color_pack_bits@pixel_index+1)
	movff	(c:buf_pixel@pix+2),(c:nd_color_pack_bits@pixel_index+2)
	movff	(c:buf_pixel@pix+3),(c:nd_color_pack_bits@pixel_index+3)
	movff	(c:buf_pixel@c),(c:nd_color_pack_bits@c)
	movff	(c:buf_pixel@c+1),(c:nd_color_pack_bits@c+1)
	movff	(c:buf_pixel@c+2),(c:nd_color_pack_bits@c+2)
	movff	(c:buf_pixel@c+3),(c:nd_color_pack_bits@c+3)
	lfsr	2,03h
	movf	((c:buf_pixel@g))^00h,c,w
	addwf	fsr2l
	movf	((c:buf_pixel@g+1))^00h,c,w
	addwfc	fsr2h
	movf	indf2,w
	movwf	((c:nd_color_pack_bits@fmt))^00h,c
	call	_nd_color_pack_bits	;wreg free
	line	158
	
l590:
	return	;funcret
	callstack 0
GLOBAL	__end_of_buf_pixel
	__end_of_buf_pixel:
	signat	_buf_pixel,16505
	global	_nd_color_pack_bits

;; *************** function _nd_color_pack_bits *****************
;; Defined at:
;;		line 136 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  out             2   24[COMRAM] PTR unsigned char 
;;		 -> NULL(0), 
;;  pixel_index     4   26[COMRAM] unsigned long 
;;  c               4   30[COMRAM] unsigned long 
;;  fmt             1   34[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  octet           4   43[COMRAM] unsigned long 
;;  per_octet       4   39[COMRAM] unsigned long 
;;  bits            1   50[COMRAM] unsigned char 
;;  cur             1   49[COMRAM] unsigned char 
;;  mask            1   48[COMRAM] unsigned char 
;;  shift           1   47[COMRAM] unsigned char 
;;  value           1   38[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      void 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        11       0       0       0       0       0       0
;;      Locals:        13       0       0       0       0       0       0
;;      Temps:          3       0       0       0       0       0       0
;;      Totals:        27       0       0       0       0       0       0
;;Total ram usage:       27 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		___lldiv
;;		___llmod
;;		___lwdiv
;;		_nd_color_to_gray2
;;		_nd_color_to_gray4
;;		_nd_color_to_mono
;; This function is called by:
;;		_buf_pixel
;; This function uses a non-reentrant model
;;
psect	text72,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_color.c"
	line	136
global __ptext72
__ptext72:
psect	text72
	file	"../../src/core/nd_color.c"
	line	136
	
_nd_color_pack_bits:
;incstack = 0
	callstack 22
	line	141
	
l5138:
	goto	l5154
	line	142
	
l5140:
	movlw	low(01h)
	movwf	((c:nd_color_pack_bits@bits))^00h,c
	
l5142:
	movff	(c:nd_color_pack_bits@c),(c:nd_color_to_mono@c)
	movff	(c:nd_color_pack_bits@c+1),(c:nd_color_to_mono@c+1)
	movff	(c:nd_color_pack_bits@c+2),(c:nd_color_to_mono@c+2)
	movff	(c:nd_color_pack_bits@c+3),(c:nd_color_to_mono@c+3)
	call	_nd_color_to_mono	;wreg free
	movwf	((c:nd_color_pack_bits@value))^00h,c
	goto	l5156
	line	143
	
l5144:
	movlw	low(02h)
	movwf	((c:nd_color_pack_bits@bits))^00h,c
	
l5146:
	movff	(c:nd_color_pack_bits@c),(c:nd_color_to_gray2@c)
	movff	(c:nd_color_pack_bits@c+1),(c:nd_color_to_gray2@c+1)
	movff	(c:nd_color_pack_bits@c+2),(c:nd_color_to_gray2@c+2)
	movff	(c:nd_color_pack_bits@c+3),(c:nd_color_to_gray2@c+3)
	call	_nd_color_to_gray2	;wreg free
	movwf	((c:nd_color_pack_bits@value))^00h,c
	goto	l5156
	line	144
	
l5148:
	movlw	low(04h)
	movwf	((c:nd_color_pack_bits@bits))^00h,c
	
l5150:
	movff	(c:nd_color_pack_bits@c),(c:nd_color_to_gray4@c)
	movff	(c:nd_color_pack_bits@c+1),(c:nd_color_to_gray4@c+1)
	movff	(c:nd_color_pack_bits@c+2),(c:nd_color_to_gray4@c+2)
	movff	(c:nd_color_pack_bits@c+3),(c:nd_color_to_gray4@c+3)
	call	_nd_color_to_gray4	;wreg free
	movwf	((c:nd_color_pack_bits@value))^00h,c
	goto	l5156
	line	146
	
l5154:
	movf	((c:nd_color_pack_bits@fmt))^00h,c,w
	; Switch size 1, requested type "simple"
; Number of cases is 3, Range of values is 0 to 2
; switch strategies available:
; Name         Instructions Cycles
; simple_byte           10     6 (average)
;	Chosen strategy is simple_byte

	xorlw	0^0	; case 0
	skipnz
	goto	l5140
	xorlw	1^0	; case 1
	skipnz
	goto	l5144
	xorlw	2^1	; case 2
	skipnz
	goto	l5148
	goto	l478

	line	148
	
l5156:
	movlw	high(08h)
	movwf	((c:___lwdiv@dividend+1))^00h,c
	movlw	low(08h)
	movwf	((c:___lwdiv@dividend))^00h,c
	movff	(c:nd_color_pack_bits@bits),(c:___lwdiv@divisor)
	clrf	((c:___lwdiv@divisor+1))^00h,c
	call	___lwdiv	;wreg free
	movff	0+?___lwdiv,(c:nd_color_pack_bits@per_octet)
	movff	1+?___lwdiv,(c:nd_color_pack_bits@per_octet+1)
	clrf	((c:nd_color_pack_bits@per_octet+2))^00h,c
	clrf	((c:nd_color_pack_bits@per_octet+3))^00h,c
	line	149
	movff	(c:nd_color_pack_bits@pixel_index),(c:___lldiv@dividend)
	movff	(c:nd_color_pack_bits@pixel_index+1),(c:___lldiv@dividend+1)
	movff	(c:nd_color_pack_bits@pixel_index+2),(c:___lldiv@dividend+2)
	movff	(c:nd_color_pack_bits@pixel_index+3),(c:___lldiv@dividend+3)
	movff	(c:nd_color_pack_bits@per_octet),(c:___lldiv@divisor)
	movff	(c:nd_color_pack_bits@per_octet+1),(c:___lldiv@divisor+1)
	movff	(c:nd_color_pack_bits@per_octet+2),(c:___lldiv@divisor+2)
	movff	(c:nd_color_pack_bits@per_octet+3),(c:___lldiv@divisor+3)
	call	___lldiv	;wreg free
	movff	0+?___lldiv,(c:nd_color_pack_bits@octet)
	movff	1+?___lldiv,(c:nd_color_pack_bits@octet+1)
	movff	2+?___lldiv,(c:nd_color_pack_bits@octet+2)
	movff	3+?___lldiv,(c:nd_color_pack_bits@octet+3)
	
	line	156
	
l5158:
	movff	(c:nd_color_pack_bits@pixel_index),(c:___llmod@dividend)
	movff	(c:nd_color_pack_bits@pixel_index+1),(c:___llmod@dividend+1)
	movff	(c:nd_color_pack_bits@pixel_index+2),(c:___llmod@dividend+2)
	movff	(c:nd_color_pack_bits@pixel_index+3),(c:___llmod@dividend+3)
	movff	(c:nd_color_pack_bits@per_octet),(c:___llmod@divisor)
	movff	(c:nd_color_pack_bits@per_octet+1),(c:___llmod@divisor+1)
	movff	(c:nd_color_pack_bits@per_octet+2),(c:___llmod@divisor+2)
	movff	(c:nd_color_pack_bits@per_octet+3),(c:___llmod@divisor+3)
	call	___llmod	;wreg free
	movf	(0+?___llmod)^00h,c,w
	mulwf	((c:nd_color_pack_bits@bits))^00h,c
	movf	((c:nd_color_pack_bits@bits))^00h,c,w
	sublw	0
	movwf	(??_nd_color_pack_bits+0+0)^00h,c
	movf	(prodl)^0f00h,c,w
	subwf	((??_nd_color_pack_bits+0+0))^00h,c,w
	addlw	low(08h)
	movwf	((c:nd_color_pack_bits@shift))^00h,c
	line	157
	
l5160:
	movff	(c:nd_color_pack_bits@shift),??_nd_color_pack_bits+0+0
	movff	(c:nd_color_pack_bits@bits),??_nd_color_pack_bits+1+0
	movlw	(01h)&0ffh
	movwf	(??_nd_color_pack_bits+2+0)^00h,c
	incf	(??_nd_color_pack_bits+1+0)^00h,c
	goto	u5454
u5455:
	bcf	status,0
	rlcf	((??_nd_color_pack_bits+2+0))^00h,c
u5454:
	decfsz	(??_nd_color_pack_bits+1+0)^00h,c
	goto	u5455
	movlw	0FFh
	addwf	((??_nd_color_pack_bits+2+0))^00h,c
	incf	(??_nd_color_pack_bits+0+0)^00h,c
	goto	u5464
u5465:
	bcf	status,0
	rlcf	((??_nd_color_pack_bits+2+0))^00h,c
u5464:
	decfsz	(??_nd_color_pack_bits+0+0)^00h,c
	goto	u5465
	movf	((??_nd_color_pack_bits+2+0))^00h,c,w
	movwf	((c:nd_color_pack_bits@mask))^00h,c
	line	159
	
l5162:
	movf	((c:nd_color_pack_bits@octet))^00h,c,w
	addwf	((c:nd_color_pack_bits@out))^00h,c,w
	movwf	c:fsr2l
	movf	((c:nd_color_pack_bits@octet+1))^00h,c,w
	addwfc	((c:nd_color_pack_bits@out+1))^00h,c,w
	movwf	1+c:fsr2l
	movf	indf2,w
	movwf	((c:nd_color_pack_bits@cur))^00h,c
	line	160
	
l5164:
	movff	(c:nd_color_pack_bits@shift),??_nd_color_pack_bits+0+0
	movff	(c:nd_color_pack_bits@value),??_nd_color_pack_bits+1+0
	incf	(??_nd_color_pack_bits+0+0)^00h,c
	goto	u5474
u5475:
	bcf	status,0
	rlcf	(??_nd_color_pack_bits+1+0)^00h,c
u5474:
	decfsz	(??_nd_color_pack_bits+0+0)^00h,c
	goto	u5475
	movf	(??_nd_color_pack_bits+1+0)^00h,c,w
	andwf	((c:nd_color_pack_bits@mask))^00h,c,w
	movwf	(??_nd_color_pack_bits+2+0)^00h,c
	movf	((c:nd_color_pack_bits@mask))^00h,c,w
	xorlw	0ffh
	andwf	((c:nd_color_pack_bits@cur))^00h,c,w
	iorwf	((??_nd_color_pack_bits+2+0))^00h,c,w
	movwf	((c:nd_color_pack_bits@cur))^00h,c
	line	161
	
l5166:
	movf	((c:nd_color_pack_bits@octet))^00h,c,w
	addwf	((c:nd_color_pack_bits@out))^00h,c,w
	movwf	c:fsr2l
	movf	((c:nd_color_pack_bits@octet+1))^00h,c,w
	addwfc	((c:nd_color_pack_bits@out+1))^00h,c,w
	movwf	1+c:fsr2l
	movff	(c:nd_color_pack_bits@cur),indf2

	line	162
	
l478:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_pack_bits
	__end_of_nd_color_pack_bits:
	signat	_nd_color_pack_bits,16505
	global	_nd_color_to_mono

;; *************** function _nd_color_to_mono *****************
;; Defined at:
;;		line 68 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  c               4   18[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          1       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_color_luma
;; This function is called by:
;;		_nd_color_pack_bits
;; This function uses a non-reentrant model
;;
psect	text73,class=CODE,space=0,reloc=2,group=0
	line	68
global __ptext73
__ptext73:
psect	text73
	file	"../../src/core/nd_color.c"
	line	68
	
_nd_color_to_mono:
;incstack = 0
	callstack 22
	line	75
	
l5000:
	movff	(c:nd_color_to_mono@c),(c:nd_color_luma@c)
	movff	(c:nd_color_to_mono@c+1),(c:nd_color_luma@c+1)
	movff	(c:nd_color_to_mono@c+2),(c:nd_color_luma@c+2)
	movff	(c:nd_color_to_mono@c+3),(c:nd_color_luma@c+3)
	call	_nd_color_luma	;wreg free
	movwf	(??_nd_color_to_mono+0+0)^00h,c
		movlw	080h-0
	cpfslt	((??_nd_color_to_mono+0+0))^00h,c
	goto	u5221
	goto	u5220

u5221:
	movlw	1
	goto	u5230
u5220:
	movlw	0
u5230:
	line	76
	
l457:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_to_mono
	__end_of_nd_color_to_mono:
	signat	_nd_color_to_mono,4217
	global	_nd_color_to_gray4

;; *************** function _nd_color_to_gray4 *****************
;; Defined at:
;;		line 65 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  c               4   18[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          1       0       0       0       0       0       0
;;      Totals:         5       0       0       0       0       0       0
;;Total ram usage:        5 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_color_luma
;; This function is called by:
;;		_nd_color_pack_bits
;; This function uses a non-reentrant model
;;
psect	text74,class=CODE,space=0,reloc=2,group=0
	line	65
global __ptext74
__ptext74:
psect	text74
	file	"../../src/core/nd_color.c"
	line	65
	
_nd_color_to_gray4:
;incstack = 0
	callstack 22
	
l4992:
	movff	(c:nd_color_to_gray4@c),(c:nd_color_luma@c)
	movff	(c:nd_color_to_gray4@c+1),(c:nd_color_luma@c+1)
	movff	(c:nd_color_to_gray4@c+2),(c:nd_color_luma@c+2)
	movff	(c:nd_color_to_gray4@c+3),(c:nd_color_luma@c+3)
	call	_nd_color_luma	;wreg free
	movwf	(??_nd_color_to_gray4+0+0)^00h,c
	swapf	((??_nd_color_to_gray4+0+0))^00h,c,w
	andlw	(0ffh shr 4) & 0ffh
	
l451:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_to_gray4
	__end_of_nd_color_to_gray4:
	signat	_nd_color_to_gray4,4217
	global	_nd_color_to_gray2

;; *************** function _nd_color_to_gray2 *****************
;; Defined at:
;;		line 66 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  c               4   18[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          2       0       0       0       0       0       0
;;      Totals:         6       0       0       0       0       0       0
;;Total ram usage:        6 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_color_luma
;; This function is called by:
;;		_nd_color_pack_bits
;; This function uses a non-reentrant model
;;
psect	text75,class=CODE,space=0,reloc=2,group=0
	line	66
global __ptext75
__ptext75:
psect	text75
	file	"../../src/core/nd_color.c"
	line	66
	
_nd_color_to_gray2:
;incstack = 0
	callstack 22
	
l4996:
	movff	(c:nd_color_to_gray2@c),(c:nd_color_luma@c)
	movff	(c:nd_color_to_gray2@c+1),(c:nd_color_luma@c+1)
	movff	(c:nd_color_to_gray2@c+2),(c:nd_color_luma@c+2)
	movff	(c:nd_color_to_gray2@c+3),(c:nd_color_luma@c+3)
	call	_nd_color_luma	;wreg free
	movwf	(??_nd_color_to_gray2+0+0)^00h,c
	movlw	06h
	movwf	(??_nd_color_to_gray2+1+0)^00h,c
u5215:
	bcf	status,0
	rrcf	((??_nd_color_to_gray2+0+0))^00h,c
	decfsz	(??_nd_color_to_gray2+1+0)^00h,c
	goto	u5215
	movf	((??_nd_color_to_gray2+0+0))^00h,c,w
	
l454:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_to_gray2
	__end_of_nd_color_to_gray2:
	signat	_nd_color_to_gray2,4217
	global	___lwdiv

;; *************** function ___lwdiv *****************
;; Defined at:
;;		line 7 in file "C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lwdiv.c"
;; Parameters:    Size  Location     Type
;;  dividend        2    0[COMRAM] unsigned int 
;;  divisor         2    2[COMRAM] unsigned int 
;; Auto vars:     Size  Location     Type
;;  quotient        2    5[COMRAM] unsigned int 
;;  counter         1    4[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  2    0[COMRAM] unsigned int 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         3       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         7       0       0       0       0       0       0
;;Total ram usage:        7 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_i2c_fill
;;		_nd_color_pack_bits
;; This function uses a non-reentrant model
;;
psect	text76,class=CODE,space=0,reloc=2,group=1
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lwdiv.c"
	line	7
global __ptext76
__ptext76:
psect	text76
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\lwdiv.c"
	line	7
	
___lwdiv:
;incstack = 0
	callstack 22
	line	13
	
l4844:
	movlw	high(0)
	movwf	((c:___lwdiv@quotient+1))^00h,c
	movlw	low(0)
	movwf	((c:___lwdiv@quotient))^00h,c
	line	14
	
l4846:
	movf	((c:___lwdiv@divisor))^00h,c,w
iorwf	((c:___lwdiv@divisor+1))^00h,c,w
	btfsc	status,2
	goto	u5011
	goto	u5010

u5011:
	goto	l1570
u5010:
	line	15
	
l4848:
	movlw	low(01h)
	movwf	((c:___lwdiv@counter))^00h,c
	line	16
	goto	l4852
	line	17
	
l4850:
	bcf	status,0
	rlcf	((c:___lwdiv@divisor))^00h,c
	rlcf	((c:___lwdiv@divisor+1))^00h,c
	line	18
	incf	((c:___lwdiv@counter))^00h,c
	line	16
	
l4852:
	
	btfss	((c:___lwdiv@divisor+1))^00h,c,(15)&7
	goto	u5021
	goto	u5020
u5021:
	goto	l4850
u5020:
	line	21
	
l4854:
	bcf	status,0
	rlcf	((c:___lwdiv@quotient))^00h,c
	rlcf	((c:___lwdiv@quotient+1))^00h,c
	line	22
	
l4856:
		movf	((c:___lwdiv@divisor))^00h,c,w
	subwf	((c:___lwdiv@dividend))^00h,c,w
	movf	((c:___lwdiv@divisor+1))^00h,c,w
	subwfb	((c:___lwdiv@dividend+1))^00h,c,w
	btfss	status,0
	goto	u5031
	goto	u5030

u5031:
	goto	l4862
u5030:
	line	23
	
l4858:
	movf	((c:___lwdiv@divisor))^00h,c,w
	subwf	((c:___lwdiv@dividend))^00h,c
	movf	((c:___lwdiv@divisor+1))^00h,c,w
	subwfb	((c:___lwdiv@dividend+1))^00h,c

	line	24
	
l4860:
	bsf	(0+(0/8)+(c:___lwdiv@quotient))^00h,c,(0)&7
	line	26
	
l4862:
	bcf	status,0
	rrcf	((c:___lwdiv@divisor+1))^00h,c
	rrcf	((c:___lwdiv@divisor))^00h,c
	line	27
	
l4864:
	decfsz	((c:___lwdiv@counter))^00h,c
	
	goto	l4854
	line	28
	
l1570:
	line	29
	movff	(c:___lwdiv@quotient),(c:?___lwdiv)
	movff	(c:___lwdiv@quotient+1),(c:?___lwdiv+1)
	line	30
	
l1577:
	return	;funcret
	callstack 0
GLOBAL	__end_of___lwdiv
	__end_of___lwdiv:
	signat	___lwdiv,8314
	global	___llmod

;; *************** function ___llmod *****************
;; Defined at:
;;		line 7 in file "C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\llmod.c"
;; Parameters:    Size  Location     Type
;;  dividend        4    0[COMRAM] unsigned long 
;;  divisor         4    4[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  counter         1    8[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  4    0[COMRAM] unsigned long 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         1       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         9       0       0       0       0       0       0
;;Total ram usage:        9 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_color_pack_bits
;; This function uses a non-reentrant model
;;
psect	text77,class=CODE,space=0,reloc=2,group=1
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\llmod.c"
	line	7
global __ptext77
__ptext77:
psect	text77
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\llmod.c"
	line	7
	
___llmod:
;incstack = 0
	callstack 23
	line	12
	
l5004:
	movf	((c:___llmod@divisor))^00h,c,w
iorwf	((c:___llmod@divisor+1))^00h,c,w
iorwf	((c:___llmod@divisor+2))^00h,c,w
iorwf	((c:___llmod@divisor+3))^00h,c,w
	btfsc	status,2
	goto	u5241
	goto	u5240

u5241:
	goto	l1499
u5240:
	line	13
	
l5006:
	movlw	low(01h)
	movwf	((c:___llmod@counter))^00h,c
	line	14
	goto	l5010
	line	15
	
l5008:
	bcf	status,0
	rlcf	((c:___llmod@divisor))^00h,c
	rlcf	((c:___llmod@divisor+1))^00h,c
	rlcf	((c:___llmod@divisor+2))^00h,c
	rlcf	((c:___llmod@divisor+3))^00h,c
	line	16
	incf	((c:___llmod@counter))^00h,c
	line	14
	
l5010:
	
	btfss	((c:___llmod@divisor+3))^00h,c,(31)&7
	goto	u5251
	goto	u5250
u5251:
	goto	l5008
u5250:
	line	19
	
l5012:
		movf	((c:___llmod@divisor))^00h,c,w
	subwf	((c:___llmod@dividend))^00h,c,w
	movf	((c:___llmod@divisor+1))^00h,c,w
	subwfb	((c:___llmod@dividend+1))^00h,c,w
	movf	((c:___llmod@divisor+2))^00h,c,w
	subwfb	((c:___llmod@dividend+2))^00h,c,w
	movf	((c:___llmod@divisor+3))^00h,c,w
	subwfb	((c:___llmod@dividend+3))^00h,c,w
	btfss	status,0
	goto	u5261
	goto	u5260

u5261:
	goto	l5016
u5260:
	line	20
	
l5014:
	movf	((c:___llmod@divisor))^00h,c,w
	subwf	((c:___llmod@dividend))^00h,c
	movf	((c:___llmod@divisor+1))^00h,c,w
	subwfb	((c:___llmod@dividend+1))^00h,c
	movf	((c:___llmod@divisor+2))^00h,c,w
	subwfb	((c:___llmod@dividend+2))^00h,c
	movf	((c:___llmod@divisor+3))^00h,c,w
	subwfb	((c:___llmod@dividend+3))^00h,c
	line	21
	
l5016:
	bcf	status,0
	rrcf	((c:___llmod@divisor+3))^00h,c
	rrcf	((c:___llmod@divisor+2))^00h,c
	rrcf	((c:___llmod@divisor+1))^00h,c
	rrcf	((c:___llmod@divisor))^00h,c
	line	22
	
l5018:
	decfsz	((c:___llmod@counter))^00h,c
	
	goto	l5012
	line	23
	
l1499:
	line	24
	movff	(c:___llmod@dividend),(c:?___llmod)
	movff	(c:___llmod@dividend+1),(c:?___llmod+1)
	movff	(c:___llmod@dividend+2),(c:?___llmod+2)
	movff	(c:___llmod@dividend+3),(c:?___llmod+3)
	line	25
	
l1506:
	return	;funcret
	callstack 0
GLOBAL	__end_of___llmod
	__end_of___llmod:
	signat	___llmod,8316
	global	___lldiv

;; *************** function ___lldiv *****************
;; Defined at:
;;		line 7 in file "C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\__lldiv.c"
;; Parameters:    Size  Location     Type
;;  dividend        4    0[COMRAM] unsigned long 
;;  divisor         4    4[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  quotient        4    8[COMRAM] unsigned long 
;;  counter         1   12[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  4    0[COMRAM] unsigned long 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         5       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        13       0       0       0       0       0       0
;;Total ram usage:       13 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_i2c_fill
;;		_nd_color_pack_bits
;;		_buf_pixel
;; This function uses a non-reentrant model
;;
psect	text78,class=CODE,space=0,reloc=2,group=1
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\__lldiv.c"
	line	7
global __ptext78
__ptext78:
psect	text78
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\__lldiv.c"
	line	7
	
___lldiv:
;incstack = 0
	callstack 22
	line	13
	
l4778:
	movlw	low(0)
	movwf	((c:___lldiv@quotient))^00h,c
	movlw	high(0)
	movwf	((c:___lldiv@quotient+1))^00h,c
	movlw	low highword(0)
	movwf	((c:___lldiv@quotient+2))^00h,c
	movlw	high highword(0)
	movwf	((c:___lldiv@quotient+3))^00h,c
	line	14
	
l4780:
	movf	((c:___lldiv@divisor))^00h,c,w
iorwf	((c:___lldiv@divisor+1))^00h,c,w
iorwf	((c:___lldiv@divisor+2))^00h,c,w
iorwf	((c:___lldiv@divisor+3))^00h,c,w
	btfsc	status,2
	goto	u4941
	goto	u4940

u4941:
	goto	l1106
u4940:
	line	15
	
l4782:
	movlw	low(01h)
	movwf	((c:___lldiv@counter))^00h,c
	line	16
	goto	l4786
	line	17
	
l4784:
	bcf	status,0
	rlcf	((c:___lldiv@divisor))^00h,c
	rlcf	((c:___lldiv@divisor+1))^00h,c
	rlcf	((c:___lldiv@divisor+2))^00h,c
	rlcf	((c:___lldiv@divisor+3))^00h,c
	line	18
	incf	((c:___lldiv@counter))^00h,c
	line	16
	
l4786:
	
	btfss	((c:___lldiv@divisor+3))^00h,c,(31)&7
	goto	u4951
	goto	u4950
u4951:
	goto	l4784
u4950:
	line	21
	
l4788:
	bcf	status,0
	rlcf	((c:___lldiv@quotient))^00h,c
	rlcf	((c:___lldiv@quotient+1))^00h,c
	rlcf	((c:___lldiv@quotient+2))^00h,c
	rlcf	((c:___lldiv@quotient+3))^00h,c
	line	22
	
l4790:
		movf	((c:___lldiv@divisor))^00h,c,w
	subwf	((c:___lldiv@dividend))^00h,c,w
	movf	((c:___lldiv@divisor+1))^00h,c,w
	subwfb	((c:___lldiv@dividend+1))^00h,c,w
	movf	((c:___lldiv@divisor+2))^00h,c,w
	subwfb	((c:___lldiv@dividend+2))^00h,c,w
	movf	((c:___lldiv@divisor+3))^00h,c,w
	subwfb	((c:___lldiv@dividend+3))^00h,c,w
	btfss	status,0
	goto	u4961
	goto	u4960

u4961:
	goto	l4796
u4960:
	line	23
	
l4792:
	movf	((c:___lldiv@divisor))^00h,c,w
	subwf	((c:___lldiv@dividend))^00h,c
	movf	((c:___lldiv@divisor+1))^00h,c,w
	subwfb	((c:___lldiv@dividend+1))^00h,c
	movf	((c:___lldiv@divisor+2))^00h,c,w
	subwfb	((c:___lldiv@dividend+2))^00h,c
	movf	((c:___lldiv@divisor+3))^00h,c,w
	subwfb	((c:___lldiv@dividend+3))^00h,c
	line	24
	
l4794:
	bsf	(0+(0/8)+(c:___lldiv@quotient))^00h,c,(0)&7
	line	26
	
l4796:
	bcf	status,0
	rrcf	((c:___lldiv@divisor+3))^00h,c
	rrcf	((c:___lldiv@divisor+2))^00h,c
	rrcf	((c:___lldiv@divisor+1))^00h,c
	rrcf	((c:___lldiv@divisor))^00h,c
	line	27
	
l4798:
	decfsz	((c:___lldiv@counter))^00h,c
	
	goto	l4788
	line	28
	
l1106:
	line	29
	movff	(c:___lldiv@quotient),(c:?___lldiv)
	movff	(c:___lldiv@quotient+1),(c:?___lldiv+1)
	movff	(c:___lldiv@quotient+2),(c:?___lldiv+2)
	movff	(c:___lldiv@quotient+3),(c:?___lldiv+3)
	line	30
	
l1113:
	return	;funcret
	callstack 0
GLOBAL	__end_of___lldiv
	__end_of___lldiv:
	signat	___lldiv,8316
	global	_nd_color_pack

;; *************** function _nd_color_pack *****************
;; Defined at:
;;		line 82 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  out             1   22[COMRAM] PTR unsigned char 
;;		 -> st77_fill_pixels@px(2), NULL(0), 
;;  octet_index     4   23[COMRAM] unsigned long 
;;  c               4   27[COMRAM] unsigned long 
;;  fmt             1   31[COMRAM] unsigned char 
;;  order           1   32[COMRAM] unsigned char 
;; Auto vars:     Size  Location     Type
;;  v               2   46[COMRAM] unsigned short 
;;  t               1   45[COMRAM] unsigned char 
;;  b               1   50[COMRAM] unsigned char 
;;  r               1   49[COMRAM] unsigned char 
;;  g               1   48[COMRAM] unsigned char 
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, fsr2l, fsr2h, status,2, status,0, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:        11       0       0       0       0       0       0
;;      Locals:         6       0       0       0       0       0       0
;;      Temps:         12       0       0       0       0       0       0
;;      Totals:        29       0       0       0       0       0       0
;;Total ram usage:       29 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 2
;; This function calls:
;;		_nd_color_to_gray8
;;		_nd_color_to_rgb332
;;		_nd_color_to_rgb565
;; This function is called by:
;;		_buf_pixel
;;		_st77_fill_pixels
;; This function uses a non-reentrant model
;;
psect	text79,class=CODE,space=0,reloc=2,group=0
	file	"../../src/core/nd_color.c"
	line	82
global __ptext79
__ptext79:
psect	text79
	file	"../../src/core/nd_color.c"
	line	82
	
_nd_color_pack:
;incstack = 0
	callstack 22
	line	85
	
l5102:
	movff	0+((c:nd_color_pack@c)+02h),(c:nd_color_pack@r)
	line	86
	movff	0+((c:nd_color_pack@c)+01h),(c:nd_color_pack@g)
	line	87
	movff	(c:nd_color_pack@c),(c:nd_color_pack@b)
	line	95
	
l5104:
		decf	((c:nd_color_pack@order))^00h,c,w
	btfss	status,2
	goto	u5441
	goto	u5440

u5441:
	goto	l5136
u5440:
	line	96
	
l5106:
	movff	(c:nd_color_pack@r),(c:nd_color_pack@t)
	movff	(c:nd_color_pack@b),(c:nd_color_pack@r)
	movff	(c:nd_color_pack@t),(c:nd_color_pack@b)
	line	97
	
l5108:
	movff	(c:nd_color_pack@g),??_nd_color_pack+0+0
	clrf	(??_nd_color_pack+0+0+1)^00h,c
	clrf	(??_nd_color_pack+0+0+2)^00h,c
	clrf	(??_nd_color_pack+0+0+3)^00h,c
	movff	??_nd_color_pack+0+2,??_nd_color_pack+0+3
	movff	??_nd_color_pack+0+1,??_nd_color_pack+0+2
	movff	??_nd_color_pack+0+0,??_nd_color_pack+0+1
	clrf	(??_nd_color_pack+0+0)^00h,c
	movff	(c:nd_color_pack@r),??_nd_color_pack+4+0
	clrf	(??_nd_color_pack+4+0+1)^00h,c
	clrf	(??_nd_color_pack+4+0+2)^00h,c
	clrf	(??_nd_color_pack+4+0+3)^00h,c
	movff	??_nd_color_pack+4+1,??_nd_color_pack+4+3
	movff	??_nd_color_pack+4+0,??_nd_color_pack+4+2
	clrf	(??_nd_color_pack+4+1)^00h,c
	clrf	(??_nd_color_pack+4+0)^00h,c
	movf	(??_nd_color_pack+0+0)^00h,c,w
	iorwf	(??_nd_color_pack+4+0)^00h,c,w
	movwf	(??_nd_color_pack+8+0)^00h,c
	movf	(??_nd_color_pack+0+1)^00h,c,w
	iorwf	(??_nd_color_pack+4+1)^00h,c,w
	movwf	1+(??_nd_color_pack+8+0)^00h,c
	
	movf	(??_nd_color_pack+0+2)^00h,c,w
	iorwf	(??_nd_color_pack+4+2)^00h,c,w
	movwf	2+(??_nd_color_pack+8+0)^00h,c
	
	movf	(??_nd_color_pack+0+3)^00h,c,w
	iorwf	(??_nd_color_pack+4+3)^00h,c,w
	movwf	3+(??_nd_color_pack+8+0)^00h,c
	movf	((c:nd_color_pack@b))^00h,c,w
	iorwf	(??_nd_color_pack+8+0)^00h,c,w
	movwf	((c:nd_color_pack@c))^00h,c
	movf	(??_nd_color_pack+8+1)^00h,c,w
	movwf	1+((c:nd_color_pack@c))^00h,c
	
	movf	(??_nd_color_pack+8+2)^00h,c,w
	movwf	2+((c:nd_color_pack@c))^00h,c
	
	movf	(??_nd_color_pack+8+3)^00h,c,w
	movwf	3+((c:nd_color_pack@c))^00h,c
	goto	l5136
	line	102
	
l5110:
	movff	(c:nd_color_pack@c),(c:nd_color_to_rgb565@c)
	movff	(c:nd_color_pack@c+1),(c:nd_color_to_rgb565@c+1)
	movff	(c:nd_color_pack@c+2),(c:nd_color_to_rgb565@c+2)
	movff	(c:nd_color_pack@c+3),(c:nd_color_to_rgb565@c+3)
	call	_nd_color_to_rgb565	;wreg free
	movff	0+?_nd_color_to_rgb565,(c:nd_color_pack@v)
	movff	1+?_nd_color_to_rgb565,(c:nd_color_pack@v+1)
	line	106
	
l5112:
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	0+((c:nd_color_pack@v)+01h),indf2

	line	107
	
l5114:
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(01h)
	addwf	fsr2l

	movff	(c:nd_color_pack@v),indf2

	goto	l463
	line	112
	
l5118:
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movf	((c:nd_color_pack@r))^00h,c,w
	andlw	low(0FCh)
	movwf	indf2,c

	line	113
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(01h)
	addwf	fsr2l

	movf	((c:nd_color_pack@g))^00h,c,w
	andlw	low(0FCh)
	movwf	indf2,c

	line	114
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movf	((c:nd_color_pack@b))^00h,c,w
	andlw	low(0FCh)
	movwf	indf2,c

	goto	l463
	line	118
	
l5122:
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_color_pack@r),indf2

	line	119
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(01h)
	addwf	fsr2l

	movff	(c:nd_color_pack@g),indf2

	line	120
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movlw	low(02h)
	addwf	fsr2l

	movff	(c:nd_color_pack@b),indf2

	goto	l463
	line	124
	
l5126:
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_color_pack@c),(c:nd_color_to_rgb332@c)
	movff	(c:nd_color_pack@c+1),(c:nd_color_to_rgb332@c+1)
	movff	(c:nd_color_pack@c+2),(c:nd_color_to_rgb332@c+2)
	movff	(c:nd_color_pack@c+3),(c:nd_color_to_rgb332@c+3)
	call	_nd_color_to_rgb332	;wreg free
	movwf	indf2,c

	goto	l463
	line	128
	
l5130:
	movf	((c:nd_color_pack@out))^00h,c,w
	addwf	((c:nd_color_pack@octet_index))^00h,c,w
	movwf	fsr2l
	clrf	fsr2h
	movff	(c:nd_color_pack@c),(c:nd_color_to_gray8@c)
	movff	(c:nd_color_pack@c+1),(c:nd_color_to_gray8@c+1)
	movff	(c:nd_color_pack@c+2),(c:nd_color_to_gray8@c+2)
	movff	(c:nd_color_pack@c+3),(c:nd_color_to_gray8@c+3)
	call	_nd_color_to_gray8	;wreg free
	movwf	indf2,c

	goto	l463
	line	133
	
l5136:
	movf	((c:nd_color_pack@fmt))^00h,c,w
	; Switch size 1, requested type "simple"
; Number of cases is 5, Range of values is 3 to 7
; switch strategies available:
; Name         Instructions Cycles
; simple_byte           16     9 (average)
;	Chosen strategy is simple_byte

	xorlw	3^0	; case 3
	skipnz
	goto	l5130
	xorlw	4^3	; case 4
	skipnz
	goto	l5126
	xorlw	5^4	; case 5
	skipnz
	goto	l5110
	xorlw	6^5	; case 6
	skipnz
	goto	l5118
	xorlw	7^6	; case 7
	skipnz
	goto	l5122
	goto	l463

	line	134
	
l463:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_pack
	__end_of_nd_color_pack:
	signat	_nd_color_pack,20601
	global	_nd_color_to_rgb565

;; *************** function _nd_color_to_rgb565 *****************
;; Defined at:
;;		line 25 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  c               4    0[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  2    0[COMRAM] unsigned short 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          8       0       0       0       0       0       0
;;      Totals:        12       0       0       0       0       0       0
;;Total ram usage:       12 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_color_pack
;; This function uses a non-reentrant model
;;
psect	text80,class=CODE,space=0,reloc=2,group=0
	line	25
global __ptext80
__ptext80:
psect	text80
	file	"../../src/core/nd_color.c"
	line	25
	
_nd_color_to_rgb565:
;incstack = 0
	callstack 23
	line	27
	
l4980:
	movf	(0+((c:nd_color_to_rgb565@c)+01h))^00h,c,w
	andlw	low(0FCh)
	movwf	(??_nd_color_to_rgb565+0+0)^00h,c
	clrf	(??_nd_color_to_rgb565+0+0+1)^00h,c

	bcf	status,0
	rlcf	(??_nd_color_to_rgb565+0+0)^00h,c
	rlcf	(??_nd_color_to_rgb565+0+1)^00h,c
	bcf	status,0
	rlcf	(??_nd_color_to_rgb565+0+0)^00h,c
	rlcf	(??_nd_color_to_rgb565+0+1)^00h,c
	bcf	status,0
	rlcf	(??_nd_color_to_rgb565+0+0)^00h,c
	rlcf	(??_nd_color_to_rgb565+0+1)^00h,c
	movff	0+((c:nd_color_to_rgb565@c)+02h),??_nd_color_to_rgb565+2+0
	movlw	0F8h
	andwf	(??_nd_color_to_rgb565+2+0)^00h,c
	movf	(??_nd_color_to_rgb565+2+0)^00h,c,w
	movwf	(??_nd_color_to_rgb565+3+0+1)^00h,c
	clrf	(??_nd_color_to_rgb565+3+0)^00h,c
	movf	(??_nd_color_to_rgb565+0+0)^00h,c,w
	iorwf	(??_nd_color_to_rgb565+3+0)^00h,c,w
	movwf	(??_nd_color_to_rgb565+5+0)^00h,c
	movf	(??_nd_color_to_rgb565+0+1)^00h,c,w
	iorwf	(??_nd_color_to_rgb565+3+1)^00h,c,w
	movwf	1+(??_nd_color_to_rgb565+5+0)^00h,c
	movff	(c:nd_color_to_rgb565@c),??_nd_color_to_rgb565+7+0
	bcf	status,0
	rrcf	(??_nd_color_to_rgb565+7+0)^00h,c
	bcf	status,0
	rrcf	(??_nd_color_to_rgb565+7+0)^00h,c
	bcf	status,0
	rrcf	(??_nd_color_to_rgb565+7+0)^00h,c

	movf	(??_nd_color_to_rgb565+7+0)^00h,c,w
	iorwf	(??_nd_color_to_rgb565+5+0)^00h,c,w
	movwf	((c:?_nd_color_to_rgb565))^00h,c
	movf	(??_nd_color_to_rgb565+5+1)^00h,c,w
	movwf	1+((c:?_nd_color_to_rgb565))^00h,c
	line	30
	
l432:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_to_rgb565
	__end_of_nd_color_to_rgb565:
	signat	_nd_color_to_rgb565,4218
	global	_nd_color_to_rgb332

;; *************** function _nd_color_to_rgb332 *****************
;; Defined at:
;;		line 48 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  c               4    0[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          3       0       0       0       0       0       0
;;      Totals:         7       0       0       0       0       0       0
;;Total ram usage:        7 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_color_pack
;; This function uses a non-reentrant model
;;
psect	text81,class=CODE,space=0,reloc=2,group=0
	line	48
global __ptext81
__ptext81:
psect	text81
	file	"../../src/core/nd_color.c"
	line	48
	
_nd_color_to_rgb332:
;incstack = 0
	callstack 23
	line	50
	
l4984:
	movff	(c:nd_color_to_rgb332@c),??_nd_color_to_rgb332+0+0
	movlw	06h
	movwf	(??_nd_color_to_rgb332+1+0)^00h,c
u5205:
	bcf	status,0
	rrcf	(??_nd_color_to_rgb332+0+0)^00h,c
	decfsz	(??_nd_color_to_rgb332+1+0)^00h,c
	goto	u5205
	movff	0+((c:nd_color_to_rgb332@c)+01h),??_nd_color_to_rgb332+2+0
	bcf	status,0
	rrcf	(??_nd_color_to_rgb332+2+0)^00h,c
	bcf	status,0
	rrcf	(??_nd_color_to_rgb332+2+0)^00h,c
	bcf	status,0
	rrcf	(??_nd_color_to_rgb332+2+0)^00h,c

	movlw	01Ch
	andwf	(??_nd_color_to_rgb332+2+0)^00h,c
	movf	(0+((c:nd_color_to_rgb332@c)+02h))^00h,c,w
	andlw	low(0E0h)
	iorwf	(??_nd_color_to_rgb332+2+0)^00h,c,w
	iorwf	(??_nd_color_to_rgb332+0+0)^00h,c,w
	line	53
	
l438:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_to_rgb332
	__end_of_nd_color_to_rgb332:
	signat	_nd_color_to_rgb332,4217
	global	_nd_color_to_gray8

;; *************** function _nd_color_to_gray8 *****************
;; Defined at:
;;		line 64 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  c               4   18[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;		None
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0, prodl, prodh, cstack
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         0       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:         4       0       0       0       0       0       0
;;Total ram usage:        4 bytes
;; Hardware stack levels used: 1
;; Hardware stack levels required when called: 1
;; This function calls:
;;		_nd_color_luma
;; This function is called by:
;;		_nd_color_pack
;; This function uses a non-reentrant model
;;
psect	text82,class=CODE,space=0,reloc=2,group=0
	line	64
global __ptext82
__ptext82:
psect	text82
	file	"../../src/core/nd_color.c"
	line	64
	
_nd_color_to_gray8:
;incstack = 0
	callstack 22
	
l4988:
	movff	(c:nd_color_to_gray8@c),(c:nd_color_luma@c)
	movff	(c:nd_color_to_gray8@c+1),(c:nd_color_luma@c+1)
	movff	(c:nd_color_to_gray8@c+2),(c:nd_color_luma@c+2)
	movff	(c:nd_color_to_gray8@c+3),(c:nd_color_luma@c+3)
	call	_nd_color_luma	;wreg free
	
l448:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_to_gray8
	__end_of_nd_color_to_gray8:
	signat	_nd_color_to_gray8,4217
	global	_nd_color_luma

;; *************** function _nd_color_luma *****************
;; Defined at:
;;		line 55 in file "../../src/core/nd_color.c"
;; Parameters:    Size  Location     Type
;;  c               4    0[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  y               2   16[COMRAM] unsigned short 
;; Return value:  Size  Location     Type
;;                  1    wreg      unsigned char 
;; Registers used:
;;		wreg, status,2, status,0, prodl, prodh
;; Tracked objects:
;;		On entry : 0/0
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         4       0       0       0       0       0       0
;;      Locals:         4       0       0       0       0       0       0
;;      Temps:         10       0       0       0       0       0       0
;;      Totals:        18       0       0       0       0       0       0
;;Total ram usage:       18 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_nd_color_to_gray8
;;		_nd_color_to_gray4
;;		_nd_color_to_gray2
;;		_nd_color_to_mono
;; This function uses a non-reentrant model
;;
psect	text83,class=CODE,space=0,reloc=2,group=0
	line	55
global __ptext83
__ptext83:
psect	text83
	file	"../../src/core/nd_color.c"
	line	55
	
_nd_color_luma:
;incstack = 0
	callstack 22
	line	58
	
l4758:
	movf	((c:nd_color_luma@c))^00h,c,w
	mullw	01Dh
	movff	prodl,??_nd_color_luma+0+0
	movff	prodh,??_nd_color_luma+0+0+1
	movf	(0+((c:nd_color_luma@c)+02h))^00h,c,w
	mullw	04Dh
	movff	prodl,??_nd_color_luma+2+0
	movff	prodh,??_nd_color_luma+2+0+1
	movf	(0+((c:nd_color_luma@c)+01h))^00h,c,w
	mullw	096h
	movff	prodl,??_nd_color_luma+4+0
	movff	prodh,??_nd_color_luma+4+0+1
	movf	(??_nd_color_luma+2+0)^00h,c,w
	addwf	(??_nd_color_luma+4+0)^00h,c,w
	movwf	(??_nd_color_luma+6+0)^00h,c
	movf	(??_nd_color_luma+2+1)^00h,c,w
	addwfc	(??_nd_color_luma+4+1)^00h,c,w
	movwf	1+(??_nd_color_luma+6+0)^00h,c
	movf	(??_nd_color_luma+0+0)^00h,c,w
	addwf	(??_nd_color_luma+6+0)^00h,c,w
	movwf	(??_nd_color_luma+8+0)^00h,c
	movf	(??_nd_color_luma+0+1)^00h,c,w
	addwfc	(??_nd_color_luma+6+1)^00h,c,w
	movwf	1+(??_nd_color_luma+8+0)^00h,c
	movf	(??_nd_color_luma+8+1)^00h,c,w
	movwf	((c:nd_color_luma@y))^00h,c
	clrf	((c:nd_color_luma@y+1))^00h,c
	line	61
	
l4760:
		decf	((c:nd_color_luma@y+1))^00h,c,w
	btfsc	status,0
	goto	u4911
	goto	u4910

u4911:
	goto	l4764
u4910:
	
l4762:
	movff	(c:nd_color_luma@y),(c:_nd_color_luma$2035)
	movff	(c:nd_color_luma@y+1),(c:_nd_color_luma$2035+1)
	goto	l444
	
l4764:
	movlw	high(0FFh)
	movwf	((c:_nd_color_luma$2035+1))^00h,c
	setf	((c:_nd_color_luma$2035))^00h,c
	
l444:
	movf	((c:_nd_color_luma$2035))^00h,c,w
	line	62
	
l445:
	return	;funcret
	callstack 0
GLOBAL	__end_of_nd_color_luma
	__end_of_nd_color_luma:
	signat	_nd_color_luma,4217
	global	___lmul

;; *************** function ___lmul *****************
;; Defined at:
;;		line 15 in file "C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\Umul32.c"
;; Parameters:    Size  Location     Type
;;  multiplier      4   13[COMRAM] unsigned long 
;;  multiplicand    4   17[COMRAM] unsigned long 
;; Auto vars:     Size  Location     Type
;;  product         4   21[COMRAM] unsigned long 
;; Return value:  Size  Location     Type
;;                  4   13[COMRAM] unsigned long 
;; Registers used:
;;		wreg, status,2, status,0
;; Tracked objects:
;;		On entry : 0/1
;;		On exit  : 0/0
;;		Unchanged: 0/0
;; Data sizes:     COMRAM   BANK0   BANK1   BANK2   BANK3   BANK4   BANK5
;;      Params:         8       0       0       0       0       0       0
;;      Locals:         4       0       0       0       0       0       0
;;      Temps:          0       0       0       0       0       0       0
;;      Totals:        12       0       0       0       0       0       0
;;Total ram usage:       12 bytes
;; Hardware stack levels used: 1
;; This function calls:
;;		Nothing
;; This function is called by:
;;		_i2c_fill
;;		_nd_gfx_buffer_octets
;;		_buf_pixel
;;		_nd_gfx_fill_rect
;; This function uses a non-reentrant model
;;
psect	text84,class=CODE,space=0,reloc=2,group=1
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\Umul32.c"
	line	15
global __ptext84
__ptext84:
psect	text84
	file	"C:\embd_toolchains\pic\xc8\v3.00\pic\sources\c99\common\Umul32.c"
	line	15
	
___lmul:
;incstack = 0
	callstack 22
	line	119
	
l4768:
	movlw	low(0)
	movwf	((c:___lmul@product))^00h,c
	movlw	high(0)
	movwf	((c:___lmul@product+1))^00h,c
	movlw	low highword(0)
	movwf	((c:___lmul@product+2))^00h,c
	movlw	high highword(0)
	movwf	((c:___lmul@product+3))^00h,c
	line	121
	
l4770:
	
	btfss	((c:___lmul@multiplier))^00h,c,(0)&7
	goto	u4921
	goto	u4920
u4921:
	goto	l4774
u4920:
	line	122
	
l4772:
	movf	((c:___lmul@multiplicand))^00h,c,w
	addwf	((c:___lmul@product))^00h,c
	movf	((c:___lmul@multiplicand+1))^00h,c,w
	addwfc	((c:___lmul@product+1))^00h,c
	movf	((c:___lmul@multiplicand+2))^00h,c,w
	addwfc	((c:___lmul@product+2))^00h,c
	movf	((c:___lmul@multiplicand+3))^00h,c,w
	addwfc	((c:___lmul@product+3))^00h,c
	line	123
	
l4774:
	bcf	status,0
	rlcf	((c:___lmul@multiplicand))^00h,c
	rlcf	((c:___lmul@multiplicand+1))^00h,c
	rlcf	((c:___lmul@multiplicand+2))^00h,c
	rlcf	((c:___lmul@multiplicand+3))^00h,c
	line	124
	
l4776:
	bcf	status,0
	rrcf	((c:___lmul@multiplier+3))^00h,c
	rrcf	((c:___lmul@multiplier+2))^00h,c
	rrcf	((c:___lmul@multiplier+1))^00h,c
	rrcf	((c:___lmul@multiplier))^00h,c
	line	125
	movf	((c:___lmul@multiplier))^00h,c,w
iorwf	((c:___lmul@multiplier+1))^00h,c,w
iorwf	((c:___lmul@multiplier+2))^00h,c,w
iorwf	((c:___lmul@multiplier+3))^00h,c,w
	btfss	status,2
	goto	u4931
	goto	u4930

u4931:
	goto	l4770
u4930:
	
l1090:
	line	128
	movff	(c:___lmul@product),(c:?___lmul)
	movff	(c:___lmul@product+1),(c:?___lmul+1)
	movff	(c:___lmul@product+2),(c:?___lmul+2)
	movff	(c:___lmul@product+3),(c:?___lmul+3)
	line	129
	
l1091:
	return	;funcret
	callstack 0
GLOBAL	__end_of___lmul
	__end_of___lmul:
	signat	___lmul,8316
psect	mediumconst
	db 0	; dummy byte at the end
	global	__smallconst
__smallconst	set	__pmediumconst
	global	__mediumconst
__mediumconst	set	__pmediumconst
	GLOBAL	__activetblptr
__activetblptr	EQU	2
	psect	intsave_regs,class=BIGRAM,space=1,noexec
	PSECT	rparam,class=COMRAM,space=1,noexec
	GLOBAL	__Lrparam
	FNCONF	rparam,??,?
	GLOBAL	___rparam_used
	___rparam_used EQU 1
	GLOBAL	___param_bank
	___param_bank EQU 0
GLOBAL	__Lparam, __Hparam
GLOBAL	__Lrparam, __Hrparam
__Lparam	EQU	__Lrparam
__Hparam	EQU	__Hrparam
	end
