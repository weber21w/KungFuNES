; Native NES music and sound-effect dispatch, with ROM-derived tables.
; KfuDriverTick receives the 33-byte state pointer in r25:r24 and the
; pause-samples flag in r22. control[16], channel[16], instrument follow.
; The 16 channel bytes retain the NES driver's queue and timer order:
; pulse2_length, pulse2_wait, pulse1_env, pulse1_wait, triangle_length,
; triangle_wait, noise_fx, sample, sample_wait, noise_pos, noise_wait,
; pulse2_env, pulse2_fx_wait, music_part, noise_fx_wait, sample_pos.
; KfuApuWrite receives the APU address in r25:r24 and the value in r22.
; AVR assembly for driver.
__SP_H__ = 0x3e
__SP_L__ = 0x3d
__SREG__ = 0x3f
__tmp_reg__ = 0
__zero_reg__ = 1
	.include ".build/audio-driver.inc"
	.section	.text.Data,"ax",@progbits
	.type	Data, @function
Data:
	push r28
	push r29
	movw r28,r24
	call VoiceSyncWindow
	movw r22,r28
	subi r22,48
	sbci r23,28
	ldi r24,lo8(1)
	call SpiRamReadU8
	pop r29
	pop r28
	ret
	.size	Data, .-Data
	.section	.text.Pulse1,"ax",@progbits
	.type	Pulse1, @function
Pulse1:
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	mov r16,r22
	mov r17,r18
	mov r22,r20
	ldi r24,lo8(1)
	ldi r25,lo8(64)
	call KfuApuWrite
	mov r22,r16
	ldi r24,0
	ldi r25,lo8(64)
	call KfuApuWrite
	mov r20,r17
	ldi r22,0
	movw r24,r28
	adiw r24,32
	call Note.isra.1
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	Pulse1, .-Pulse1
	.section	.text.SilenceFirst,"ax",@progbits
	.type	SilenceFirst, @function
SilenceFirst:
	ldi r22,lo8(-112)
	ldi r24,0
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(-112)
	ldi r24,lo8(12)
	ldi r25,lo8(64)
; Retain the release tail branch and its following section boundary.
	rjmp KfuApuWrite
	ret
	.size	SilenceFirst, .-SilenceFirst
	.section	.text.KfuDriverTick,"ax",@progbits
.global	KfuDriverTick
	.type	KfuDriverTick, @function
KfuDriverTick:
	ldi r26,0
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 8) * 2)
1:
	movw r28,r24
	mov r17,r22
	ldi r22,lo8(-1)
	ldi r24,lo8(23)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldd r24,Y+15
	tst r24
	breq .L5
	std Y+1,r24
	mov r25,r24
	rjmp .L6
.L5:
	ldd r25,Y+1
	tst r25
	brne .+2
	rjmp .L7
.L6:
	sbrs r25,0
	rjmp .L8
	tst r24
	breq .L9
	ldi r24,lo8(21)
	std Y+6,r24
	ldi r22,lo8(28)
	ldi r24,lo8(8)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r20,lo8(10)
	ldi r22,lo8(8)
	movw r24,r28
	adiw r24,32
	call Note.isra.1
.L9:
	ldi r18,lo8(72)
	ldi r20,lo8(127)
	ldd r22,Y+32
	movw r24,r28
	call Pulse1
	ldd r24,Y+6
	ldi r25,0
	sbiw r24,51
	call Data
	mov r16,r24
	mov r22,r24
	ldi r24,0
	ldi r25,lo8(64)
	call KfuApuWrite
	cpse r16,__zero_reg__
	rjmp .L10
	ldi r25,lo8(2)
	ldi r24,lo8(2)
.L8:
	sbrs r25,1
	rjmp .L11
	tst r24
	breq .L12
	ldi r24,lo8(14)
	std Y+6,r24
	ldi r18,lo8(48)
	ldi r20,lo8(-106)
	ldi r22,lo8(120)
	movw r24,r28
	call Pulse1
.L12:
	ldd r16,Y+6
	cpi r16,lo8(11)
	brsh .L13
	cpi r16,lo8(10)
	brne .L14
	ldi r22,lo8(-102)
	ldi r24,lo8(1)
	ldi r25,lo8(64)
	call KfuApuWrite
.L14:
	ldi r22,lo8(-112)
	ldi r24,lo8(12)
	ldi r25,lo8(64)
	rjmp .L156
.L13:
	ldd r24,Y+22
	cpse r24,__zero_reg__
	rjmp .L10
	ldi r22,lo8(-106)
	ldi r24,lo8(12)
	ldi r25,lo8(64)
	call KfuApuWrite
	mov r30,r16
	ldi r31,0
	subi r30,lo8(-(kfu_kick_noise-11))
	sbci r31,hi8(-(kfu_kick_noise-11))
	lpm r22, Z
	ldi r24,lo8(14)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(24)
	ldi r24,lo8(15)
	ldi r25,lo8(64)
	rjmp .L156
.L11:
	sbrs r25,2
	rjmp .L7
	tst r24
	breq .L17
	ldi r24,lo8(5)
	std Y+6,r24
	ldi r18,0
	ldi r20,lo8(-99)
	ldi r22,lo8(-101)
	movw r24,r28
	call Pulse1
.L17:
	ldd r24,Y+6
	cpi r24,lo8(3)
	brne .L10
	ldi r22,lo8(-109)
	ldi r24,lo8(1)
	ldi r25,lo8(64)
.L156:
	call KfuApuWrite
.L10:
	ldd r24,Y+6
	subi r24,lo8(-(-1))
	std Y+6,r24
	cpse r24,__zero_reg__
	rjmp .L7
	std Y+1,__zero_reg__
	ldi r22,0
	ldi r24,lo8(8)
	ldi r25,lo8(64)
	call KfuApuWrite
	call SilenceFirst
.L7:
	ldd r16,Y+14
	cpi r16,lo8(4)
	brne .L18
	movw r24,r28
	adiw r24,5
	call StopMusic.isra.0
	rjmp .L19
.L18:
	ldd r24,Y+2
	sbrc r24,0
	rjmp .L20
	sbrs r16,0
	rjmp .L21
	std Y+2,r16
	ldi r24,lo8(54)
	std Y+28,r24
	ldi r22,lo8(70)
	ldi r24,lo8(4)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(127)
	ldi r24,lo8(5)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r20,lo8(40)
	ldi r22,lo8(4)
	movw r24,r28
	adiw r24,32
	call Note.isra.1
.L20:
	ldd r24,Y+28
	cpi r24,lo8(24)
	brne .L23
	ldi r20,lo8(32)
	ldi r22,lo8(4)
	movw r24,r28
	adiw r24,32
	call Note.isra.1
	cpse r24,__zero_reg__
	rjmp .L23
.L25:
	std Y+2,r16
	ldi r24,lo8(8)
	std Y+28,r24
	ldi r22,lo8(65)
	ldi r24,lo8(4)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(127)
	ldi r24,lo8(5)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r20,lo8(28)
	ldi r22,lo8(4)
	movw r24,r28
	adiw r24,32
	call Note.isra.1
	rjmp .L23
.L21:
	sbrc r16,1
	rjmp .L25
	sbrs r24,1
	rjmp .L19
.L23:
	ldd r24,Y+28
	subi r24,lo8(-(-1))
	std Y+28,r24
	cpse r24,__zero_reg__
	rjmp .L19
	std Y+2,__zero_reg__
	ldi r22,lo8(-112)
	ldi r24,lo8(4)
	ldi r25,lo8(64)
	call KfuApuWrite
.L19:
	ldd r25,Y+12
	tst r25
	breq .L27
	std Y+22,r25
	mov r24,r25
	rjmp .L28
.L27:
	ldd r24,Y+22
	tst r24
	brne .+2
	rjmp .L29
.L28:
	sbrs r24,0
	rjmp .L30
	tst r25
	breq .L90
	ldi r25,lo8(12)
	std Y+30,r25
	rjmp .L90
.L30:
	sbrs r24,1
	rjmp .L32
.L33:
	tst r25
	breq .L91
	rjmp .L39
.L90:
	ldi r18,lo8(13)
	ldi r25,0
.L31:
	ldd r22,Y+30
	ldi r23,0
	movw r30,r22
	add r30,r18
	adc r31,__zero_reg__
	subi r30,lo8(-(kfu_noise_data))
	sbci r31,hi8(-(kfu_noise_data))
	lpm r16, Z
	add r22,r25
	adc r23,__zero_reg__
	movw r30,r22
	subi r30,lo8(-(kfu_noise_data))
	sbci r31,hi8(-(kfu_noise_data))
	lpm r22, Z
	cpse r22,__zero_reg__
	rjmp .L38
	sbrs r24,0
	rjmp .L40
	ldi r24,lo8(2)
.L39:
	ldi r25,lo8(10)
	std Y+30,r25
	ldi r25,lo8(26)
	ldi r18,lo8(36)
	rjmp .L31
.L32:
	sbrs r24,2
	rjmp .L34
	tst r25
	breq .L92
	ldi r25,lo8(5)
	std Y+30,r25
	rjmp .L92
.L34:
	sbrs r24,3
	rjmp .L29
.L36:
	tst r25
	breq .L37
.L40:
	ldi r24,lo8(3)
	std Y+30,r24
	ldi r16,lo8(12)
	ldi r22,lo8(63)
	rjmp .L38
.L91:
	ldi r18,lo8(36)
	ldi r25,lo8(26)
	rjmp .L31
.L92:
	ldi r18,lo8(51)
	ldi r25,lo8(46)
	rjmp .L31
.L38:
	std Y+32,r16
	ldi r24,lo8(12)
	ldi r25,lo8(64)
	call KfuApuWrite
	mov r22,r16
	ldi r24,lo8(14)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(24)
	ldi r24,lo8(15)
	ldi r25,lo8(64)
	call KfuApuWrite
.L37:
	ldd r24,Y+30
	subi r24,lo8(-(-1))
	std Y+30,r24
	cpse r24,__zero_reg__
	rjmp .L29
	ldi r22,lo8(-16)
	ldi r24,lo8(12)
	ldi r25,lo8(64)
	call KfuApuWrite
	std Y+22,__zero_reg__
.L29:
	cpse r17,__zero_reg__
	rjmp .L42
	ldd r24,Y+23
	tst r24
	breq .L43
	ldd r25,Y+24
	subi r25,lo8(-(-1))
	std Y+24,r25
	cpse r25,__zero_reg__
	rjmp .L42
	cpi r24,lo8(8)
	brne .+2
	rjmp .L45
.L46:
	ldd r18,Y+31
	subi r18,lo8(-(-1))
	std Y+31,r18
	tst r18
	brne .+2
	rjmp .L45
	cpi r24,lo8(-128)
	breq .L94
	cpi r24,lo8(64)
	breq .L95
	cpi r24,lo8(32)
	breq .L96
	ldi r24,0
	rjmp .L47
.L94:
	ldi r24,lo8(63)
	rjmp .L47
.L95:
	ldi r24,lo8(42)
	rjmp .L47
.L96:
	ldi r24,lo8(21)
.L47:
	ldi r19,0
	add r18,r24
	adc r19,__zero_reg__
	movw r30,r18
	subi r30,lo8(-(kfu_sample_data+14))
	sbci r31,hi8(-(kfu_sample_data+14))
	lpm r30, Z
	std Y+24,r30
	movw r30,r18
	subi r30,lo8(-(kfu_sample_data+7))
	sbci r31,hi8(-(kfu_sample_data+7))
	lpm r22, Z
	movw r30,r18
	subi r30,lo8(-(kfu_sample_data))
	sbci r31,hi8(-(kfu_sample_data))
	lpm r16, Z
	rjmp .L48
.L43:
	ldd r24,Y+13
	tst r24
	breq .L42
	cpi r24,lo8(32)
	breq .L97
	cpi r24,lo8(8)
	brne .L49
	std Y+23,r24
	ldi r25,lo8(58)
	std Y+24,r25
.L51:
	ldi r16,0
	rjmp .L50
.L49:
	cpi r24,lo8(9)
	brlo .L51
	std Y+23,r24
	ldi r25,lo8(8)
	std Y+31,r25
	std Y+32,r25
	rjmp .L46
.L50:
	subi r16,lo8(-(1))
	sbrc r24,0
	rjmp .L160
	lsr r24
	rjmp .L50
.L160:
	ldi r22,lo8(15)
	rjmp .L48
.L97:
	ldi r22,lo8(15)
	ldi r16,lo8(10)
.L48:
	std Y+32,r22
	ldi r24,lo8(16)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r17,0
	movw r24,r16
	sbiw r24,30
	call Data
	mov r22,r24
	ldi r24,lo8(18)
	ldi r25,lo8(64)
	call KfuApuWrite
	movw r24,r16
	sbiw r24,20
	call Data
	mov r22,r24
	ldi r24,lo8(19)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(15)
	ldi r24,lo8(21)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(31)
	ldi r24,lo8(21)
	ldi r25,lo8(64)
	call KfuApuWrite
	rjmp .L42
.L45:
	std Y+23,__zero_reg__
.L42:
	ldd r25,Y+11
	tst r25
	breq .L53
	cpi r25,lo8(64)
	brne .L54
	ldd r24,Y+5
	std Y+3,r24
	rjmp .L55
.L54:
	cpi r25,lo8(1)
	brne .L55
	ldi r24,lo8(8)
	std Y+29,r24
	rjmp .L55
.L53:
	ldd r24,Y+5
	cpse r24,__zero_reg__
	rjmp .L56
	rjmp .L57
.L55:
	std Y+5,r25
	cpi r25,lo8(1)
	breq .L58
	ldi r24,lo8(1)
	rjmp .L59
.L58:
	ldd r24,Y+29
	subi r24,lo8(-(1))
	cpi r24,lo8(19)
	brne .L157
	ldi r24,lo8(9)
.L157:
	std Y+29,r24
	ldd r24,Y+29
	rjmp .L62
.L59:
	sbrc r25,0
	rjmp .L62
	subi r24,lo8(-(1))
	lsr r25
	rjmp .L59
.L62:
	ldi r25,0
	subi r24,24
	sbci r25,3
	call Data
	mov r16,r24
	ldi r17,0
	movw r24,r16
	subi r24,23
	sbci r25,3
	call Data
	std Y+7,r24
	movw r24,r16
	subi r24,22
	sbci r25,3
	call Data
	std Y+9,r24
	movw r24,r16
	subi r24,21
	sbci r25,3
	call Data
	std Y+10,r24
	movw r24,r16
	subi r24,20
	sbci r25,3
	call Data
	std Y+8,r24
	movw r24,r16
	subi r24,19
	sbci r25,3
	call Data
	std Y+4,r24
	movw r24,r16
	subi r24,18
	sbci r25,3
	call Data
	std Y+25,r24
	ldi r24,lo8(1)
	std Y+26,r24
	std Y+21,r24
	std Y+19,r24
	std Y+17,r24
	st Y,__zero_reg__
.L56:
	ldd r24,Y+17
	subi r24,lo8(-(-1))
	std Y+17,r24
	cpse r24,__zero_reg__
	rjmp .L64
	ld r25,Y
	ldi r24,lo8(1)
	add r24,r25
	st Y,r24
	ldd r18,Y+10
	ldi r19,0
	mov r19,r18
	clr r18
	ldd r20,Y+9
	mov r24,r25
	ldi r25,0
	add r24,r20
	adc r25,__zero_reg__
	add r24,r18
	adc r25,r19
	call Data
	cpse r24,__zero_reg__
	rjmp .L65
	ldd r25,Y+5
	cpi r25,lo8(-128)
	brne .L66
	ldd r25,Y+3
.L66:
	andi r25,lo8(3)
	breq .+2
	rjmp .L55
	movw r24,r28
	adiw r24,5
	call StopMusic.isra.0
	rjmp .L57
.L65:
	sbrs r24,7
	rjmp .L67
	andi r24,lo8(7)
	ldd r25,Y+7
	add r24,r25
	ldi r25,0
	subi r24,-88
	sbc r25,__zero_reg__
	call Data
	std Y+16,r24
	ld r25,Y
	ldi r24,lo8(1)
	add r24,r25
	st Y,r24
	ldd r18,Y+10
	ldi r19,0
	mov r19,r18
	clr r18
	ldd r20,Y+9
	mov r24,r25
	ldi r25,0
	add r24,r20
	adc r25,__zero_reg__
	add r24,r18
	adc r25,r19
	call Data
.L67:
	ldd r17,Y+2
	std Y+32,r17
	cpse r17,__zero_reg__
	rjmp .L68
	mov r20,r24
	ldi r22,lo8(4)
	movw r24,r28
	adiw r24,32
	call Note.isra.1
	cpse r24,__zero_reg__
	ldi r17,lo8(15)
.L69:
	std Y+27,r17
	ldd r24,Y+17
	cpi r24,lo8(16)
	brlo .L99
	ldi r22,lo8(-122)
	rjmp .L70
.L99:
	ldi r22,lo8(-124)
.L70:
	ldd r24,Y+5
	cpi r24,lo8(32)
	brne .L71
	ldi r22,lo8(-121)
.L71:
	std Y+32,r22
	ldi r24,lo8(4)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(127)
	ldi r24,lo8(5)
	ldi r25,lo8(64)
	call KfuApuWrite
.L68:
	ldd r24,Y+16
	std Y+17,r24
.L64:
	ldd r24,Y+2
	cpse r24,__zero_reg__
	rjmp .L72
	ldd r24,Y+5
	andi r24,lo8(3)
	breq .L72
	ldd r24,Y+27
	tst r24
	breq .L73
	ldi r25,lo8(-1)
	add r25,r24
	std Y+27,r25
.L73:
	ldi r25,0
	subi r24,-126
	sbc r25,__zero_reg__
	call Data
	mov r22,r24
	ldi r24,lo8(4)
	ldi r25,lo8(64)
	call KfuApuWrite
.L72:
	ldd r25,Y+4
	tst r25
	brne .+2
	rjmp .L75
	ldd r24,Y+19
	subi r24,lo8(-(-1))
	std Y+19,r24
	cpse r24,__zero_reg__
	rjmp .L76
	ldi r24,lo8(1)
	add r24,r25
	std Y+4,r24
	ldd r18,Y+10
	ldi r19,0
	mov r19,r18
	clr r18
	ldd r20,Y+9
	mov r24,r25
	ldi r25,0
	add r24,r20
	adc r25,__zero_reg__
	add r24,r18
	adc r25,r19
	call Data
	mov r17,r24
	tst r24
	breq .L100
	std Y+32,r24
	bst r24,0
	clr r12
	bld r12,0
	mov r13,__zero_reg__
	lsl r12
	rol r13
	lsl r12
	rol r13
	swap r24
	lsr r24
	lsr r24
	andi r24,lo8(3)
	or r12,r24
	ldd r24,Y+7
	add r12,r24
	mov r24,r12
	ldi r25,0
	subi r24,-88
	sbc r25,__zero_reg__
	call Data
	std Y+19,r24
	mov r20,r17
	andi r20,lo8(62)
	ldi r22,0
	movw r24,r28
	adiw r24,32
	call Note.isra.1
	cpse r24,__zero_reg__
	ldi r24,lo8(63)
.L78:
	std Y+18,r24
	ldi r17,lo8(6)
	rjmp .L77
.L100:
	ldi r17,lo8(16)
.L77:
	std Y+32,r17
	ldi r22,lo8(127)
	ldi r24,lo8(1)
	ldi r25,lo8(64)
	call KfuApuWrite
	mov r22,r17
	ldi r24,0
	ldi r25,lo8(64)
	call KfuApuWrite
.L76:
	ldd r24,Y+5
	sbrs r24,5
	rjmp .L75
	ldd r24,Y+18
	tst r24
	breq .L80
	ldi r25,lo8(-1)
	add r25,r24
	std Y+18,r25
.L80:
	ldi r25,0
	subi r24,114
	sbc r25,__zero_reg__
	call Data
	mov r22,r24
	ldi r24,0
	ldi r25,lo8(64)
	call KfuApuWrite
.L75:
	ldd r25,Y+8
	cpse r25,__zero_reg__
	rjmp .L81
.L84:
	ldi r22,0
	rjmp .L158
.L81:
	ldd r24,Y+21
	subi r24,lo8(-(-1))
	std Y+21,r24
	cpse r24,__zero_reg__
	rjmp .L82
	ldi r24,lo8(1)
	add r24,r25
	std Y+8,r24
	ldd r18,Y+10
	ldi r19,0
	mov r19,r18
	clr r18
	ldd r20,Y+9
	mov r24,r25
	ldi r25,0
	add r24,r20
	adc r25,__zero_reg__
	add r24,r18
	adc r25,r19
	call Data
	tst r24
	breq .L84
	sbrs r24,7
	rjmp .L85
	andi r24,lo8(7)
	ldd r25,Y+7
	add r24,r25
	ldi r25,0
	subi r24,-88
	sbc r25,__zero_reg__
	call Data
	std Y+20,r24
	mov r22,r24
	lsl r22
	lsl r22
	subi r22,lo8(-(-8))
	cpi r22,lo8(56)
	brlo .L86
	ldi r22,lo8(127)
.L86:
	ldi r24,lo8(8)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldd r25,Y+8
	ldi r24,lo8(1)
	add r24,r25
	std Y+8,r24
	ldd r18,Y+10
	ldi r19,0
	mov r19,r18
	clr r18
	ldd r20,Y+9
	mov r24,r25
	ldi r25,0
	add r24,r20
	adc r25,__zero_reg__
	add r24,r18
	adc r25,r19
	call Data
	tst r24
	brne .+2
	rjmp .L84
.L85:
	mov r20,r24
	ldi r22,lo8(8)
	movw r24,r28
	adiw r24,32
	call Note.isra.1
	ldd r24,Y+20
	std Y+21,r24
	ldd r24,Y+5
	cpi r24,lo8(32)
	brne .L82
	ldi r22,lo8(-1)
.L158:
	ldi r24,lo8(8)
	ldi r25,lo8(64)
	call KfuApuWrite
.L82:
	ldd r24,Y+5
	sbrs r24,0
	rjmp .L57
	ldd r24,Y+26
	subi r24,lo8(-(-1))
	std Y+26,r24
	cpse r24,__zero_reg__
	rjmp .L57
	ldd r18,Y+25
	ldi r24,lo8(1)
	add r24,r18
	std Y+25,r24
	ldd r24,Y+9
	ldi r19,0
	add r18,r24
	adc r19,__zero_reg__
	ldd r24,Y+10
	ldi r25,0
	mov r25,r24
	clr r24
	add r24,r18
	adc r25,r19
	call Data
	mov r17,r24
	std Y+32,r24
	bst r24,0
	clr r14
	bld r14,0
	mov r15,__zero_reg__
	lsl r14
	rol r15
	lsl r14
	rol r15
	swap r24
	lsr r24
	lsr r24
	andi r24,lo8(3)
	or r14,r24
	ldd r24,Y+7
	add r14,r24
	mov r24,r14
	ldi r25,0
	subi r24,-88
	sbc r25,__zero_reg__
	call Data
	std Y+26,r24
	andi r17,lo8(62)
	breq .L57
	ldi r24,lo8(3)
	std Y+32,r24
	ldi r22,lo8(20)
	ldi r24,lo8(12)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(3)
	ldi r24,lo8(14)
	ldi r25,lo8(64)
	call KfuApuWrite
	ldi r22,lo8(24)
	ldi r24,lo8(15)
	ldi r25,lo8(64)
	call KfuApuWrite
.L57:
	std Y+11,__zero_reg__
	std Y+12,__zero_reg__
	std Y+13,__zero_reg__
	std Y+14,__zero_reg__
	std Y+15,__zero_reg__
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(8)
	jmp __epilogue_restores__ + ((18 - 8) * 2)
	.size	KfuDriverTick, .-KfuDriverTick
	.section	.text.StopMusic.isra.0,"ax",@progbits
	.type	StopMusic.isra.0, @function
StopMusic.isra.0:
	movw r30,r24
	st Z,__zero_reg__
	ldi r22,0
	ldi r24,lo8(8)
	ldi r25,lo8(64)
	call KfuApuWrite
	call SilenceFirst
	ldi r22,lo8(-112)
	ldi r24,lo8(4)
	ldi r25,lo8(64)
	call KfuApuWrite
	ret
	.size	StopMusic.isra.0, .-StopMusic.isra.0
	.section	.text.Note.isra.1,"ax",@progbits
	.type	Note.isra.1, @function
Note.isra.1:
	push r16
	push r17
	push r28
	push r29
	mov r28,r22
	movw r30,r24
	st Z,r22
	mov r16,r20
	ldi r17,0
	movw r24,r16
	subi r24,-1
	sbc r25,__zero_reg__
	call Data
	mov r29,r24
	tst r24
	breq .L163
	ldi r24,lo8(2)
	add r24,r28
	ldi r25,0
	mov r22,r29
	subi r25,-64
	call KfuApuWrite
	movw r24,r16
	dec r25
	call Data
	mov r22,r24
	ori r22,lo8(8)
	subi r28,lo8(-(3))
	mov r24,r28
	ldi r25,0
	subi r25,-64
	call KfuApuWrite
.L163:
	mov r24,r29
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	Note.isra.1, .-Note.isra.1
