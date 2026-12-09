/*
 *  Uzebox Kernel
 *  Copyright (C) 2008-2009 Alec Bourque
 *                2017 Sandor Zsuga (Jubatian)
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
; AVR assembly for uzeboxVideoEngine.
__SP_H__ = 0x3e
__SP_L__ = 0x3d
__SREG__ = 0x3f
__tmp_reg__ = 0
__zero_reg__ = 1
	.section	.data.sprites_on,"aw",@progbits
	.type	sprites_on, @object
	.size	sprites_on, 1
sprites_on:
	.byte	1
	.section	.text.SetUserRamTilesCount,"ax",@progbits
.global	SetUserRamTilesCount
	.type	SetUserRamTilesCount, @function
SetUserRamTilesCount:
	sts user_ram_tiles_c_tmp,r24
	ret
	.size	SetUserRamTilesCount, .-SetUserRamTilesCount
	.section	.text.DisplayLogo,"ax",@progbits
.global	DisplayLogo
	.type	DisplayLogo, @function
DisplayLogo:
	ret
	.size	DisplayLogo, .-DisplayLogo
	.section	.text.InitializeVideoMode,"ax",@progbits
.global	InitializeVideoMode
	.type	InitializeVideoMode, @function
InitializeVideoMode:
	sts free_tile_index,__zero_reg__
	sts user_ram_tiles_c_tmp,__zero_reg__
	ret
	.size	InitializeVideoMode, .-InitializeVideoMode
	.section	.text.VideoModeVsync,"ax",@progbits
.global	VideoModeVsync
	.type	VideoModeVsync, @function
VideoModeVsync:
	ret
	.size	VideoModeVsync, .-VideoModeVsync
	.section	.text.WaitVsync,"ax",@progbits
.global	WaitVsync
	.type	WaitVsync, @function
WaitVsync:
	push r16
	push r17
	push r28
	push r29
	movw r16,r24
	ldi r28,0
	ldi r29,0
.L98:
	cp r28,r16
	cpc r29,r17
	brge .L103
.L101:
	call GetVsyncFlag
	tst r24
	breq .L101
	call ClearVsyncFlag
	adiw r28,1
	rjmp .L98
.L103:
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	WaitVsync, .-WaitVsync
.global __do_copy_data
