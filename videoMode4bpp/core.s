/* Exact-pair4bpp scanout for the game and standalone raster probe. */
#include <avr/io.h>
#define sub_video_mode3 unused_8bpp_driver
#undef TIMER1_OVF_vect
#define TIMER1_OVF_vect unused_8bpp_overflow
#include "videoMode3core.s"
.global tile_table_lo
#undef sub_video_mode3
#undef TIMER1_OVF_vect
#define TIMER1_OVF_vect _VECTOR(15)

.section .noinit
.balign 256
.global kfu4_palette
kfu4_palette:
.space 256

.section .text.kfu4_scanout,"ax",@progbits
.global sub_video_mode3
.global TIMER1_OVF_vect

/* 16-bit VRAM entries are32-byte-aligned pointers; ROM>=0x1000, SRAM tiles<0x1000.
 * Each byte selects two adjacent palette bytes. No nibble mask/swap needed.
 * ROM->ROM and RAM->RAM tile starts are45 cycles apart (5.625 cycles/pixel).
 * Cross-memory transitions compensate for the extra ROM load cycle.
 */
sub_video_mode3:
    cli
    clr r16
    sts _SFR_MEM_ADDR(TIMSK1),r16
    ldi r28,lo8(vram)
    ldi r29,hi8(vram)
    movw r10,r28
    lds r8,render_lines_count
    clr r22
    clr r17
    ldi r16,(1<<CS10)
    sts _SFR_MEM_ADDR(TCCR1B),r16
    /* Startup entropy collection can leave TOV1 pending. Discard that old
     * overflow before handing the timer to scanout, or its first line ends
     * immediately when SEI executes. This does not mask interrupts. */
    ldi r16,(1<<TOV1)
    sts _SFR_MEM_ADDR(TIFR1),r16
    ldi r16,(1<<TOIE1)
    sts _SFR_MEM_ADDR(TIMSK1),r16
    ldi r27,hi8(kfu4_palette)
    /* Align the first owned HSYNC with the stock kernel entry timing. */
    WAIT r16,1334
.global Kfu4Line
Kfu4Line:
.Lline:
    rcall hsync_pulse
    WAIT r16,42
    ldi r16,hi8(0xffff-1453)
    sts _SFR_MEM_ADDR(TCNT1H),r16
    ldi r16,lo8(0xffff-1453)
    sts _SFR_MEM_ADDR(TCNT1L),r16
    sei
    movw r28,r10
    ld r20,Y+
    ld r21,Y+
    or r20,r22
    movw r30,r20
    cpi r21,0x10
    brsh .Lfirst_rom
    rjmp .Lfirst_ram
.Lfirst_rom:
    rjmp .Lrom
.Lfirst_ram:
    rjmp .Lram

.Lrom_tail:
    out PIXOUT,r16
.Lrom:
    lpm r26,Z+
    ld r16,X+
    out PIXOUT,r16
    ld r16,X
    ld r20,Y+
    out PIXOUT,r16
    lpm r26,Z+
    ld r16,X+
    out PIXOUT,r16
    ld r16,X
    ld r21,Y+
    out PIXOUT,r16
    lpm r26,Z+
    ld r16,X+
    out PIXOUT,r16
    ld r16,X
    or r20,r22
    cpi r21,0x10
    out PIXOUT,r16
    lpm r26,Z+
    ld r16,X+
    out PIXOUT,r16
    ld r16,X
    movw r30,r20
    brsh .Lrom_tail
    rjmp .Lram_tail

.Lram_tail:
    out PIXOUT,r16
.Lram:
    ld r26,Z+
    ld r16,X+
    nop
    out PIXOUT,r16
    ld r16,X
    ld r20,Y+
    out PIXOUT,r16
    ld r26,Z+
    ld r16,X+
    nop
    out PIXOUT,r16
    ld r16,X
    ld r21,Y+
    out PIXOUT,r16
    ld r26,Z+
    ld r16,X+
    nop
    out PIXOUT,r16
    ld r16,X
    or r20,r22
    cpi r21,0x10
    out PIXOUT,r16
    ld r26,Z+
    ld r16,X+
    out PIXOUT,r16
    ld r16,X
    movw r30,r20
    brsh .Lrom_tail
    rjmp .Lram_tail

/* Timer1 overflow terminates output without a per-tile counter. */

TIMER1_OVF_vect:
    out PIXOUT,r17
    pop r0
    pop r0
    subi r22,252
    cpi r22,32
    brne .Lsame_row
    clr r22
    ldi r16,64
    add r10,r16
    adc r11,r17
    rjmp .Lrow_done
.Lsame_row:
    WAIT r16,5
.Lrow_done:
    dec r8
    breq .Lframe_end4
    /* Overflow dispatch plus this tail must keep consecutive SYNC falls
     * exactly 1820 clocks apart (including mixed ROM/SRAM tile paths). */
    WAIT r16,55
    rjmp .Lline
.Lframe_end4:
    /* The exit branch is two clocks shorter than the continuing-line tail. */
    WAIT r18,50
    ldi r16,hi8(101-TIMER1_DISPLACE)
    sts _SFR_MEM_ADDR(TCNT1H),r16
    ldi r16,lo8(101-TIMER1_DISPLACE)
    sts _SFR_MEM_ADDR(TCNT1L),r16
    rcall hsync_pulse
    lds r30,sync_flags
    ldi r20,SYNC_FLAG_FIELD
    ori r30,SYNC_FLAG_VSYNC
    eor r30,r20
    sts sync_flags,r30
    ldi r16,(1<<OCF1B)|(1<<OCF1A)|(1<<TOV1)
    sts _SFR_MEM_ADDR(TIFR1),r16
    ldi r16,(1<<WGM12)|(1<<CS10)
    sts _SFR_MEM_ADDR(TCCR1B),r16
    ldi r16,(1<<OCIE1A)
    sts _SFR_MEM_ADDR(TIMSK1),r16
    ret
