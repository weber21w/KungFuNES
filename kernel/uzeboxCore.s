/*
 *  Uzebox Kernel
 *  Copyright (C) 2008-2009 Alec Bourque
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *  Uzebox is a reserved trade mark
*/
; Local assembly subset for the Kung Fu kernel configuration.
; AVR assembly for uzeboxCore.
__SP_H__ = 0x3e
__SP_L__ = 0x3d
__SREG__ = 0x3f
__tmp_reg__ = 0
__zero_reg__ = 1
	.comm	joypadsConnectionStatus,1,1
	.section	.init7,"ax",@progbits
.global	wdt_init
	.type	wdt_init, @function
wdt_init:
	out 0x34,__zero_reg__
	in __tmp_reg__,__SREG__
	cli
	wdr
	lds r24,96
	ori r24,24
	sts 96,r24
	sts 96,__zero_reg__
	out __SREG__,__tmp_reg__
	.size	wdt_init, .-wdt_init
	.section	.init8,"ax",@progbits
.global	Initialize
	.type	Initialize, @function
Initialize:
	cli
	ldi r24,lo8(io_table)
	ldi r25,hi8(io_table)
.L3:
	movw r30,r24
	lpm r18, Z+
	lpm r19, Z
	movw r30,r18
	clr r31
	st Z,r19
	adiw r24,2
	ldi r18,hi8(io_table+50)
	cpi r24,lo8(io_table+50)
	cpc r25,r18
	brne .L3
	sts sync_phase,__zero_reg__
	sts sync_flags,__zero_reg__
	ldi r24,lo8(18)
	sts sync_pulse,r24
	ldi r24,lo8(-80)
	sts render_lines_count,r24
	ldi r24,lo8(38)
	sts first_render_line,r24
	sts joypad1_status_hi+1,__zero_reg__
	sts joypad1_status_hi,__zero_reg__
	sts joypad2_status_hi+1,__zero_reg__
	sts joypad2_status_hi,__zero_reg__
	ldi r24,lo8(1)
	sts sound_enabled,r24
	call InitializeVideoMode
	sei
	call DisplayLogo
	.size	Initialize, .-Initialize
.global	debug_port1
	.section	.rodata.debug_port1,"a",@progbits
	.type	debug_port1, @object
	.size	debug_port1, 2
debug_port1:
	.word	57
.global	debug_port2
	.section	.rodata.debug_port2,"a",@progbits
	.type	debug_port2, @object
	.size	debug_port2, 2
debug_port2:
	.word	58
	.section	.text.SetRenderingParameters,"ax",@progbits
.global	SetRenderingParameters
	.type	SetRenderingParameters, @function
SetRenderingParameters:
	sts render_lines_count,r22
	sts first_render_line,r24
	ret
	.size	SetRenderingParameters, .-SetRenderingParameters
.global	io_table
	.section	.progmem.data.io_table,"a",@progbits
	.type	io_table, @object
	.size	io_table, 50
io_table:
	.word	129
	.word	69
	.word	-163
	.word	4190
	.word	-217
	.word	-11734
	.word	32043
	.word	3105
	.word	-1246
	.word	133
	.word	132
	.word	905
	.word	-29304
	.word	2433
	.word	623
	.word	16964
	.word	71
	.word	325
	.word	-31824
	.word	179
	.word	433
	.word	-18140
	.word	22309
	.word	7562
	.word	907
	.section	.text.ReadButtons,"ax",@progbits
.global	ReadButtons
	.type	ReadButtons, @function
ReadButtons:
	sbi 0x2,2
	lpm
	lpm
	lpm
	lpm
	cbi 0x2,2
	ldi r20,lo8(16)
	ldi r24,0
	ldi r25,0
	ldi r18,0
	ldi r19,0
.L9:
	lsr r19
	ror r18
	lsr r25
	ror r24
	lpm
	lpm
	lpm
	lpm
	cbi 0x2,3
	sbis 0,0
	ori r19,128
.L7:
	sbis 0,1
	ori r25,128
.L8:
	sbi 0x2,3
	lpm
	lpm
	lpm
	lpm
	subi r20,lo8(-(-1))
	brne .L9
	sts joypad1_status_lo+1,r19
	sts joypad1_status_lo,r18
	sts joypad2_status_lo+1,r25
	sts joypad2_status_lo,r24
	lds r24,joypad1_status_lo
	lds r25,joypad1_status_lo+1
	sbiw r24,15
	breq .L10
	lds r24,joypad2_status_lo
	lds r25,joypad2_status_lo+1
	sbiw r24,15
	brne .L6
.L10:
	call SoftReset
.L6:
	ret
	.size	ReadButtons, .-ReadButtons
	.section	.text.ReadControllers,"ax",@progbits
.global	ReadControllers
	.type	ReadControllers, @function
ReadControllers:
	sts joypadsConnectionStatus,__zero_reg__
	sbic 0,0
	rjmp .L18
	ldi r24,lo8(1)
	sts joypadsConnectionStatus,r24
.L18:
	sbic 0,1
	rjmp .L19
	lds r24,joypadsConnectionStatus
	ori r24,lo8(2)
	sts joypadsConnectionStatus,r24
.L19:
	call ReadButtons
	ret
	.size	ReadControllers, .-ReadControllers
	.section	.text.GetPrngNumber,"ax",@progbits
.global	GetPrngNumber
	.type	GetPrngNumber, @function
GetPrngNumber:
	sbiw r24,0
	breq .L56
	sts prng_state.1871+1,r25
	sts prng_state.1871,r24
.L56:
	lds r18,prng_state.1871
	lds r19,prng_state.1871+1
	movw r20,r18
	lsr r21
	ror r20
	lsr r21
	ror r20
	movw r24,r18
	ldi r22,3
	1:
	lsr r25
	ror r24
	dec r22
	brne 1b
	eor r24,r20
	eor r25,r21
	eor r24,r18
	eor r25,r19
	movw r20,r18
	ldi r23,5
	1:
	lsr r21
	ror r20
	dec r23
	brne 1b
	eor r24,r20
	eor r25,r21
	clr r25
	lsr r24
	ror r25
	clr r24
	lsr r19
	ror r18
	or r24,r18
	or r25,r19
	sts prng_state.1871+1,r25
	sts prng_state.1871,r24
	ret
	.size	GetPrngNumber, .-GetPrngNumber
	.section	.bss.prng_state.1871,"aw",@nobits
	.type	prng_state.1871, @object
	.size	prng_state.1871, 2
prng_state.1871:
	.zero	2
.global __do_copy_data
.global __do_clear_bss
