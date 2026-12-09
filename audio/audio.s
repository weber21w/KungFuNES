; Native 2A03 register model and foreground frame sequencer.
; Public arguments follow the AVR ABI. All calls preserve r2-r17 and Y.
; driver is 33 bytes: control[16], channel[16], then instrument.
; apu is 39 bytes: regs[16], length[4], decay[3], divider[3], envStart,
; linear, linearReload, sweepDivider[2], sweepReload, enables, dmc[3],
; resets, pendingLaugh, paused. These offsets are shared by the code below.
; The HSYNC synthesis path reads the separate Apu* publication variables.
;
; Compact envelope option: Quarter shares one body across all three channels.
; Specializing the three channel calls previously used 96 more flash bytes.
; A rolling-mask build measured 1837 mean AudioTick cycles versus 2461 for
; the earlier variable-mask build across 672 AVR requests, including ISRs.
; These are whole-build measurements, with alignment and related changes.
;
; Step divides only the low 16 DDS numerator bits after normalizing the top
; word. The slower alternative is an unsigned 32-bit divide of 465928 or
; 232964 by timer+1. It can save flash when that helper is already linked.
; Retain frequency caching when choosing either implementation.
; AVR assembly for audio.
__SP_H__ = 0x3e
__SP_L__ = 0x3d
__SREG__ = 0x3f
__tmp_reg__ = 0
__zero_reg__ = 1
	.include ".build/audio-driver.inc"
	.section	.bss.driver,"aw",@nobits
	.type	driver, @object
	.size	driver, 33
driver:
	.zero	33
	.section	.bss.apu,"aw",@nobits
	.type	apu, @object
	.size	apu, 39
apu:
	.zero	39
	.section	.progmem.data.lengths,"a",@progbits
	.type	lengths, @object
	.size	lengths, 32
lengths:
	.byte	10
	.byte	-2
	.byte	20
	.byte	2
	.byte	40
	.byte	4
	.byte	80
	.byte	6
	.byte	-96
	.byte	8
	.byte	60
	.byte	10
	.byte	14
	.byte	12
	.byte	26
	.byte	14
	.byte	12
	.byte	16
	.byte	24
	.byte	18
	.byte	48
	.byte	20
	.byte	96
	.byte	22
	.byte	-64
	.byte	24
	.byte	72
	.byte	26
	.byte	16
	.byte	28
	.byte	32
	.byte	30
	.section	.progmem.data.noiseRates,"a",@progbits
	.type	noiseRates, @object
	.size	noiseRates, 16
noiseRates:
	.byte	1
	.byte	1
	.byte	1
	.byte	1
	.byte	1
	.byte	1
	.byte	1
	.byte	1
	.byte	2
	.byte	2
	.byte	3
	.byte	4
	.byte	7
	.byte	9
	.byte	18
	.byte	36
	.section	.text.Timer,"ax",@progbits
	.type	Timer, @function
Timer:
	ldi r18,lo8(4)
	mul r24,r18
	movw r24,r0
	clr __zero_reg__
	movw r30,r24
	subi r30,lo8(-(apu))
	sbci r31,hi8(-(apu))
	ldd r24,Z+3
	andi r24,lo8(7)
	ldi r25,0
	mov r25,r24
	clr r24
	ldd r18,Z+2
	or r24,r18
	ret
	.size	Timer, .-Timer
	.section	.text.Target,"ax",@progbits
	.type	Target, @function
Target:
	push r28
	mov r28,r24
	call Timer
	ldi r18,lo8(4)
	mul r28,r18
	movw r30,r0
	clr __zero_reg__
	subi r30,lo8(-(apu))
	sbci r31,hi8(-(apu))
	ldd r20,Z+1
	mov r18,r20
	andi r18,lo8(7)
	movw r22,r24
	rjmp 2f
	1:
	lsr r23
	ror r22
	2:
	dec r18
	brpl 1b
	sbrs r20,3
	rjmp .L3
	sub r24,r22
	sbc r25,r23
	ldi r18,lo8(1)
	ldi r19,0
	tst r28
	breq .L4
	ldi r18,0
	ldi r19,0
.L4:
	sub r24,r18
	sbc r25,r19
	rjmp .L5
.L3:
	add r24,r22
	adc r25,r23
.L5:
	pop r28
	ret
	.size	Target, .-Target
	.section	.text.Quarter,"ax",@progbits
	.type	Quarter, @function
Quarter:
	push r28
	push r29
	lds r25,apu+26
	ldi r30,lo8(apu)
	ldi r31,hi8(apu)
	ldi r22,0
	ldi r23,0
	ldi r19,lo8(1)
	ldi r18,0
	ldi r26,lo8(15)
.L16:
	cpi r18,lo8(2)
	breq .L20
	movw r20,r22
	rjmp .L11
.L20:
	ldi r20,lo8(12)
	ldi r21,0
.L11:
	movw r28,r20
	subi r28,lo8(-(apu))
	sbci r29,hi8(-(apu))
	ld r24,Y
	mov r20,r25
	and r20,r19
	breq .L12
	mov r20,r19
	com r20
	and r25,r20
	std Z+20,r26
	andi r24,lo8(15)
	std Z+23,r24
	rjmp .L13
.L12:
	ldd r20,Z+23
	tst r20
	breq .L14
	subi r20,lo8(-(-1))
	std Z+23,r20
	rjmp .L13
.L14:
	mov r20,r24
	andi r20,lo8(15)
	std Z+23,r20
	ldd r20,Z+20
	tst r20
	breq .L15
	subi r20,lo8(-(-1))
	std Z+20,r20
	rjmp .L13
.L15:
	sbrc r24,5
	std Z+20,r26
.L13:
	subi r18,lo8(-(1))
	lsl r19
	adiw r30,1
	subi r22,-4
	sbci r23,-1
	cpi r18,lo8(3)
	brne .L16
	sts apu+26,r25
	lds r24,apu+28
	lds r25,apu+8
	tst r24
	breq .L17
	mov r24,r25
	andi r24,lo8(127)
	rjmp .L28
.L17:
	lds r24,apu+27
	tst r24
	breq .L18
	subi r24,lo8(-(-1))
.L28:
	sts apu+27,r24
.L18:
	sbrs r25,7
	sts apu+28,__zero_reg__
.L10:
	pop r29
	pop r28
	ret
	.size	Quarter, .-Quarter
	.section	.text.Half,"ax",@progbits
	.type	Half, @function
Half:
	ldi r26,0
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 11) * 2)
1:
	lds r19,apu+8
	andi r19,lo8(-128)
	ldi r22,lo8(apu)
	mov r12,r22
	ldi r22,hi8(apu)
	mov r13,r22
	movw r26,r12
	movw r30,r12
	ldi r24,0
.L32:
	cpi r24,lo8(2)
	breq .L38
	ld r18,X
	andi r18,lo8(32)
	rjmp .L30
.L38:
	mov r18,r19
.L30:
	ldd r25,Z+16
	tst r25
	breq .L31
	cpse r18,__zero_reg__
	rjmp .L31
	subi r25,lo8(-(-1))
	std Z+16,r25
.L31:
	subi r24,lo8(-(1))
	adiw r30,1
	adiw r26,4
	cpi r24,lo8(4)
	brne .L32
	ldi r20,lo8(apu)
	mov r14,r20
	ldi r20,hi8(apu)
	mov r15,r20
	ldi r16,0
	ldi r17,0
	clr r10
	inc r10
	mov r11,__zero_reg__
.L35:
	movw r28,r10
	mov r0,r16
	rjmp 2f
	1:
	lsl r28
	rol r29
	2:
	dec r0
	brpl 1b
	movw r30,r14
	ldd r9,Z+1
	movw r30,r12
	ldd r24,Z+29
	cpse r24,__zero_reg__
	rjmp .L33
	sbrs r9,7
	rjmp .L34
	mov r24,r9
	andi r24,lo8(7)
	breq .L34
	mov r24,r16
	call Timer
	sbiw r24,8
	brlo .L34
	mov r24,r16
	call Target
	movw r18,r24
	cp r24,__zero_reg__
	ldi r31,8
	cpc r25,r31
	brsh .L34
	movw r30,r14
	std Z+2,r24
	ldd r25,Z+3
	andi r25,lo8(-8)
	mov r24,r25
	or r24,r19
	std Z+3,r24
	lds r18,apu+36
	movw r24,r28
	ldi r19,3
	1:
	lsl r24
	rol r25
	dec r19
	brne 1b
	or r24,r18
	sts apu+36,r24
	rjmp .L34
.L33:
	lds r25,apu+31
	and r25,r28
	brne .L34
	subi r24,lo8(-(-1))
	movw r30,r12
	std Z+29,r24
.L37:
	subi r16,-1
	sbci r17,-1
	ldi r31,4
	add r14,r31
	adc r15,__zero_reg__
	ldi r18,-1
	sub r12,r18
	sbc r13,r18
	cpi r16,2
	cpc r17,__zero_reg__
	breq .+2
	rjmp .L35
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(11)
	jmp __epilogue_restores__ + ((18 - 11) * 2)
.L34:
	mov r24,r9
	swap r24
	andi r24,lo8(7)
	movw r30,r12
	std Z+29,r24
	com r28
	lds r24,apu+31
	and r28,r24
	sts apu+31,r28
	rjmp .L37
	.size	Half, .-Half
	.section	.text.KfuApuWrite,"ax",@progbits
.global	KfuApuWrite
	.type	KfuApuWrite, @function
KfuApuWrite:
	mov r18,r24
	cpi r24,lo8(16)
	brlo .+2
	rjmp .L49
	movw r20,r24
	clr r21
	cpi r24,lo8(12)
	brsh .L50
	sbrs r24,1
	rjmp .L50
	movw r30,r20
	subi r30,lo8(-(apu))
	sbci r31,hi8(-(apu))
	ld r19,Z
	eor r19,r22
	sbrc r24,0
	andi r19,lo8(7)
.L51:
	tst r19
	breq .L50
	lds r19,apu+36
	cpi r18,lo8(4)
	brlo .L71
	cpi r18,lo8(8)
	brlo .L72
	ldi r23,lo8(32)
	rjmp .L52
.L71:
	ldi r23,lo8(8)
	rjmp .L52
.L72:
	ldi r23,lo8(16)
.L52:
	or r19,r23
	sts apu+36,r19
.L50:
	movw r30,r20
	subi r30,lo8(-(apu))
	sbci r31,hi8(-(apu))
	st Z,r22
	movw r20,r24
	andi r20,3
	clr r21
	cpi r20,3
	cpc r21,__zero_reg__
	breq .+2
	rjmp .L54
	lsr r24
	lsr r24
	mov r26,r24
	ldi r27,0
	lds r20,apu+32
	ldi r21,0
	mov r0,r24
	rjmp 2f
	1:
	asr r21
	ror r20
	2:
	dec r0
	brpl 1b
	sbrs r20,0
	rjmp .L55
	lsr r22
	lsr r22
	lsr r22
	mov r30,r22
	ldi r31,0
	subi r30,lo8(-(lengths))
	sbci r31,hi8(-(lengths))
	lpm r30, Z
	subi r26,lo8(-(apu))
	sbci r27,hi8(-(apu))
	adiw r26,16
	st X,r30
.L55:
	cpi r24,lo8(2)
	brne .L56
	ldi r24,lo8(1)
	sts apu+28,r24
	ret
.L56:
	lds r19,apu+26
	cpi r24,lo8(3)
	breq .L73
	ldi r25,lo8(1)
	mov r0,r24
	rjmp 2f
	1:
	lsl r25
	2:
	dec r0
	brpl 1b
	rjmp .L58
.L73:
	ldi r25,lo8(4)
.L58:
	or r25,r19
	sts apu+26,r25
	cpi r24,lo8(2)
	brsh .L54
	ldi r20,lo8(1)
	ldi r21,0
	movw r22,r20
	rjmp 2f
	1:
	lsl r22
	rol r23
	2:
	dec r24
	brpl 1b
	movw r24,r22
	lds r25,apu+36
	or r24,r25
	sts apu+36,r24
.L54:
	cpi r18,lo8(1)
	brne .L60
	lds r24,apu+31
	ori r24,lo8(1)
	rjmp .L91
.L60:
	cpi r18,lo8(5)
	breq .+2
	rjmp .L48
	lds r24,apu+31
	ori r24,lo8(2)
.L91:
	sts apu+31,r24
	ret
.L49:
	cpi r24,lo8(16)
	brne .L63
	andi r22,lo8(15)
	sts apu+33,r22
	ret
.L63:
	cpi r24,lo8(18)
	brne .L64
	sts apu+34,r22
	ret
.L64:
	cpi r24,lo8(19)
	brne .L65
	sts apu+35,r22
	ret
.L65:
	cpi r24,lo8(21)
	breq .+2
	rjmp .L66
	mov r18,r22
	andi r18,lo8(15)
	sts apu+32,r18
	ldi r30,lo8(apu)
	ldi r31,hi8(apu)
	ldi r24,lo8(4)
	ldi r25,lo8(1)
.L68:
	mov r19,r18
	and r19,r25
	brne .L67
	std Z+16,__zero_reg__
.L67:
	lsl r25
	subi r24,lo8(-(-1))
	adiw r30,1
	cpse r24,__zero_reg__
	rjmp .L68
	sbrs r22,4
	rjmp .L48
	lds r20,apu+34
	lds r21,apu+35
	lds r22,apu+33
	ldi r24,lo8(kfu_dmc_clips)
	ldi r25,hi8(kfu_dmc_clips)
	ldi r18,lo8(kfu_dmc_clips+96)
	ldi r19,hi8(kfu_dmc_clips+96)
.L70:
	movw r30,r24
	lpm r23, Z
	cpse r23,r20
	rjmp .L69
	adiw r30,1
	lpm r30, Z
	cpse r30,r21
	rjmp .L69
	movw r30,r24
	adiw r30,2
	lpm r30, Z
	cpse r30,r22
	rjmp .L69
	movw r30,r24
	adiw r30,3
	lpm r24, Z
	call VoicePlayClip
	ret
.L69:
	adiw r24,4
	cp r18,r24
	cpc r19,r25
	brne .L70
	ret
.L66:
	cpi r24,lo8(23)
	brne .L48
	sbrs r22,7
	rjmp .L48
	call Quarter
	call Half
.L48:
	ret
	.size	KfuApuWrite, .-KfuApuWrite
	.section	.text.Step,"ax",@progbits
	.type	Step, @function
Step:
	mov r18,r22
	movw r22,r24
	subi r22,lo8(-1)
	sbci r23,hi8(-1)
	ldi r24,lo8(465928)
	ldi r25,hi8(465928)
	ldi r20,7
	clr r21
	tst r18
	breq 1f
	ldi r24,lo8(232964)
	ldi r25,hi8(232964)
	ldi r20,3
1: cp r20,r22
	cpc r21,r23
	brlo 2f
	sub r20,r22
	sbc r21,r23
	rjmp 1b
2: ldi r18,16
3: add r24,r24
	adc r25,r25
	adc r20,r20
	adc r21,r21
	cp r20,r22
	cpc r21,r23
	brlo 4f
	sub r20,r22
	sbc r21,r23
	ori r24,1
4: dec r18
	brne 3b
	ret
	.size	Step, .-Step
	.section	.text.Publish,"ax",@progbits
	.type	Publish, @function
Publish:
	ldi r26,0
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 12) * 2)
1:
	lds r24,apu+36
	sbrs r24,3
	rjmp .L117
	ldi r24,0
	call Timer
	ldi r22,0
	call Step
	movw r8,r24
	rjmp .L94
.L117:
	mov r8,__zero_reg__
	mov r9,__zero_reg__
.L94:
	lds r24,apu+36
	sbrs r24,4
	rjmp .L118
	ldi r24,lo8(1)
	call Timer
	ldi r22,0
	call Step
	movw r10,r24
	rjmp .L95
.L118:
	mov r10,__zero_reg__
	mov r11,__zero_reg__
.L95:
	lds r24,apu+36
	sbrs r24,5
	rjmp .L119
	ldi r24,lo8(2)
	call Timer
	ldi r22,lo8(1)
	call Step
	movw r12,r24
	rjmp .L96
.L119:
	mov r12,__zero_reg__
	mov r13,__zero_reg__
.L96:
	lds r24,apu+16
	lds r29,apu
	tst r24
	breq .L122
	ldi r24,0
	call Timer
	sbiw r24,8
	brlo .L122
	lds r24,apu+1
	sbrc r24,3
	rjmp .L98
	ldi r24,0
	call Target
	cp r24,__zero_reg__
	sbci r25,8
	brge .L122
.L98:
	sbrs r29,4
	rjmp .L99
	mov r16,r29
	andi r16,lo8(15)
	rjmp .L100
.L99:
	lds r16,apu+20
.L100:
	lsl r16
	rjmp .L97
.L122:
	ldi r16,0
.L97:
	lds r24,apu+17
	lds r28,apu+4
	tst r24
	breq .L125
	ldi r24,lo8(1)
	call Timer
	sbiw r24,8
	brlo .L125
	lds r24,apu+5
	sbrc r24,3
	rjmp .L102
	ldi r24,lo8(1)
	call Target
	cp r24,__zero_reg__
	sbci r25,8
	brge .L125
.L102:
	sbrs r28,4
	rjmp .L103
	mov r17,r28
	andi r17,lo8(15)
	rjmp .L104
.L103:
	lds r17,apu+21
.L104:
	lsl r17
	rjmp .L101
.L125:
	ldi r17,0
.L101:
	lds r24,apu+18
	tst r24
	breq .L127
	lds r24,apu+27
	tst r24
	breq .L127
	ldi r24,lo8(2)
	call Timer
	ldi r18,lo8(1)
	sbiw r24,2
	brsh .L106
	ldi r18,0
.L106:
	mov r14,r18
	rjmp .L105
.L127:
	mov r14,__zero_reg__
.L105:
	lds r24,apu+19
	tst r24
	breq .L128
	lds r24,apu+12
	sbrs r24,4
	rjmp .L108
	andi r24,lo8(15)
	mov r15,r24
	rjmp .L107
.L108:
	lds r15,apu+22
	rjmp .L107
.L128:
	mov r15,__zero_reg__
.L107:
	swap r29
	lsr r29
	lsr r29
	andi r29,lo8(3)
	swap r28
	lsr r28
	lsr r28
	andi r28,lo8(3)
	tst r29
	breq .L129
	swap r29
	lsl r29
	lsl r29
	andi r29,lo8(-64)
	rjmp .L109
.L129:
	ldi r29,lo8(32)
.L109:
	tst r28
	breq .L130
	swap r28
	lsl r28
	lsl r28
	andi r28,lo8(-64)
	rjmp .L110
.L130:
	ldi r28,lo8(32)
.L110:
	call VoiceSyncWindow
	lds r24,apu+36
	sbrs r24,3
	rjmp .L111
	sts ApuPulse1StepLo,r8
	sts ApuPulse1StepHi,r9
.L111:
	sts ApuPulse1DutyLimit,r29
	sts ApuPulse1Amp,r16
	sbrs r24,0
	rjmp .L112
	sts ApuPulse1PhaseHi,__zero_reg__
	sts ApuPulse1PhaseLo,__zero_reg__
.L112:
	sbrs r24,4
	rjmp .L113
	sts ApuPulse2StepLo,r10
	sts ApuPulse2StepHi,r11
.L113:
	sts ApuPulse2DutyLimit,r28
	sts ApuPulse2Amp,r17
	sbrs r24,1
	rjmp .L114
	sts ApuPulse2PhaseHi,__zero_reg__
	sts ApuPulse2PhaseLo,__zero_reg__
.L114:
	sbrs r24,5
	rjmp .L115
	sts ApuTriStepLo,r12
	sts ApuTriStepHi,r13
.L115:
	sts ApuTriAmp,r14
	lds r30,apu+14
	mov r24,r30
	rol r24
	clr r24
	rol r24
	sts ApuNoiseMode,r24
	sts ApuNoiseAmp,r15
	andi r30,lo8(15)
	ldi r31,0
	subi r30,lo8(-(noiseRates))
	sbci r31,hi8(-(noiseRates))
	lpm r30, Z
	sts ApuNoiseReload8,r30
	lds r25,ApuNoiseDivider8
	lds r24,ApuNoiseReload8
	cp r24,r25
	brsh .L116
	lds r24,ApuNoiseReload8
	sts ApuNoiseDivider8,r24
.L116:
	sts apu+36,__zero_reg__
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(12)
	jmp __epilogue_restores__ + ((18 - 12) * 2)
	.size	Publish, .-Publish
	.section	.text.AudioStop,"ax",@progbits
.global	AudioStop
	.type	AudioStop, @function
AudioStop:
	ldi r20,lo8(33)
	ldi r21,0
	ldi r22,0
	ldi r23,0
	ldi r24,lo8(driver)
	ldi r25,hi8(driver)
	call memset
	ldi r20,lo8(39)
	ldi r21,0
	ldi r22,0
	ldi r23,0
	ldi r24,lo8(apu)
	ldi r25,hi8(apu)
	call memset
	ldi r30,lo8(apu)
	ldi r31,hi8(apu)
	ldi r24,lo8(15)
	std Z+32,r24
	ldi r24,lo8(56)
	std Z+36,r24
	ldi r24,lo8(48)
	std Z+12,r24
	std Z+4,r24
	st Z,r24
	ldi r24,lo8(127)
	std Z+5,r24
	std Z+1,r24
	call VoiceSyncWindow
	ldi r24,lo8(1)
	ldi r25,0
	sts ApuNoiseLfsr+1,r25
	sts ApuNoiseLfsr,r24
	sts ApuNoiseDivider8,r24
	call VoiceStop
	call Publish
	ret
	.size	AudioStop, .-AudioStop
	.section	.text.AudioRequest,"ax",@progbits
.global	AudioRequest
	.type	AudioRequest, @function
AudioRequest:
	cpi r24,lo8(5)
	brsh .L148
	tst r22
	breq .L148
	lds r25,driver+23
	cpi r25,lo8(8)
	breq .L148
	lds r25,driver+13
	cpi r25,lo8(8)
	breq .L148
	cpse r24,__zero_reg__
	rjmp .L150
	sts driver+11,r22
	ret
.L150:
	mov r30,r24
	ldi r31,0
	subi r30,lo8(-(driver+11))
	sbci r31,hi8(-(driver+11))
	ld r24,Z
	or r22,r24
	st Z,r22
.L148:
	ret
	.size	AudioRequest, .-AudioRequest
	.section	.text.AudioStartEntrance,"ax",@progbits
.global	AudioStartEntrance
	.type	AudioStartEntrance, @function
AudioStartEntrance:
	push r28
	mov r28,r24
	call AudioStop
	ldi r22,lo8(8)
	mov r24,r28
	call AudioRequest
	pop r28
	ret
	.size	AudioStartEntrance, .-AudioStartEntrance
	.section	.text.AudioDefeat,"ax",@progbits
.global	AudioDefeat
	.type	AudioDefeat, @function
AudioDefeat:
	push r28
	mov r28,r24
	call AudioStop
	ldi r24,lo8(4)
	sts driver+14,r24
	ldi r24,lo8(8)
	sts driver+13,r24
	ldi r24,lo8(-1)
	add r24,r28
	cpi r24,lo8(5)
	brsh .L161
	cpi r28,lo8(3)
	breq .L164
	cpi r28,lo8(4)
	breq .L165
	ldi r24,lo8(16)
	rjmp .L163
.L164:
	ldi r24,lo8(64)
	rjmp .L163
.L165:
	ldi r24,lo8(-128)
.L163:
	sts apu+37,r24
.L161:
	pop r28
	ret
	.size	AudioDefeat, .-AudioDefeat
	.section	.text.AudioDeathLaugh,"ax",@progbits
.global	AudioDeathLaugh
	.type	AudioDeathLaugh, @function
AudioDeathLaugh:
	push r28
	push r29
	ldi r28,lo8(apu)
	ldi r29,hi8(apu)
	ldd r22,Y+37
	ldi r24,lo8(2)
	call AudioRequest
	std Y+37,__zero_reg__
	pop r29
	pop r28
	ret
	.size	AudioDeathLaugh, .-AudioDeathLaugh
	.section	.text.AudioPause,"ax",@progbits
.global	AudioPause
	.type	AudioPause, @function
AudioPause:
	push r28
	lds r25,apu+38
	cp r25,r24
	breq .L168
	mov r28,r24
	sts apu+38,r24
	call VoicePause
	cpse r28,__zero_reg__
	rjmp .L171
	ldi r22,lo8(-128)
	rjmp .L170
.L171:
	ldi r22,lo8(64)
.L170:
	ldi r24,0
	call AudioRequest
.L168:
	pop r28
	ret
	.size	AudioPause, .-AudioPause
	.section	.text.AudioTick,"ax",@progbits
.global	AudioTick
	.type	AudioTick, @function
AudioTick:
	lds r22,apu+38
	ldi r24,lo8(driver)
	ldi r25,hi8(driver)
	call KfuDriverTick
	call Quarter
	call Quarter
	call Half
	call Quarter
	call Publish
	call VoiceTick
	ret
	.size	AudioTick, .-AudioTick
.global __do_clear_bss
