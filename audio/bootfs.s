; FAT16/FAT32 traversal over Bootlib's resident CRC-checked SD services.
; Public FsState pointers use r25:r24. BootFsSkipSectors takes its count
; in r23:r22. Boolean routines return success in r24, sector reads return
; Bootlib's error status. All public calls preserve AVR callee-save registers.
; FsState is 56 bytes. Bootlib SD state occupies 0..22; file_size 23,
; fat_start 27, data_start 31, root_start 35, root_cluster 39,
; current_cluster 43, current_lba 47, root_sectors 51,
; sectors_per_cluster 53, sector_in_cluster 54, fat_type 55.
; The deployment file is KUNGFU.UZE, with payload starting at sector 121
; after the 512-byte UZE header and 60 KiB padded program.
; AVR assembly for bootfs.
__SP_H__ = 0x3e
__SP_L__ = 0x3d
__SREG__ = 0x3f
__tmp_reg__ = 0
__zero_reg__ = 1
	.section	.progmem.data.self_name,"a",@progbits
	.type	self_name, @object
	.size	self_name, 11
self_name:
	.byte	75
	.byte	85
	.byte	78
	.byte	71
	.byte	70
	.byte	85
	.byte	32
	.byte	32
	.byte	85
	.byte	90
	.byte	69
	.section	.text.rd32,"ax",@progbits
	.type	rd32, @function
rd32:
	movw r30,r24
	ld r22,Z
	ldd r23,Z+1
	ldd r24,Z+2
	ldd r25,Z+3
	ret
	.size	rd32, .-rd32
	.section	.text.BootFsSharedSpiIdle,"ax",@progbits
.global	BootFsSharedSpiIdle
	.type	BootFsSharedSpiIdle, @function
BootFsSharedSpiIdle:
	sbi 0x2,4
	sbi 0xb,6
	sbi 0x1,4
	sbi 0xa,6
	ret
	.size	BootFsSharedSpiIdle, .-BootFsSharedSpiIdle
	.section	.text.BootFsSpiRamEarlySetup,"ax",@progbits
.global	BootFsSpiRamEarlySetup
	.type	BootFsSpiRamEarlySetup, @function
BootFsSpiRamEarlySetup:
	call BootFsSharedSpiIdle
	in r24,0x4
	ori r24,lo8(-96)
	out 0x4,r24
	cbi 0x4,6
	ldi r24,lo8(80)
	out 0x2c,r24
	ldi r24,lo8(1)
	out 0x2d,r24
	ret
	.size	BootFsSpiRamEarlySetup, .-BootFsSpiRamEarlySetup
	.section	.text.read_lba,"ax",@progbits
	.type	read_lba, @function
read_lba:
	push r12
	push r13
	push r14
	push r15
	push r28
	push r29
	movw r28,r24
	movw r12,r20
	movw r14,r22
	call BootFsSharedSpiIdle
	call SPI_Set_SD
	movw r22,r14
	movw r20,r12
	movw r24,r28
	call SDC_Read_Sector
	mov r28,r24
	call BootFsSpiRamEarlySetup
	mov r24,r28
	pop r29
	pop r28
	pop r15
	pop r14
	pop r13
	pop r12
	ret
	.size	read_lba, .-read_lba
	.section	.text.fat_next,"ax",@progbits
	.type	fat_next, @function
fat_next:
	push r12
	push r13
	push r14
	push r15
	push r28
	push r29
	movw r28,r24
	ldd r24,Y+55
	movw r12,r20
	movw r14,r22
	cpi r24,lo8(16)
	brne .L6
	lsl r12
	rol r13
	rol r14
	rol r15
	rjmp .L7
.L6:
	ldi r19,2
	1:
	lsl r12
	rol r13
	rol r14
	rol r15
	dec r19
	brne 1b
.L7:
	ldd r24,Y+27
	ldd r25,Y+28
	ldd r26,Y+29
	ldd r27,Y+30
	movw r22,r14
	movw r20,r12
	ldi r18,9
	1:
	lsr r23
	ror r22
	ror r21
	ror r20
	dec r18
	brne 1b
	add r20,r24
	adc r21,r25
	adc r22,r26
	adc r23,r27
	movw r24,r28
	call read_lba
	cpse r24,__zero_reg__
	rjmp .L10
	movw r24,r12
	andi r25,1
	ldd r18,Y+55
	subi r24,lo8(-(ram_tiles))
	sbci r25,hi8(-(ram_tiles))
	cpi r18,lo8(16)
	brne .L9
	movw r30,r24
	ld r20,Z
	ldd r21,Z+1
	ldi r22,0
	ldi r23,0
	movw r26,r22
	movw r24,r20
	sbiw r24,2
	sbc r26,__zero_reg__
	sbc r27,__zero_reg__
	cpi r24,-10
	sbci r25,-1
	cpc r26,__zero_reg__
	cpc r27,__zero_reg__
	brlo .L11
	rjmp .L10
.L9:
	call rd32
	movw r26,r24
	movw r24,r22
	andi r27,15
	movw r12,r24
	movw r14,r26
	ldi r18,2
	sub r12,r18
	sbc r13,__zero_reg__
	sbc r14,__zero_reg__
	sbc r15,__zero_reg__
	ldi r30,-10
	cp r12,r30
	ldi r30,-1
	cpc r13,r30
	cpc r14,r30
	ldi r30,15
	cpc r15,r30
	brlo .L12
.L10:
	ldi r30,0
	ldi r19,0
	ldi r18,0
	ldi r25,0
	rjmp .L8
.L11:
	mov r30,r20
	mov r19,r21
	mov r18,r22
	mov r25,r23
	rjmp .L8
.L12:
	mov r30,r24
	mov r19,r25
	mov r18,r26
	mov r25,r27
.L8:
	mov r22,r30
	mov r23,r19
	mov r24,r18
	pop r29
	pop r28
	pop r15
	pop r14
	pop r13
	pop r12
	ret
	.size	fat_next, .-fat_next
	.section	.text.BootFsMount,"ax",@progbits
.global	BootFsMount
	.type	BootFsMount, @function
BootFsMount:
	ldi r26,lo8(10)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 16) * 2)
1:
	std Y+10,r25
	std Y+9,r24
	call BootFsSharedSpiIdle
	ldi r30,lo8(2)
	ldi r31,lo8(-16)
	lpm r24, Z+
	lpm r25, Z
	cpi r24,-80
	sbci r25,7
	breq .+2
	rjmp .L16
	ldi r30,lo8(4)
	ldi r31,lo8(-16)
	lpm r24, Z+
	lpm r25, Z
	cpi r24,16
	sbci r25,-83
	breq .+2
	rjmp .L16
	ldi r30,lo8(6)
	ldi r31,lo8(-16)
	lpm r24, Z
	cpi r24,lo8(80)
	brsh .+2
	rjmp .L16
	lpm r30, Z
	cpi r30,lo8(80)
	brne .L17
	ldi r30,lo8(7)
	ldi r31,lo8(-16)
	lpm r30, Z
	cpi r30,lo8(6)
	brsh .+2
	rjmp .L16
.L17:
	ldi r24,lo8(23)
	ldd r26,Y+9
	ldd r27,Y+10
	0:
	st X+,__zero_reg__
	dec r24
	brne 0b
	ldi r24,lo8(ram_tiles)
	ldi r25,hi8(ram_tiles)
	ldd r30,Y+9
	ldd r31,Y+10
	std Z+2,r25
	std Z+1,r24
	movw r24,r30
	call SDC_Init
	tst r24
	brne .+2
	rjmp .L18
	cpi r24,lo8(4)
	breq .+2
	rjmp .L16
	ldi r16,lo8(-24)
	ldi r17,lo8(3)
.L20:
	ldi r24,lo8(-24)
	ldi r25,lo8(3)
	call WaitUs
	ldi r20,0
	ldi r21,0
	movw r22,r20
	ldi r24,lo8(55)
	call SDC_Command
	call SDC_Release
	ldi r20,0
	ldi r21,0
	ldi r22,0
	ldi r23,lo8(64)
	ldi r24,lo8(41)
	call SDC_Command
	mov r15,r24
	call SDC_Release
	subi r16,1
	sbc r17,__zero_reg__
	breq .L19
	ldi r31,lo8(1)
	cp r15,r31
	breq .L20
.L19:
	cpse r15,__zero_reg__
	rjmp .L16
	ldi r20,0
	ldi r21,0
	movw r22,r20
	ldi r24,lo8(58)
	call SDC_Command
	mov r16,r24
	ldi r25,0
	ldi r24,0
	ldi r18,lo8(-1)
.L24:
	out 0x2e,r18
.L22:
	in __tmp_reg__,0x2d
	sbrs __tmp_reg__,7
	rjmp .L22
	in r17,0x2e
	cpse r24,__zero_reg__
	mov r17,r25
.L23:
	subi r24,lo8(-(1))
	cpi r24,lo8(4)
	breq .L76
	mov r25,r17
	rjmp .L24
.L76:
	call SDC_Release
	cpse r16,__zero_reg__
	rjmp .L16
	sbrs r17,6
	rjmp .L41
	ldi r24,lo8(3)
	rjmp .L25
.L41:
	ldi r24,lo8(1)
.L25:
	ldd r26,Y+9
	ldd r27,Y+10
	st X,r24
.L18:
	call BootFsSpiRamEarlySetup
	ldi r20,0
	ldi r21,0
	movw r22,r20
	ldd r24,Y+9
	ldd r25,Y+10
	call read_lba
	cpse r24,__zero_reg__
	rjmp .L16
	call valid_bpb.constprop.5
	cpse r24,__zero_reg__
	rjmp .L42
	ldi r16,0
	ldi r17,0
.L29:
	movw r24,r16
	ldi r31,4
	1:
	lsl r24
	rol r25
	dec r31
	brne 1b
	movw r30,r24
	subi r30,lo8(-(ram_tiles+446))
	sbci r31,hi8(-(ram_tiles+446))
	movw r10,r30
	movw r24,r30
	adiw r24,8
	call rd32
	movw r12,r22
	movw r14,r24
	movw r26,r10
	adiw r26,4
	ld r24,X
	tst r24
	breq .L27
	cp r12,__zero_reg__
	cpc r13,__zero_reg__
	cpc r14,__zero_reg__
	cpc r15,__zero_reg__
	breq .+2
	rjmp .L28
.L27:
	subi r16,-1
	sbci r17,-1
	cpi r16,4
	cpc r17,__zero_reg__
	brne .L29
	rjmp .L16
.L42:
	mov r12,__zero_reg__
	mov r13,__zero_reg__
	movw r14,r12
.L26:
	lds r4,ram_tiles+22
	lds r5,ram_tiles+22+1
	cp r4,__zero_reg__
	cpc r5,__zero_reg__
	breq .L30
	mov r6,__zero_reg__
	mov r7,__zero_reg__
	rjmp .L31
.L30:
	ldi r24,lo8(ram_tiles+36)
	ldi r25,hi8(ram_tiles+36)
	call rd32
	movw r4,r22
	movw r6,r24
.L31:
	lds r22,ram_tiles+19
	lds r23,ram_tiles+19+1
	cp r22,__zero_reg__
	cpc r23,__zero_reg__
	breq .+2
	rjmp .L32
	ldi r24,lo8(ram_tiles+32)
	ldi r25,hi8(ram_tiles+32)
	call rd32
	std Y+1,r22
	std Y+2,r23
	std Y+3,r24
	std Y+4,r25
	cp r4,__zero_reg__
	cpc r5,__zero_reg__
	cpc r6,__zero_reg__
	cpc r7,__zero_reg__
	brne .+2
	rjmp .L16
	or r22,r23
	or r22,r24
	or r22,r25
	brne .+2
	rjmp .L16
.L39:
	lds r17,ram_tiles+13
	lds r18,ram_tiles+16
	lds r24,ram_tiles+17
	lds r25,ram_tiles+17+1
	ldi r26,0
	ldi r27,0
	ldi r19,5
	1:
	lsl r24
	rol r25
	rol r26
	rol r27
	dec r19
	brne 1b
	subi r24,1
	sbci r25,-2
	sbci r26,-1
	sbci r27,-1
	movw r20,r24
	movw r22,r26
	ldi r30,9
	1:
	lsr r23
	ror r22
	ror r21
	ror r20
	dec r30
	brne 1b
	std Y+5,r20
	std Y+6,r21
	std Y+7,r22
	std Y+8,r23
	lds r24,ram_tiles+14
	lds r25,ram_tiles+14+1
	movw r8,r12
	movw r10,r14
	add r8,r24
	adc r9,r25
	adc r10,__zero_reg__
	adc r11,__zero_reg__
	ldd r26,Y+9
	ldd r27,Y+10
	adiw r26,27
	st X+,r8
	st X+,r9
	st X+,r10
	st X,r11
	sbiw r26,27+3
	mov r26,r18
	ldi r27,0
	movw r20,r6
	movw r18,r4
	call __muluhisi3
	add r8,r22
	adc r9,r23
	adc r10,r24
	adc r11,r25
	ldd r30,Y+9
	ldd r31,Y+10
	std Z+35,r8
	std Z+36,r9
	std Z+37,r10
	std Z+38,r11
	ldd r18,Y+5
	ldd r19,Y+6
	ldd r20,Y+7
	ldd r21,Y+8
	add r8,r18
	adc r9,r19
	adc r10,r20
	adc r11,r21
	std Z+31,r8
	std Z+32,r9
	std Z+33,r10
	std Z+34,r11
	sub r12,r8
	sbc r13,r9
	sbc r14,r10
	sbc r15,r11
	ldd r22,Y+1
	ldd r23,Y+2
	ldd r24,Y+3
	ldd r25,Y+4
	add r22,r12
	adc r23,r13
	adc r24,r14
	adc r25,r15
	mov r18,r17
	ldi r19,0
	ldi r20,0
	ldi r21,0
	call __udivmodsi4
	cpi r18,-11
	ldi r27,15
	cpc r19,r27
	cpc r20,__zero_reg__
	cpc r21,__zero_reg__
	brsh .+2
	rjmp .L16
	cpi r18,-11
	sbci r19,-1
	cpc r20,__zero_reg__
	cpc r21,__zero_reg__
	brsh .L43
	ldi r16,lo8(16)
	rjmp .L33
.L43:
	ldi r16,lo8(32)
.L33:
	ldd r26,Y+9
	ldd r27,Y+10
	adiw r26,55
	st X,r16
	sbiw r26,55
	adiw r26,53
	st X,r17
	sbiw r26,53
	ldd r30,Y+5
	ldd r31,Y+6
	adiw r26,51+1
	st X,r31
	st -X,r30
	sbiw r26,51
	cpi r16,lo8(32)
	brne .L44
	ldi r24,lo8(ram_tiles+44)
	ldi r25,hi8(ram_tiles+44)
	call rd32
	movw r20,r22
	movw r22,r24
	andi r23,15
	rjmp .L34
.L44:
	ldi r20,0
	ldi r21,0
	movw r22,r20
.L34:
	ldd r26,Y+9
	ldd r27,Y+10
	adiw r26,39
	st X+,r20
	st X+,r21
	st X+,r22
	st X,r23
	sbiw r26,39+3
	movw r30,r26
	std Z+43,__zero_reg__
	std Z+44,__zero_reg__
	std Z+45,__zero_reg__
	std Z+46,__zero_reg__
	adiw r26,47
	st X+,__zero_reg__
	st X+,__zero_reg__
	st X+,__zero_reg__
	st X,__zero_reg__
	sbiw r26,47+3
	adiw r26,54
	st X,__zero_reg__
	ldi r24,lo8(1)
	cpi r16,lo8(16)
	breq .L74
	cpi r20,2
	cpc r21,__zero_reg__
	cpc r22,__zero_reg__
	cpc r23,__zero_reg__
	brsh .L74
.L16:
	ldi r24,0
	rjmp .L74
.L28:
	movw r22,r14
	movw r20,r12
	ldd r24,Y+9
	ldd r25,Y+10
	call read_lba
	cpse r24,__zero_reg__
	rjmp .L16
	call valid_bpb.constprop.5
	cpse r24,__zero_reg__
	rjmp .L26
	rjmp .L16
.L32:
	cp r4,__zero_reg__
	cpc r5,__zero_reg__
	cpc r6,__zero_reg__
	cpc r7,__zero_reg__
	breq .L16
	movw r18,r22
	ldi r20,0
	ldi r21,0
	std Y+1,r18
	std Y+2,r19
	std Y+3,r20
	std Y+4,r21
	rjmp .L39
.L74:
	adiw r28,10
	ldi r30, lo8(16)
	jmp __epilogue_restores__ + ((18 - 16) * 2)
	.size	BootFsMount, .-BootFsMount
	.section	.text.BootFsOpenSelf,"ax",@progbits
.global	BootFsOpenSelf
	.type	BootFsOpenSelf, @function
BootFsOpenSelf:
	push r8
	push r9
	push r10
	push r11
	push r12
	push r13
	push r14
	push r15
	push r17
	push r28
	push r29
	movw r28,r24
	ldd r24,Y+55
	cpi r24,lo8(16)
	brne .L78
	mov r14,__zero_reg__
	mov r15,__zero_reg__
.L79:
	ldd r24,Y+51
	ldd r25,Y+52
	cp r14,r24
	cpc r15,r25
	brsh .L99
	ldd r20,Y+35
	ldd r21,Y+36
	ldd r22,Y+37
	ldd r23,Y+38
	add r20,r14
	adc r21,r15
	adc r22,__zero_reg__
	adc r23,__zero_reg__
	movw r24,r28
	call read_lba
	cpse r24,__zero_reg__
	rjmp .L99
	movw r24,r28
	call scan_dir_sector.constprop.3
	cpse r24,__zero_reg__
	rjmp .L100
	ldi r24,-1
	sub r14,r24
	sbc r15,r24
	rjmp .L79
.L78:
	ldd r12,Y+39
	ldd r13,Y+40
	ldd r14,Y+41
	ldd r15,Y+42
	rjmp .L86
.L100:
	ldi r25,lo8(1)
	cpi r24,lo8(1)
	breq .L81
.L99:
	ldi r25,0
	rjmp .L81
.L90:
	movw r22,r10
	movw r20,r8
	add r20,r17
	adc r21,__zero_reg__
	adc r22,__zero_reg__
	adc r23,__zero_reg__
	movw r24,r28
	call read_lba
	cpse r24,__zero_reg__
	rjmp .L99
	movw r24,r28
	call scan_dir_sector.constprop.3
	cpse r24,__zero_reg__
	rjmp .L100
	subi r17,lo8(-(1))
.L87:
	ldd r24,Y+53
	cp r17,r24
	brlo .L90
	movw r22,r14
	movw r20,r12
	movw r24,r28
	call fat_next
	movw r12,r22
	movw r14,r24
.L86:
	ldi r24,2
	cp r12,r24
	cpc r13,__zero_reg__
	cpc r14,__zero_reg__
	cpc r15,__zero_reg__
	brlo .L99
	ldd r26,Y+53
	ldi r27,0
	movw r20,r14
	movw r18,r12
	subi r18,2
	sbc r19,__zero_reg__
	sbc r20,__zero_reg__
	sbc r21,__zero_reg__
	call __muluhisi3
	ldd r8,Y+31
	ldd r9,Y+32
	ldd r10,Y+33
	ldd r11,Y+34
	add r8,r22
	adc r9,r23
	adc r10,r24
	adc r11,r25
	ldi r17,0
	rjmp .L87
.L81:
	mov r24,r25
	pop r29
	pop r28
	pop r17
	pop r15
	pop r14
	pop r13
	pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	ret
	.size	BootFsOpenSelf, .-BootFsOpenSelf
	.section	.text.FsReadSector,"ax",@progbits
.global	FsReadSector
	.type	FsReadSector, @function
FsReadSector:
	movw r30,r24
	ldd r20,Z+47
	ldd r21,Z+48
	ldd r22,Z+49
	ldd r23,Z+50
	cp r20,__zero_reg__
	cpc r21,__zero_reg__
	cpc r22,__zero_reg__
	cpc r23,__zero_reg__
	breq .L104
	call read_lba
	ldi r25,lo8(1)
	cpse r24,__zero_reg__
	rjmp .L103
	ldi r25,0
.L103:
	mov r24,r25
	ret
.L104:
	ldi r24,lo8(1)
	ret
	.size	FsReadSector, .-FsReadSector
	.section	.text.FsNextSector,"ax",@progbits
.global	FsNextSector
	.type	FsNextSector, @function
FsNextSector:
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	ldd r24,Y+54
	subi r24,lo8(-(1))
	ldd r25,Y+53
	cp r24,r25
	brsh .L106
	std Y+54,r24
	ldd r24,Y+47
	ldd r25,Y+48
	ldd r26,Y+49
	ldd r27,Y+50
	adiw r24,1
	adc r26,__zero_reg__
	adc r27,__zero_reg__
	rjmp .L109
.L106:
	ldd r20,Y+43
	ldd r21,Y+44
	ldd r22,Y+45
	ldd r23,Y+46
	movw r24,r28
	call fat_next
	cpi r22,2
	cpc r23,__zero_reg__
	cpc r24,__zero_reg__
	cpc r25,__zero_reg__
	brlo .L108
	std Y+43,r22
	std Y+44,r23
	std Y+45,r24
	std Y+46,r25
	std Y+54,__zero_reg__
	movw r18,r22
	movw r20,r24
	subi r18,2
	sbc r19,__zero_reg__
	sbc r20,__zero_reg__
	sbc r21,__zero_reg__
	ldd r26,Y+53
	ldi r27,0
	call __muluhisi3
	ldd r16,Y+31
	ldd r17,Y+32
	ldd r18,Y+33
	ldd r19,Y+34
	movw r26,r24
	movw r24,r22
	add r24,r16
	adc r25,r17
	adc r26,r18
	adc r27,r19
.L109:
	std Y+47,r24
	std Y+48,r25
	std Y+49,r26
	std Y+50,r27
	ldi r24,0
	rjmp .L107
.L108:
	ldi r24,lo8(1)
.L107:
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	FsNextSector, .-FsNextSector
	.section	.text.BootFsSkipSectors,"ax",@progbits
.global	BootFsSkipSectors
	.type	BootFsSkipSectors, @function
BootFsSkipSectors:
	push r16
	push r17
	push r28
	push r29
	movw r16,r24
	movw r28,r22
.L111:
	sbiw r28,0
	breq .L115
	movw r24,r16
	call FsNextSector
	sbiw r28,1
	tst r24
	breq .L111
	ldi r24,0
	rjmp .L112
.L115:
	ldi r24,lo8(1)
.L112:
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	BootFsSkipSectors, .-BootFsSkipSectors
	.section	.text.scan_dir_sector.constprop.3,"ax",@progbits
	.type	scan_dir_sector.constprop.3, @function
scan_dir_sector.constprop.3:
	push r12
	push r13
	push r14
	push r15
	push r28
	push r29
	ldi r18,0
	ldi r19,0
.L121:
	movw r26,r18
	ldi r31,5
	1:
	lsl r26
	rol r27
	dec r31
	brne 1b
	subi r26,lo8(-(ram_tiles))
	sbci r27,hi8(-(ram_tiles))
	ld r20,X
	tst r20
	breq .L124
	cpi r20,lo8(-27)
	breq .L118
	cpi r20,lo8(5)
	breq .L118
	adiw r26,11
	ld r20,X
	sbiw r26,11
	cpi r20,lo8(15)
	breq .L118
	andi r20,lo8(24)
	brne .L118
	movw r28,r26
	ldi r30,lo8(self_name)
	ldi r31,hi8(self_name)
	movw r14,r26
	ldi r20,11
	add r14,r20
	adc r15,__zero_reg__
.L119:
	ld r22,Y+
	lpm r20, Z
	ldi r23,0
	ldi r21,0
	cp r22,r20
	cpc r23,r21
	brne .L118
	adiw r30,1
	cp r14,r28
	cpc r15,r29
	brne .L119
	rjmp .L138
.L118:
	subi r18,-1
	sbci r19,-1
	cpi r18,16
	cpc r19,__zero_reg__
	brne .L121
	ldi r24,0
	rjmp .L137
.L124:
	ldi r24,lo8(2)
	rjmp .L137
.L138:
	adiw r26,26
	ld r12,X+
	ld r13,X
	sbiw r26,26+1
	mov r14,__zero_reg__
	mov r15,__zero_reg__
	movw r30,r24
	ldd r20,Z+55
	cpi r20,lo8(32)
	brne .L123
	adiw r26,20
	ld r20,X+
	ld r21,X
	sbiw r26,20+1
	ldi r22,0
	ldi r23,0
	movw r22,r20
	clr r21
	clr r20
	or r12,r20
	or r13,r21
	or r14,r22
	or r15,r23
.L123:
	ldi r30,15
	and r15,r30
	ldi r31,2
	cp r12,r31
	cpc r13,__zero_reg__
	cpc r14,__zero_reg__
	cpc r15,__zero_reg__
	brlo .L118
	movw r28,r24
	movw r24,r26
	adiw r24,28
	call rd32
	std Y+23,r22
	std Y+24,r23
	std Y+25,r24
	std Y+26,r25
	std Y+43,r12
	std Y+44,r13
	std Y+45,r14
	std Y+46,r15
	std Y+54,__zero_reg__
	movw r20,r14
	movw r18,r12
	subi r18,2
	sbc r19,__zero_reg__
	sbc r20,__zero_reg__
	sbc r21,__zero_reg__
	ldd r26,Y+53
	ldi r27,0
	call __muluhisi3
	ldd r12,Y+31
	ldd r13,Y+32
	ldd r14,Y+33
	ldd r15,Y+34
	movw r26,r24
	movw r24,r22
	add r24,r12
	adc r25,r13
	adc r26,r14
	adc r27,r15
	std Y+47,r24
	std Y+48,r25
	std Y+49,r26
	std Y+50,r27
	ldi r24,lo8(1)
.L137:
	pop r29
	pop r28
	pop r15
	pop r14
	pop r13
	pop r12
	ret
	.size	scan_dir_sector.constprop.3, .-scan_dir_sector.constprop.3
	.section	.text.valid_bpb.constprop.5,"ax",@progbits
	.type	valid_bpb.constprop.5, @function
valid_bpb.constprop.5:
	lds r24,ram_tiles+11
	lds r25,ram_tiles+11+1
	cp r24,__zero_reg__
	sbci r25,2
	brne .L145
	lds r24,ram_tiles+13
	tst r24
	breq .L145
	ldi r25,0
	movw r18,r24
	subi r18,1
	sbc r19,__zero_reg__
	and r24,r18
	and r25,r19
	or r24,r25
	brne .L145
	lds r25,ram_tiles+16
	lds r18,ram_tiles+14
	lds r19,ram_tiles+14+1
	or r18,r19
	breq .L145
	subi r25,lo8(-(-1))
	ldi r24,lo8(1)
	cpi r25,lo8(2)
	brlo .L140
.L145:
	ldi r24,0
.L140:
	ret
	.size	valid_bpb.constprop.5, .-valid_bpb.constprop.5
