; PCM publication, boot-time asset loading and foreground SPI transfers.
; VoiceInit uses a 56-byte local filesystem state and the first 512 RAM-tile
; bytes as startup scratch. It checks the concatenated payload with Bootlib
; CRC after writing and reading SPI RAM. Asset offsets and CRC are guarded
; by gameplay/asset-contract.json during the final pack.
; Foreground transfers run with interrupts enabled. VoiceSyncWindow and
; KfuScoreSyncWindow preserve r20-r23, sampling TCNT1 before the line period.
; Admit only 384 <= TCNT1 < 1280 on normal lines, with short-line admission
; ending at 448 or 400 for the score transfer. Linked timing checks cover
; the setup, transfer and CS release on every accepted timer value.
; AVR assembly for voice.
__SP_H__ = 0x3e
__SP_L__ = 0x3d
__SREG__ = 0x3f
__tmp_reg__ = 0
__zero_reg__ = 1
.global	ApuLastSample
	.section	.data.ApuLastSample,"aw",@progbits
	.type	ApuLastSample, @object
	.size	ApuLastSample, 1
ApuLastSample:
	.byte	-128
	.comm	ApuPulse1PhaseLo,1,1
	.comm	ApuPulse1PhaseHi,1,1
	.comm	ApuPulse1StepLo,1,1
	.comm	ApuPulse1StepHi,1,1
	.comm	ApuPulse1Amp,1,1
	.comm	ApuPulse1DutyLimit,1,1
	.comm	ApuPulse2PhaseLo,1,1
	.comm	ApuPulse2PhaseHi,1,1
	.comm	ApuPulse2StepLo,1,1
	.comm	ApuPulse2StepHi,1,1
	.comm	ApuPulse2Amp,1,1
	.comm	ApuPulse2DutyLimit,1,1
	.comm	ApuTriPhaseLo,1,1
	.comm	ApuTriPhaseHi,1,1
	.comm	ApuTriStepLo,1,1
	.comm	ApuTriStepHi,1,1
	.comm	ApuTriAmp,1,1
.global	ApuNoiseLfsr
	.section	.data.ApuNoiseLfsr,"aw",@progbits
	.type	ApuNoiseLfsr, @object
	.size	ApuNoiseLfsr, 2
ApuNoiseLfsr:
	.word	1
.global	ApuNoiseDivider8
	.section	.data.ApuNoiseDivider8,"aw",@progbits
	.type	ApuNoiseDivider8, @object
	.size	ApuNoiseDivider8, 1
ApuNoiseDivider8:
	.byte	1
.global	ApuNoiseReload8
	.section	.data.ApuNoiseReload8,"aw",@progbits
	.type	ApuNoiseReload8, @object
	.size	ApuNoiseReload8, 1
ApuNoiseReload8:
	.byte	1
	.comm	ApuNoiseMode,1,1
	.comm	ApuNoiseAmp,1,1
	.comm	PcmEnabled,1,1
.global	PcmRunMask
	.section	.data.PcmRunMask,"aw",@progbits
	.type	PcmRunMask, @object
	.size	PcmRunMask, 1
PcmRunMask:
	.byte	-1
	.comm	PcmBank,1,1
	.comm	PcmLast,1,1
	.comm	PcmBusHolds,1,1
	.comm	PcmPhase,1,1
	.comm	PcmPosition,2,1
	.section	.bss.ready,"aw",@nobits
	.type	ready, @object
	.size	ready, 1
ready:
	.zero	1
	.section	.bss.pausedLevel,"aw",@nobits
	.type	pausedLevel, @object
	.size	pausedLevel, 1
pausedLevel:
	.zero	1
	.section	.bss.pendingLaugh,"aw",@nobits
	.type	pendingLaugh, @object
	.size	pendingLaugh, 1
pendingLaugh:
	.zero	1
	.section	.text.AudioVsync,"ax",@progbits
.global	AudioVsync
	.type	AudioVsync, @function
AudioVsync:
	ret
	.size	AudioVsync, .-AudioVsync
	.section	.text.VoiceSyncWindow,"ax",@progbits
.global	VoiceSyncWindow
	.type	VoiceSyncWindow, @function
VoiceSyncWindow:
	ldi r18,192
	rjmp .Lspi_window
	.global KfuScoreSyncWindow
KfuScoreSyncWindow: ldi r18,144
	.Lspi_window: lds r24,132
	lds r25,133
	cpi r24,128
	ldi r19,1
	cpc r25,r19
	brlo .Lspi_window
	lds r26,136
	lds r27,137
	cpi r26,27
	sbci r27,7
	breq .Lspi_normal
	cp r24,r18
	cpc r25,r19
	brsh .Lspi_window
	ret
	.Lspi_normal: cpi r25,5
	brsh .Lspi_window
	ret
	.size	VoiceSyncWindow, .-VoiceSyncWindow
	.section	.text.VoiceStop,"ax",@progbits
.global	VoiceStop
	.type	VoiceStop, @function
VoiceStop:
	sts PcmEnabled,__zero_reg__
	sts pausedLevel,__zero_reg__
	sts PcmLast,__zero_reg__
	sts pendingLaugh,__zero_reg__
	ldi r24,lo8(-1)
	sts PcmRunMask,r24
	ret
	.size	VoiceStop, .-VoiceStop
	.section	.text.VoiceInit,"ax",@progbits
.global	VoiceInit
	.type	VoiceInit, @function
VoiceInit:
	ldi r26,lo8(56)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 18) * 2)
1:
	sts ready,__zero_reg__
	call VoiceStop
	movw r24,r28
	adiw r24,1
	call BootFsMount
	cpse r24,__zero_reg__
	rjmp .L5
.L7:
	ldi r24,0
	rjmp .L6
.L5:
	call BootFsSpiRamEarlySetup
	call SpiRamInitGetSize
	cpi r24,lo8(2)
	brlo .L7
	movw r24,r28
	adiw r24,1
	call BootFsOpenSelf
	tst r24
	breq .L7
	ldd r24,Y+24
	ldd r25,Y+25
	ldd r26,Y+26
	ldd r27,Y+27
	cpi r24,-48
	sbci r25,-17
	sbci r26,2
	cpc r27,__zero_reg__
	brne .L7
	ldi r22,lo8(121)
	ldi r23,0
	movw r24,r28
	adiw r24,1
	call BootFsSkipSectors
	tst r24
	breq .L7
	ldi r20,lo8(-48)
	mov r4,r20
	ldi r20,lo8(-3)
	mov r5,r20
	clr r6
	inc r6
	mov r7,__zero_reg__
	mov r12,__zero_reg__
	mov r13,__zero_reg__
	movw r14,r12
	ldi r16,lo8(-1)
	ldi r17,lo8(-1)
.L12:
	cp r4,__zero_reg__
	ldi r24,2
	cpc r5,r24
	cpc r6,__zero_reg__
	cpc r7,__zero_reg__
	brlo .L16
	mov r2,__zero_reg__
	ldi r19,lo8(2)
	mov r3,r19
	rjmp .L8
.L16:
	ldi r18,lo8(-48)
	mov r2,r18
	clr r3
	inc r3
.L8:
	movw r24,r28
	adiw r24,1
	call FsReadSector
	cpse r24,__zero_reg__
	rjmp .L7
	movw r8,r14
	clr r10
	clr r11
	movw r18,r2
	ldi r20,lo8(ram_tiles)
	ldi r21,hi8(ram_tiles)
	movw r22,r12
	mov r24,r8
	call SpiRamWriteFrom
	movw r18,r2
	ldi r20,lo8(ram_tiles)
	ldi r21,hi8(ram_tiles)
	movw r22,r12
	mov r24,r8
	call SpiRamReadInto
	ldi r25,lo8(ram_tiles)
	mov r8,r25
	ldi r25,hi8(ram_tiles)
	mov r9,r25
	movw r30,r2
	subi r30,lo8(-(ram_tiles))
	sbci r31,hi8(-(ram_tiles))
	movw r10,r30
.L9:
	cp r8,r10
	cpc r9,r11
	breq .L29
	movw r30,r8
	ld r22,Z+
	movw r8,r30
	movw r24,r16
	call SDC_CRC16_Byte
	movw r16,r24
	rjmp .L9
.L29:
	ldi r31,1
	cp r4,r31
	ldi r31,2
	cpc r5,r31
	cpc r6,__zero_reg__
	cpc r7,__zero_reg__
	brsh .L11
.L14:
	ldi r18,2
	add r13,r18
	adc r14,__zero_reg__
	adc r15,__zero_reg__
	ldi r24,2
	sub r5,r24
	sbc r6,__zero_reg__
	sbc r7,__zero_reg__
	cp r12,__zero_reg__
	ldi r25,-2
	cpc r13,r25
	ldi r25,1
	cpc r14,r25
	cpc r15,__zero_reg__
	breq .+2
	rjmp .L12
	rjmp .L30
.L11:
	movw r24,r28
	adiw r24,1
	call FsNextSector
	tst r24
	breq .L14
	rjmp .L7
.L30:
	ldi r24,lo8(1)
	cpi r16,-38
	ldi r30,-47
	cpc r17,r30
	breq .L15
	ldi r24,0
.L15:
	sts ready,r24
.L6:
	adiw r28,56
	ldi r30, lo8(18)
	jmp __epilogue_restores__ + ((18 - 18) * 2)
	.size	VoiceInit, .-VoiceInit
	.section	.text.VoicePlayClip,"ax",@progbits
.global	VoicePlayClip
	.type	VoicePlayClip, @function
VoicePlayClip:
	ldi r26,lo8(4)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 2) * 2)
1:
	lds r25,ready
	tst r25
	breq .L31
	cpi r24,lo8(32)
	brsh .L31
	sts pendingLaugh,__zero_reg__
	sts PcmEnabled,__zero_reg__
	ldi r25,lo8(4)
	mul r24,r25
	movw r22,r0
	clr __zero_reg__
	ldi r18,lo8(4)
	ldi r19,0
	movw r20,r28
	subi r20,-1
	sbci r21,-1
	ldi r24,0
	call SpiRamReadInto
	ldd r24,Y+3
	sts PcmBank,r24
	ldd r24,Y+1
	ldd r25,Y+2
	sts PcmPosition+1,r25
	sts PcmPosition,r24
	sts PcmPhase,__zero_reg__
	ldd r24,Y+4
	sts pausedLevel,r24
	call VoiceSyncWindow
	ldd r24,Y+4
	sts PcmLast,r24
	ldi r24,lo8(1)
	sts PcmEnabled,r24
.L31:
	adiw r28,4
	ldi r30, lo8(2)
	jmp __epilogue_restores__ + ((18 - 2) * 2)
	.size	VoicePlayClip, .-VoicePlayClip
	.section	.text.VoicePlayRequest,"ax",@progbits
.global	VoicePlayRequest
	.type	VoicePlayRequest, @function
VoicePlayRequest:
	tst r24
	breq .L36
	mov r18,r24
	ldi r19,0
	movw r20,r18
	subi r20,1
	sbc r21,__zero_reg__
	and r18,r20
	and r19,r21
	or r18,r19
	brne .L36
	ldi r25,0
.L38:
	sbrc r24,0
	rjmp .L43
	lsr r24
	subi r25,lo8(-(1))
	rjmp .L38
.L43:
	mov r24,r25
	call VoicePlayClip
.L36:
	ret
	.size	VoicePlayRequest, .-VoicePlayRequest
	.section	.text.VoiceTick,"ax",@progbits
.global	VoiceTick
	.type	VoiceTick, @function
VoiceTick:
	lds r24,PcmRunMask
	tst r24
	breq .L52
	lds r24,PcmEnabled
	cpse r24,__zero_reg__
	rjmp .L52
	lds r24,pendingLaugh
	cpse r24,__zero_reg__
	call VoicePlayRequest
.L52:
	ret
	.size	VoiceTick, .-VoiceTick
	.section	.text.VoicePause,"ax",@progbits
.global	VoicePause
	.type	VoicePause, @function
VoicePause:
	push r28
	lds r28,PcmRunMask
	ldi r18,lo8(1)
	cpse r28,__zero_reg__
	rjmp .L67
	ldi r18,0
.L67:
	ldi r25,lo8(1)
	cpse r24,__zero_reg__
	rjmp .L68
	ldi r25,0
.L68:
	cpse r18,r25
	rjmp .L65
	call VoiceSyncWindow
	tst r28
	breq .L69
	lds r24,PcmLast
	sts pausedLevel,r24
	sts PcmRunMask,__zero_reg__
	rjmp .L65
.L69:
	lds r24,pausedLevel
	sts PcmLast,r24
	ldi r24,lo8(-1)
	sts PcmRunMask,r24
.L65:
	pop r28
	ret
	.size	VoicePause, .-VoicePause
	.section	.text.ReadGroupByte,"ax",@progbits
.global	ReadGroupByte
	.type	ReadGroupByte, @function
ReadGroupByte:
	movw r22,r24
	subi r22,lo8(-(-13367))
	sbci r23,hi8(-(-13367))
	rjmp KfuReadByteWindow
	.size	ReadGroupByte, .-ReadGroupByte
	.section	.text.ActorReadFrame,"ax",@progbits
.global	ActorReadFrame
	.type	ActorReadFrame, @function
ActorReadFrame:
	movw r20,r22
	ldi r18,34
	mul r24,r18
	movw r22,r0
	clr __zero_reg__
	subi r22,lo8(-(-12925))
	sbci r23,hi8(-(-12925))
	rcall VoiceSyncWindow
	ldi r18,17
	ldi r19,0
	ldi r24,1
	call SpiRamReadInto
	movw r20,r26
	subi r22,lo8(-17)
	sbci r23,hi8(-17)
	rcall VoiceSyncWindow
	ldi r18,17
	ldi r19,0
	ldi r24,1
	jmp SpiRamReadInto
	.size	ActorReadFrame, .-ActorReadFrame
	.section	.text.ReadRuleByte,"ax",@progbits
.global	ReadRuleByte
	.type	ReadRuleByte, @function
ReadRuleByte:
	movw r22,r24
	subi r22,lo8(-(-8879))
	sbci r23,hi8(-(-8879))
	.global KfuReadByteWindow
KfuReadByteWindow: rcall VoiceSyncWindow
	ldi r24,1
	jmp SpiRamReadU8
	.size	ReadRuleByte, .-ReadRuleByte
	.section	.text.ScoreIO,"ax",@progbits
.global	ScoreIO
	.type	ScoreIO, @function
ScoreIO:
	movw r20,r24
	rcall KfuScoreSyncWindow
	ldi r18,21
	clr r19
	tst r22
	ldi r22,lo8(-8099)
	ldi r23,hi8(-8099)
	.global KfuStateTransfer
KfuStateTransfer: ldi r24,1
	breq .Lscore_read
	jmp SpiRamWriteFrom
.Lscore_read: jmp SpiRamReadInto
	.size	ScoreIO, .-ScoreIO
	.section	.text.TurnIO,"ax",@progbits
.global	TurnIO
	.type	TurnIO, @function
TurnIO:
	movw r20,r24
	rcall VoiceSyncWindow
	ldi r18,16
	clr r19
	tst r22
	ldi r22,lo8(-8078)
	ldi r23,hi8(-8078)
	rjmp KfuStateTransfer
	.size	TurnIO, .-TurnIO
	.section	.text.MothIO,"ax",@progbits
.global	MothIO
	.type	MothIO, @function
MothIO:
	movw r30,r24
	mov r21,r20
	rcall VoiceSyncWindow
	mov r20,r22
	lsl r20
	add r20,r22
	lsl r20
	ldi r22,lo8(-8062)
	ldi r23,hi8(-8062)
	add r22,r20
	adc r23,__zero_reg__
	mov r25,r21
	movw r20,r30
	ldi r18,6
	clr r19
	tst r25
	rjmp KfuStateTransfer
	.size	MothIO, .-MothIO
	.section	.text.ColdPatternRead,"ax",@progbits
.global	ColdPatternRead
	.type	ColdPatternRead, @function
ColdPatternRead:
	movw r20,r22
	ldi r18,16
	mul r24,r18
	movw r22,r0
	clr __zero_reg__
	subi r22,lo8(-(-5808))
	sbci r23,hi8(-(-5808))
	rcall VoiceSyncWindow
	ldi r18,16
	clr r19
	rjmp KfuStateTransfer
	.size	ColdPatternRead, .-ColdPatternRead
	.section	.text.SceneRead16,"ax",@progbits
.global	SceneRead16
	.type	SceneRead16, @function
SceneRead16:
	movw r20,r22
	movw r22,r24
	.global KfuSceneReadWindow
KfuSceneReadWindow: rcall VoiceSyncWindow
	ldi r18,16
	clr r19
	ldi r24,1
	jmp SpiRamReadInto
	.size	SceneRead16, .-SceneRead16
.global __do_copy_data
.global __do_clear_bss
