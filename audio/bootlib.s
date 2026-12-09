/* Resident Bootlib 5.0.06+ API bridge. Same entry points/ABI as kernel/bootlib.s.
 * Mount verifies the resident signature/version before using these services.
 * Avoid linking Bootlib's old FAT16-only compatibility driver into the game. */
#include <avr/io.h>
.section .text.SPI_Set_Max,"ax",@progbits
.global SPI_Set_Max
SPI_Set_Max:
    ldi r30,(1<<SPE)|(1<<MSTR)
    out _SFR_IO_ADDR(SPCR),r30
    ldi r30,(1<<SPI2X)
    out _SFR_IO_ADDR(SPSR),r30
    ret
.section .text.SPI_Set_SD,"ax",@progbits
.global SPI_Set_SD
SPI_Set_SD:
    ldi r30,(1<<SPE)|(1<<MSTR)|(1<<SPR0)
    out _SFR_IO_ADDR(SPCR),r30
    ldi r30,(1<<SPI2X)
    out _SFR_IO_ADDR(SPSR),r30
    ret
.macro resident name,address
.section .text.\name,"ax",@progbits
.global \name
\name:
    jmp \address
.endm
resident SDC_CRC16_Byte,0xf00a
resident SDC_Command,0xf00e
resident SDC_Release,0xf010
resident SDC_Init,0xf012
resident SDC_Read_Sector,0xf016
