	.section	.text.SceneSetTable,"ax",@progbits
	.type	SceneSetTable, @function
SceneSetTable:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	sts sceneTileBank+1,r25
	sts sceneTileBank,r24
	jmp SetTileTable
	.size	SceneSetTable, .-SceneSetTable
	.section	.bss.pairHash,"aw",@nobits
	.type	pairHash, @object
	.size	pairHash, 64
pairHash:
	.zero	64
	.section	.data.kfu4_state
	.type	pairLast, @object
	.size	pairLast, 1
pairLast:
	.zero	1
	.section	.bss.palettePage,"aw",@nobits
	.type	palettePage, @object
	.size	palettePage, 1
palettePage:
	.zero	1
.global	secondPad
	.section	.bss.secondPad,"aw",@nobits
	.type	secondPad, @object
	.size	secondPad, 2
secondPad:
	.zero	2
	.section	.bss.spriteBlueCodes,"aw",@nobits
	.p2align	4
	.type	spriteBlueCodes, @object
	.size	spriteBlueCodes, 16
spriteBlueCodes:
	.zero	16
.global	spritePairs
	.section	.bss.spritePairs,"aw",@nobits
	.p2align	4
	.type	spritePairs, @object
	.size	spritePairs, 16
spritePairs:
	.zero	16
	.section	.data.kfu4_state
	.type	spritePalette, @object
	.size	spritePalette, 2
spritePalette:
	.zero	2
.global	KfuPairOverflow
	.type	KfuPairOverflow, @object
	.size	KfuPairOverflow, 1
KfuPairOverflow:
	.zero	1
.global	KfuPairPeak
	.type	KfuPairPeak, @object
	.size	KfuPairPeak, 1
KfuPairPeak:
	.zero	1
	.section	.text.SceneDynamicMiss,"ax",@progbits
	.type	SceneDynamicMiss, @function
SceneDynamicMiss:
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 6 */
.L__stack_usage = 6
	lds r19,pairLast
	mov r26,r19
	ldi r27,0
	tst r19
	breq .L877
	ldi r21,lo8(1)
	movw r30,r26
	subi r30,lo8(-(kfu4_palette))
	sbci r31,hi8(-(kfu4_palette))
	ld r25,Z
	cpse r25,r24
.L877:
	ldi r21,0
.L864:
	mov r23,r21
	andi r23,lo8(1)
	sbrs r21,0
	rjmp .L878
	ldi r28,lo8(-1)
	ldi r29,0
	rjmp .L866
.L878:
	ldi r28,lo8(-2)
	ldi r29,0
.L866:
	mov r30,r18
	ldi r31,0
	movw r16,r30
	subi r16,lo8(-(pairHash))
	sbci r17,hi8(-(pairHash))
	movw r14,r16
	movw r30,r16
	ld r25,Z
	cpse r25,__zero_reg__
	rjmp .L867
	cp r26,r28
	cpc r27,r29
	brlt .L868
.L867:
	ldi r16,lo8(kfu4_palette)
	ldi r17,hi8(kfu4_palette)
	ldi r25,0
.L869:
	cp r25,r19
	breq .L886
	movw r30,r16
	ld r18,Z+
	movw r16,r30
	cpse r24,r18
	rjmp .L870
	ld r18,Z
	cp r18,r22
	breq .L871
.L870:
	subi r25,lo8(-(1))
	rjmp .L869
.L886:
	cp r26,r28
	cpc r27,r29
	brlt .L868
	cpi r25,lo8(-1)
	brne .L873
	cpi r24,lo8(-1)
	breq .L873
	sts spriteColors,r24
	sts spriteBlueCodes,r22
.L873:
	ldi r24,lo8(1)
	sts KfuPairOverflow,r24
	mov r24,r20
	rjmp .L874
.L868:
	cpse r23,__zero_reg__
	rjmp .L875
	cpse r19,__zero_reg__
	subi r19,lo8(-(1))
.L876:
	mov r26,r19
	ldi r27,0
	subi r26,lo8(-(kfu4_palette))
	sbci r27,hi8(-(kfu4_palette))
	st X,r24
.L875:
	ldi r26,lo8(1)
	add r26,r19
	sts pairLast,r26
	ldi r27,0
	subi r26,lo8(-(kfu4_palette))
	sbci r27,hi8(-(kfu4_palette))
	st X,r22
	mov r25,r19
.L871:
	ldi r24,lo8(1)
	add r24,r25
	movw r30,r14
	st Z,r24
	lds r24,pairLast
	lsr r24
	subi r24,lo8(-(1))
	lds r18,KfuPairPeak
	cp r18,r24
	brsh .L879
	sts KfuPairPeak,r24
.L879:
	mov r24,r25
.L874:
/* epilogue start */
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(6)
	jmp __epilogue_restores__ + ((18 - 6) * 2)
	.size	SceneDynamicMiss, .-SceneDynamicMiss
	.section	.text.SceneDynamicPair,"ax",@progbits
	.type	SceneDynamicPair, @function
SceneDynamicPair:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  83 "../videoMode4bpp/game.h" 1
	lds r25,pairLast
	cpi r25,255
	brne 5f
	cpi r24,255
	breq 5f
	lds r25,spriteColors
	cp r24,r25
	brne 5f
	lds r25,spriteBlueCodes
	cp r22,r25
	brne 5f
	ldi r25,1
	sts KfuPairOverflow,r25
	mov r24,r20
	ret
5:
	ldi r19,45
	mul r24,r19
	mov r18,r0
	clr r1
	eor r18,r22
	andi r18,63
	mov r19,r18
	1: mov r30,r18
	ldi r31,0
	subi r30,lo8(-(pairHash))
	sbci r31,hi8(-(pairHash))
	ld r25,Z
	tst r25
	breq 3f
	dec r25
	mov r26,r25
	ldi r27,hi8(kfu4_palette)
	ld r23,X+
	cp r24,r23
	brne 2f
	ld r23,X
	cp r22,r23
	breq 4f
	2: inc r18
	andi r18,63
	cp r18,r19
	brne 1b
	3: rjmp SceneDynamicMiss
	4: mov r24,r25
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	SceneDynamicPair, .-SceneDynamicPair
	.section	.text.ScenePair,"ax",@progbits
	.type	ScenePair, @function
ScenePair:
	; kfu4_palette is page aligned. ZL is the next even pair code.
	ldi r30,lo8(kfu4_palette)
	ldi r31,hi8(kfu4_palette)
	; 79 entries: scan three on the first pass, then four at a time.
	rjmp .Lpair_scan_three
.Lpair_scan_four:
	ld r18,Z+
	cp r18,r24
	ld r19,Z+
	cpc r19,r22
	breq .Lpair_scan_hit
.Lpair_scan_three:
	.rept 3
	ld r18,Z+
	cp r18,r24
	ld r19,Z+
	cpc r19,r22
	breq .Lpair_scan_hit
	.endr
	cpi r30,158
	brne .Lpair_scan_four
	rjmp SceneDynamicPair
.Lpair_scan_hit:
	mov r24,r30
	subi r24,2
	ret
	.size	ScenePair, .-ScenePair
	.global KfuPaletteHashSeeds
	.section .progmem.data.KfuPaletteHashSeeds,"a",@progbits
	.type KfuPaletteHashSeeds, @object
KfuPaletteHashSeeds:
	.byte 0,50,91,118,157
	.byte 207,211,169,163,148,213,154,229,165,159,183,217,38,255,56,179
	.byte 191,209,30,193,96,197,79,203,64,158,171,50,50,173,72,167
	.byte 170,207,181,195,189,255,161,199,175,187,177,205,215,185,7,102
	.byte 110,201,120,148,189,195,154,108,171,179,38,56,254,96,197,187
	.byte 30,64,158,173,244,165,161,169,181,50,28,159,167,72,20,193
	.byte 191,60,185,110,183,102,142,177,163,199,175,217,163,148,159,167
	.byte 154,224,38,56,158,22,96,64,30,64,50,24,171,72,128,165
	.byte 20,110,102,65,169,161,88,175,148,154,229,193,171,189,38,56
	.byte 55,187,96,64,30,158,246,179,165,161,169,50,181,60,159,167
	.byte 195,72,0,117,173,110,102,177,183,70,185,163,191,72,148,154
	.byte 100,171,38,56,54,96,64,30,158,244,165,161,169,173,175,29
	.byte 50,159,167,72,0,20,110,102,4,163
	.size KfuPaletteHashSeeds, .-KfuPaletteHashSeeds
	.section	.text.ScenePaletteReset,"ax",@progbits
	.type	ScenePaletteReset, @function
ScenePaletteReset:
	KFU_SAVE_ZERO 7
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 7 */
.L__stack_usage = 7
	ldi r24,lo8(-1)
	sts spriteColors,r24
	lds r13,playerFloor
	mov r30,r13
	lsl r30
	ldi r31,0
	subi r30,lo8(-(KfuExtraPages))
	sbci r31,hi8(-(KfuExtraPages))
	lpm r16,Z+
	lpm r28,Z
	lds r24,pairLast
	tst r24
	brne .Lpalette_check_page
	ldi r20,158
	ldi r21,0
	ldi r22,lo8(KfuPalette)
	ldi r23,hi8(KfuPalette)
	ldi r24,lo8(kfu4_palette)
	ldi r25,hi8(kfu4_palette)
	call memcpy_P
	rjmp .Lpalette_reload
.Lpalette_check_page:
	lds r24,palettePage
	cp r13,r24
	breq .L902
.Lpalette_reload:
	; The descending destination code is also the low byte of Z.
	; Rule offset 608 plus the page offset minus the fixed 158 bytes.
	ldi r17,0
	subi r16,lo8(-450)
	sbci r17,hi8(-450)
	mov r29,r28
	lsl r29
	subi r29,lo8(-158)
.Lpalette_reload_byte:
	cpi r29,158
	breq .Lpalette_page_loaded
	dec r29
	movw r24,r16
	add r24,r29
	adc r25,__zero_reg__
	call ReadRuleByte
	mov r30,r29
	ldi r31,hi8(kfu4_palette)
	st Z,r24
	rjmp .Lpalette_reload_byte
.Lpalette_page_loaded:
	sts palettePage,r13
.L902:
	sts spritePalette+1,__zero_reg__
	sts spritePalette,__zero_reg__
	; Five offsets, then groups of eight slots with a low-bit-first mask.
	ldi r30,lo8(KfuPaletteHashSeeds)
	ldi r31,hi8(KfuPaletteHashSeeds)
	add r30,r13
	adc r31,__zero_reg__
	lpm r18,Z
	ldi r30,lo8(KfuPaletteHashSeeds+5)
	ldi r31,hi8(KfuPaletteHashSeeds+5)
	add r30,r18
	adc r31,__zero_reg__
	ldi r26,lo8(pairHash)
	ldi r27,hi8(pairHash)
	ldi r24,8
.Lpalette_hash_group:
	lpm r18,Z+
	ldi r25,2
.Lpalette_hash_slots:
	; Read the low nibble, then swap in the high nibble for the second pass.
	.irp bit,0,1,2,3
	clr r0
	sbrc r18,\bit
	lpm r0,Z+
	st X+,r0
	.endr
	swap r18
	dec r25
	brne .Lpalette_hash_slots
	dec r24
	brne .Lpalette_hash_group
	lsl r28
	subi r28,99
	sts pairLast,r28
	lsr r28
	subi r28,lo8(-(1))
	lds r24,KfuPairPeak
	cp r24,r28
	brsh .L899
	sts KfuPairPeak,r28
.L899:
/* epilogue start */
	jmp KfuRestoreZero7
	.size	ScenePaletteReset, .-ScenePaletteReset
	.section	.text.SceneBank,"ax",@progbits
	.type	SceneBank, @function
SceneBank:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r18,sceneTileBank
	lds r19,sceneTileBank+1
	ldi r20,hi8(stageTiles)
	cpi r18,lo8(stageTiles)
	cpc r19,r20
	brne .L918
	subi r24,-32
	sbc r25,__zero_reg__
	cpi r24,96
	sbci r25,1
	brsh .L919
	lds r24,middle_tile_table
	lds r25,middle_tile_table+1
	ret
.L918:
	movw r24,r18
	ret
.L919:
	ldi r24,lo8(stageTiles)
	ldi r25,hi8(stageTiles)
	ret
	.size	SceneBank, .-SceneBank
	.section	.text.ScenePut,"ax",@progbits
	.type	ScenePut, @function
ScenePut:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	movw r16,r24
	lsl r16
	rol r17
	subi r16,lo8(-(vram))
	sbci r17,hi8(-(vram))
	mov r28,r22
	ldi r29,0
	cpi r22,lo8(55)
	brsh .L921
	movw r24,r28
	ldi r19,5
	1:
	lsl r24
	rol r25
	dec r19
	brne 1b
	subi r24,lo8(-(ram_tiles))
	sbci r25,hi8(-(ram_tiles))
	rjmp .L922
.L921:
	call SceneBank
	sbiw r28,55
	ldi r18,5
	1:
	lsl r28
	rol r29
	dec r18
	brne 1b
	add r24,r28
	adc r25,r29
.L922:
	movw r30,r16
	std Z+1,r25
	st Z,r24
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	ScenePut, .-ScenePut
	.section	.text.SceneMarkTransparentPairs,"ax",@progbits
	.type	SceneMarkTransparentPairs, @function
SceneMarkTransparentPairs:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r30,lo8(spritePairs)
	ldi r31,hi8(spritePairs)
	ldi r24,lo8(-1)
	std Z+4,r24
	std Z+1,r24
	std Z+8,r24
	std Z+2,r24
	std Z+12,r24
	std Z+3,r24
	ret
	.size	SceneMarkTransparentPairs, .-SceneMarkTransparentPairs
	.section	.text.SceneLoadSpritePalette,"ax",@progbits
	.type	SceneLoadSpritePalette, @function
SceneLoadSpritePalette:
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 6 */
.L__stack_usage = 6
	movw r16,r24
	ldi r24,lo8(-1)
	sts spriteColors,r24
	sts spritePalette+1,r17
	sts spritePalette,r16
	ldi r24,hi8(playerPalette)
	cpi r16,lo8(playerPalette)
	cpc r17,r24
	breq .L931
	movw r24,r16
	subi r24,lo8(gripperPalettes)
	sbci r25,hi8(gripperPalettes)
	clr r25
	asr r25
	ror r24
	asr r25
	ror r24
	mov r28,r24
	rjmp .L925
.L931:
	ldi r28,lo8(1)
.L925:
	ldi r30,3
	mul r28,r30
	movw r30,r0
	clr __zero_reg__
	subi r30,lo8(-(KfuSpriteColorRanks))
	sbci r31,hi8(-(KfuSpriteColorRanks))
	ldi r26,lo8(spriteColors+1)
	ldi r27,hi8(spriteColors+1)
	.rept 3
	lpm r0,Z+
	st X+,r0
	.endr
	cpi r28,4
	brne .Lpalette_fixed
	lds r24,playerFloor
	cpi r24,2
	breq .L926
.Lpalette_fixed:
	mov r30,r28
	swap r30
	andi r30,240
	clr r31
	subi r30,lo8(-(KfuSpriteBluePairs))
	sbci r31,hi8(-(KfuSpriteBluePairs))
	ldi r26,lo8(spriteBlueCodes)
	ldi r27,hi8(spriteBlueCodes)
	ldi r28,lo8(spritePairs)
	ldi r29,hi8(spritePairs)
	ldi r24,16
.Lpalette_copy_both:
	lpm r0,Z+
	st X+,r0
	st Y+,r0
	dec r24
	brne .Lpalette_copy_both
	rjmp .Lpalette_mark
.Lpalette_mark:
	pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r14
	rjmp SceneMarkTransparentPairs
.L926:
	ldi r24,lo8(spriteBlueCodes)
	mov r14,r24
	ldi r24,hi8(spriteBlueCodes)
	mov r15,r24
	ldi r28,lo8(spritePairs)
	ldi r29,hi8(spritePairs)
.L930:
	mov r24,r14
	andi r24,15
	; Palette 4's prepared row contains the exact fixed hits. Its
	; other codes belong to another floor's extra page, so resolve
	; those pairs with the current dynamic cache in key order.
	mov r30,r24
	clr r31
	subi r30,lo8(-(KfuSpriteBluePairs+64))
	sbci r31,hi8(-(KfuSpriteBluePairs+64))
	lpm r25,Z
	cpi r25,158
	brsh .Lpalette_dynamic_pair
	mov r24,r25
	rjmp .Lpalette_store_pair
.Lpalette_dynamic_pair:
	mov r25,r24
	lsr r24
	lsr r24
	andi r25,lo8(3)
	breq .L932
	movw r30,r16
	add r30,r25
	adc r31,__zero_reg__
/* #APP */
 ;  183 "../videoMode4bpp/game.h" 1
	lpm r22, Z
	
 ;  0 "" 2
/* #NOAPP */
	rjmp .L928
.L932:
	ldi r22,lo8(-39)
.L928:
	tst r24
	breq .L933
	movw r30,r16
	add r30,r24
	adc r31,__zero_reg__
/* #APP */
 ;  183 "../videoMode4bpp/game.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	rjmp .L929
.L933:
	ldi r24,lo8(-39)
.L929:
	ldi r20,lo8(118)
	call SceneDynamicPair
.Lpalette_store_pair:
	movw r30,r14
	st Z+,r24
	st Y+,r24
	movw r14,r30
	andi r30,15
	brne .L930
	rjmp .Lpalette_mark
	.size	SceneLoadSpritePalette, .-SceneLoadSpritePalette
	.section	.text.SceneSpritePalette,"ax",@progbits
	.type	SceneSpritePalette, @function
SceneSpritePalette:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r18,spritePalette
	lds r19,spritePalette+1
	cp r18,r24
	cpc r19,r25
	breq .L936
	rjmp SceneLoadSpritePalette
.L936:
	ret
	.size	SceneSpritePalette, .-SceneSpritePalette
	.section	.text.SceneTransparentPair,"ax",@progbits
	.type	SceneTransparentPair, @function
SceneTransparentPair:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	mov r25,r24
	ldi r19,lo8(1)
	cpi r22,lo8(4)
	brsh .L939
	ldi r19,0
.L939:
	add r19,r25
	cpi r20,lo8(17)
	brsh .L940
	cpi r18,lo8(17)
	brsh .L940
	cpi r22,lo8(4)
	brlo .L948
	mov r30,r20
	rjmp .L941
.L948:
	mov r30,r18
	mov r18,r20
.L941:
	ldi r31,0
	lsl r30
	rol r31
	subi r30,lo8(-(KfuPairRows))
	sbci r31,hi8(-(KfuPairRows))
/* #APP */
 ;  31 "../videoMode4bpp/game.h" 1
	lpm r26, Z+
	lpm r27, Z
	
 ;  0 "" 2
/* #NOAPP */
	mov r24,r26
	mov r21,r27
	andi r21,lo8(127)
	clr r27
	subi r26,lo8(-(KfuPalette+1))
	sbci r27,hi8(-(KfuPalette+1))
	mov r30,r18
	ldi r31,0
	subi r30,lo8(-(KfuRankColors))
	sbci r31,hi8(-(KfuRankColors))
/* #APP */
 ;  34 "../videoMode4bpp/game.h" 1
	lpm r18, Z
	
 ;  0 "" 2
/* #NOAPP */
.L942:
	subi r21,1
	brcs .L940
	movw r30,r26
/* #APP */
 ;  35 "../videoMode4bpp/game.h" 1
	lpm r23, Z
	
 ;  0 "" 2
/* #NOAPP */
	cp r23,r18
	brlo .L943
	cpse r18,r23
	rjmp .L940
	rjmp .L951
.L943:
	adiw r26,2
	subi r24,lo8(-(2))
	rjmp .L942
.L951:
	cpi r24,lo8(-1)
	brne .L946
.L940:
	mov r30,r20
	ldi r31,0
	subi r30,lo8(-(KfuRankColors))
	sbci r31,hi8(-(KfuRankColors))
/* #APP */
 ;  207 "../videoMode4bpp/game.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	mov r26,r19
	ldi r27,0
	subi r26,lo8(-(kfu4_palette))
	sbci r27,hi8(-(kfu4_palette))
	ld r24,X
	mov r20,r25
	cpi r22,lo8(4)
	brlo .L947
	mov r22,r24
	mov r24,r30
	rjmp .L950
.L947:
	mov r22,r30
.L950:
	call SceneDynamicPair
.L946:
	ret
	.size	SceneTransparentPair, .-SceneTransparentPair
	.section	.text.SceneSlowPairTrampoline,"ax",@progbits
	.type	SceneSlowPairTrampoline, @function
SceneSlowPairTrampoline:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  216 "../videoMode4bpp/game.h" 1
	push r18
	push r19
	push r20
	push r21
	push r26
	push r27
	mov r20,r25
	mov r18,r23
	rcall SceneTransparentPair
	pop r27
	pop r26
	pop r21
	pop r20
	pop r19
	pop r18
	ret
	.global SceneMixedPair
SceneMixedPair: ld r24,X
	cpi r24,118
	breq 1f
	mov r30,r22
	cpi r22,4
	brlo 2f
	lsr r30
	lsr r30
	2:
	ori r30,lo8(spriteColors)
	ldi r31,hi8(spriteColors)
	ld r25,Z
	mov r30,r24
	ldi r31,hi8(kfu4_palette)
	cpi r22,4
	brlo 3f
	inc r30
	3: ld r23,Z
	cpi r23,217
	breq 1f
	cpi r25,17
	brlo 6f
	ldi r23,255
	rjmp SceneSlowPairTrampoline
	6: tst r23
	breq 7f
	cpi r23,103
	breq 8f
	mov r30,r23
	swap r23
	andi r23,15
	eor r30,r23
	andi r30,127
	ldi r31,0
	subi r30,lo8(-(KfuColorRank))
	sbci r31,hi8(-(KfuColorRank))
	lpm r23,Z
	rjmp 9f
	7: clr r23
	rjmp 9f
	8: ldi r23,1
	9: cpi r25,6
	brsh 5f
	cpi r23,6
	brsh 5f
	; Both ranks are below six, so MUL leaves r1 zero.
	ldi r30,6
	cpi r22,4
	brlo .Lmixed_right
	mul r25,r30
	add r0,r23
	rjmp .Lmixed_common
.Lmixed_right:
	mul r23,r30
	add r0,r25
.Lmixed_common:
	movw r30,r0
	subi r30,lo8(-(KfuCommonPairIndex))
	sbci r31,hi8(-(KfuCommonPairIndex))
	lpm r24,Z
	ret
	5: rjmp SceneSlowPairTrampoline
	1: mov r30,r22
	ori r30,lo8(spriteBlueCodes)
	ldi r31,hi8(spriteBlueCodes)
	ld r24,Z
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	SceneSlowPairTrampoline, .-SceneSlowPairTrampoline
	.section	.text.MenuSetTile,"ax",@progbits
	.type	MenuSetTile, @function
MenuSetTile:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	mov r30,r24
	ldi r31,0
	ldi r24,lo8(32)
	mul r22,r24
	add r30,r0
	adc r31,r1
	clr __zero_reg__
	lsl r30
	rol r31
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	mov r24,r20
	ldi r25,0
	ldi r19,5
	1:
	lsl r24
	rol r25
	dec r19
	brne 1b
	tst r18
	breq .L954
	cpi r20,lo8(54)
	brlo .L954
	subi r24,lo8(-(titleTiles-1728))
	sbci r25,hi8(-(titleTiles-1728))
	rjmp .L955
.L954:
	subi r24,lo8(-(ram_tiles))
	sbci r25,hi8(-(ram_tiles))
.L955:
	std Z+1,r25
	st Z,r24
	ret
	.size	MenuSetTile, .-MenuSetTile
	.section	.text.CopyPackedTile,"ax",@progbits
	.type	CopyPackedTile, @function
CopyPackedTile:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r18,hi8(playerBgTiles)
	cpi r24,lo8(playerBgTiles)
	cpc r25,r18
	brne .L960
	movw r26,r22
	ldi r24,lo8(4)
	ldi r25,lo8(118)
/* #APP */
 ;  284 "../videoMode4bpp/game.h" 1
	1: .rept 8
	st X+,r25
	.endr
	dec r24
	brne 1b
 ;  0 "" 2
/* #NOAPP */
	ret
.L960:
	movw r30,r24
	movw r26,r22
	ldi r24,lo8(4)
/* #APP */
 ;  289 "../videoMode4bpp/game.h" 1
	1: .rept 8
	lpm r0,Z+
	st X+,r0
	.endr
	dec r24
	brne 1b
 ;  0 "" 2
/* #NOAPP */
	ret
	.size	CopyPackedTile, .-CopyPackedTile
	.section	.text.SceneSetTile,"ax",@progbits
	.type	SceneSetTile, @function
SceneSetTile:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r18,sceneTileBank
	lds r19,sceneTileBank+1
	ldi r25,hi8(stageTiles)
	cpi r18,lo8(stageTiles)
	cpc r19,r25
	brne .L963
	ldi r25,lo8(-7)
	add r25,r22
	cpi r25,lo8(11)
	brsh .L963
	lds r18,middle_tile_table
	lds r19,middle_tile_table+1
.L963:
	mov r30,r24
	ldi r31,0
	ldi r24,lo8(32)
	mul r22,r24
	add r30,r0
	adc r31,r1
	clr __zero_reg__
	lsl r30
	rol r31
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	ldi r25,lo8(32)
	mul r20,r25
	add r18,r0
	adc r19,r1
	clr __zero_reg__
	std Z+1,r19
	st Z,r18
	ret
	.size	SceneSetTile, .-SceneSetTile
	.section	.text.LoadRoundTiles,"ax",@progbits
	.type	LoadRoundTiles, @function
LoadRoundTiles:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r20,lo8(32)
	mul r22,r20
	movw r18,r0
	clr __zero_reg__
	ldi r20,lo8(32)
	mul r24,r20
	movw r24,r0
	clr __zero_reg__
	movw r20,r24
	subi r20,lo8(-(ram_tiles))
	sbci r21,hi8(-(ram_tiles))
	ldi r22,lo8(-87)
	ldi r23,lo8(-58)
	ldi r24,lo8(1)
	jmp SpiRamReadInto
	.size	LoadRoundTiles, .-LoadRoundTiles
	.section	.text.WaitAudioVsync,"ax",@progbits
	.type	WaitAudioVsync, @function
WaitAudioVsync:
	push r28
/* prologue: function */
/* frame size = 0 */
/* stack size = 1 */
.L__stack_usage = 1
	mov r28,r24
.L966:
	tst r28
	breq .L972
	ldi r24,lo8(1)
	ldi r25,0
	call WaitVsync
	call AudioTick
	ldi r24,0
	call StepNativeRandomGated
	lds r24,playerMomentum
	mov r25,r24
	andi r25,lo8(7)
	breq .L967
	subi r24,lo8(-(-1))
	sts playerMomentum,r24
.L967:
	subi r28,lo8(-(-1))
	rjmp .L966
.L972:
/* epilogue start */
	pop r28
	ret
	.size	WaitAudioVsync, .-WaitAudioVsync
	.section	.text.WaitGameplayField,"ax",@progbits
	.type	WaitGameplayField, @function
WaitGameplayField:
	push r28
/* prologue: function */
/* frame size = 0 */
/* stack size = 1 */
.L__stack_usage = 1
	mov r28,r24
	andi r28,lo8(-65)
	ldi r24,lo8(1)
	ldi r25,0
	call WaitVsync
	call AudioTick
	mov r24,r28
	call StepNativeRandomGated
	cpse r28,__zero_reg__
	rjmp .L973
	lds r24,playerMomentum
	mov r25,r24
	andi r25,lo8(7)
	breq .L973
	subi r24,lo8(-(-1))
	sts playerMomentum,r24
.L973:
/* epilogue start */
	pop r28
	ret
	.size	WaitGameplayField, .-WaitGameplayField
	.section	.text.HideSprites,"ax",@progbits
.global	HideSprites
	.type	HideSprites, @function
HideSprites:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ret
	.size	HideSprites, .-HideSprites
	.section	.text.SetVRAM,"ax",@progbits
.global	SetVRAM
	.type	SetVRAM, @function
SetVRAM:
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	mov r17,r24
	ldi r28,0
	ldi r29,0
.L980:
	mov r22,r17
	movw r24,r28
	call ScenePut
	adiw r28,1
	cpi r28,-64
	ldi r24,2
	cpc r29,r24
	brne .L980
/* epilogue start */
	pop r29
	pop r28
	pop r17
	ret
	.size	SetVRAM, .-SetVRAM
	.section	.text.FillRamTile,"ax",@progbits
.global	FillRamTile
	.type	FillRamTile, @function
FillRamTile:
	push r28
/* prologue: function */
/* frame size = 0 */
/* stack size = 1 */
.L__stack_usage = 1
	mov r28,r24
	mov r24,r22
	ldi r20,0
	call ScenePair
	ldi r25,lo8(32)
	mul r28,r25
	movw r30,r0
	clr __zero_reg__
	subi r30,lo8(-(ram_tiles))
	sbci r31,hi8(-(ram_tiles))
	ldi r25,lo8(33)
.L983:
	subi r25,lo8(-(-1))
	breq .L985
	st Z+,r24
	rjmp .L983
.L985:
/* epilogue start */
	pop r28
	ret
	.size	FillRamTile, .-FillRamTile
	.section	.text.DrawBanner,"ax",@progbits
.global	DrawBanner
	.type	DrawBanner, @function
DrawBanner:
	KFU_SAVE_ZERO 7
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 7 */
.L__stack_usage = 7
	mov r13,r24
	mov r28,r22
	mov r16,r18
	ldi r17,0
	add r16,r22
	adc r17,__zero_reg__
	mov r14,r20
	mov r15,__zero_reg__
	add r14,r24
	adc r15,__zero_reg__
.L987:
	mov r24,r28
	ldi r25,0
	cp r24,r16
	cpc r25,r17
	brge .L986
	mov r29,r13
.L990:
	mov r24,r29
	ldi r25,0
	cp r24,r14
	cpc r25,r15
	brge .L991
	ldi r20,0
	mov r22,r28
	mov r24,r29
	call SceneSetTile
	subi r29,lo8(-(1))
	rjmp .L990
.L991:
	subi r28,lo8(-(1))
	rjmp .L987
.L986:
/* epilogue start */
	jmp KfuRestoreZero7
	.size	DrawBanner, .-DrawBanner
	.section	.text.DrawTileString,"ax",@progbits
.global	DrawTileString
	.type	DrawTileString, @function
DrawTileString:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	mov r17,r22
	mov r28,r24
	add r28,r18
	mov r29,r20
	sub r29,r24
.L993:
	mov r20,r29
	add r20,r24
	cp r24,r28
	breq .L995
	ldi r16,lo8(1)
	add r16,r24
	mov r22,r17
	call SceneSetTile
	mov r24,r16
	rjmp .L993
.L995:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	DrawTileString, .-DrawTileString
	.section	.data.kfu4_state
	.type	spriteShareBase, @object
	.size	spriteShareBase, 1
spriteShareBase:
	.zero	1
	.section	.text.BlendPackedSpan,"ax",@progbits
.global	BlendPackedSpan
	.type	BlendPackedSpan, @function
BlendPackedSpan:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  114 "../KungFu.c" 1
	push r2
	push r3
	push r4
	push r5
	push r7
	movw r2,r24
	movw r26,r22
	mov r4,r20
	mov r5,r21
	andi r21,15
	swap r20
	andi r20,7
	ldi r25,4
	sub r25,r20
	mov r7,r25
	.Lkfu_span_row: movw r30,r2
	sbrc r5,6
	rjmp .Lkfu_span_ram
	lpm r18,Z+
	lpm r19,Z+
	rjmp .Lkfu_span_loaded
	.Lkfu_span_ram: ld r18,Z+
	ld r19,Z+
.Lkfu_span_loaded: movw r2,r30
	sbrs r5,7
	rjmp 1f
	mov r23,r18
	mov r18,r19
	mov r19,r23
	swap r18
	mov r25,r18
	andi r18,204
	lsr r18
	lsr r18
	andi r25,51
	lsl r25
	lsl r25
	or r18,r25
	swap r19
	mov r25,r19
	andi r19,204
	lsr r19
	lsr r19
	andi r25,51
	lsl r25
	lsl r25
	or r19,r25
	1: sbrs r4,2
	rjmp 2f
	mov r18,r19
	clr r19
	2: sbrs r4,1
	rjmp 3f
	swap r18
	andi r18,240
	mov r25,r19
	swap r25
	andi r25,15
	or r18,r25
	swap r19
	andi r19,240
	3: sbrs r4,0
	rjmp 4f
	lsl r19
	rol r18
	lsl r19
	rol r18
	4: sbrs r4,3
	rjmp 5f
	lsr r18
	ror r19
	lsr r18
	ror r19
	5:
	mov r22,r18
	swap r22
	andi r22,15
	breq 7f
	mov r30,r22
	ori r30,lo8(spritePairs)
	ldi r31,hi8(spritePairs)
	ld r24,Z
	cpi r24,255
	brne 6f
	rcall SceneMixedPair
	6: st X,r24
	7: adiw r26,1
	cpi r20,1
	breq .Lkfu_span_next
	mov r22,r18
	andi r22,15
	breq 7f
	mov r30,r22
	ori r30,lo8(spritePairs)
	ldi r31,hi8(spritePairs)
	ld r24,Z
	cpi r24,255
	brne 6f
	rcall SceneMixedPair
	6: st X,r24
	7: adiw r26,1
	cpi r20,2
	breq .Lkfu_span_next
	mov r22,r19
	swap r22
	andi r22,15
	breq 7f
	mov r30,r22
	ori r30,lo8(spritePairs)
	ldi r31,hi8(spritePairs)
	ld r24,Z
	cpi r24,255
	brne 6f
	rcall SceneMixedPair
	6: st X,r24
	7: adiw r26,1
	cpi r20,3
	breq .Lkfu_span_next
	mov r22,r19
	andi r22,15
	breq 7f
	mov r30,r22
	ori r30,lo8(spritePairs)
	ldi r31,hi8(spritePairs)
	ld r24,Z
	cpi r24,255
	brne 6f
	rcall SceneMixedPair
	6: st X,r24
	7: adiw r26,1
	.Lkfu_span_next: add r26,r7
	adc r27,r1
	dec r21
	breq .Lkfu_span_done
	rjmp .Lkfu_span_row
	.Lkfu_span_done: pop r7
	pop r5
	pop r4
	pop r3
	pop r2
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	BlendPackedSpan, .-BlendPackedSpan
	.section	.text.WalkCell,"ax",@progbits
	.type	WalkCell, @function
WalkCell:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  8 "../walk_cell_avr.h" 1
	movw r30,r24
	lsl r30
	rol r31
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	ld r24,Z
	ldd r25,Z+1
	cpi r25,16
	brsh .Lcell_allocate
	lds r18,spriteShareBase
	tst r18
	breq .Lcell_return
	ldi r19,32
	mul r18,r19
	movw r18,r0
	clr __zero_reg__
	subi r18,lo8(-(ram_tiles))
	sbci r19,hi8(-(ram_tiles))
	cp r24,r18
	cpc r25,r19
	brsh .Lcell_return
.Lcell_allocate: lds r18,free_tile_index
	cpi r18,55
	brlo 1f
	clr r24
	clr r25
	ret
1: push r28
	push r29
	movw r28,r30
	ldi r19,32
	mul r18,r19
	movw r22,r0
	clr __zero_reg__
	subi r22,lo8(-(ram_tiles))
	sbci r23,hi8(-(ram_tiles))
	inc r18
	sts free_tile_index,r18
	cpi r25,16
	brlo 2f
	call CopyPackedTile
	rjmp 4f
2: movw r30,r24
	movw r26,r22
	ldi r18,4
3: .rept 8
	ld r0,Z+
	st X+,r0
	.endr
	dec r18
	brne 3b
4: ; Both copy paths leave X just after the new 32-byte tile.
	sbiw r26,32
	movw r24,r26
	st Y,r24
	std Y+1,r25
	pop r29
	pop r28
.Lcell_return: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	WalkCell, .-WalkCell
	.section	.text.SparsePatternRead,"ax",@progbits
	.type	SparsePatternRead, @function
SparsePatternRead:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  165 "../KungFu.c" 1
	ldi r18,16
	mul r24,r18
	movw r24,r0
	clr __zero_reg__
	subi r24,lo8(-(-1888))
	sbci r25,hi8(-(-1888))
	jmp SceneRead16
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	SparsePatternRead, .-SparsePatternRead
	.section	.text.BlitPackedTile,"ax",@progbits
	.type	BlitPackedTile, @function
BlitPackedTile:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  11 "../blit_packed_avr.h" 1
	movw r26,r20
	adiw r26,7
	ldi r25,1
	cpi r26,7
	cpc r27,r25
	brlo 1f
	ret
1: movw r26,r18
	adiw r26,7
	cpi r26,175
	cpc r27,__zero_reg__
	brlo 2f
	ret
2: push r2
	push r3
	push r4
	push r5
	push r6
	push r7
	push r8
	push r9
	push r10
	push r11
	push r12
	push r13
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
	movw r12,r20
	movw r14,r18
	bst r24,0
	clr r16
	bld r16,7
	mov r17,r22
	mov r30,r22
	clr r31
	sbrs r24,7
	rjmp .Lblit_other_bank
	subi r30,lo8(-(KfuHazardPatternMap))
	sbci r31,hi8(-(KfuHazardPatternMap))
	lpm r18,Z
	mov r30,r17
	lsr r30
	lsr r30
	lsr r30
	clr r31
	subi r30,lo8(-(KfuHazardPatternHigh))
	sbci r31,hi8(-(KfuHazardPatternHigh))
	lpm r19,Z
	mov r20,r17
	andi r20,7
	rjmp 4f
3: lsr r19
4: dec r20
	brpl 3b
	andi r19,1
	ldi r30,lo8(hazardTilePalettes)
	ldi r31,hi8(hazardTilePalettes)
	rjmp .Lblit_palette_selector
.Lblit_other_bank: clr r19
	sbrs r24,6
	rjmp .Lblit_player_bank
	subi r30,lo8(-(KfuEnemyPatternMap))
	sbci r31,hi8(-(KfuEnemyPatternMap))
	lpm r18,Z
	ldi r30,lo8(gripperTilePalettes)
	ldi r31,hi8(gripperTilePalettes)
.Lblit_palette_selector: mov r20,r17
	lsr r20
	add r30,r20
	adc r31,__zero_reg__
	lpm r20,Z
	sbrc r17,0
	swap r20
	andi r20,15
	lsl r20
	lsl r20
	clr r21
	subi r20,lo8(-(gripperPalettes))
	sbci r21,hi8(-(gripperPalettes))
	movw r6,r20
	rjmp .Lblit_pattern
.Lblit_player_bank: subi r30,lo8(-(KfuPlayerPatternMap))
	sbci r31,hi8(-(KfuPlayerPatternMap))
	lpm r18,Z
	ldi r20,lo8(playerPalette)
	ldi r21,hi8(playerPalette)
	movw r6,r20
.Lblit_pattern: clr r17
	tst r19
	brne .Lblit_extended
	mov r24,r18
	subi r24,173
	cpi r24,83
	brlo .Lblit_sparse
	mov r24,r18
	subi r24,29
	cpi r24,144
	brsh .Lblit_raw
	subi r24,lo8(-(101))
	rjmp .Lblit_cold
.Lblit_extended: movw r24,r18
	subi r24,lo8(267)
	sbci r25,hi8(267)
	brcc .Lblit_cold
	subi r18,lo8(83+144)
.Lblit_raw: ldi r20,16
	mul r18,r20
	movw r8,r0
	clr __zero_reg__
	ldi r20,lo8(KfuEnemyInterleaved)
	ldi r21,hi8(KfuEnemyInterleaved)
	add r8,r20
	adc r9,r21
	rjmp .Lblit_render
.Lblit_sparse: ldi r17,1
	rjmp .Lblit_buffer
.Lblit_cold: ldi r17,2
.Lblit_buffer: .rept 8
	rcall .+0
	.endr
	in r28,__SP_L__
	in r29,__SP_H__
	movw r22,r28
	subi r22,lo8(-1)
	sbci r23,hi8(-1)
	movw r8,r22
	ori r16,64
	cpi r17,1
	brne 5f
	call SparsePatternRead
	rjmp .Lblit_render
5: call ColdPatternRead
.Lblit_render: movw r24,r6
	call SceneSpritePalette
	movw r24,r8
	mov r22,r16
	movw r20,r12
	movw r18,r14
	movw r2,r24
	mov r8,r22
	mov r4,r20
	mov r5,r18
	ldi r24,7
	and r4,r24
	and r5,r24
	.rept 3
	asr r21
	ror r20
	asr r19
	ror r18
	.endr
	mov r6,r20
	mov r7,r18
	clr r9
.Lparts_row: mov r24,r7
	add r24,r9
	cpi r24,3
	brsh 5f
	rjmp .Lparts_next_row
5: cpi r24,21
	brlo 6f
	rjmp .Lparts_next_row
6:
	mov r18,r8
	andi r18,240
	mov r8,r18
	tst r9
	brne 1f
	clr r10
	mov r11,r5
	lsl r11
	lsl r11
	ldi r18,8
	sub r18,r5
	rjmp 2f
1: ldi r18,8
	sub r18,r5
	mov r10,r18
	lsl r10
	clr r11
	mov r18,r5
2: or r8,r18
	clr r12
.Lparts_column: mov r22,r6
	add r22,r12
	cpi r22,32
	brsh .Lparts_next_column
	mov r24,r7
	add r24,r9
	ldi r25,32
	mul r24,r25
	movw r24,r0
	clr __zero_reg__
	add r24,r22
	adc r25,__zero_reg__
	call WalkCell
	mov r18,r24
	or r18,r25
	breq .Lparts_next_column
	movw r22,r24
	add r22,r11
	adc r23,__zero_reg__
	tst r12
	brne 3f
	mov r18,r4
	lsr r18
	add r22,r18
	adc r23,__zero_reg__
	mov r18,r4
	andi r18,1
	ldi r20,9
	sub r20,r4
	add r20,r18
	lsr r20
	swap r20
	lsl r18
	lsl r18
	lsl r18
	or r20,r18
	rjmp 4f
3: mov r20,r4
	inc r20
	lsr r20
	swap r20
	ldi r18,8
	sub r18,r4
	or r20,r18
4: mov r21,r8
	movw r24,r2
	add r24,r10
	adc r25,__zero_reg__
	call BlendPackedSpan
.Lparts_next_column: tst r12
	brne .Lparts_next_row
	tst r4
	breq .Lparts_next_row
	inc r12
	rjmp .Lparts_column
.Lparts_next_row: tst r9
	brne .Lparts_done
	tst r5
	breq .Lparts_done
	inc r9
	rjmp .Lparts_row
.Lparts_done: 
	tst r17
	breq .Lblit_done
	.rept 16
	pop r0
	.endr
.Lblit_done: pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r14
	pop r13
	pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	pop r7
	pop r6
	pop r5
	pop r4
	pop r3
	pop r2
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	BlitPackedTile, .-BlitPackedTile
; The row has four packed source bytes. Expand pair writes so the hot path
; does not rotate the byte registers or dispatch a loop for each byte.
.macro KFU_WALK_PAIR advance=1
	breq .Lwalk_empty\@
	mov r30,r22
	ori r30,lo8(spritePairs)
	ldi r31,hi8(spritePairs)
	ld r24,Z
	cpi r24,255
	brne .Lwalk_store\@
	rcall SceneMixedPair
.Lwalk_store\@:
	st X,r24
.Lwalk_empty\@:
	.if \advance
	adiw r26,1
	dec r9
	brne .Lwalk_next\@
	ldi r23,4
	mov r9,r23
	ld r26,Y+
	ld r27,Y+
	or r26,r20
.Lwalk_next\@:
	.endif
.endm

.macro KFU_WALK_EVEN byte
	mov r22,\byte
	swap r22
	andi r22,15
	KFU_WALK_PAIR
	mov r22,\byte
	andi r22,15
	KFU_WALK_PAIR
.endm

.macro KFU_WALK_ODD byte
	; Keep the shifted byte in r18 across SceneMixedPair.
	mov r18,\byte
	lsr r18
	lsr r18
	mov r22,r18
	swap r22
	andi r22,3
	or r22,r10
	KFU_WALK_PAIR
	mov r22,r18
	andi r22,15
	KFU_WALK_PAIR
	mov r23,\byte
	lsl r23
	lsl r23
	andi r23,12
	mov r10,r23
.endm
	.section	.text.WalkMixedRow,"ax",@progbits
	.type	WalkMixedRow, @function
WalkMixedRow:
; Private row ABI (walking/falling only):
; r24:r25 and r22:r23 = source lanes, r20:r21 = VRAM cell,
; r18 = packed phase/row/face, r19 = row count.
; Clobbers r2-r5; both outer renderers save these once.
; r16/r17 stay live in the walking loop across this call.
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  393 "../KungFu.c" 1
	push r12
	push r13
	push r14
	push r15
	push r28
	push r29
	push r8
	push r9
	push r10
	movw r12,r22
	sub r12,r24
	sbc r13,r25
	movw r2,r24
	movw r4,r22
	mov r8,r18
	; Y is the next VRAM entry, preserved by SceneMixedPair.
	movw r28,r20
	lsl r28
	rol r29
	subi r28,lo8(-(vram))
	sbci r29,hi8(-(vram))
	.Lkfu_walk_row: ld r26,Y+
	ld r27,Y+
	; SceneMixedPair preserves r20, so keep the row offset across all pairs.
	mov r20,r8
	andi r20,28
	or r26,r20
	mov r25,r8
	swap r25
	lsr r25
	lsr r25
	andi r25,3
	or r26,r25
	ldi r23,4
	sub r23,r25
	mov r9,r23
	clr r10
	movw r30,r2
	lpm r14,Z+
	lpm r15,Z
	movw r30,r4
	lpm r5,Z+
	lpm r21,Z+
	movw r2,r30
	sbrs r8,0
	rjmp .Lkfu_walk_read_ready
	mov r18,r14
	mov r14,r15
	mov r15,r18
	mov r18,r5
	mov r5,r21
	mov r21,r18
	mov r18,r14
	swap r18
	mov r23,r18
	andi r23,51
	lsl r23
	lsl r23
	andi r18,204
	lsr r18
	lsr r18
	or r18,r23
	mov r14,r18
	mov r18,r15
	swap r18
	mov r23,r18
	andi r23,51
	lsl r23
	lsl r23
	andi r18,204
	lsr r18
	lsr r18
	or r18,r23
	mov r15,r18
	mov r18,r5
	swap r18
	mov r23,r18
	andi r23,51
	lsl r23
	lsl r23
	andi r18,204
	lsr r18
	lsr r18
	or r18,r23
	mov r5,r18
	mov r18,r21
	swap r18
	mov r23,r18
	andi r23,51
	lsl r23
	lsl r23
	andi r18,204
	lsr r18
	lsr r18
	or r18,r23
	mov r21,r18
	.Lkfu_walk_read_ready: sbrc r8,5
	rjmp .Lkfu_walk_odd
	KFU_WALK_EVEN r14
	KFU_WALK_EVEN r15
	KFU_WALK_EVEN r5
	KFU_WALK_EVEN r21
	rjmp .Lkfu_walk_done
	.Lkfu_walk_odd:
	KFU_WALK_ODD r14
	KFU_WALK_ODD r15
	KFU_WALK_ODD r5
	KFU_WALK_ODD r21
	mov r22,r10
	tst r22
	KFU_WALK_PAIR 0
	.Lkfu_walk_done: dec r19
	breq .Lkfu_walk_return
	movw r4,r2
	sub r2,r12
	sbc r3,r13
	sbiw r28,6
	cpi r20,28
	breq 9f
	ldi r23,4
	add r8,r23
	rjmp 10f
	9: ldi r23,225
	and r8,r23
	subi r28,lo8(-64)
	sbci r29,hi8(-64)
	10: rjmp .Lkfu_walk_row
	.Lkfu_walk_return: pop r10
	pop r9
	pop r8
	pop r29
	pop r28
	pop r15
	pop r14
	pop r13
	pop r12
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	WalkMixedRow, .-WalkMixedRow
	.section	.text.WalkPatternPair,"ax",@progbits
	.type	WalkPatternPair, @function
WalkPatternPair:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  9 "../walk_pattern_avr.h" 1
	ldi r30,lo8(KfuWalkPatterns)
	ldi r31,hi8(KfuWalkPatterns)
	add r30,r24
	adc r31,__zero_reg__
	lpm r20,Z+
	lpm r21,Z
	tst r22
	breq 1f
	mov r0,r20
	mov r20,r21
	mov r21,r0
1: ldi r18,16
	mul r20,r18
	movw r24,r0
	mul r21,r18
	movw r22,r0
	clr __zero_reg__
	ldi r18,lo8(KfuEnemyInterleaved)
	ldi r19,hi8(KfuEnemyInterleaved)
	add r24,r18
	adc r25,r19
	add r22,r18
	adc r23,r19
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	WalkPatternPair, .-WalkPatternPair
	.section	.text.DrawWalkingTiles,"ax",@progbits
	.type	DrawWalkingTiles, @function
DrawWalkingTiles:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  11 "../walking_tiles_avr.h" 1
	push r2
	push r3
	push r4
	push r5
	push r6
	push r7
	push r8
	push r9
	push r10
	push r11
	push r12
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
	mov r12,r24
	mov r28,r22
	ldi r29,2
	subi r28,160
	sbci r29,0
	ldi r24,lo8(gripperPalettes)
	ldi r25,hi8(gripperPalettes)
	call SceneSpritePalette
	sbrs r12,7
	rjmp 2f
	ldi r26,lo8(spritePairs)
	ldi r27,hi8(spritePairs)
	ldi r30,lo8(spriteBlueCodes)
	ldi r31,hi8(spriteBlueCodes)
	ldi r18,16
1: ld r0,Z+
	st X+,r0
	dec r18
	brne 1b
2: ldi r18,118
	mov r14,r18
	clr r15
	mov r24,r12
	andi r24,63
	lsl r24
	ldi r30,lo8(KfuWalkCoverage)
	ldi r31,hi8(KfuWalkCoverage)
	add r30,r24
	adc r31,__zero_reg__
	lpm r6,Z+
	lpm r7,Z
	.Lwalk_row: clr r17
.Lwalk_cell: sbrs r6,0
	rjmp 3f
	movw r24,r28
	add r24,r17
	adc r25,__zero_reg__
	call WalkCell
3: lsr r7
	ror r6
	inc r17
	cpi r17,3
	brlo .Lwalk_cell
	mov r24,r12
	swap r24
	andi r24,3
	ldi r18,10
	mul r24,r18
	mov r24,r0
	clr __zero_reg__
	mov r18,r15
	lsl r18
	add r24,r18
	mov r22,r12
	andi r22,1
	call WalkPatternPair
	movw r8,r24
	movw r10,r22
	clr r16
	.Lwalk_y: ldi r17,8
	sub r17,r16
	sbrs r12,7
	rjmp .Lwalk_emit
	ldi r18,4
	cp r15,r18
	brlo .Lwalk_emit
	mov r18,r15
	subi r18,3
	swap r18
	lsl r18
	mov r19,r16
	lsl r19
	lsl r19
	add r18,r19
	ldi r30,lo8(playerBgTiles)
	ldi r31,hi8(playerBgTiles)
	add r30,r18
	adc r31,__zero_reg__
	lpm r19,Z
	cp r19,r14
	breq .Lwalk_batch
	mov r14,r19
	movw r20,r30
	ldi r30,lo8(KfuGripperFloorPairs)
	ldi r31,hi8(KfuGripperFloorPairs)
	tst r19
	breq 5f
	adiw r30,16
5: ldi r26,lo8(spritePairs)
	ldi r27,hi8(spritePairs)
	ldi r18,16
6: lpm r0,Z+
	st X+,r0
	dec r18
	brne 6b
	movw r30,r20
	.Lwalk_batch: ldi r17,1
7: mov r18,r16
	add r18,r17
	cpi r18,8
	brsh .Lwalk_emit
	adiw r30,4
	lpm r18,Z
	cp r18,r14
	brne .Lwalk_emit
	inc r17
	rjmp 7b
	.Lwalk_emit: mov r24,r16
	lsl r24
	clr r25
	add r24,r8
	adc r25,r9
	mov r22,r16
	lsl r22
	clr r23
	add r22,r10
	adc r23,r11
	movw r20,r28
	mov r18,r12
	andi r18,14
	swap r18
	sbrc r12,0
	ori r18,1
	mov r19,r16
	lsl r19
	lsl r19
	or r18,r19
	mov r19,r17
	call WalkMixedRow
	add r16,r17
	cpi r16,8
	brsh 8f
	rjmp .Lwalk_y
8: adiw r28,32
	inc r15
	ldi r18,5
	cp r15,r18
	brsh 9f
	rjmp .Lwalk_row
9: sbrc r12,7
	call SceneMarkTransparentPairs
	pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r14
	pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	pop r7
	pop r6
	pop r5
	pop r4
	pop r3
	pop r2
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	DrawWalkingTiles, .-DrawWalkingTiles
	.section	.text.DrawFallingTiles,"ax",@progbits
	.type	DrawFallingTiles, @function
DrawFallingTiles:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  9 "../falling_tiles_avr.h" 1
	push r2
	push r3
	push r4
	push r5
	push r12
	push r13
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
	mov r12,r24
	mov r13,r22
	mov r14,r20
	clr r15
	ldi r24,lo8(gripperPalettes)
	ldi r25,hi8(gripperPalettes)
	call SceneSpritePalette
	.Lfall_row: ldi r18,3
	cp r15,r18
	brne 1f
	sbrc r12,0
	inc r13
	sbrs r12,0
	dec r13
1:
	ldi r18,168
	cp r14,r18
	brlo 3f
	rjmp .Lfall_done
3: mov r28,r14
	andi r28,248
	clr r29
	lsl r28
	rol r29
	lsl r28
	rol r29
	add r28,r13
	adc r29,__zero_reg__
	tst r15
	breq 4f
	ldi r18,3
	cp r15,r18
	breq 4f
	mov r18,r14
	andi r18,7
	brne 5f
4: rcall .Lfall_cells
5: ldi r17,168
	sub r17,r14
	cpi r17,9
	brlo 6f
	ldi r17,8
6: mov r18,r14
	andi r18,7
	add r18,r17
	cpi r18,9
	brlo 7f
	adiw r28,32
	push r17
	rcall .Lfall_cells
	pop r17
	sbiw r28,32
7: mov r24,r15
	lsl r24
	subi r24,lo8(-30)
	mov r22,r12
	andi r22,1
	call WalkPatternPair
	movw r20,r28
	mov r18,r12
	andi r18,14
	swap r18
	sbrc r12,0
	ori r18,1
	mov r19,r14
	andi r19,7
	lsl r19
	lsl r19
	or r18,r19
	mov r19,r17
	call WalkMixedRow
	ldi r18,8
	add r14,r18
	inc r15
	ldi r18,4
	cp r15,r18
	brsh .Lfall_done
	rjmp .Lfall_row
	.Lfall_done: pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r14
	pop r13
	pop r12
	pop r5
	pop r4
	pop r3
	pop r2
	ret
	.Lfall_cells: ldi r16,2
	mov r18,r12
	andi r18,14
	breq 8f
	inc r16
8: clr r17
9: movw r24,r28
	add r24,r17
	adc r25,__zero_reg__
	call WalkCell
	inc r17
	cp r17,r16
	brlo 9b
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	DrawFallingTiles, .-DrawFallingTiles
; Identical register ABI: call the packed blitter directly, without a wrapper.
.global BlitSpriteRaw
.set BlitSpriteRaw,BlitPackedTile
	.section	.text.Pressed,"ax",@progbits
	.type	Pressed, @function
Pressed:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r20,oldPadState
	lds r21,oldPadState+1
	and r20,r24
	and r21,r25
	or r20,r21
	brne .L1008
	lds r18,padState
	lds r19,padState+1
	and r18,r24
	and r19,r25
	ldi r24,lo8(1)
	or r18,r19
	brne .L1006
.L1008:
	ldi r24,0
.L1006:
	andi r24,lo8(1)
	ret
	.size	Pressed, .-Pressed
	.section	.text.UpdatePads,"ax",@progbits
	.type	UpdatePads, @function
UpdatePads:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r24,padState
	lds r25,padState+1
	sts oldPadState+1,r25
	sts oldPadState,r24
	ldi r24,0
	call ReadJoypad
	sts padState+1,r25
	sts padState,r24
	ldi r24,lo8(1)
	call ReadJoypad
	sts secondPad+1,r25
	sts secondPad,r24
	ret
	.size	UpdatePads, .-UpdatePads
	.section	.text.GameOver,"ax",@progbits
.global	GameOver
	.type	GameOver, @function
GameOver:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	ldi r22,lo8(4)
	ldi r24,0
	call AudioRequest
	ldi r18,lo8(3)
	ldi r20,lo8(20)
	ldi r22,lo8(12)
	ldi r24,lo8(6)
	call DrawBanner
	ldi r24,lo8(1)
	call WaitAudioVsync
	ldi r28,lo8(-116)
	ldi r29,lo8(1)
.L1011:
	ldi r24,lo8(1)
	call WaitAudioVsync
	sbiw r28,1
	brne .L1011
	ldi r24,0
	call SetVRAM
	ldi r22,lo8(-29)
	ldi r24,0
	call FillRamTile
	ldi r24,lo8(23)
	call WaitAudioVsync
	ldi r22,0
	ldi r24,0
	call FillRamTile
	ldi r24,lo8(2)
	call WaitAudioVsync
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	GameOver, .-GameOver
.global	turnFlags
	.section	.data.turnFlags,"aw",@progbits
	.type	turnFlags, @object
	.size	turnFlags, 1
turnFlags:
	.zero	1
	.section	.text.InitTurns,"ax",@progbits
	.type	InitTurns, @function
InitTurns:
	ldi r26,lo8(16)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 4) * 2)
1:
/* prologue: function */
/* frame size = 16 */
/* stack size = 20 */
.L__stack_usage = 20
	movw r16,r28
	subi r16,-1
	sbci r17,-1
	ldi r24,lo8(16)
	movw r30,r16
	0:
	st Z+,__zero_reg__
	dec r24
	brne 0b
	movw r24,r28
	adiw r24,8
	call SessionStart
	ldi r22,lo8(1)
	movw r24,r16
	call TurnIO
/* epilogue start */
	adiw r28,16
	ldi r30, lo8(4)
	jmp __epilogue_restores__ + ((18 - 4) * 2)
	.size	InitTurns, .-InitTurns
	.section	.text.SwitchTurn,"ax",@progbits
	.type	SwitchTurn, @function
SwitchTurn:
	ldi r26,lo8(37)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 3) * 2)
1:
/* prologue: function */
/* frame size = 37 */
/* stack size = 40 */
.L__stack_usage = 40
	lds r25,turnFlags
	sbrc r25,1
	rjmp .L1015
.L1017:
	ldi r24,0
	rjmp .L1016
.L1015:
	mov r17,r24
	ldi r22,0
	movw r24,r28
	adiw r24,22
	call TurnIO
	ldd r24,Y+32
	tst r24
	breq .L1017
	tst r17
	breq .L1022
	ldi r22,0
	movw r24,r28
	adiw r24,1
	call ScoreIO
	movw r26,r28
	adiw r26,22
	ldi r24,0
	ldi r25,0
.L1021:
	cpi r24,lo8(7)
	brsh .L1018
	ldi r30,lo8(1)
	ldi r31,0
	add r30,r28
	adc r31,r29
	add r30,r24
	adc r31,r25
	rjmp .L1019
.L1018:
	cpi r24,lo8(12)
	brsh .L1020
	movw r30,r24
	subi r30,lo8(-(session-7))
	sbci r31,hi8(-(session-7))
	rjmp .L1019
.L1020:
	cpi r24,lo8(12)
	breq .L1023
	ldi r30,lo8(gameSelection)
	ldi r31,hi8(gameSelection)
	rjmp .L1019
.L1023:
	ldi r30,lo8(dragonCount)
	ldi r31,hi8(dragonCount)
.L1019:
	ld r18,Z
	ld r19,X
	st Z,r19
	st X+,r18
	adiw r24,1
	cpi r24,14
	cpc r25,__zero_reg__
	brne .L1021
	ldi r22,lo8(1)
	movw r24,r28
	adiw r24,22
	call TurnIO
	ldi r22,lo8(1)
	movw r24,r28
	adiw r24,1
	call ScoreIO
	lds r25,turnFlags
	ldi r24,lo8(1)
	eor r24,r25
	sts turnFlags,r24
.L1022:
	ldi r24,lo8(1)
.L1016:
/* epilogue start */
	adiw r28,37
	ldi r30, lo8(3)
	jmp __epilogue_restores__ + ((18 - 3) * 2)
	.size	SwitchTurn, .-SwitchTurn
	.section	.text.DrawTitleMap,"ax",@progbits
	.type	DrawTitleMap, @function
DrawTitleMap:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	ldi r16,lo8(vram)
	ldi r17,hi8(vram)
	ldi r28,lo8(-48)
	ldi r29,lo8(-29)
.L1031:
	movw r22,r28
	ldi r24,lo8(1)
	call SpiRamReadU16
	sbrs r25,7
	rjmp .L1029
	ldi r18,lo8(titleTiles-32768)
	ldi r19,hi8(titleTiles-32768)
	rjmp .L1030
.L1029:
	ldi r18,lo8(ram_tiles)
	ldi r19,hi8(ram_tiles)
.L1030:
	add r24,r18
	adc r25,r19
	movw r30,r16
	st Z+,r24
	st Z+,r25
	movw r16,r30
	adiw r28,2
	cpi r28,80
	ldi r31,-23
	cpc r29,r31
	brne .L1031
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	DrawTitleMap, .-DrawTitleMap
	.section	.text.Title,"ax",@progbits
	.type	Title, @function
Title:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	mov r28,r24
	call AudioStop
	sts turnFlags,__zero_reg__
	ldi r22,0
	ldi r24,lo8(38)
	call SetRenderingParameters
	call RestoreBackground
	ldi r24,lo8(titleTiles)
	ldi r25,hi8(titleTiles)
	call SceneSetTable
	tst r28
	breq .L1034
	ldi r24,0
	call SetVRAM
	ldi r22,lo8(82)
	ldi r24,0
	call FillRamTile
	ldi r22,lo8(-80)
	ldi r24,lo8(38)
	call SetRenderingParameters
	ldi r24,lo8(7)
	call WaitAudioVsync
	ldi r22,0
	ldi r24,0
	call FillRamTile
	ldi r24,lo8(2)
	call WaitAudioVsync
.L1034:
	ldi r22,0
	ldi r24,lo8(38)
	call SetRenderingParameters
	ldi r18,0
	ldi r19,lo8(1)
	ldi r20,lo8(kfu4_palette)
	ldi r21,hi8(kfu4_palette)
	ldi r22,lo8(-23)
	ldi r23,lo8(-66)
	ldi r24,lo8(1)
	call SpiRamReadInto
	ldi r18,lo8(-64)
	ldi r19,lo8(6)
	ldi r20,lo8(ram_tiles)
	ldi r21,hi8(ram_tiles)
	ldi r22,lo8(-23)
	ldi r23,lo8(-65)
	ldi r24,lo8(1)
	call SpiRamReadInto
	sts pairLast,__zero_reg__
	sts spritePalette+1,__zero_reg__
	sts spritePalette,__zero_reg__
	call DrawTitleMap
	sts gameSelection,__zero_reg__
	ldi r22,lo8(22)
	ldi r24,lo8(12)
	call TitleSetTile.constprop.5
	ldi r22,lo8(-80)
	ldi r24,lo8(38)
	call SetRenderingParameters
.L1042:
	ldi r28,lo8(104)
	ldi r29,lo8(2)
.L1035:
	ldi r24,lo8(1)
	call WaitAudioVsync
	call UpdatePads
	ldi r24,lo8(52)
	ldi r25,0
	call Pressed
	tst r24
	breq .L1036
	lds r24,gameSelection
	lsl r24
	ldi r22,lo8(3)
	subi r24,lo8(-(12))
	call TitleSetTile.constprop.5
	ldi r24,lo8(16)
	ldi r25,0
	call Pressed
	cpse r24,__zero_reg__
	rjmp .L1041
	ldi r25,lo8(1)
	rjmp .L1037
.L1041:
	ldi r25,lo8(3)
.L1037:
	lds r24,gameSelection
	add r24,r25
	andi r24,lo8(3)
	sts gameSelection,r24
	lsl r24
	ldi r22,lo8(22)
	subi r24,lo8(-(12))
	call TitleSetTile.constprop.5
.L1036:
	ldi r24,lo8(8)
	ldi r25,0
	call Pressed
	tst r24
	breq .L1038
	ldi r24,lo8(1)
	call WaitAudioVsync
	ldi r28,0
	rjmp .L1039
.L1038:
	lds r24,padState
	lds r25,padState+1
	or r24,r25
	brne .L1042
	sbiw r28,1
	brne .L1035
	ldi r28,lo8(1)
.L1039:
	ldi r24,0
	call SetVRAM
	ldi r22,0
	ldi r24,0
	call FillRamTile
	ldi r24,lo8(22)
	call WaitAudioVsync
	ldi r22,lo8(-29)
	ldi r24,0
	call FillRamTile
	ldi r24,lo8(14)
	call WaitAudioVsync
	ldi r24,lo8(stageTiles)
	ldi r25,hi8(stageTiles)
	call SceneSetTable
	mov r24,r28
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	Title, .-Title
	.section	.text.FloorIntro,"ax",@progbits
.global	FloorIntro
	.type	FloorIntro, @function
FloorIntro:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r18,lo8(1)
	ldi r20,lo8(18)
	ldi r22,lo8(12)
	ldi r24,lo8(6)
	call DrawBanner
	ldi r22,lo8(8)
	ldi r24,0
	call AudioRequest
	ldi r24,lo8(120)
	call WaitAudioVsync
	ldi r18,lo8(1)
	ldi r20,lo8(18)
	ldi r22,lo8(12)
	ldi r24,lo8(6)
	call DrawBanner
	ldi r24,lo8(81)
	jmp WaitAudioVsync
	.size	FloorIntro, .-FloorIntro
	.section	.text.TimeOver,"ax",@progbits
.global	TimeOver
	.type	TimeOver, @function
TimeOver:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r24,0
	call AudioDefeat
	ldi r24,lo8(1)
	call WaitAudioVsync
	ldi r18,lo8(1)
	ldi r20,lo8(10)
	ldi r22,lo8(13)
	ldi r24,lo8(6)
	call DrawBanner
	ldi r24,lo8(-86)
	jmp WaitAudioVsync
	.size	TimeOver, .-TimeOver
	.section	.text.WalkingCellsPlain,"ax",@progbits
	.type	WalkingCellsPlain, @function
WalkingCellsPlain:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  10 "../walk_map_avr.h" 1
	tst r22
	breq .Lmap_plain_true
	mov r30,r24
	clr r31
	lsl r30
	rol r31
	subi r30,lo8(-(vram+704))
	sbci r31,hi8(-(vram+704))
	mov r26,r22
	lsl r26
	neg r26
	subi r26,lo8(-64)
	lds r20,middle_tile_table
	lds r21,middle_tile_table+1
	ldi r18,5
	.Lmap_plain_row: mov r23,r22
.Lmap_plain_cell: ld r24,Z+
	ld r25,Z+
	cp r24,r20
	cpc r25,r21
	breq 1f
	clr r24
	ret
1: dec r23
	brne .Lmap_plain_cell
	dec r18
	breq .Lmap_plain_true
	cpi r18,2
	brsh 2f
	subi r20,lo8(-32)
	sbci r21,hi8(-32)
2: add r30,r26
	adc r31,__zero_reg__
	rjmp .Lmap_plain_row
.Lmap_plain_true: ldi r24,1
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	WalkingCellsPlain, .-WalkingCellsPlain
	.section	.text.CopyWalkingCells,"ax",@progbits
	.type	CopyWalkingCells, @function
CopyWalkingCells:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  22 "../walk_map_avr.h" 1
	tst r20
	breq 3f
	mov r30,r24
	clr r31
	lsl r30
	rol r31
	subi r30,lo8(-(vram+704))
	sbci r31,hi8(-(vram+704))
	mov r26,r22
	clr r27
	lsl r26
	rol r27
	subi r26,lo8(-(vram+704))
	sbci r27,hi8(-(vram+704))
	lsl r20
	ldi r19,64
	sub r19,r20
	ldi r18,5
1: mov r21,r20
2: ld r0,X+
	st Z+,r0
	dec r21
	brne 2b
	add r26,r19
	adc r27,__zero_reg__
	add r30,r19
	adc r31,__zero_reg__
	dec r18
	brne 1b
3: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	CopyWalkingCells, .-CopyWalkingCells
	.section	.text.DrawActorTiles,"ax",@progbits
	.type	DrawActorTiles, @function
DrawActorTiles:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  12 "../actor_tiles_avr.h" 1
	push r8
	push r9
	push r10
	push r11
	push r12
	push r13
	push r14
	push r15
	push r28
	push r29
	movw r28,r24
	movw r12,r18
	movw r14,r16
	ldi r18,64
	or r18,r20
	cpi r22,35
	brlo 1f
	ori r18,128
	1: cpi r22,15
	brne 2f
	ori r18,2
	2: mov r8,r18
	ldi r18,6
	mov r10,r18
	.Lactor_row: ldi r30,6
	sub r30,r10
	lsr r30
	ldi r31,0
	subi r30,lo8(-(spriteFrameInfo))
	sbci r31,hi8(-(spriteFrameInfo))
	ld r18,Z
	sbrs r10,0
	rjmp 3f
	swap r18
	3: andi r18,15
	sbrs r8,0
	rjmp 4f
	ldi r30,lo8(KfuReverseNibble)
	ldi r31,hi8(KfuReverseNibble)
	add r30,r18
	adc r31,__zero_reg__
	lpm r18,Z
	lsl r18
	4: sbrs r8,1
	rjmp 5f
	ldi r19,1
	cp r10,r19
	brne 5f
	ldi r18,28
	sbrc r8,0
	ldi r18,7
	5: mov r11,r18
	clr r9
	.Lactor_col: tst r11
	breq .Lactor_next
	sbrs r11,0
	rjmp .Lactor_skip
	mov r18,r9
	sbrs r8,0
	rjmp 6f
	ldi r18,4
	sub r18,r9
	6: movw r30,r28
	add r30,r18
	adc r31,__zero_reg__
	ld r22,Z
	mov r20,r9
	lsl r20
	lsl r20
	lsl r20
	clr r21
	add r20,r12
	adc r21,r13
	movw r18,r14
	mov r24,r8
	andi r24,253
	call BlitSpriteRaw
	.Lactor_skip: inc r9
	lsr r11
	rjmp .Lactor_col
	.Lactor_next: adiw r28,5
	ldi r18,8
	add r14,r18
	adc r15,__zero_reg__
	dec r10
	breq .Lactor_done
	rjmp .Lactor_row
	.Lactor_done:
	pop r29
	pop r28
	pop r15
	pop r14
	pop r13
	pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	DrawActorTiles, .-DrawActorTiles
	.section	.text.GripperTop,"ax",@progbits
	.type	GripperTop, @function
GripperTop:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  16 "../actor_position_avr.h" 1
	movw r30,r24
	ldd r18,Z+2
	ldd r19,Z+6
	ldd r20,Z+8
	cpi r18,11
	breq .Lpos_absolute
	mov r24,r19
	subi r24,5
	cpi r24,5
	brlo .Lpos_absolute
	cpi r19,13
	breq .Lpos_absolute
	cpi r19,14
	breq .Lpos_absolute
	cpi r19,17
	brne 1f
.Lpos_absolute: mov r24,r20
	clr r25
	sbiw r24,55
	ret
1: ldi r24,80
	clr r25
	cpi r19,3
	brne .Lpos_humanoid
	sub r24,r20
	sbc r25,__zero_reg__
	cpi r20,72
	brne .Lpos_ret
	ldd r21,Z+5
	cpi r21,2
	brne .Lpos_ret
	sbiw r24,8
	ret
	.Lpos_humanoid: cpi r18,3
	brne 2f
	clr r21
	sbrc r20,7
	dec r21
	add r24,r20
	adc r25,r21
	ret
2: cpi r19,16
	breq .Lpos_subtract
	cpi r19,10
	brne .Lpos_ret
	cpi r18,1
	breq 3f
	cpi r18,10
	brne .Lpos_ret
3: ldd r21,Z+3
	sbrs r21,6
	ret
	lsr r20
	andi r20,63
	.Lpos_subtract: sub r24,r20
	sbc r25,__zero_reg__
.Lpos_ret: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	GripperTop, .-GripperTop
	.section	.text.GripperLeftAt,"ax",@progbits
	.type	GripperLeftAt, @function
GripperLeftAt:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  29 "../actor_position_avr.h" 1
	movw r30,r24
	lds r18,spriteFrameInfo+3
	ldd r19,Z+6
	cpi r19,3
	brne 1f
	ldd r19,Z+8
	cpi r19,72
	brne 1f
	ldd r19,Z+5
	cpi r19,2
	brne 1f
	subi r18,lo8(-8)
1: ldd r19,Z+4
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	sub r24,r22
	sbc r25,r23
	tst r19
	brne 2f
	sub r24,r18
	sbc r25,__zero_reg__
	ret
2: add r24,r18
	adc r25,__zero_reg__
	sbiw r24,40
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	GripperLeftAt, .-GripperLeftAt
	.section	.text.GripperTileCost,"ax",@progbits
	.type	GripperTileCost, @function
GripperTileCost:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  12 "../tile_cost_avr.h" 1
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	movw r16,r22
	call GripperFrame
	push r24
	movw r22,r16
	movw r24,r28
	call GripperLeftAt
	movw r16,r24
	movw r24,r28
	call GripperTop
	movw r20,r24
	movw r22,r16
	pop r18
	ldd r19,Y+4
	mov r26,r22
	andi r26,7
	breq 1f
	ldi r26,1
1: mov r24,r20
	andi r24,7
	breq 2f
	ori r26,2
2: movw r28,r22
	movw r16,r20
	.rept 3
	asr r29
	ror r28
	asr r17
	ror r16
	.endr
	lds r22,spriteShareBase
	ldi r23,32
	mul r22,r23
	movw r14,r0
	clr __zero_reg__
	ldi r30,lo8(ram_tiles)
	ldi r31,hi8(ram_tiles)
	add r14,r30
	adc r15,r31
	clr r20
	clr r21
	clr r27
	.Lcost_row: clr r22
	cpi r21,6
	brsh 3f
	mov r30,r21
	lsr r30
	clr r31
	subi r30,lo8(-(spriteFrameInfo))
	sbci r31,hi8(-(spriteFrameInfo))
	ld r22,Z
	sbrc r21,0
	swap r22
	andi r22,15
3: tst r19
	breq 4f
	ldi r30,lo8(KfuReverseNibble)
	ldi r31,hi8(KfuReverseNibble)
	add r30,r22
	adc r31,__zero_reg__
	lpm r22,Z
	lsl r22
4: cpi r18,15
	brne 5f
	cpi r21,5
	brne 5f
	ldi r22,28
	tst r19
	breq 5f
	ldi r22,7
5: mov r23,r22
	sbrc r26,1
	or r23,r20
	mov r20,r22
	sbrs r26,0
	rjmp 6f
	mov r24,r23
	lsl r24
	or r23,r24
6: tst r23
	breq .Lcost_next_row
	cpi r16,21
	cpc r17,__zero_reg__
	brsh .Lcost_next_row
	ldi r22,64
	mul r16,r22
	movw r24,r0
	clr __zero_reg__
	movw r30,r28
	lsl r30
	rol r31
	add r30,r24
	adc r31,r25
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	movw r24,r28
	.Lcost_column: sbrs r23,0
	rjmp .Lcost_next_column
	cpi r24,32
	cpc r25,__zero_reg__
	brsh .Lcost_next_column
	ld r0,Z
	ldd r22,Z+1
	cpi r22,16
	brsh 7f
	cp r0,r14
	cpc r22,r15
	brsh .Lcost_next_column
7: inc r27
.Lcost_next_column: adiw r24,1
	adiw r30,2
	lsr r23
	brne .Lcost_column
	.Lcost_next_row: subi r16,lo8(-1)
	sbci r17,hi8(-1)
	inc r21
	cpi r21,6
	brlo 8f
	brne .Lcost_done
	sbrs r26,1
	rjmp .Lcost_done
8: rjmp .Lcost_row
.Lcost_done: mov r24,r27
	pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r14
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	GripperTileCost, .-GripperTileCost
	.section	.text.WalkingTileCost,"ax",@progbits
	.type	WalkingTileCost, @function
WalkingTileCost:
	push r16
	push r17
	push r28
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	andi r24,lo8(63)
	mov r30,r24
	ldi r31,0
	lsl r30
	rol r31
	subi r30,lo8(-(KfuWalkCoverage))
	sbci r31,hi8(-(KfuWalkCoverage))
/* #APP */
 ;  113 "../gripper_render.h" 1
	lpm r18, Z+
	lpm r19, Z
	
 ;  0 "" 2
/* #NOAPP */
	lds r20,spriteShareBase
	ldi r24,lo8(32)
	mul r20,r24
	movw r20,r0
	clr __zero_reg__
	subi r20,lo8(-(ram_tiles))
	sbci r21,hi8(-(ram_tiles))
	ldi r23,0
	lsl r22
	rol r23
	ldi r26,0
	ldi r27,0
	ldi r24,0
	subi r22,64
	sbci r23,-3
.L1058:
	movw r30,r22
	add r30,r26
	adc r31,r27
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	ldi r28,lo8(3)
.L1062:
	sbrs r18,0
	rjmp .L1059
	ld r16,Z
	ldd r17,Z+1
	cp r16,__zero_reg__
	ldi r25,16
	cpc r17,r25
	brsh .L1064
	ldi r25,lo8(1)
	cp r16,r20
	cpc r17,r21
	brlo .L1060
	ldi r25,0
	rjmp .L1060
.L1064:
	ldi r25,lo8(1)
.L1060:
	sbrc r25,0
	subi r24,lo8(-(1))
.L1059:
	lsr r19
	ror r18
	subi r28,lo8(-(-1))
	adiw r30,2
	cpse r28,__zero_reg__
	rjmp .L1062
	subi r26,-64
	sbci r27,-1
	cpi r26,64
	ldi r25,1
	cpc r27,r25
	brne .L1058
/* epilogue start */
	pop r28
	pop r17
	pop r16
	ret
	.size	WalkingTileCost, .-WalkingTileCost
	.section	.text.DrawDragonEffects,"ax",@progbits
	.type	DrawDragonEffects, @function
DrawDragonEffects:
	KFU_SAVE_ZERO 14
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 14 */
.L__stack_usage = 14
	movw r30,r24
	ldd r14,Z+5
	tst r14
	brne .+2
	rjmp .L1072
	movw r28,r22
	movw r16,r24
	ldd r24,Z+7
	andi r24,lo8(7)
	mov r15,r24
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	movw r10,r24
	sub r10,r28
	sbc r11,r29
	movw r30,r16
	ldd r28,Z+8
	ldi r29,0
	ldi r31,lo8(3)
	cpse r15,r31
	rjmp .L1074
	sbiw r28,50
	ldi r25,lo8(dragonFireTiles)
	mov r12,r25
	ldi r25,hi8(dragonFireTiles)
	mov r13,r25
	ldi r18,lo8(-8)
	mov r6,r18
	clr r7
	dec r7
.L1075:
	movw r8,r12
	ldi r24,lo8(32)
	mov r14,r24
	mov r15,__zero_reg__
.L1079:
	movw r30,r16
	ldd r25,Z+4
	tst r25
	breq .L1076
	movw r20,r14
	rjmp .L1077
.L1076:
	movw r20,r6
	sub r20,r14
	sbc r21,r15
.L1077:
	movw r30,r8
/* #APP */
 ;  142 "../gripper_render.h" 1
	lpm r22, Z
	
 ;  0 "" 2
/* #NOAPP */
	add r20,r10
	adc r21,r11
	ldi r24,lo8(1)
	cpse r25,__zero_reg__
	rjmp .L1078
	ldi r24,0
.L1078:
	movw r18,r28
	ori r24,lo8(-64)
	call BlitSpriteRaw
	ldi r31,8
	sub r14,r31
	sbc r15,__zero_reg__
	ldi r24,2
	add r8,r24
	adc r9,__zero_reg__
	cp r14,__zero_reg__
	cpc r15,__zero_reg__
	brne .L1079
	adiw r28,8
	ldi r30,-1
	sub r12,r30
	sbc r13,r30
	ldi r31,lo8(dragonFireTiles+2)
	cp r12,r31
	ldi r31,hi8(dragonFireTiles+2)
	cpc r13,r31
	brne .+2
	rjmp .L1072
	rjmp .L1075
.L1074:
	ldi r24,lo8(5)
	cpse r15,r24
	rjmp .L1081
	ldi r30,lo8(7)
	rjmp .L1088
.L1081:
	ldi r30,lo8(13)
.L1088:
	sub r30,r14
	ldi r31,0
	subi r30,lo8(-(dragonEffectOffsets))
	sbci r31,hi8(-(dragonEffectOffsets))
/* #APP */
 ;  146 "../gripper_render.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	mov r24,r30
	ldi r25,0
	movw r16,r24
	subi r16,lo8(-(dragonEffects))
	sbci r17,hi8(-(dragonEffects))
	movw r30,r16
/* #APP */
 ;  147 "../gripper_render.h" 1
	lpm r15, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r30,r24
	subi r30,lo8(-(dragonEffects+1))
	sbci r31,hi8(-(dragonEffects+1))
/* #APP */
 ;  147 "../gripper_render.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	sbiw r28,55
	add r28,r24
	adc r29,__zero_reg__
	subi r16,-2
	sbci r17,-1
	movw r12,r10
	ldi r31,8
	sub r12,r31
	sbc r13,__zero_reg__
.L1083:
	tst r15
	breq .L1072
	movw r30,r16
/* #APP */
 ;  149 "../gripper_render.h" 1
	lpm r14, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r18,r28
	movw r20,r12
	mov r22,r14
	ldi r24,lo8(-64)
	call BlitSpriteRaw
	movw r18,r28
	movw r20,r10
	mov r22,r14
	ldi r24,lo8(-63)
	call BlitSpriteRaw
	adiw r28,8
	dec r15
	subi r16,-1
	sbci r17,-1
	rjmp .L1083
.L1072:
/* epilogue start */
	jmp KfuRestoreZero14
	.size	DrawDragonEffects, .-DrawDragonEffects
	.section	.text.DrawMothLamps,"ax",@progbits
	.type	DrawMothLamps, @function
DrawMothLamps:
	KFU_SAVE_ZERO 15
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 15 */
.L__stack_usage = 15
	lds r18,playerFloor
	cpi r18,lo8(3)
	breq .+2
	rjmp .L1089
	ldi r18,lo8(mothLampPositions)
	mov r14,r18
	ldi r18,hi8(mothLampPositions)
	mov r15,r18
	ldi r16,lo8(mothLampHeights)
	ldi r17,hi8(mothLampHeights)
	ldi r19,lo8(4)
	mov r5,r19
	ldi r18,lo8(-6)
	ldi r19,lo8(-1)
	movw r6,r18
	sub r6,r24
	sbc r7,r25
.L1091:
	movw r30,r14
/* #APP */
 ;  161 "../gripper_render.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r12,r6
	ldi r31,lo8(8)
	mul r24,r31
	add r12,r0
	adc r13,r1
	clr __zero_reg__
	movw r30,r16
/* #APP */
 ;  162 "../gripper_render.h" 1
	lpm r28, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r29,0
	movw r8,r28
	ldi r31,55
	sub r8,r31
	sbc r9,__zero_reg__
	movw r18,r8
	movw r20,r12
	ldi r22,lo8(105)
	ldi r24,0
	call BlitSpriteRaw
	movw r10,r12
	ldi r24,4
	add r10,r24
	adc r11,__zero_reg__
	movw r18,r8
	movw r20,r10
	ldi r22,lo8(105)
	ldi r24,lo8(1)
	call BlitSpriteRaw
	sbiw r28,50
	movw r18,r28
	movw r20,r12
	ldi r22,lo8(106)
	ldi r24,0
	call BlitSpriteRaw
	movw r18,r28
	movw r20,r10
	ldi r22,lo8(106)
	ldi r24,lo8(1)
	call BlitSpriteRaw
	dec r5
	ldi r25,-1
	sub r14,r25
	sbc r15,r25
	subi r16,-1
	sbci r17,-1
	cpse r5,__zero_reg__
	rjmp .L1091
.L1089:
/* epilogue start */
	jmp KfuRestoreZero15
	.size	DrawMothLamps, .-DrawMothLamps
	.section	.text.DrawGrippers,"ax",@progbits
	.type	DrawGrippers, @function
DrawGrippers:
	ldi r26,lo8(10)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 18) * 2)
1:
/* prologue: function */
/* frame size = 10 */
/* stack size = 28 */
.L__stack_usage = 28
	movw r14,r24
	movw r10,r22
	sts spriteShareBase,__zero_reg__
	movw r12,r24
	ldi r18,64
	add r12,r18
	adc r13,__zero_reg__
	movw r30,r12
	ld r24,Z
	cpi r24,lo8(3)
	brne .L1095
.L1108:
	movw r30,r12
	ld r24,Z
	mov r25,r24
	andi r25,lo8(-3)
	cpi r25,lo8(1)
	breq .+2
	rjmp .L1236
	rjmp .L1240
.L1095:
	cpi r24,lo8(1)
	brne .L1168
	ldi r25,lo8(1)
	movw r30,r14
	ldd r18,Z+42
	cpi r18,lo8(4)
	breq .L1098
.L1168:
	ldi r25,0
.L1098:
	sbrs r25,0
	rjmp .L1100
	ldi r16,lo8(floorTwoWorkspace)
	ldi r17,hi8(floorTwoWorkspace)
	ldi r24,lo8(floorTwoWorkspace+20)
	mov r8,r24
	ldi r24,hi8(floorTwoWorkspace+20)
	mov r9,r24
.L1102:
	movw r30,r16
	ldd r24,Z+2
	subi r24,lo8(-(-2))
	cpi r24,lo8(3)
	brsh .L1101
	ld r20,Z
	ldd r21,Z+1
	sub r20,r10
	sbc r21,r11
	cpi r20,-1
	cpc r21,__zero_reg__
	breq .+2
	brsh .L1101
	ldd r24,Z+8
	mov r30,r24
	ldi r31,0
	subi r30,lo8(-(boomerangTiles))
	sbci r31,hi8(-(boomerangTiles))
/* #APP */
 ;  193 "../gripper_render.h" 1
	lpm r22, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r30,r16
	ldd r18,Z+5
	ldi r19,0
	subi r18,55
	sbc r19,__zero_reg__
	ldi r24,lo8(64)
	call BlitSpriteRaw
.L1101:
	subi r16,-10
	sbci r17,-1
	cp r8,r16
	cpc r9,r17
	brne .L1102
	ldi r17,0
.L1106:
	ldi r18,0
	movw r20,r28
	subi r20,-1
	sbci r21,-1
	mov r22,r17
	movw r24,r14
	call KnifeIO
	ldd r24,Y+4
	tst r24
	breq .L1104
	ldd r18,Y+3
	ldi r19,0
	subi r18,8
	sbc r19,__zero_reg__
	ldd r20,Y+1
	ldd r21,Y+2
	subi r20,4
	sbc r21,__zero_reg__
	sub r20,r10
	sbc r21,r11
	ldd r24,Y+5
	cpse r24,__zero_reg__
	rjmp .L1169
	ldi r24,lo8(64)
	rjmp .L1105
.L1169:
	ldi r24,lo8(65)
.L1105:
	ldi r22,lo8(-54)
	call BlitSpriteRaw
.L1104:
	subi r17,lo8(-(1))
	cpi r17,lo8(4)
	brne .L1106
.L1112:
	lds r24,playerFloor
	sbrc r24,0
	rjmp .L1107
	rjmp .L1108
.L1100:
	andi r24,lo8(-3)
	cpi r24,lo8(4)
	brne .L1109
	movw r16,r14
	movw r8,r14
	ldi r31,18
	add r8,r31
	adc r9,__zero_reg__
.L1111:
	movw r30,r16
	ldd r24,Z+41
	tst r24
	breq .L1110
	ldd r18,Z+38
	ldi r19,0
	subi r18,55
	sbc r19,__zero_reg__
	ldd r20,Z+36
	ldd r21,Z+37
	sub r20,r10
	sbc r21,r11
	ldi r22,lo8(-46)
	ldi r24,lo8(-64)
	call BlitSpriteRaw
.L1110:
	subi r16,-6
	sbci r17,-1
	cp r8,r16
	cpc r9,r17
	brne .L1111
	rjmp .L1112
.L1109:
	ldi r17,0
.L1116:
	ldi r18,0
	movw r20,r28
	subi r20,-1
	sbci r21,-1
	mov r22,r17
	movw r24,r14
	call KnifeIO
	ldd r24,Y+4
	tst r24
	breq .L1114
	ldd r18,Y+3
	ldi r19,0
	subi r18,8
	sbc r19,__zero_reg__
	ldd r20,Y+1
	ldd r21,Y+2
	subi r20,4
	sbc r21,__zero_reg__
	sub r20,r10
	sbc r21,r11
	ldd r24,Y+5
	cpse r24,__zero_reg__
	rjmp .L1170
	ldi r24,lo8(64)
	rjmp .L1115
.L1170:
	ldi r24,lo8(65)
.L1115:
	ldi r22,lo8(-54)
	call BlitSpriteRaw
.L1114:
	subi r17,lo8(-(1))
	cpi r17,lo8(4)
	brne .L1116
	rjmp .L1112
.L1107:
	lds r24,corridorWorkspace+11
	cpi r24,lo8(-1)
	brne .+2
	rjmp .L1108
	ldi r16,lo8(corridorWorkspace)
	ldi r17,hi8(corridorWorkspace)
	ldi r27,lo8(corridorWorkspace+12)
	mov r8,r27
	ldi r27,hi8(corridorWorkspace+12)
	mov r9,r27
.L1118:
	movw r30,r16
	ldd r24,Z+3
	cpse r24,__zero_reg__
	rjmp .L1117
.L1122:
	subi r16,-4
	sbci r17,-1
	cp r8,r16
	cpc r9,r17
	brne .L1118
	rjmp .L1108
.L1117:
	cpi r24,lo8(7)
	brlo .L1171
	cpi r24,lo8(12)
	brlo .L1172
	ldi r26,lo8(-49)
	mov r6,r26
	rjmp .L1119
.L1171:
	ldi r31,lo8(-45)
	mov r6,r31
	rjmp .L1119
.L1172:
	ldi r30,lo8(-47)
	mov r6,r30
.L1119:
	mov r7,__zero_reg__
.L1121:
	movw r30,r16
	ldd r18,Z+2
	ldi r19,0
	subi r18,55
	sbc r19,__zero_reg__
	mov r22,r7
	lsr r22
	ldi r31,lo8(8)
	mul r22,r31
	add r18,r0
	adc r19,r1
	clr __zero_reg__
	movw r30,r16
	ld r20,Z
	ldd r21,Z+1
	movw r30,r20
	sub r30,r10
	sbc r31,r11
	mov r24,r7
	andi r24,lo8(1)
	mov r20,r24
	ldi r21,0
	ldi r23,3
	1:
	lsl r20
	rol r21
	dec r23
	brne 1b
	add r20,r30
	adc r21,r31
	add r22,r6
	cpse r24,__zero_reg__
	rjmp .L1173
	ldi r24,lo8(64)
	rjmp .L1120
.L1173:
	ldi r24,lo8(65)
.L1120:
	call BlitSpriteRaw
	inc r7
	ldi r31,lo8(4)
	cpse r7,r31
	rjmp .L1121
	rjmp .L1122
.L1236:
	subi r24,lo8(-(-8))
	ldi r18,lo8(1)
	ldi r25,0
	cpi r24,lo8(2)
	brlo .L1123
	ldi r18,0
.L1123:
	std Y+2,r18
	std Y+3,r25
	rjmp .L1096
.L1240:
	ldi r20,lo8(1)
	ldi r21,0
	std Y+3,r21
	std Y+2,r20
.L1096:
	ldd r21,Y+2
	andi r21,lo8(1)
	std Y+10,r21
	ldd r24,Y+2
	sbrs r24,0
	rjmp .L1125
	movw r30,r14
	ldd r24,Z+42
	cpi r24,lo8(12)
	brne .L1125
	ldd r24,Z+49
	cpi r24,lo8(2)
	brne .L1127
	ldd r24,Z+39
	cpse r24,__zero_reg__
	rjmp .L1127
	ldd r18,Z+53
	ldi r19,0
	subi r18,8
	sbc r19,__zero_reg__
	ldd r20,Z+51
	ldd r21,Z+52
	sub r20,r10
	sbc r21,r11
	ldi r22,lo8(-59)
	ldi r24,lo8(-64)
	call BlitSpriteRaw
.L1127:
	movw r30,r14
	ldd r24,Z+49
	cpi r24,lo8(7)
	brlo .L1128
	ldd r24,Z+63
	swap r24
	andi r24,lo8(3)
	ldi r18,lo8(9)
	mul r24,r18
	add r30,r0
	adc r31,r1
	clr __zero_reg__
	rjmp .L1129
.L1128:
	cpi r24,lo8(3)
	brlo .L1125
	movw r30,r14
	adiw r30,36
.L1129:
	ldd r24,Z+8
	andi r24,lo8(7)
	breq .L1125
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	sub r24,r10
	sbc r25,r11
	call DrawPuff.constprop.4
.L1125:
	movw r30,r12
	ld r24,Z
	cpi r24,lo8(3)
	breq .L1174
	ldd r31,Y+2
	subi r31,lo8(-(4))
	std Y+8,r31
	rjmp .L1130
.L1174:
	ldi r18,lo8(1)
	std Y+8,r18
.L1130:
	std Y+6,__zero_reg__
	std Y+5,__zero_reg__
	std Y+7,__zero_reg__
	ldi r20,lo8(-1)
	std Y+1,r20
	ldi r18,lo8(9)
	mov r7,r18
.L1165:
	ldd r21,Y+10
	tst r21
	breq .L1131
	ldd r24,Y+5
	tst r24
	breq .L1175
.L1131:
	movw r30,r14
	ldd r18,Z+62
	ldd r24,Y+5
	ldd r25,Y+6
	ldd r20,Y+2
	ldd r21,Y+3
	sub r24,r20
	sbc r25,r21
	add r24,r18
	adc r25,__zero_reg__
	ldi r22,lo8(4)
	ldi r23,0
	call __divmodhi4
	movw r8,r24
	rjmp .L1132
.L1175:
	ldi r25,lo8(4)
	mov r8,r25
	mov r9,__zero_reg__
.L1132:
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ldd r24,Z+2
	tst r24
	brne .+2
	rjmp .L1164
	ldd r13,Z+6
	ldi r21,lo8(6)
	cpse r13,r21
	rjmp .L1134
	cpi r24,lo8(4)
	brne .L1134
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	sub r24,r10
	sbc r25,r11
	call DrawPuff.constprop.4
	rjmp .L1164
.L1134:
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	movw r16,r24
	sub r16,r10
	sbc r17,r11
	movw r24,r16
	adiw r24,40
	cpi r24,80
	sbci r25,1
	brlo .+2
	rjmp .L1164
	ldi r31,lo8(12)
	cp r13,r31
	breq .L1135
	ldi r18,lo8(15)
	cpse r13,r18
	rjmp .L1136
.L1135:
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ldd r24,Z+8
	sbrc r24,7
	rjmp .L1164
.L1136:
	mul r7,r8
	movw r2,r0
	mul r7,r9
	add r3,r0
	clr __zero_reg__
	add r2,r14
	adc r3,r15
	movw r24,r2
	call GripperFrame
	mov r6,r24
	movw r12,r16
	ldi r20,8
	sub r12,r20
	sbc r13,__zero_reg__
	ldi r24,3
	1:
	asr r13
	ror r12
	dec r24
	brne 1b
	mov r24,r16
	andi r24,lo8(7)
	brne .L1176
	ldi r16,lo8(2)
	rjmp .L1137
.L1176:
	ldi r16,lo8(3)
.L1137:
	ldi r21,lo8(8)
	mul r6,r21
	add r24,r0
	clr __zero_reg__
	lsl r24
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ldd r5,Z+4
	add r5,r24
	ldd r25,Z+6
	cpse r25,__zero_reg__
	rjmp .L1179
	ldi r24,lo8(2)
	cp r24,r6
	brlo .L1179
	sbrc r13,7
	rjmp .L1179
	ldi r24,lo8(1)
	movw r18,r12
	add r18,r16
	adc r19,__zero_reg__
	cpi r18,33
	cpc r19,__zero_reg__
	brlt .L1138
.L1179:
	ldi r24,0
.L1138:
	mov r30,r24
	andi r30,lo8(1)
	std Y+4,r30
	sbrc r24,0
	rjmp .L1140
	cpse r25,__zero_reg__
	rjmp .L1183
	ldi r31,lo8(90)
	cpse r6,r31
	rjmp .L1183
	sbrc r13,7
	rjmp .L1183
	movw r24,r12
	add r24,r16
	adc r25,__zero_reg__
	sbiw r24,33
	brge .L1183
.L1140:
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ldi r24,lo8(1)
	ldd r25,Z+2
	cpi r25,lo8(2)
	brne .L1141
.L1183:
	ldi r24,0
.L1141:
	sbrs r24,0
	rjmp .L1143
	mov r22,r16
	mov r24,r12
	call WalkingCellsPlain
	mov r4,r24
	tst r24
	breq .L1143
	ldd r18,Y+1
	cpi r18,lo8(-1)
	breq .L1144
	ldi r19,0
	mov r24,r16
	ldi r25,0
	movw r20,r18
	add r20,r24
	adc r21,r25
	cp r12,r20
	cpc r13,r21
	brlt .+2
	rjmp .L1145
	add r24,r12
	adc r25,r13
	cp r18,r24
	cpc r19,r25
	brlt .L1146
	rjmp .L1145
.L1143:
	mov r4,__zero_reg__
.L1146:
	ldi r30,lo8(-1)
	std Y+1,r30
.L1144:
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ldd r24,Z+6
	cpi r24,lo8(9)
	brne .L1184
	ldi r17,lo8(1)
	ldd r24,Z+5
	cpse r24,__zero_reg__
	rjmp .L1147
.L1184:
	ldi r17,0
.L1147:
	andi r17,lo8(1)
	ldd r20,Y+4
	cpse r20,__zero_reg__
	rjmp .L1149
	ldi r22,lo8(KfuFrameScratch)
	ldi r23,hi8(KfuFrameScratch)
	mov r24,r6
	call ActorReadFrame
	ldi r20,lo8(4)
	ldi r21,0
	ldi r22,lo8(KfuFrameScratch+30)
	ldi r23,hi8(KfuFrameScratch+30)
	ldi r24,lo8(spriteFrameInfo)
	ldi r25,hi8(spriteFrameInfo)
	call memcpy
.L1149:
	lds r21,free_tile_index
	std Y+9,r21
	cpi r21,lo8(13)
	brsh .L1150
	cpse r17,__zero_reg__
	rjmp .L1150
.L1158:
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ldd r24,Z+6
	cpi r24,lo8(9)
	brne .L1152
	rjmp .L1241
.L1150:
	tst r4
	breq .L1153
	ldd r24,Y+4
	tst r24
	breq .L1154
	mov r30,r5
	ldi r31,0
	subi r30,lo8(-(KfuWalkCosts))
	sbci r31,hi8(-(KfuWalkCosts))
/* #APP */
 ;  268 "../gripper_render.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r25,0
	rjmp .L1155
.L1153:
	ldd r25,Y+4
	tst r25
	breq .L1154
	mov r22,r12
	mov r24,r5
	call WalkingTileCost
	rjmp .L1239
.L1154:
	movw r22,r10
	movw r24,r2
	call GripperTileCost
.L1239:
	ldi r25,0
	cpse r17,__zero_reg__
	rjmp .L1185
	ldi r18,0
	ldi r19,0
	rjmp .L1157
.L1185:
	ldi r18,lo8(10)
	ldi r19,0
.L1157:
	add r24,r18
	adc r25,r19
.L1155:
; The extra tile can complete a fast walking rectangle. Keep the previous
; admission ceiling for the generic compositor's expensive cold actors.
	ldi r18,54
	ldd r19,Y+4
	cpse r19,r1
	inc r18
	ldi r19,0
	ldd r30,Y+9
	sub r18,r30
	sbc r19,__zero_reg__
	cp r18,r24
	cpc r19,r25
	brge .+2
	rjmp .L1164
	rjmp .L1158
.L1241:
	movw r22,r10
	movw r24,r2
	call DrawDragonEffects
	movw r30,r2
	ldd r22,Z+7
	ldd r24,Z+5
	call DragonHidden.isra.1
	cpse r24,__zero_reg__
	rjmp .L1164
.L1152:
	ldd r31,Y+4
	tst r31
	breq .L1242
	cpse r4,__zero_reg__
	rjmp .L1186
	ldi r24,0
	rjmp .L1161
.L1186:
	ldi r24,lo8(-128)
.L1161:
	mov r22,r12
	or r24,r5
	call DrawWalkingTiles
	tst r4
	brne .+2
	rjmp .L1164
	ldd r31,Y+1
	cpi r31,lo8(-1)
	breq .+2
	rjmp .L1164
	std Y+7,r5
	std Y+1,r12
	rjmp .L1164
.L1242:
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	ldd r24,Z+6
	cpse r24,__zero_reg__
	rjmp .L1162
	ldi r18,lo8(3)
	cpse r6,r18
	rjmp .L1162
	cp __zero_reg__,r12
	cpc __zero_reg__,r13
	brge .L1162
	movw r24,r12
	add r24,r16
	adc r25,__zero_reg__
	sbiw r24,32
	brge .L1162
	movw r24,r2
	call GripperTop
	ldi r20,lo8(8)
	add r20,r24
	mov r22,r12
	mov r24,r5
	call DrawFallingTiles
	rjmp .L1164
.L1162:
	movw r24,r2
	call GripperTop
	movw r16,r24
	movw r22,r10
	movw r24,r2
	call GripperLeftAt
	mul r7,r8
	movw r30,r0
	mul r7,r9
	add r31,r0
	clr __zero_reg__
	add r30,r14
	adc r31,r15
	movw r18,r24
	ldd r20,Z+4
	mov r22,r6
	ldi r24,lo8(KfuFrameScratch)
	ldi r25,hi8(KfuFrameScratch)
	call DrawActorTiles
	tst r4
	breq .L1164
	ldd r20,Y+1
	cpi r20,lo8(-1)
	brne .L1164
	std Y+1,r12
	std Y+7,r5
.L1164:
	ldd r24,Y+5
	ldd r25,Y+6
	adiw r24,1
	std Y+6,r25
	std Y+5,r24
	ldd r25,Y+8
	cp r24,r25
	brsh .+2
	rjmp .L1165
	sts spriteShareBase,__zero_reg__
/* epilogue start */
	call KfuRestoreFrameScratch
	adiw r28,10
	ldi r30, lo8(18)
	jmp __epilogue_restores__ + ((18 - 18) * 2)
.L1145:
	ldd r31,Y+7
	cpse r5,r31
	rjmp .L1144
	mov r20,r16
	ldd r22,Y+1
	mov r24,r12
	call CopyWalkingCells
	lds r24,free_tile_index
	sts spriteShareBase,r24
	rjmp .L1164
	.size	DrawGrippers, .-DrawGrippers
	.section	.text.DrawPlayer,"ax",@progbits
	.type	DrawPlayer, @function
DrawPlayer:
	KFU_SAVE_ZERO 13
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 13 */
.L__stack_usage = 13
	sts spriteShareBase,__zero_reg__
	movw r30,r24
	ldd r18,Z+16
	cpse r18,__zero_reg__
	rjmp .L1244
	ldd r18,Z+2
	ldd r19,Z+3
	cpi r18,-15
	sbci r19,-6
	brge .+2
	rjmp .L1243
.L1244:
	movw r12,r22
	movw r16,r24
	call PlayerFrame
	mov r15,r24
	ldi r22,lo8(KfuFrameScratch)
	ldi r23,hi8(KfuFrameScratch)
	ldi r24,lo8(99)
	add r24,r15
	call ActorReadFrame
	movw r30,r16
	ldd r14,Z+7
	mov r30,r15
	ldi r31,0
	subi r30,lo8(-(playerAnchorX))
	sbci r31,hi8(-(playerAnchorX))
/* #APP */
 ;  712 "../KungFu.c" 1
	lpm r15, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r30,r16
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	sub r24,r12
	sbc r25,r13
	mov r18,r15
	ldi r19,0
	tst r14
	breq .L1247
	ldi r30,lo8(40)
	ldi r31,0
	movw r20,r30
	sub r20,r18
	sbc r21,r19
	movw r18,r20
.L1247:
	movw r10,r24
	sub r10,r18
	sbc r11,r19
	movw r30,r16
	ldd r24,Z+2
	ldd r25,Z+3
	call ActorPixelX
	clr r15
	inc r15
	cpse r14,__zero_reg__
	rjmp .L1248
	mov r15,__zero_reg__
.L1248:
	ldi r18,lo8(80)
	ldi r19,0
	movw r12,r18
	sub r12,r24
	sbc r13,r25
	ldi r16,0
	ldi r24,lo8(4)
	mov r7,r24
.L1249:
	movw r8,r10
	ldi r17,0
.L1252:
	tst r14
	breq .L1255
	mov r25,r7
	sub r25,r17
	rjmp .L1250
.L1255:
	mov r25,r17
.L1250:
	add r25,r16
	ldi r30,lo8(KfuFrameScratch)
	ldi r31,hi8(KfuFrameScratch)
	add r30,r25
	adc r31,__zero_reg__
	ld r22,Z
	tst r22
	breq .L1251
	movw r18,r12
	movw r20,r8
	mov r24,r15
	call BlitPackedTile
.L1251:
	subi r17,lo8(-(1))
	ldi r31,8
	add r8,r31
	adc r9,__zero_reg__
	cpi r17,lo8(5)
	brne .L1252
	subi r16,lo8(-(5))
	ldi r20,8
	add r12,r20
	adc r13,__zero_reg__
	cpi r16,lo8(30)
	brne .L1249
	call KfuRestoreFrameScratch
.L1243:
/* epilogue start */
	jmp KfuRestoreZero13
	.size	DrawPlayer, .-DrawPlayer
	.section	.data.hudHealth,"aw",@progbits
	.type	hudHealth, @object
	.size	hudHealth, 1
hudHealth:
	.byte	-1
	.section	.data.hudBossHealth,"aw",@progbits
	.type	hudBossHealth, @object
	.size	hudBossHealth, 1
hudBossHealth:
	.byte	-1
	.section	.data.kfu4_state
	.type	hudTime, @object
	.size	hudTime, 2
hudTime:
	.zero	2
	.section	.text.DrawHud,"ax",@progbits
	.type	DrawHud, @function
DrawHud:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r24,lo8(-1)
	sts hudBossHealth,r24
	sts hudHealth,r24
	ldi r24,lo8(-1)
	ldi r25,lo8(-1)
	sts hudTime+1,r25
	sts hudTime,r24
	lds r18,sceneTileBank
	lds r19,sceneTileBank+1
	ldi r30,lo8(compactHud)
	ldi r31,hi8(compactHud)
	ldi r26,lo8(vram)
	ldi r27,hi8(vram)
.L1264:
/* #APP */
 ;  755 "../KungFu.c" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r20,r18
	ldi r22,lo8(32)
	mul r24,r22
	add r20,r0
	adc r21,r1
	clr __zero_reg__
	st X+,r20
	st X+,r21
	adiw r30,1
	ldi r24,hi8(vram+128)
	cpi r26,lo8(vram+128)
	cpc r27,r24
	brne .L1264
	jmp DrawSessionHud
	.size	DrawHud, .-DrawHud
	.section	.text.DrawPlayerHealth,"ax",@progbits
	.type	DrawPlayerHealth, @function
DrawPlayerHealth:
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 6 */
.L__stack_usage = 6
	mov r28,r24
	andi r28,lo8(127)
	lds r24,hudHealth
	cpse r28,r24
	rjmp .L1267
	lds r24,hudBossHealth
	cp r24,r22
	breq .L1266
.L1267:
	mov r29,r22
	sts hudHealth,r28
	sts hudBossHealth,r22
	mov r15,__zero_reg__
	ldi r24,lo8(92)
.L1269:
	ldi r16,lo8(6)
	ldi r17,lo8(-1)
	add r17,r24
.L1272:
	mov r14,r28
	cpi r28,lo8(9)
	brlo .L1270
	ldi r24,lo8(8)
	mov r14,r24
	rjmp .L1278
.L1270:
	tst r28
	breq .L1273
.L1278:
	mov r20,r17
	add r20,r14
	rjmp .L1271
.L1273:
	ldi r20,lo8(1)
.L1271:
	mov r22,r15
	mov r24,r16
	call SceneSetTile
	sub r28,r14
	subi r16,lo8(-(1))
	cpi r16,lo8(12)
	brne .L1272
	inc r15
	mov r28,r29
	ldi r24,lo8(114)
	ldi r25,lo8(2)
	cpse r15,r25
	rjmp .L1269
.L1266:
/* epilogue start */
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(6)
	jmp __epilogue_restores__ + ((18 - 6) * 2)
	.size	DrawPlayerHealth, .-DrawPlayerHealth
	.section	.text.DrawBackgroundBands,"ax",@progbits
	.type	DrawBackgroundBands, @function
DrawBackgroundBands:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  12 "../background_avr.h" 1
	push r12
	push r13
	push r14
	push r15
	push r16
	push r17
	mov r18,r24
	andi r18,7
	mov r13,r18
	lsr r24
	lsr r24
	lsr r24
	andi r24,7
	mov r12,r24
	mov r18,r22
	andi r18,7
	mov r15,r18
	lsr r22
	lsr r22
	lsr r22
	andi r22,7
	mov r14,r22
	call ScenePaletteReset
	ldi r30,lo8(roof_scroll+18)
	ldi r31,hi8(roof_scroll+18)
	add r30,r13
	adc r31,__zero_reg__
	rcall .Lbg_read_tile
	ldi r26,lo8(vram+128)
	ldi r27,hi8(vram+128)
	ldi r18,16
	rcall .Lbg_fill
	ldi r30,lo8(ceiling_edge+2)
	ldi r31,hi8(ceiling_edge+2)
	rcall .Lbg_read_tile
	ldi r26,lo8(vram+192)
	ldi r27,hi8(vram+192)
	ldi r18,16
	rcall .Lbg_fill
	ldi r30,lo8(ceiling_bottom+2)
	ldi r31,hi8(ceiling_bottom+2)
	rcall .Lbg_read_tile
	ldi r26,lo8(vram+384)
	ldi r27,hi8(vram+384)
	ldi r18,16
	rcall .Lbg_fill
	lds r20,middle_tile_table
	lds r21,middle_tile_table+1
	ldi r26,lo8(vram+448)
	ldi r27,hi8(vram+448)
	ldi r18,128
	rcall .Lbg_fill
	subi r20,lo8(-32)
	sbci r21,hi8(-32)
	ldi r18,16
	rcall .Lbg_fill
	subi r20,lo8(-32)
	sbci r21,hi8(-32)
	ldi r18,16
	rcall .Lbg_fill
	subi r20,lo8(-32)
	sbci r21,hi8(-32)
	ldi r18,16
	rcall .Lbg_fill
	mov r16,r15
	ldi r17,3
	ldi r26,lo8(vram+1216)
	ldi r27,hi8(vram+1216)
	lds r24,playerFloor
	tst r24
	breq .Lbg_joists
	.Lbg_bottom: ldi r30,lo8(roof_scroll+2)
	ldi r31,hi8(roof_scroll+2)
	add r30,r16
	adc r31,__zero_reg__
	rcall .Lbg_read_tile
	ldi r18,16
	rcall .Lbg_fill
	ldi r24,8
	add r16,r24
	dec r17
	brne .Lbg_bottom
	rjmp .Lbg_after_bottom
	.Lbg_joists:
	; The two visible rows have eight phase-selected columns.
	mov r17,r15
	lsl r17
	lsl r17
	lsl r17
.Lbg_joist_row:
	mov r16,r14
	ldi r19,8
.Lbg_joist_col:
	mov r24,r16
	andi r24,7
	or r24,r17
	ldi r30,lo8(floor_posts_scroll+2)
	ldi r31,hi8(floor_posts_scroll+2)
	add r30,r24
	adc r31,__zero_reg__
	rcall .Lbg_read_tile
	rcall .Lbg_repeat
	subi r26,62
	sbci r27,0
	inc r16
	dec r19
	brne .Lbg_joist_col
	adiw r26,48
	subi r17,lo8(-64)
	brpl .Lbg_joist_row
	; The backing row is uniform for every phase, including scratch restore.
	ldi r30,lo8(floor_posts_scroll+130)
	ldi r31,hi8(floor_posts_scroll+130)
	rcall .Lbg_read_tile
	ldi r18,16
	rcall .Lbg_fill
.Lbg_after_bottom:
	lsl r13
	lsl r13
	lsl r13
	ldi r17,8
	ldi r26,lo8(vram+256)
	ldi r27,hi8(vram+256)
	.Lbg_ceiling: mov r24,r12
	andi r24,7
	or r24,r13
	mov r16,r24
	ldi r30,lo8(ceiling_decor_scroll+2)
	ldi r31,hi8(ceiling_decor_scroll+2)
	add r30,r16
	adc r31,__zero_reg__
	rcall .Lbg_read_tile
	rcall .Lbg_repeat
	ldi r30,lo8(ceiling_post_scroll+2)
	ldi r31,hi8(ceiling_post_scroll+2)
	add r30,r16
	adc r31,__zero_reg__
	rcall .Lbg_read_tile
	rcall .Lbg_repeat
	subi r26,126
	sbci r27,0
	inc r12
	dec r17
	brne .Lbg_ceiling
	mov r16,r15
	lsl r16
	mov r24,r14
	andi r24,1
	or r16,r24
	ldi r30,lo8(floor_decor_scroll+2)
	ldi r31,hi8(floor_decor_scroll+2)
	add r30,r16
	adc r31,__zero_reg__
	rcall .Lbg_read_tile
	movw r14,r20
	ldi r24,1
	eor r16,r24
	ldi r30,lo8(floor_decor_scroll+2)
	ldi r31,hi8(floor_decor_scroll+2)
	add r30,r16
	adc r31,__zero_reg__
	rcall .Lbg_read_tile
	ldi r26,lo8(vram+1152)
	ldi r27,hi8(vram+1152)
	ldi r18,16
	.Lbg_floor: st X+,r14
	st X+,r15
	st X+,r20
	st X+,r21
	dec r18
	brne .Lbg_floor
	pop r17
	pop r16
	pop r15
	pop r14
	pop r13
	pop r12
	ret
	.Lbg_read_tile: lpm r24,Z
	ldi r18,32
	mul r24,r18
	movw r20,r0
	clr __zero_reg__
	subi r20,lo8(-(stageTiles))
	sbci r21,hi8(-(stageTiles))
	ret
	.Lbg_fill: .rept 2
	st X+,r20
	st X+,r21
	.endr
	dec r18
	brne .Lbg_fill
	ret
	.Lbg_repeat: ldi r18,4
1: st X+,r20
	st X,r21
	adiw r26,15
	dec r18
	brne 1b
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	DrawBackgroundBands, .-DrawBackgroundBands
	.section	.text.RestoreCeilingOcclusion,"ax",@progbits
	.type	RestoreCeilingOcclusion, @function
RestoreCeilingOcclusion:
	ldi r26,lo8(3)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 18) * 2)
1:
/* prologue: function */
/* frame size = 3 */
/* stack size = 21 */
.L__stack_usage = 21
	movw r18,r24
	ldi r25,3
	1:
	lsr r19
	ror r18
	dec r25
	brne 1b
	std Y+1,r18
	andi r24,lo8(7)
	ldi r25,0
	movw r10,r24
	ldi r18,3
	1:
	lsl r10
	rol r11
	dec r18
	brne 1b
	ldi r19,lo8(vram+128)
	mov r14,r19
	ldi r19,hi8(vram+128)
	mov r15,r19
	ldi r20,lo8(2)
	mov r3,r20
	ldi r21,lo8(ceiling_edge+2)
	mov r4,r21
	ldi r21,hi8(ceiling_edge+2)
	mov r5,r21
	movw r18,r24
	subi r18,lo8(-(roof_scroll+18))
	sbci r19,hi8(-(roof_scroll+18))
	movw r6,r18
.L1281:
	movw r12,r14
	mov r2,__zero_reg__
.L1283:
	movw r26,r12
	ld r16,X+
	ld r17,X+
	movw r12,r26
	cp r16,__zero_reg__
	ldi r27,16
	cpc r17,r27
	brlo .L1282
.L1295:
	inc r2
	ldi r30,lo8(32)
	cpse r2,r30
	rjmp .L1283
	rjmp .L1310
.L1282:
	ldd r24,Y+1
	add r24,r2
	andi r24,lo8(7)
	ldi r31,lo8(2)
	cpse r3,r31
	rjmp .L1285
	movw r30,r6
	rjmp .L1309
.L1285:
	ldi r31,lo8(3)
	cpse r3,r31
	rjmp .L1287
	movw r30,r4
	rjmp .L1309
.L1287:
	ldi r31,lo8(4)
	cpse r3,r31
	rjmp .L1288
	movw r30,r10
	add r30,r24
	adc r31,__zero_reg__
	subi r30,lo8(-(ceiling_decor_scroll+2))
	sbci r31,hi8(-(ceiling_decor_scroll+2))
	rjmp .L1309
.L1288:
	ldi r18,lo8(5)
	cpse r3,r18
	rjmp .L1289
	movw r30,r10
	add r30,r24
	adc r31,__zero_reg__
	subi r30,lo8(-(ceiling_post_scroll+2))
	sbci r31,hi8(-(ceiling_post_scroll+2))
	rjmp .L1309
.L1289:
	ldi r30,lo8(ceiling_bottom+2)
	ldi r31,hi8(ceiling_bottom+2)
.L1309:
/* #APP */
 ;  740 "../KungFu.c" 1
	lpm r19, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r26,lo8(32)
	mul r19,r26
	movw r24,r0
	clr __zero_reg__
	movw r8,r16
	ldi r27,32
	add r8,r27
	adc r9,__zero_reg__
	sub r24,r16
	sbc r25,r17
	std Y+3,r25
	std Y+2,r24
.L1294:
	ldd r30,Y+2
	ldd r31,Y+3
	add r30,r16
	adc r31,r17
	subi r30,lo8(-(stageTiles))
	sbci r31,hi8(-(stageTiles))
/* #APP */
 ;  849 "../KungFu.c" 1
	lpm r25, Z
	
 ;  0 "" 2
/* #NOAPP */
	cpi r25,lo8(118)
	breq .L1290
	movw r30,r16
	ld r20,Z
	mov r26,r25
	ldi r27,0
	subi r26,lo8(-(kfu4_palette))
	sbci r27,hi8(-(kfu4_palette))
	ld r24,X
	movw r30,r26
	ldd r22,Z+1
	cpi r24,lo8(-39)
	brne .L1291
	mov r30,r20
	ldi r31,0
	subi r30,lo8(-(kfu4_palette))
	sbci r31,hi8(-(kfu4_palette))
	ld r24,Z
	cpi r22,lo8(-39)
	brne .L1293
	rjmp .L1292
.L1291:
	cpi r22,lo8(-39)
	breq .L1292
	movw r26,r16
	st X,r25
	rjmp .L1290
.L1292:
	mov r30,r20
	ldi r31,0
	subi r30,lo8(-(kfu4_palette))
	sbci r31,hi8(-(kfu4_palette))
	ldd r22,Z+1
.L1293:
	call ScenePair
	movw r30,r16
	st Z,r24
.L1290:
	subi r16,-1
	sbci r17,-1
	cp r8,r16
	cpc r9,r17
	brne .L1294
	rjmp .L1295
.L1310:
	inc r3
	ldi r31,64
	add r14,r31
	adc r15,__zero_reg__
	ldi r18,lo8(7)
	cpse r3,r18
	rjmp .L1281
/* epilogue start */
	adiw r28,3
	ldi r30, lo8(18)
	jmp __epilogue_restores__ + ((18 - 18) * 2)
	.size	RestoreCeilingOcclusion, .-RestoreCeilingOcclusion
	.section	.text.AwardExtraLife,"ax",@progbits
	.type	AwardExtraLife, @function
AwardExtraLife:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r18,session+2
	sbrc r18,7
	ldi r24,lo8(5)
.L1312:
	mov r25,r18
	andi r25,lo8(127)
	sbrs r18,6
	rjmp .L1313
.L1315:
	sts session+2,r25
	ret
.L1313:
	cpi r24,lo8(5)
	brlo .L1315
	ori r25,lo8(64)
	sts session+2,r25
	lds r24,session+3
	subi r24,lo8(-(1))
	sts session+3,r24
	ldi r22,lo8(1)
	ldi r24,lo8(3)
	jmp AudioRequest
	.size	AwardExtraLife, .-AwardExtraLife
	.section	.text.DrawSessionHud,"ax",@progbits
	.type	DrawSessionHud, @function
DrawSessionHud:
	ldi r26,lo8(21)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 7) * 2)
1:
/* prologue: function */
/* frame size = 21 */
/* stack size = 28 */
.L__stack_usage = 28
	lds r24,session
	lds r25,session+1
	lds r18,hudTime
	lds r19,hudTime+1
	cp r24,r18
	cpc r25,r19
	brne .L1317
.L1321:
	ldi r22,0
	movw r24,r28
	adiw r24,1
	call ScoreIO
	movw r14,r28
	ldi r24,2
	add r14,r24
	adc r15,__zero_reg__
	ldi r16,0
	ldi r17,0
	rjmp .L1318
.L1317:
	sts hudTime+1,r25
	sts hudTime,r24
	ldi r17,lo8(32)
	ldi r18,lo8(10)
	mov r14,r18
	mov r15,__zero_reg__
.L1319:
	subi r17,lo8(-(-1))
	cpi r17,lo8(27)
	breq .L1321
	movw r22,r14
	call __udivmodhi4
	mov r13,r22
	mov r16,r23
	ldi r20,lo8(122)
	add r20,r24
	ldi r22,0
	mov r24,r17
	call SceneSetTile
	mov r24,r13
	mov r25,r16
	rjmp .L1319
.L1318:
	lds r24,gameB
	ldi r30,lo8(1)
	ldi r31,0
	add r30,r28
	adc r31,r29
	add r30,r16
	adc r31,r17
	ldi r25,lo8(7)
	mul r24,r25
	add r30,r0
	adc r31,r1
	clr __zero_reg__
	ldd r30,Z+8
	ldi r31,0
	subi r30,lo8(-(redScoreTiles))
	sbci r31,hi8(-(redScoreTiles))
/* #APP */
 ;  874 "../KungFu.c" 1
	lpm r20, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r24,lo8(13)
	mov r13,r24
	add r13,r16
	ldi r22,0
	mov r24,r13
	call SceneSetTile
	movw r30,r14
	ld r20,Z+
	movw r14,r30
	subi r20,lo8(-(122))
	ldi r22,lo8(1)
	mov r24,r13
	call SceneSetTile
	subi r16,-1
	sbci r17,-1
	cpi r16,6
	cpc r17,__zero_reg__
	brne .L1318
	lds r20,dragonCount
	cpi r20,lo8(10)
	brsh .L1325
	subi r20,lo8(-(122))
	rjmp .L1322
.L1325:
	ldi r20,lo8(-125)
.L1322:
	ldi r22,lo8(1)
	ldi r24,lo8(22)
	call SceneSetTile
	lds r20,session+3
	tst r20
	breq .L1326
	subi r20,lo8(-(-1))
	cpi r20,lo8(10)
	brsh .L1327
	rjmp .L1323
.L1326:
	ldi r20,0
.L1323:
	subi r20,lo8(-(122))
	rjmp .L1324
.L1327:
	ldi r20,lo8(-125)
.L1324:
	ldi r22,0
	ldi r24,lo8(22)
	call SceneSetTile
	lds r20,session+4
	subi r20,lo8(-(123))
	ldi r22,lo8(1)
	ldi r24,lo8(29)
	call SceneSetTile
/* epilogue start */
	adiw r28,21
	ldi r30, lo8(7)
	jmp __epilogue_restores__ + ((18 - 7) * 2)
	.size	DrawSessionHud, .-DrawSessionHud
	.section	.text.DrawPlayerBackground,"ax",@progbits
	.type	DrawPlayerBackground, @function
DrawPlayerBackground:
	KFU_SAVE_ZERO 10
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 10 */
.L__stack_usage = 10
	movw r28,r24
	call PlayerFrame
	cpi r24,lo8(4)
	brlo .L1330
	cpi r24,lo8(6)
	breq .L1336
	cpi r24,lo8(8)
	breq .L1337
	cpi r24,lo8(15)
	breq .L1338
	movw r24,r28
	call PlayerCamera
	movw r22,r24
	movw r24,r28
	call DrawPlayer
	rjmp .L1329
.L1336:
	ldi r24,lo8(4)
	rjmp .L1330
.L1337:
	ldi r24,lo8(5)
	rjmp .L1330
.L1338:
	ldi r24,lo8(6)
.L1330:
	mov r30,r24
	ldi r31,0
	lsl r30
	rol r31
	ldd r24,Y+7
	add r30,r24
	adc r31,__zero_reg__
	lsl r30
	rol r31
	subi r30,lo8(-(playerBgOffsets))
	sbci r31,hi8(-(playerBgOffsets))
/* #APP */
 ;  14 "../player_background.h" 1
	lpm r24, Z+
	lpm r25, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r28,r24
	subi r28,lo8(-(playerBgMap))
	sbci r29,hi8(-(playerBgMap))
	movw r30,r28
/* #APP */
 ;  16 "../player_background.h" 1
	lpm r17, Z
	
 ;  0 "" 2
/* #NOAPP */
	mov r16,r17
	andi r16,lo8(15)
	swap r17
	andi r17,lo8(15)
	movw r30,r24
	subi r30,lo8(-(playerBgMap+1))
	sbci r31,hi8(-(playerBgMap+1))
/* #APP */
 ;  17 "../player_background.h" 1
	lpm r12, Z+
	lpm r13, Z
	
 ;  0 "" 2
/* #NOAPP */
	adiw r28,3
	mov r10,r16
	mov r11,__zero_reg__
.L1332:
	subi r17,1
	brcs .L1329
	mov r14,__zero_reg__
	mov r15,__zero_reg__
.L1335:
	cp r14,r16
	brsh .L1345
	movw r30,r28
	add r30,r14
	adc r31,r15
/* #APP */
 ;  20 "../player_background.h" 1
	lpm r22, Z
	
 ;  0 "" 2
/* #NOAPP */
	tst r22
	breq .L1333
	subi r22,lo8(-(55))
	movw r24,r12
	add r24,r14
	adc r25,r15
	call ScenePut
.L1333:
	ldi r31,-1
	sub r14,r31
	sbc r15,r31
	rjmp .L1335
.L1345:
	add r28,r10
	adc r29,r11
	ldi r24,32
	add r12,r24
	adc r13,__zero_reg__
	rjmp .L1332
.L1329:
/* epilogue start */
	jmp KfuRestoreZero10
	.size	DrawPlayerBackground, .-DrawPlayerBackground
	.section	.text.DrawStairs,"ax",@progbits
	.type	DrawStairs, @function
DrawStairs:
	ldi r26,lo8(9)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 18) * 2)
1:
/* prologue: function */
/* frame size = 9 */
/* stack size = 27 */
.L__stack_usage = 27
	std Y+3,r24
	ldi r31,lo8(30)
	mov r10,r31
	mov r11,__zero_reg__
	ldi r26,lo8(-32)
	mov r8,r26
	mov r9,__zero_reg__
	mov r6,__zero_reg__
	mov r4,r22
	mov r5,__zero_reg__
.L1347:
	mov r7,__zero_reg__
	ldi r24,lo8(31)
	mov r2,r24
	mov r3,__zero_reg__
	sub r2,r10
	sbc r3,r11
	ldi r19,lo8(7)
	add r19,r6
	std Y+7,r19
.L1361:
	mov r24,r7
	ldi r25,0
	std Y+2,r25
	std Y+1,r24
	ldi r25,lo8(8)
	cp r6,r25
	brne .+2
	rjmp .L1359
	ldd r30,Y+1
	ldd r31,Y+2
	sbiw r30,3
	brlt .+2
	rjmp .L1370
.L1360:
	ldd r18,Y+3
	tst r18
	breq .L1348
	movw r24,r10
	ldd r30,Y+1
	ldd r31,Y+2
	sub r24,r30
	sbc r25,r31
	ldi r30,3
	1:
	lsl r24
	rol r25
	dec r30
	brne 1b
	add r24,r4
	adc r25,r5
	rjmp .L1369
.L1348:
	ldd r18,Y+1
	ldd r19,Y+2
	add r18,r2
	adc r19,r3
	ldi r23,3
	1:
	lsl r18
	rol r19
	dec r23
	brne 1b
	sub r18,r4
	sbc r19,r5
	std Y+2,r19
	std Y+1,r18
	sbrs r19,7
	rjmp .L1350
	subi r18,-1
	sbci r19,-1
	std Y+2,r19
	std Y+1,r18
.L1350:
	ldd r24,Y+1
	ldd r25,Y+2
.L1369:
	asr r25
	ror r24
	std Y+9,r25
	std Y+8,r24
	cpse r7,__zero_reg__
	rjmp .L1363
	ldd r25,Y+3
	cpse r25,__zero_reg__
	rjmp .L1364
	ldi r20,lo8(88)
	rjmp .L1351
.L1363:
	ldi r20,lo8(1)
	rjmp .L1351
.L1364:
	ldi r20,lo8(89)
.L1351:
	ldd r24,Y+8
	ldd r25,Y+9
	andi r24,3
	clr r25
	or r24,r25
	brne .L1352
	ldd r30,Y+8
	ldd r31,Y+9
	cpi r30,-128
	cpc r31,__zero_reg__
	brlo .+2
	rjmp .L1354
	movw r24,r30
	asr r25
	ror r24
	asr r25
	ror r24
	ldd r22,Y+7
	call SceneSetTile
	rjmp .L1354
.L1352:
	ldi r24,lo8(32)
	mul r20,r24
	movw r18,r0
	clr __zero_reg__
	std Y+6,r19
	std Y+5,r18
	mov r12,__zero_reg__
	mov r13,__zero_reg__
.L1357:
	std Y+4,r12
	mov r24,r12
	andi r24,lo8(3)
	ldd r14,Y+8
	ldd r15,Y+9
	add r14,r24
	adc r15,__zero_reg__
	ldi r25,-128
	cp r14,r25
	cpc r15,__zero_reg__
	brsh .L1355
	movw r24,r14
	asr r25
	ror r24
	asr r25
	ror r24
	add r24,r8
	adc r25,r9
	lsl r24
	rol r25
	movw r30,r24
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	std Y+2,r31
	std Y+1,r30
	ld r24,Z
	ldd r25,Z+1
	cp r24,__zero_reg__
	ldi r31,16
	cpc r25,r31
	brlo .L1356
	lds r16,free_tile_index
	ldi r18,lo8(1)
	add r18,r16
	sts free_tile_index,r18
	ldi r18,lo8(32)
	mul r16,r18
	movw r16,r0
	clr __zero_reg__
	subi r16,lo8(-(ram_tiles))
	sbci r17,hi8(-(ram_tiles))
	movw r22,r16
	call CopyPackedTile
	ldd r30,Y+1
	ldd r31,Y+2
	std Z+1,r17
	st Z,r16
	movw r24,r16
.L1356:
	ldd r30,Y+5
	ldd r31,Y+6
	add r30,r12
	adc r31,r13
	subi r30,lo8(-(playerBgTiles))
	sbci r31,hi8(-(playerBgTiles))
/* #APP */
 ;  22 "../floor_render.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldd r18,Y+4
	andi r18,lo8(28)
	ldi r31,3
	and r14,r31
	clr r15
	add r24,r18
	adc r25,__zero_reg__
	movw r26,r24
	add r26,r14
	adc r27,r15
	st X,r30
.L1355:
	ldi r18,-1
	sub r12,r18
	sbc r13,r18
	ldi r19,32
	cp r12,r19
	cpc r13,__zero_reg__
	breq .+2
	rjmp .L1357
.L1354:
	inc r7
	rjmp .L1361
.L1370:
	inc r6
	ldi r31,32
	add r8,r31
	adc r9,__zero_reg__
	ldi r18,1
	sub r10,r18
	sbc r11,__zero_reg__
	rjmp .L1347
.L1359:
	ldd r24,Y+1
	ldd r25,Y+2
	or r24,r25
	brne .+2
	rjmp .L1360
/* epilogue start */
	adiw r28,9
	ldi r30, lo8(18)
	jmp __epilogue_restores__ + ((18 - 18) * 2)
	.size	DrawStairs, .-DrawStairs
.global	clearTiles
	.section	.text.kfu4_assets
	.p2align	5
	.type	clearTiles, @object
	.size	clearTiles, 1
clearTiles:
	.zero	1
.global	clearHeading
	.section	.progmem.data.clearHeading,"a",@progbits
	.type	clearHeading, @object
	.size	clearHeading, 13
clearHeading:
	.byte	11,15,16,16,18,0,6,0,9,15,10,8,18
.global	clearPrompt
	.section	.progmem.data.clearPrompt,"a",@progbits
	.type	clearPrompt, @object
	.size	clearPrompt, 13
clearPrompt:
	.byte	19,20,8,18,20,0,20,16,0,17,15,8,21
.global	rescueHeading
	.section	.progmem.data.rescueHeading,"a",@progbits
	.type	rescueHeading, @object
	.size	rescueHeading, 14
rescueHeading:
	.byte	19,21,15,3,5,8,0,5,19,0,19,8,11,10
.global	clearDigits
	.section	.progmem.data.clearDigits,"a",@progbits
	.type	clearDigits, @object
	.size	clearDigits, 5
clearDigits:
	.byte	6,7,14,13,12
.global	assetError
	.section	.progmem.data.assetError,"a",@progbits
	.type	assetError, @object
	.size	assetError, 13
assetError:
	.byte	19,4,0,11,5,15,10,0,10,18,18,16,18
.global	assetRetry
	.section	.progmem.data.assetRetry,"a",@progbits
	.type	assetRetry, @object
	.size	assetRetry, 14
assetRetry:
	.byte	19,20,8,18,20,0,20,16,0,18,10,20,18,21
.global	gameOverHeading
	.section	.progmem.data.gameOverHeading,"a",@progbits
	.type	gameOverHeading, @object
	.size	gameOverHeading, 9
gameOverHeading:
	.byte	1,8,2,10,0,16,3,10,18
	.section	.text.ClearSetTile,"ax",@progbits
	.type	ClearSetTile, @function
ClearSetTile:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r18,0
	jmp MenuSetTile
	.size	ClearSetTile, .-ClearSetTile
	.section	.text.DrawAssetError,"ax",@progbits
	.type	DrawAssetError, @function
DrawAssetError:
	push r16
	push r17
	push r28
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	call RestoreBackground
	ldi r24,lo8(clearTiles)
	ldi r25,hi8(clearTiles)
	call SceneSetTable
	ldi r18,lo8(-64)
	ldi r19,lo8(2)
	ldi r20,lo8(ram_tiles)
	ldi r21,hi8(ram_tiles)
	ldi r22,lo8(9)
	ldi r23,lo8(-55)
	ldi r24,lo8(1)
	call SpiRamReadInto
	ldi r24,0
	call SetVRAM
	ldi r16,lo8(assetError)
	ldi r17,hi8(assetError)
	ldi r28,lo8(9)
.L1373:
	movw r30,r16
/* #APP */
 ;  83 "../floor_render.h" 1
	lpm r20, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r22,lo8(9)
	mov r24,r28
	call ClearSetTile
	subi r16,-1
	sbci r17,-1
	subi r28,lo8(-(1))
	cpi r28,lo8(22)
	brne .L1373
	ldi r16,lo8(assetRetry)
	ldi r17,hi8(assetRetry)
	ldi r28,lo8(9)
.L1374:
	movw r30,r16
/* #APP */
 ;  84 "../floor_render.h" 1
	lpm r20, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r22,lo8(12)
	mov r24,r28
	call ClearSetTile
	subi r16,-1
	sbci r17,-1
	subi r28,lo8(-(1))
	cpi r28,lo8(23)
	brne .L1374
/* epilogue start */
	pop r28
	pop r17
	pop r16
	ret
	.size	DrawAssetError, .-DrawAssetError
	.section	.text.DrawGameOver,"ax",@progbits
	.type	DrawGameOver, @function
DrawGameOver:
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 6 */
.L__stack_usage = 6
	movw r28,r24
	tst r22
	breq .L1378
	call RestoreBackground
	movw r22,r28
	movw r24,r28
	call DrawBackgroundBands
	ldi r24,lo8(19)
	sts free_tile_index,r24
	movw r24,r28
	call DrawMothLamps
.L1378:
	call DrawSessionHud
	ldi r22,lo8(19)
	ldi r24,0
	call LoadRoundTiles
	ldi r28,lo8(70)
	ldi r29,lo8(1)
.L1379:
	movw r14,r28
	ldi r24,20
	add r14,r24
	adc r15,__zero_reg__
	movw r16,r28
.L1380:
	ldi r22,lo8(5)
	movw r24,r16
	call ScenePut
	subi r16,-1
	sbci r17,-1
	cp r16,r14
	cpc r17,r15
	brne .L1380
	adiw r28,32
	cpi r28,-90
	ldi r24,1
	cpc r29,r24
	brne .L1379
	ldi r28,lo8(102)
	ldi r29,lo8(1)
.L1382:
	movw r30,r28
	subi r30,lo8(-(gameOverPanel-358))
	sbci r31,hi8(-(gameOverPanel-358))
/* #APP */
 ;  99 "../floor_render.h" 1
	lpm r22, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r24,r28
	call ScenePut
	adiw r28,1
	cpi r28,122
	ldi r24,1
	cpc r29,r24
	brne .L1382
	lds r22,turnFlags
	andi r22,lo8(1)
	ldi r24,lo8(103)
	ldi r25,lo8(1)
	call ScenePut
/* epilogue start */
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(6)
	jmp __epilogue_restores__ + ((18 - 6) * 2)
	.size	DrawGameOver, .-DrawGameOver
	.section	.text.WaitEndingFields,"ax",@progbits
	.type	WaitEndingFields, @function
WaitEndingFields:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
.L1389:
	sbiw r28,0
	breq .L1391
	ldi r24,lo8(1)
	call WaitAudioVsync
	sbiw r28,1
	rjmp .L1389
.L1391:
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	WaitEndingFields, .-WaitEndingFields
	.section	.text.InitSequencePause,"ax",@progbits
	.type	InitSequencePause, @function
InitSequencePause:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r25,padState
	ldi r24,0
/* #APP */
 ;  23 "../ending_render.h" 1
	bst r25,3
	bld r24,6
 ;  0 "" 2
/* #NOAPP */
	sts floorTwoWorkspace+11,r24
	ret
	.size	InitSequencePause, .-InitSequencePause
	.section	.text.TallyScore,"ax",@progbits
	.type	TallyScore, @function
TallyScore:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	mov r28,r24
	call InitSequencePause
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	ldi r25,0
	subi r24,2
	sbci r25,-1
	call WaitSequenceFields
	andi r28,lo8(127)
	ldi r29,0
.L1394:
	lds r24,nativeRandom+7
	andi r24,lo8(3)
	brne .L1395
	ldi r22,lo8(2)
	ldi r24,lo8(3)
	call AudioRequest
.L1395:
	cpi r28,lo8(-1)
	breq .L1396
	sbrc r29,0
	rjmp .L1397
	tst r28
	breq .L1403
	ldi r22,0
	ldi r24,lo8(49)
	call ScoreUpdate
	cpi r24,lo8(5)
	brlo .L1398
	lds r24,session+2
	ori r24,lo8(-128)
	sts session+2,r24
.L1398:
	subi r28,lo8(-(-1))
	ldi r22,0
	mov r24,r28
	call DrawPlayerHealth
	rjmp .L1400
.L1396:
	lds r24,session
	lds r25,session+1
	cpi r24,9
	cpc r25,__zero_reg__
	brlo .L1399
	ldi r24,lo8(8)
	ldi r25,0
.L1399:
	ldi r22,0
	subi r24,lo8(-(64))
	call ScoreUpdate
	call AwardExtraLife
	lds r24,session
	lds r25,session+1
	sbiw r24,8
	sts session+1,r25
	sts session,r24
	sbrs r25,7
	rjmp .L1400
	sts session+1,__zero_reg__
	sts session,__zero_reg__
	rjmp .L1401
.L1400:
	call DrawSessionHud
	rjmp .L1397
.L1403:
	ldi r28,lo8(-1)
.L1397:
	subi r29,lo8(-(1))
	ldi r24,lo8(1)
	ldi r25,0
	call WaitSequenceFields
	cpi r28,lo8(-1)
	breq .+2
	rjmp .L1394
	lds r24,session
	lds r25,session+1
	or r24,r25
	breq .+2
	rjmp .L1394
	lds r24,nativeRandom+7
	andi r24,lo8(3)
	brne .L1401
	ldi r22,lo8(2)
	ldi r24,lo8(3)
	call AudioRequest
.L1401:
	call DrawSessionHud
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	ldi r25,0
	adiw r24,45
	call WaitSequenceFields
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	TallyScore, .-TallyScore
	.section	.text.StepPause,"ax",@progbits
	.type	StepPause, @function
StepPause:
	push r28
/* prologue: function */
/* frame size = 0 */
/* stack size = 1 */
.L__stack_usage = 1
	mov r25,r24
	andi r25,lo8(63)
	breq .L1405
	subi r24,lo8(-(-1))
	rjmp .L1406
.L1405:
	sbrc r22,3
	rjmp .L1407
	andi r24,lo8(-65)
	rjmp .L1406
.L1407:
	sbrc r24,6
	rjmp .L1406
	subi r24,lo8(-(-128))
	mov r28,r24
	ori r28,lo8(104)
	mov r24,r28
	rol r24
	clr r24
	rol r24
	call AudioPause
	mov r24,r28
.L1406:
/* epilogue start */
	pop r28
	ret
	.size	StepPause, .-StepPause
	.section	.text.WaitSequenceFields,"ax",@progbits
	.type	WaitSequenceFields, @function
WaitSequenceFields:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
.L1411:
	lds r24,floorTwoWorkspace+11
	call WaitGameplayField
	call UpdatePads
	lds r22,padState
	lds r23,padState+1
	lds r24,floorTwoWorkspace+11
	call StepPause
	sts floorTwoWorkspace+11,r24
	ldi r24,0
	call AwardExtraLife
	lds r24,floorTwoWorkspace+11
	andi r24,lo8(-65)
	brne .L1410
	sbiw r28,1
.L1410:
	sbiw r28,0
	brne .L1411
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	WaitSequenceFields, .-WaitSequenceFields
	.section	.text.SceneByte,"ax",@progbits
	.type	SceneByte, @function
SceneByte:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
	ldd r24,Y+2
	cpi r24,lo8(16)
	brne .L1414
	movw r22,r28
	subi r22,-3
	sbci r23,-1
	ld r24,Y
	ldd r25,Y+1
	call SceneRead16
	ld r24,Y
	ldd r25,Y+1
	adiw r24,16
	std Y+1,r25
	st Y,r24
	std Y+2,__zero_reg__
.L1414:
	ldd r24,Y+2
	ldi r25,lo8(1)
	add r25,r24
	std Y+2,r25
	add r28,r24
	adc r29,__zero_reg__
	ldd r24,Y+3
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	SceneByte, .-SceneByte
	.section	.text.SceneWord,"ax",@progbits
	.type	SceneWord, @function
SceneWord:
	push r16
	push r17
	push r28
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	movw r16,r24
	call SceneByte
	mov r28,r24
	movw r24,r16
	call SceneByte
	mov r18,r28
	ldi r19,0
	movw r20,r18
	or r21,r24
	movw r24,r20
/* epilogue start */
	pop r28
	pop r17
	pop r16
	ret
	.size	SceneWord, .-SceneWord
	.section	.text.SceneCopy,"ax",@progbits
	.type	SceneCopy, @function
SceneCopy:
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 6 */
.L__stack_usage = 6
	movw r16,r20
	movw r28,r22
	movw r14,r24
	sub r14,r22
	sbc r15,r23
.L1417:
	movw r22,r28
	movw r24,r28
	add r24,r14
	adc r25,r15
	call SceneRead16
	adiw r28,16
	subi r16,16
	sbc r17,__zero_reg__
	brne .L1417
/* epilogue start */
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(6)
	jmp __epilogue_restores__ + ((18 - 6) * 2)
	.size	SceneCopy, .-SceneCopy
	.section	.text.PlaySequence,"ax",@progbits
	.type	PlaySequence, @function
PlaySequence:
	ldi r26,lo8(26)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 18) * 2)
1:
/* prologue: function */
/* frame size = 26 */
/* stack size = 44 */
.L__stack_usage = 44
	movw r10,r24
	call VoiceStop
	movw r18,r10
	subi r18,-1
	sbci r19,-2
	std Y+21,r19
	std Y+20,r18
	movw r24,r28
	adiw r24,1
	movw r12,r24
	ldi r24,lo8(19)
	movw r30,r12
	0:
	st Z+,__zero_reg__
	dec r24
	brne 0b
	movw r24,r10
	inc r25
	std Y+2,r25
	std Y+1,r24
	ldi r24,lo8(16)
	std Y+3,r24
	ldi r20,0
	ldi r21,lo8(1)
	ldi r22,lo8(kfu4_palette)
	ldi r23,hi8(kfu4_palette)
	movw r24,r10
	call SceneCopy
	movw r24,r12
	call SceneByte
	ldd r16,Y+20
	ldd r17,Y+21
	ldi r31,lo8(32)
	mul r24,r31
	add r16,r0
	adc r17,r1
	clr __zero_reg__
	call InitSequencePause
	ldi r18,118
	cp r10,r18
	ldi r18,91
	cpc r11,r18
	brne .L1420
	ldi r19,lo8(96)
	std Y+23,r19
	rjmp .L1454
.L1420:
	std Y+23,__zero_reg__
.L1454:
	std Y+24,__zero_reg__
	ldi r24,118
	cp r10,r24
	ldi r24,91
	cpc r11,r24
	brne .L1422
	std Y+22,__zero_reg__
	rjmp .L1424
.L1422:
	ldi r25,lo8(2)
	std Y+22,r25
.L1424:
	std Y+2,r17
	std Y+1,r16
	ldi r30,lo8(16)
	std Y+3,r30
	movw r24,r12
	call SceneWord
	movw r8,r24
	or r24,r25
	brne .+2
	rjmp .L1425
	movw r24,r12
	call SceneByte
	mov r5,r24
	movw r24,r12
	call SceneByte
	mov r4,r24
	mov r6,r24
	mov r7,__zero_reg__
	movw r18,r6
	lsl r18
	rol r19
	std Y+26,r19
	std Y+25,r18
	mov r3,__zero_reg__
.L1426:
	mov r14,r3
	mov r15,__zero_reg__
	ldd r24,Y+25
	ldd r25,Y+26
	cp r14,r24
	cpc r15,r25
	brge .L1455
	movw r24,r12
	call SceneByte
	movw r30,r14
	subi r30,lo8(-(vram+192))
	sbci r31,hi8(-(vram+192))
	st Z,r24
	inc r3
	rjmp .L1426
.L1455:
	ldi r25,2
	add r6,r25
	adc r7,__zero_reg__
	lsl r6
	rol r7
	add r16,r6
	adc r17,r7
	ldi r23,lo8(vram+192)
	mov r14,r23
	ldi r23,hi8(vram+192)
	mov r15,r23
	mov r7,__zero_reg__
.L1428:
	cp r7,r4
	breq .L1456
	movw r30,r14
	ld r22,Z
	ldd r24,Z+1
	ldi r31,lo8(32)
	mul r22,r31
	movw r22,r0
	clr __zero_reg__
	subi r22,lo8(-(ram_tiles))
	sbci r23,hi8(-(ram_tiles))
	ldi r20,lo8(32)
	ldi r21,0
	ldd r18,Y+20
	ldd r19,Y+21
	ldi r30,lo8(32)
	mul r24,r30
	add r18,r0
	adc r19,r1
	clr __zero_reg__
	movw r24,r18
	call SceneCopy
	inc r7
	ldi r31,2
	add r14,r31
	adc r15,__zero_reg__
	rjmp .L1428
.L1456:
	sbrs r5,7
	rjmp .L1443
	movw r6,r16
	ldi r18,2
	add r6,r18
	adc r7,__zero_reg__
	movw r24,r12
	call SceneWord
	movw r16,r10
	add r16,r24
	adc r17,r25
	mov r19,r5
	andi r19,lo8(127)
	mov r5,r19
	rjmp .L1430
.L1443:
	mov r6,__zero_reg__
	mov r7,__zero_reg__
.L1430:
	std Y+2,r17
	std Y+1,r16
	ldi r24,lo8(16)
	std Y+3,r24
	ldd r14,Y+23
	ldd r15,Y+24
.L1437:
	movw r24,r12
	call SceneByte
	mov r4,r24
	movw r2,r14
	lsl r2
	rol r3
	ldi r25,lo8(-33)
	cp r25,r24
	brsh .L1431
	movw r24,r12
	call SceneByte
	subi r16,-2
	sbci r17,-1
	ldi r19,lo8(35)
	add r19,r4
	movw r30,r2
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	ldi r25,0
	lsl r24
	rol r25
	neg r25
	neg r24
	sbc r25,__zero_reg__
	mov r18,r19
.L1432:
	subi r18,1
	brcs .L1457
	movw r26,r30
	add r26,r24
	adc r27,r25
	ld r20,X+
	ld r21,X
	st Z+,r20
	st Z+,r21
	rjmp .L1432
.L1457:
	add r14,r19
	adc r15,__zero_reg__
	rjmp .L1434
.L1431:
	ldi r30,-1
	sub r14,r30
	sbc r15,r30
	movw r30,r2
	subi r30,lo8(-(vram))
	sbci r31,hi8(-(vram))
	ldi r25,0
	ldi r18,lo8(53)
	ldi r19,5
	1:
	lsl r24
	rol r25
	dec r19
	brne 1b
	cp r18,r4
	brlo .L1435
	subi r24,lo8(-(ram_tiles))
	sbci r25,hi8(-(ram_tiles))
	rjmp .L1436
.L1435:
	subi r24,lo8(-(stageTiles-1728))
	sbci r25,hi8(-(stageTiles-1728))
.L1436:
	subi r16,-1
	sbci r17,-1
	std Z+1,r25
	st Z,r24
.L1434:
	ldi r19,-64
	cp r14,r19
	ldi r19,2
	cpc r15,r19
	brsh .+2
	rjmp .L1437
	cp r6,__zero_reg__
	cpc r7,__zero_reg__
	breq .L1438
	movw r16,r6
.L1438:
	sbrs r5,6
	rjmp .L1439
	call ResetNativeRandom
	mov r24,r5
	andi r24,lo8(63)
	mov r5,r24
.L1439:
	tst r5
	breq .L1440
	mov r22,r5
	ldd r24,Y+22
	call AudioRequest
.L1440:
	ldi r25,-1
	cp r8,r25
	cpc r9,r25
	brne .L1441
	lds r24,floorTwoWorkspace+10
	call TallyScore
	ldi r24,lo8(1)
	call WaitAudioVsync
	rjmp .L1424
.L1441:
	movw r24,r8
	call WaitSequenceFields
	rjmp .L1424
.L1425:
	sts pairLast,__zero_reg__
	sts spritePalette+1,__zero_reg__
	sts spritePalette,__zero_reg__
/* epilogue start */
	adiw r28,26
	ldi r30, lo8(18)
	jmp __epilogue_restores__ + ((18 - 18) * 2)
	.size	PlaySequence, .-PlaySequence
	.section	.text.DrawRoundBanner,"ax",@progbits
	.type	DrawRoundBanner, @function
DrawRoundBanner:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	mov r29,r24
	lds r28,free_tile_index
	ldi r22,lo8(16)
	mov r24,r28
	call LoadRoundTiles
	ldi r16,lo8(39)
	ldi r17,lo8(1)
.L1478:
	movw r30,r16
	subi r30,lo8(-(roundBanner-295))
	sbci r31,hi8(-(roundBanner-295))
/* #APP */
 ;  894 "../KungFu.c" 1
	lpm r22, Z
	
 ;  0 "" 2
/* #NOAPP */
	add r22,r28
	movw r24,r16
	call ScenePut
	subi r16,-1
	sbci r17,-1
	cpi r16,57
	ldi r24,1
	cpc r17,r24
	brne .L1478
	lds r22,turnFlags
	andi r22,lo8(1)
	add r22,r28
	ldi r24,lo8(40)
	ldi r25,lo8(1)
	call ScenePut
	lds r22,session+4
	add r22,r28
	ldi r24,lo8(49)
	ldi r25,lo8(1)
	call ScenePut
	cpse r29,__zero_reg__
	rjmp .L1479
.L1481:
	subi r28,lo8(-(16))
	sts free_tile_index,r28
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
.L1479:
	ldi r16,lo8(76)
	ldi r17,lo8(1)
.L1480:
	movw r30,r16
	subi r30,lo8(-(roundReady-332))
	sbci r31,hi8(-(roundReady-332))
/* #APP */
 ;  897 "../KungFu.c" 1
	lpm r22, Z
	
 ;  0 "" 2
/* #NOAPP */
	add r22,r28
	movw r24,r16
	call ScenePut
	subi r16,-1
	sbci r17,-1
	cpi r16,83
	ldi r24,1
	cpc r17,r24
	brne .L1480
	rjmp .L1481
	.size	DrawRoundBanner, .-DrawRoundBanner

.set KfuFrameScratch,vram+1344
.section .text.KfuRestoreFrameScratch,"ax",@progbits
.type KfuRestoreFrameScratch,@function
KfuRestoreFrameScratch:
; Restore 17 hidden map entries using the untouched last eight columns.
	push r28
	push r29
	ldi r26,lo8(KfuFrameScratch)
	ldi r27,hi8(KfuFrameScratch)
	ldi r28,lo8(KfuFrameScratch+16)
	ldi r29,hi8(KfuFrameScratch+16)
	ldi r30,lo8(KfuFrameScratch+48)
	ldi r31,hi8(KfuFrameScratch+48)
	.rept 16
	ld r19,Z+
	st X+,r19
	st Y+,r19
	.endr
	sbiw r30,16
	ld r19,Z+
	st Y+,r19
	ld r19,Z
	st Y,r19
	pop r29
	pop r28
	ret
.size KfuRestoreFrameScratch,.-KfuRestoreFrameScratch
