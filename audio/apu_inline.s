/* Adapted from the supplied 2a03_inline.s. Four DDS channels plus SPI PCM, fixed-cycle
 * normal kernel hook plus the scrolling renderer SPI-read prefix.
 * Synthesis advances during all normal and vertical-sync line periods.
 * Control states come from the original ROM driver at runtime.
 */
#include <avr/io.h>
#include <defines.h>
.equ SPDR_IO, _SFR_IO_ADDR(SPDR)

#ifndef AUDIO_OUT_HSYNC_CYCLES
#define AUDIO_OUT_HSYNC_CYCLES 217
#endif
#ifndef AUDIO_OUT_VSYNC_CYCLES
#define AUDIO_OUT_VSYNC_CYCLES 261
#endif

#ifndef APU_MIX_PULSE1
#define APU_MIX_PULSE1 1
#endif

#ifndef APU_MIX_PULSE2
#define APU_MIX_PULSE2 1
#endif

#ifndef APU_MIX_TRIANGLE
#define APU_MIX_TRIANGLE 1
#endif

#ifndef APU_MIX_NOISE
#define APU_MIX_NOISE 1
#endif

#ifndef APU_HSYNC_MIX_WAIT
#define APU_HSYNC_MIX_WAIT 0
#endif

#ifndef APU_PREEQ_SYNC_WAIT
#define APU_PREEQ_SYNC_WAIT 54
#endif

#ifndef APU_HSYNC_FRONT_WAIT
#define APU_HSYNC_FRONT_WAIT 12
#endif

/* Keep the normal SYNC rising instruction at cycle128 (136-clock pulse). PCM command/address writes
 * replace front padding; sample read/end handling replaces tail padding.
 * Every synthesis path saves r21. EQ raises SYNC before mixing; serration
 * leaves the rising edge to the kernel compare-B interrupt.
 * tools/check_audio.py exhaustively checks the compiled paths.
 */
#if AUDIO_OUT_HSYNC_CYCLES != 217 || AUDIO_OUT_VSYNC_CYCLES != 261
#error Zelda PCM mixer requires 217/261-cycle kernel contracts
#endif

.macro WAIT_CYCLES count
	.rept \count
		nop
	.endr
.endm

.macro PCM_BEGIN
    lds r21,PcmEnabled
    lds ZH,PcmRunMask
    and r21,ZH
    /* A foreground transaction always retains ownership until CS closes. */
    sbis _SFR_IO_ADDR(PORTA),PA4
    clr r21
    sbis _SFR_IO_ADDR(PORTD),PD6
    clr r21
    sbrs r21,0
    rjmp .Lpcm_no_select\@
    cbi _SFR_IO_ADDR(PORTA),PA4
    rjmp .Lpcm_selected\@
.Lpcm_no_select\@:
    WAIT_CYCLES 3
.Lpcm_selected\@:
    ldi ZH,3
    sbrc r21,0
    out SPDR_IO,ZH
.endm

.macro PCM_BANK
    lds ZH,PcmBank
    sbrc r21,0
    out SPDR_IO,ZH
.endm
.macro PCM_HIGH
    lds ZH,PcmPosition+1
    sbrc r21,0
    out SPDR_IO,ZH
.endm
.macro PCM_LOW
    lds ZH,PcmPosition
    sbrc r21,0
    out SPDR_IO,ZH
.endm

/* Exactly 34 cycles, active, terminal, idle, paused, or bus-busy.
 * Samples are 4-bit fixed deltas (nibble-8, high nibble first; nibble 0 ends
 * the stream). The same SPI byte is fetched on both of its lines; the
 * position advances after the low nibble. PcmLast carries the signed
 * level, gain-limited offline to -32..31. A bus-busy line holds the level
 * without advancing the stream.
 */
.macro PCM_FINISH
    tst r21
    breq .Lpcm_idle\@
    in r21,SPDR_IO
    sbi _SFR_IO_ADDR(PORTA),PA4
    lds ZH,PcmPhase
    sbrs ZH,0
    swap r21
    andi r21,0x0F
    breq .Lpcm_end\@
    subi r21,8
    lds r0,PcmLast
    add r0,r21
    sts PcmLast,r0
    /* Position += phase bit (16-bit, flags untouched by lds/sts/sbrc). */
    lds r21,PcmPosition
    sbrc ZH,0
    subi r21,0xFF
    sts PcmPosition,r21
    lds r21,PcmPosition+1
    sbrc ZH,0
    sbci r21,0xFF
    sts PcmPosition+1,r21
    inc ZH
    sts PcmPhase,ZH
    rjmp .Lpcm_done\@
.Lpcm_end\@:
    sts PcmEnabled,r21
    WAIT_CYCLES 18
    rjmp .Lpcm_done\@
.Lpcm_idle\@:
    lds ZH,PcmEnabled
    lds r0,PcmRunMask
    and ZH,r0
    lds r0,PcmBusHolds
    add r0,ZH
    sts PcmBusHolds,r0
    neg ZH
    sbc ZH,ZH
    lds r0,PcmLast
    and ZH,r0
    sts PcmLast,ZH
    WAIT_CYCLES 14
.Lpcm_done\@:
    lds r0,PcmLast
    add ZL,r0
.endm

.macro TONAL
	ldi  ZL, 0x80

#if APU_MIX_PULSE1
	/* Pulse 1: phase += step, output amp while phase < duty_limit. */
	lds  ZH, ApuPulse1PhaseLo
	lds  r0, ApuPulse1StepLo
	add  ZH, r0
	sts  ApuPulse1PhaseLo, ZH
	lds  ZH, ApuPulse1PhaseHi
	lds  r0, ApuPulse1StepHi
	adc  ZH, r0
	sts  ApuPulse1PhaseHi, ZH
	lds  r0, ApuPulse1DutyLimit
	cp   ZH, r0
	clr  r0
	sbc  r0, r0
	lds  ZH, ApuPulse1Amp
	and  ZH, r0
	add  ZL, ZH
#endif

    PCM_BANK
#if APU_MIX_PULSE2
	/* Pulse 2: same oscillator, with its own duty threshold. */
	lds  ZH, ApuPulse2PhaseLo
	lds  r0, ApuPulse2StepLo
	add  ZH, r0
	sts  ApuPulse2PhaseLo, ZH
	lds  ZH, ApuPulse2PhaseHi
	lds  r0, ApuPulse2StepHi
	adc  ZH, r0
	sts  ApuPulse2PhaseHi, ZH
	lds  r0, ApuPulse2DutyLimit
	cp   ZH, r0
	clr  r0
	sbc  r0, r0
	lds  ZH, ApuPulse2Amp
	and  ZH, r0
	add  ZL, ZH
#endif

    PCM_HIGH
#if APU_MIX_TRIANGLE
	/* Triangle approximation, fixed-cycle.
	 *
	 * Do not branch on ApuTriAmp here.  Branching on whether triangle is
	 * currently audible moves the SYNC raise point and makes HSYNC pulse with
	 * the music.  Always advance/fold the phase, then mask the signed triangle
	 * offset to zero when the frame-side gate says the channel is silent.
	 */
	lds  ZH, ApuTriPhaseLo
	lds  r0, ApuTriStepLo
	add  ZH, r0
	sts  ApuTriPhaseLo, ZH
	lds  ZH, ApuTriPhaseHi
	lds  r0, ApuTriStepHi
	adc  ZH, r0
	sts  ApuTriPhaseHi, ZH
    PCM_LOW
    lds ZH,ApuTriPhaseHi
	sbrc ZH, 7
	com  ZH
	swap ZH
	andi ZH, 0x0f
	subi ZH, 0x08
	lds  r0, ApuTriAmp
	neg  r0
	sbc  r0, r0
	and  ZH, r0
	add  ZL, ZH
#endif

.endm
.macro NOISE
#if APU_MIX_NOISE
		/* 15-bit NES-style noise, fixed-cycle after the HSYNC rising edge.
		 *
		 * This replaces the old 8-bit Galois shortcut.  The LFSR is stored as a
		 * 15-bit right-shifting value in ApuNoiseLfsr.  On each divider expiry:
		 *
		 *   feedback = bit0 XOR (mode ? bit6 : bit1)
		 *   lfsr >>= 1
		 *   bit14 = feedback
		 *
		 * Only r0/Z are used; do not use r18+ here unless the kernel wrapper is
		 * proven to save them for this custom SOUND_MIXER=3 path.  The no-clock
		 * path burns the same number of cycles as the clock path, so noise period
		 * changes do not make HSYNC pulse with the audio.
		 */
		lds  ZH, ApuNoiseDivider8
		dec  ZH
		breq 4f
		sts  ApuNoiseDivider8, ZH
		lds  r0, ApuNoiseLfsr
		WAIT_CYCLES 24
		rjmp 5f
	4:
		lds  ZH, ApuNoiseReload8
		sts  ApuNoiseDivider8, ZH
		lds  r0, ApuNoiseLfsr

		/* Select bit1 or bit6 feedback tap.  Both tap paths are cycle-balanced. */
		lds  ZH, ApuNoiseMode
		tst  ZH
		brne 6f
		mov  ZH, r0
		lsr  ZH
		eor  ZH, r0
		WAIT_CYCLES 4
		bst  ZH, 0
		rjmp 7f
	6:
		mov  ZH, r0
		lsr  ZH
		lsr  ZH
		lsr  ZH
		lsr  ZH
		lsr  ZH
		lsr  ZH
		eor  ZH, r0
		bst  ZH, 0
	7:
		/* Right shift 15-bit register and insert feedback into bit14. */
		lds  ZH, ApuNoiseLfsr+1
		lsr  ZH
		ror  r0
		bld  ZH, 6
		sts  ApuNoiseLfsr, r0
		sts  ApuNoiseLfsr+1, ZH
	5:
		/* NES noise gate: output volume only when LFSR bit0 is clear. */
		lds  ZH, ApuNoiseAmp
		sbrs r0, 0
		add  ZL, ZH
		sbrc r0, 0
		nop
#endif

.endm

.global InitSound
.global update_sound
.global update_sound_buffer
.global update_sound_buffer_2
.global update_sound_buffer_fast
.global process_music
.global sound_enabled
.global mixer

.extern ApuLastSample
.extern ApuPulse1PhaseLo
.extern ApuPulse1PhaseHi
.extern ApuPulse1StepLo
.extern ApuPulse1StepHi
.extern ApuPulse1Amp
.extern ApuPulse1DutyLimit
.extern ApuPulse2PhaseLo
.extern ApuPulse2PhaseHi
.extern ApuPulse2StepLo
.extern ApuPulse2StepHi
.extern ApuPulse2Amp
.extern ApuPulse2DutyLimit
.extern ApuTriPhaseLo
.extern ApuTriPhaseHi
.extern ApuTriStepLo
.extern ApuTriStepHi
.extern ApuTriAmp
.extern ApuNoiseAmp
.extern ApuNoiseLfsr
.extern ApuNoiseMode
.extern ApuNoiseDivider8
.extern ApuNoiseReload8

.section .bss
sound_enabled: .space 1
mixer: .space 1

.section .text

process_music:
	jmp AudioVsync

InitSound:
	ldi r24, 1
	sts sound_enabled, r24
	ldi r24, 0x80
	sts ApuLastSample, r24
	ret

update_sound_buffer:
update_sound_buffer_2:
update_sound_buffer_fast:
	lds r24, ApuLastSample
	sts _SFR_MEM_ADDR(OCR2A), r24
	ret

/*
 * Safe custom HSYNC mixer hook.
 *
 * The kernel's inline/custom sound path is also responsible for raising SYNC
 * back high at precise cycle positions.  A full per-HSYNC APU mix routine here
 * held SYNC low until after the audio work and broke video lock. Each path
 * now preserves its edge timing while advancing audio once per line:
 *
 *   ZL bit 0: pre/post-eq sync high at the 68-cycle point
 *   ZL bit 1: hsync high at the 136-cycle point
 *   ZL bit 2: serration/equalization path; do not raise SYNC here
 *
 * In:       ZL = video phase
 * Destroys: ZH, r0, flags.  Z/r0 are saved by the kernel ISR wrapper.
 */
update_sound:
	/* Output the sample generated on the previous HSYNC.  The ISR already
	 * saved r0/Z, so keep this routine hot: use only r0 and ZH as scratch.
	 */
	lds  r0, ApuLastSample
	sts  _SFR_MEM_ADDR(OCR2A), r0

		/* Normal HSYNC and pre/post-equalization use independent delays.
		 * Pre/post-equalization is aligned to the stock 68-cycle pulse.
		 */
        /* EQ takes one extra prefix clock before SBI. Its fallthrough tail
         * gives that clock back, preserving the261-cycle kernel contract. */
        sbrc ZL,0
        rjmp .Lpreeq_raise
        nop /* Keep the normal/serration prefix at its existing duration. */
	1:
		/* Normal HSYNC path.  If this is not an HSYNC call, do not burn the
		 * visible-line budget.
		 */
		sbrs ZL, 1
		rjmp 3f
		push r21
        PCM_BEGIN
		WAIT_CYCLES APU_HSYNC_FRONT_WAIT

	/* Pulse/triangle synthesis packed into the HSYNC low slot.
	 *
	 * Pulse channels use the NES duty bits from $4000/$4004 as a phase
	 * threshold, preserving the separate duty settings of the two channels.
	 *
	 * Triangle is a deliberately cheap centered approximation: update the phase,
	 * fold the high byte into a 4-bit triangle-ish ramp, then add -8..+7 around
	 * the unsigned sample center.
	 */
	TONAL

	/* End the video sync pulse before the longer noise update.  Pulse 1/2 and
	 * triangle intentionally occupy the low-pulse slot; noise is post-edge work.
	 * LDI moves across SBI: rise is one clock later, while the following SPI
     * write and total217-cycle path retain their original instruction times.
     * SBI starts128 clocks after entry, yielding136 clocks between GPIO edges.
	 */
    ldi ZH,0
	sbi  _SFR_IO_ADDR(SYNC_PORT), SYNC_PIN

    sbrc r21,0
    out SPDR_IO,ZH
.global ApuMixFinish
ApuMixFinish:
	NOISE
    PCM_FINISH

	sts  ApuLastSample, ZL

	/* Tail padding changes total mixer cost only. Any oscillator configuration
	 * changes must pass the compiled edge, total and SPI-window checks.
	 */
	WAIT_CYCLES APU_HSYNC_MIX_WAIT
    pop r21
	ret

3:
    /* Serration pulse is ended by TIMER1_COMPB, not this routine.
     * Match the pre/post-EQ prefix so both paths advance audio identically. */
    WAIT_CYCLES 52
    rjmp .Lvsync_mix
.Lpreeq_raise:
    WAIT_CYCLES APU_PREEQ_SYNC_WAIT
    sbi _SFR_IO_ADDR(SYNC_PORT),SYNC_PIN
    nop /* Fallthrough replaces the old two-cycle post-edge RJMP. */
.global ApuVsyncMix
.Lvsync_mix:
ApuVsyncMix:
    push r21
    PCM_BEGIN
    TONAL
    nop /* Complete the low-address SPI byte before launching the read. */
    ldi ZH,0
    sbrc r21,0
    out SPDR_IO,ZH
    rjmp ApuMixFinish

#ifndef MODE3
.global update_sound_spi
update_sound_spi:
    push r21
    lds r0,ApuLastSample
    sts _SFR_MEM_ADDR(OCR2A),r0
    PCM_BEGIN
    WAIT_CYCLES 17
    TONAL
    sbi _SFR_IO_ADDR(SYNC_PORT),SYNC_PIN
    ldi ZH,0
    sbrc r21,0
    out SPDR_IO,ZH
    NOISE
    PCM_FINISH
    sts ApuLastSample,ZL
    cbi _SFR_IO_ADDR(PORTA),PA4
    ldi r16,3
    out SPDR_IO,r16
    WAIT_CYCLES 55
	clr r1
    movw ZL,r24

    /* Address bank byte. */
    ldd  r16,Z+11
    out  SPDR_IO,r16

    /* WAIT WINDOW 1: exactly 16 cycles while bank shifts.
     * Advance row bases/pointers by one pixel row, or on tile-y wrap load the
     * next source row's row-0 tile pointers and rewind bases by seven rows. */
    tst  r9                        /* 1 */
    breq .Lrv_wrap                 /* same 1 / wrap 2 */
    ldi  r20,8                     /* same-row prefix now 3 */
    add  r2,r20                    /* +1 */
    adc  r3,r1                     /* +1 */
    add  r4,r20                    /* +1 */
    adc  r5,r1                     /* +1 */
    add  r26,r20                   /* +1 */
    adc  r27,r1                    /* +1 */
    add  r14,r20                   /* +1 */
    adc  r15,r1                    /* +1 =11 */
    nop                            /* 12 */
    nop                            /* 13 */
    nop                            /* 14 */
    rjmp .Lrv_high                 /* +2 =16 */
.Lrv_wrap:
    ldi  r20,56                    /* branch prefix3 +1 =4 */
    sub  r2,r20                    /* +1 */
    sbc  r3,r1                     /* +1 */
    sub  r4,r20                    /* +1 */
    sbc  r5,r1                     /* +1 =8 */
    ldd  r26,Z+5                   /* +2 */
    ldd  r27,Z+6                   /* +2 */
    ldd  r14,Z+7                   /* +2 */
    ldd  r15,Z+8                   /* +2 =>16 */

.Lrv_high:
    ldd  r16,Z+10
    out  SPDR_IO,r16

    /* WAIT WINDOW 2: exactly 16 cycles while high address shifts.
     * Load current edge pixels and the first hot override state. */
    movw ZL,r6                     /* 1 */
    ld   r16,Z+                    /* 2 */
    ld   r17,Z+                    /* 2 */
    movw r6,ZL                     /* 1 =6 */
    movw ZL,r24                    /* 1 =7 */
    ldd  r18,Z+0                   /* 2 =9 */
    ldd  r12,Z+1                   /* 2 =11 */
    ldd  r13,Z+2                   /* 2 =13 */
    ldd  YL,Z+3                    /* 2 =15 */
    nop                            /* 1 =16 */

    ldd  r20,Z+9                   /* address low */
    out  SPDR_IO,r20

    /* WAIT WINDOW 3: exactly 16 cycles while low address shifts.
     * Finish row state, load the computed-return target, and advance the
     * persistent tile-y/hot-row pointer for the NEXT visible line. */
    ldd  YH,Z+4                    /* 2 */
    ldd  r10,Z+13                  /* 2 =4 */
    ldd  r11,Z+14                  /* 2 =6 */
    /* r23 is loaded in the aligned/fine dispatch path, freeing four cycles
     * here for the persistent tile-y/hot-row update. */
    ldi  r20,0x20                  /* 1 */
    add  r9,r20                    /* 1 */
    brcc .Lrv_no_row_advance       /* nonwrap taken2, wrap not1 */
    adiw r24,15                    /* wrap +2 */
    rjmp .Lrv_update_pad           /* +2 =>7 */
.Lrv_no_row_advance:
    nop                            /* +1 */
    rjmp .Lrv_update_pad           /* +2 =>7 */
.Lrv_update_pad:
    /* r8 is intentionally disposable in the fine-X suffix. Reloading it here
     * costs no scanline time: LDS(2)+NOP(1) replaces the old three NOPs. */
    lds  r8,vm_scan_fine_x /* 14..15 */
    nop                            /* 16 */

.Lrv_launch:
    ldi  r20,0xff
    out  SPDR_IO,r20               /* source tile1 transfer in flight */
    clr  r1
    pop  r21                       /* custom ABI pushed only r21 */
    ret

#endif
