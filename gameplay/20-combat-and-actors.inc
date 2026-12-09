	.section	.text.StartBoomerang,"ax",@progbits
	.type	StartBoomerang, @function
StartBoomerang:
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	movw r28,r24
	mov r17,r22
	call DifficultyBand
	ldi r18,lo8(4)
	mul r24,r18
	movw r24,r0
	clr __zero_reg__
	subi r24,lo8(-(thresholds.2302))
	sbci r25,hi8(-(thresholds.2302))
	movw r30,r24
/* #APP */
 ;  10 "../boomerang.h" 1
	lpm r18, Z
	
 ;  0 "" 2
/* #NOAPP */
	cp r17,r18
	brlo .L41
	adiw r30,1
/* #APP */
 ;  10 "../boomerang.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	cp r17,r30
	brlo .L42
	movw r30,r24
	adiw r30,2
/* #APP */
 ;  10 "../boomerang.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	cp r17,r24
	brlo .L43
	ldi r24,lo8(3)
	rjmp .L39
.L41:
	ldi r24,0
	rjmp .L39
.L42:
	ldi r24,lo8(1)
	rjmp .L39
.L43:
	ldi r24,lo8(2)
.L39:
	ldi r25,lo8(1)
	std Y+2,r25
	std Y+9,r25
	std Y+6,r24
	sbrc r24,0
	rjmp .L44
	ldi r24,lo8(17)
	rjmp .L40
.L44:
	ldi r24,lo8(8)
.L40:
	std Y+7,r24
/* epilogue start */
	pop r29
	pop r28
	pop r17
	ret
	.size	StartBoomerang, .-StartBoomerang
	.section	.text.StepBoomerang,"ax",@progbits
	.type	StepBoomerang, @function
StepBoomerang:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	movw r28,r24
	ldd r24,Y+2
	tst r24
	brne .+2
	rjmp .L70
	cpi r24,lo8(1)
	brne .L48
	cpse r20,__zero_reg__
	rjmp .L70
	ldi r24,lo8(2)
	std Y+2,r24
	subi r22,22
	sbc r23,__zero_reg__
	std Y+1,r23
	st Y,r22
	std Y+8,__zero_reg__
	std Y+4,__zero_reg__
	ldd r24,Y+6
	cpi r24,lo8(2)
	brlo .L62
	ldi r24,lo8(-88)
	rjmp .L50
.L62:
	ldi r24,lo8(-110)
.L50:
	std Y+5,r24
	rjmp .L70
.L48:
	cpi r24,lo8(5)
	brne .L51
	cpse r20,__zero_reg__
	rjmp .L70
	std Y+2,__zero_reg__
	std Y+9,__zero_reg__
	rjmp .L70
.L51:
	ldd r25,Y+4
	cpi r24,lo8(2)
	brne .L52
	sbrs r25,7
	rjmp .L52
	ldi r24,lo8(3)
	std Y+2,r24
.L52:
	andi r18,lo8(3)
	brne .L53
	ldd r24,Y+8
	subi r24,lo8(-(1))
	andi r24,lo8(3)
	std Y+8,r24
.L53:
	ldd r18,Y+3
	ldi r24,lo8(-96)
	add r24,r18
	std Y+3,r24
	cp r24,r18
	brlo .L63
	ldi r18,lo8(1)
	rjmp .L54
.L63:
	ldi r18,lo8(2)
.L54:
	add r25,r18
	std Y+4,r25
	ldd r19,Y+2
	cpi r19,lo8(2)
	breq .L55
	cpi r19,lo8(3)
	brne .L56
	ldd r24,Y+7
	cpi r24,lo8(14)
	brsh .L55
	subi r24,lo8(-(-5))
	cpi r24,lo8(4)
	brsh .L56
.L55:
	neg r18
.L56:
	ld r24,Y
	ldd r25,Y+1
	add r24,r18
	adc r25,__zero_reg__
	sbrc r18,7
	dec r25
	std Y+1,r25
	st Y,r24
	cpi r19,lo8(3)
	brne .L57
	ldd r24,Y+7
	mov r30,r24
	ldi r31,0
	subi r30,lo8(-(curve.2328))
	sbci r31,hi8(-(curve.2328))
/* #APP */
 ;  37 "../boomerang.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldd r25,Y+6
	cpi r25,lo8(1)
	breq .L59
	neg r30
.L59:
	ldd r25,Y+5
	add r30,r25
	std Y+5,r30
	subi r24,lo8(-(-1))
	std Y+7,r24
	cpi r24,lo8(9)
	breq .L60
	sbrs r24,7
	rjmp .L70
.L60:
	ldi r24,lo8(4)
	std Y+2,r24
	std Y+4,__zero_reg__
.L70:
	ldi r24,0
	rjmp .L47
.L57:
	cpi r19,lo8(4)
	brne .L70
	inc r17
	cp r24,r16
	cpc r25,r17
	brge .L61
; NES $D74F accepts the boss-side catch only while the boss is
; on the visible page. An offscreen boss catches at camera+256.
	cp r22,r16
	cpc r23,r17
	brge .L70
	subi r22,21
	sbc r23,__zero_reg__
	cp r24,r22
	cpc r25,r23
	brlt .L70
.L61:
	ldi r24,lo8(5)
	std Y+2,r24
	ldi r24,0
	ldi r25,lo8(-1)
	std Y+1,r25
	st Y,r24
	ldi r24,lo8(8)
.L47:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	StepBoomerang, .-StepBoomerang
	.section	.bss.nativeRandom,"aw",@nobits
	.type	nativeRandom, @object
	.size	nativeRandom, 8
nativeRandom:
	.zero	8
	.section	.bss.nativeBoomFastClock,"aw",@nobits
	.type	nativeBoomFastClock, @object
	.size	nativeBoomFastClock, 1
nativeBoomFastClock:
	.zero	1
	.section	.bss.corridorWorkspace,"aw",@nobits
	.type	corridorWorkspace, @object
	.size	corridorWorkspace, 12
corridorWorkspace:
	.zero	12
/* #APP */
	.global retiredGroups
.set retiredGroups,corridorWorkspace
.global containerBreak
.set containerBreak,corridorWorkspace
/* #NOAPP */
	.section	.bss.floorTwoWorkspace,"aw",@nobits
	.type	floorTwoWorkspace, @object
	.size	floorTwoWorkspace, 20
floorTwoWorkspace:
	.zero	20
	.section	.bss.boomerangWorkspaceActive,"aw",@nobits
	.type	boomerangWorkspaceActive, @object
	.size	boomerangWorkspaceActive, 1
boomerangWorkspaceActive:
	.zero	1
/* #APP */
	.global floorTwoGroups
.set floorTwoGroups,floorTwoWorkspace
.global boomerangs
.set boomerangs,floorTwoWorkspace
/* #NOAPP */
	.section	.text.StepNativeRandomGated,"ax",@progbits
	.type	StepNativeRandomGated, @function
StepNativeRandomGated:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	mov r18,r24
	ldi r30,lo8(nativeRandom)
	ldi r31,hi8(nativeRandom)
/* #APP */
 ;  58 "../native_rng.h" 1
	tst r18
	brne 4f
	lds r24,nativeBoomFastClock
	subi r24,1
	adc r24,__zero_reg__
	sts nativeBoomFastClock,r24
	ldd r24,Z+4
	mov r25,r24
	andi r25,15
	brne 2f
	subi r24,6
	brcc 3f
	ldi r24,10
	rjmp 3f
2: dec r24
3: std Z+4,r24
	4: ld r24,Z
	ldd r0,Z+1
	eor r24,r0
	lsr r24
	lsr r24
	ldi r25,4
1: ld r24,Z
	ror r24
	st Z+,r24
	dec r25
	brne 1b
	ldd r24,Z+2
	ror r24
	std Z+2,r24
	tst r18
	brne 5f
	ldd r24,Z+3
	inc r24
	std Z+3,r24
5:
 ;  0 "" 2
/* #NOAPP */
	cpse r18,__zero_reg__
	rjmp .L71
	lds r24,corridorWorkspace+11
	cpi r24,lo8(-1)
	breq .L76
	lds r24,boomerangWorkspaceActive
	cpse r24,__zero_reg__
	rjmp .L71
	ldi r30,lo8(floorTwoWorkspace)
	ldi r31,hi8(floorTwoWorkspace)
	rjmp .L74
.L76:
	ldi r30,lo8(corridorWorkspace)
	ldi r31,hi8(corridorWorkspace)
.L74:
/* #APP */
 ;  22 "../native_rng.h" 1
	ldd r24,Z+3
	subi r24,1
	adc r24,__zero_reg__
	std Z+3,r24
 ;  0 "" 2
/* #NOAPP */
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	cpi r24,lo8(10)
	brne .L71
	ldd r24,Z+5
	tst r24
	breq .L71
	subi r24,lo8(-(-1))
	std Z+5,r24
.L71:
	ret
	.size	StepNativeRandomGated, .-StepNativeRandomGated
	.section	.text.ResetNativeRandom,"ax",@progbits
	.type	ResetNativeRandom, @function
ResetNativeRandom:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r30,lo8(nativeRandom)
	ldi r31,hi8(nativeRandom)
	ldi r24,lo8(6)
	st Z,r24
	std Z+1,r24
	std Z+2,r24
	std Z+3,r24
	std Z+6,r24
	std Z+7,__zero_reg__
	std Z+5,__zero_reg__
	std Z+4,__zero_reg__
	ret
	.size	ResetNativeRandom, .-ResetNativeRandom
	.section	.text.CombatFacingMask,"ax",@progbits
	.type	CombatFacingMask, @function
CombatFacingMask:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	movw r18,r20
	andi r18,192
	clr r19
	or r18,r19
	brne .L82
.L84:
	ldi r24,0
	ldi r25,0
	rjmp .L83
.L82:
	lds r18,playerFloor
	bst r20,7
	clr r26
	bld r26,0
	ldi r27,0
	mov r30,r18
	andi r30,1
	ldi r31,0
	cp r26,r30
	cpc r27,r31
	breq .L84
	movw r30,r24
	subi r30,-64
	sbci r31,-1
	ld r19,Z
	cpi r19,lo8(1)
	brne .L84
	movw r30,r24
	ldd r19,Z+38
	tst r19
	breq .L84
	cpi r18,lo8(4)
	breq .L85
	movw r20,r24
	subi r20,-36
	sbci r21,-1
.L87:
	ldd r18,Z+2
	tst r18
	breq .L86
	ldd r18,Z+6
	cpi r18,lo8(2)
	brlo .L84
	cpi r18,lo8(10)
	breq .L84
	cpi r18,lo8(15)
	breq .L84
.L86:
	adiw r30,9
	cp r30,r20
	cpc r31,r21
	brne .L87
.L85:
	movw r16,r22
	movw r30,r24
	ldd r24,Z+36
	ldd r25,Z+37
	call ActorPixelX
	movw r28,r24
	movw r24,r16
	call PlayerCamera
	movw r18,r28
	sub r18,r24
	sbc r19,r25
	movw r24,r18
	mov r24,r25
	clr r25
	or r24,r25
	brne .L84
	movw r30,r16
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	sub r28,r24
	sbc r29,r25
	adiw r28,47
	cpi r28,95
	cpc r29,__zero_reg__
	brlo .+2
	rjmp .L84
	ldi r24,0
	ldi r25,lo8(-128)
.L83:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	CombatFacingMask, .-CombatFacingMask
	.section	.bss.extraKnives,"aw",@nobits
	.type	extraKnives, @object
	.size	extraKnives, 12
extraKnives:
	.zero	12
	.section	.bss.throwerHit,"aw",@nobits
	.type	throwerHit, @object
	.size	throwerHit, 1
throwerHit:
	.zero	1
	.section	.text.KfuClearCombatBytes,"ax",@progbits
	.type	KfuClearCombatBytes, @function
KfuClearCombatBytes:
	; X is the destination and r20 is a nonzero byte count.
	st X+,__zero_reg__
	dec r20
	brne KfuClearCombatBytes
	ret
	.size	KfuClearCombatBytes, .-KfuClearCombatBytes
	.section	.text.ResetCombat,"ax",@progbits
	.type	ResetCombat, @function
ResetCombat:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
	call ResetUpperKnives
	sts gameSelection,__zero_reg__
	sts throwerHit,__zero_reg__
	sts nativeBoomFastClock,__zero_reg__
	ldi r20,lo8(12)
	ldi r26,lo8(extraKnives)
	ldi r27,hi8(extraKnives)
	call KfuClearCombatBytes
	sts boomerangWorkspaceActive,__zero_reg__
	ldi r20,lo8(12)
	ldi r26,lo8(corridorWorkspace)
	ldi r27,hi8(corridorWorkspace)
	call KfuClearCombatBytes
	ldi r20,lo8(11)
	ldi r26,lo8(floorTwoWorkspace)
	ldi r27,hi8(floorTwoWorkspace)
	call KfuClearCombatBytes
	call GroupQuota
	ldi r30,lo8(floorTwoWorkspace)
	ldi r31,hi8(floorTwoWorkspace)
	std Z+10,r24
	std Z+9,r24
	ldi r20,71
	std Z+6,r20
	movw r26,r28
	call KfuClearCombatBytes
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	ResetCombat, .-ResetCombat
	.section	.text.TomTomHeight,"ax",@progbits
	.type	TomTomHeight, @function
TomTomHeight:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldd r24,Z+6
	cpi r24,lo8(10)
	brne .L110
	ldd r24,Z+2
	cpi r24,lo8(1)
	breq .L107
	cpi r24,lo8(10)
	brne .L110
.L107:
	ldd r25,Z+3
	bst r25,6
	clr r25
	bld r25,0
	rjmp .L106
.L110:
	ldi r25,0
.L106:
	sbrs r25,0
	rjmp .L111
	ldd r24,Z+8
	lsr r24
	andi r24,lo8(63)
	ret
.L111:
	ldi r24,0
	ret
	.size	TomTomHeight, .-TomTomHeight
	.section	.text.GripperFrame,"ax",@progbits
	.type	GripperFrame, @function
GripperFrame:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  25 "../actor_pose_avr.h" 1
	movw r30,r24
	ldd r19,Z+2
	ldd r20,Z+5
	mov r24,r20
	cpi r19,11
	brne 1f
	ret
1: ldd r18,Z+6
	cpi r18,2
	brsh .Lpose_special
	.Lpose_regular: cpi r19,3
	brne 2f
	ldi r24,3
	cpi r18,1
	brne 1f
	ldi r24,16
1: ret
2: cpi r18,1
	breq .Lpose_thrower
	ldi r24,2
	cpi r19,2
	breq 1f
	mov r21,r20
	andi r21,127
	clr r24
	cpi r21,6
	brlo 2f
	inc r24
2: sbrs r20,7
	rjmp 1f
	tst r24
	breq 3f
	ldi r24,90
	ret
3: ldi r24,2
1: ret
.Lpose_thrower: andi r20,7
	ldi r30,lo8(.Lpose_thrower_table)
	ldi r31,hi8(.Lpose_thrower_table)
	add r30,r20
	adc r31,__zero_reg__
	lpm r24,Z
	ret
	.Lpose_special: mov r24,r18
	subi r24,2
	cpi r24,16
	brsh .Lpose_regular
	ldd r21,Z+3
	ldd r22,Z+8
	lsl r24
	ldi r30,lo8(.Lpose_kind_table)
	ldi r31,hi8(.Lpose_kind_table)
	add r30,r24
	adc r31,__zero_reg__
	lpm r0,Z+
	lpm r31,Z
	mov r30,r0
	ijmp
	.Lpose_kind_table: .word pm(.Lpose_humanoid),pm(.Lpose_thomas),pm(.Lpose_boomerang),pm(.Lpose_snake)
	.word pm(.Lpose_ball),pm(.Lpose_ball),pm(.Lpose_ball),pm(.Lpose_ball)
	.word pm(.Lpose_tomtom),pm(.Lpose_humanoid),pm(.Lpose_magic),pm(.Lpose_moth)
	.word pm(.Lpose_fire),pm(.Lpose_magic),pm(.Lpose_mrx),pm(.Lpose_return_fire)
	.Lpose_mrx: ldi r24,89
	cpi r19,3
	breq 1f
	mov r24,r20
	subi r24,-67
1: ret
	.Lpose_magic: ldi r24,96
	cpi r19,3
	breq 1f
	mov r24,r20
	subi r24,-56
1: ret
	.Lpose_moth: lsr r20
	lsr r20
	lsr r20
	andi r20,1
	ldi r24,63
	add r24,r20
	ret
	.Lpose_fire: ldi r24,65
	rjmp 1f
	.Lpose_return_fire: ldi r24,97
1: andi r20,1
	add r24,r20
	ret
	.Lpose_ball: mov r24,r18
	subi r24,-28
	ret
	.Lpose_snake: ldi r24,32
	rjmp 1f
	.Lpose_thomas: ldi r24,18
1: add r24,r20
	ret
	.Lpose_boomerang: ldi r24,31
	cpi r19,3
	breq 1f
	mov r24,r20
	subi r24,-25
1: ret
	.Lpose_humanoid: ldi r30,lo8(.Lpose_humanoid_table)
	ldi r31,hi8(.Lpose_humanoid_table)
	add r30,r19
	adc r31,__zero_reg__
	lpm r24,Z
	cpi r24,10
	breq 3f
	tst r24
	breq 2f
	lsl r22
	lsl r22
	add r24,r22
	rjmp 3f
2: mov r24,r20
	lsr r24
	lsr r24
	lsr r24
	andi r24,1
3: cpi r18,11
	brne 4f
	subi r24,-42
	ret
4: ldi r30,lo8(.Lpose_staff_table)
	ldi r31,hi8(.Lpose_staff_table)
	add r30,r24
	adc r31,__zero_reg__
	lpm r24,Z
	ret
	.Lpose_tomtom: cpi r19,1
	breq 1f
	cpi r19,10
	brne 4f
1: sbrs r21,6
	rjmp 4f
	mov r22,r21
	andi r22,63
	breq 4f
	sbrs r21,7
	rjmp 2f
	ldi r24,56
	sub r24,r22
	mov r22,r24
2: ldi r24,55
	cpi r22,14
	brlo 3f
	cpi r22,32
	brsh 5f
	ldi r24,53
	ret
5: cpi r22,42
	brsh 3f
	ldi r24,54
3: ret
4: ldi r24,41
	cpi r19,3
	breq 3b
	ldi r24,40
	cpi r19,2
	breq 3b
	andi r20,127
	ldi r24,38
	cpi r20,6
	brlo 3b
	inc r24
	ret
	.Lpose_thrower_table: .byte 4,5,5,6,7,8,9,16
	.Lpose_humanoid_table: .byte 0,0,0,10,4,2,0,3,0,5,0
	.Lpose_staff_table: .byte 10,11,12,13,21,23,14,15,22,24,17
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	GripperFrame, .-GripperFrame
	.section	.text.PlayerAttackHitsBox,"ax",@progbits
	.type	PlayerAttackHitsBox, @function
PlayerAttackHitsBox:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  18 "../attack_box_avr.h" 1
	movw r30,r24
	ldd r24,Z+16
	tst r24
	breq .Latk_inactive
	ldd r24,Z+13
	tst r24
	breq .Latk_inactive
	ldd r24,Z+14
	tst r24
	breq .Latk_inactive
	ldd r26,Z+2
	ldd r27,Z+3
	or r26,r27
	brne 1f
; The live ground attack hits during NES animation step 1.
	subi r24,13
	cpi r24,7
	brlo 1f
.Latk_inactive: clr r24
	ret
1: push r14
	push r15
	push r28
	push r29
	movw r28,r30
	ldi r24,4
	tst r26
	brne 2f
	ldd r24,Y+8
	tst r24
	breq 2f
	ldi r24,2
2: ldd r26,Y+13
	cpi r26,2
	brne 3f
	inc r24
3: mov r14,r24
	ldi r27,8
	cpi r24,5
	brne 4f
	ldi r27,11
4: ldi r24,10
	cpi r26,1
	breq 5f
	ldi r24,14
	ldi r26,4
	cp r14,r26
	brlo 5f
	ldi r24,12
5: mov r15,r24
	mov r26,r24
	add r26,r27
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	ldd r0,Y+7
	tst r0
	breq .Latk_left
	ldi r30,lo8(1702)
	ldi r31,hi8(1702)
	lds r0,playerFloor
	sbrs r0,0
	subi r30,lo8(-64)
	cp r24,r30
	cpc r25,r31
	brlt 6f
	rjmp .Latk_false
6: add r24,r15
	adc r25,__zero_reg__
	rjmp .Latk_x
.Latk_left: ldi r30,26
	clr r31
	lds r0,playerFloor
	sbrs r0,0
	subi r30,lo8(-64)
	cp r24,r30
	cpc r25,r31
	brge 7f
	rjmp .Latk_false
7: sub r24,r26
	sbc r25,__zero_reg__
.Latk_x: cp r20,r24
	cpc r21,r25
	brlt .Latk_false
	add r24,r27
	adc r25,__zero_reg__
	cp r24,r22
	cpc r25,r23
	brlt .Latk_false
	ldi r30,lo8(.Latk_bottoms)
	ldi r31,hi8(.Latk_bottoms)
	add r30,r14
	adc r31,__zero_reg__
	lpm r24,Z
	subi r24,47
	clr r25
	cp r24,r18
	cpc r25,r19
	brlt .Latk_false
	sbiw r30,6
	lpm r24,Z
	subi r24,47
	cp r16,r24
	cpc r17,r25
	brlt .Latk_false
	ldi r24,1
	rjmp .Latk_done
.Latk_false: clr r24
.Latk_done: pop r29
	pop r28
	pop r15
	pop r14
	ret
	.Latk_tops: .byte 150,150,160,176,120,135
	.Latk_bottoms: .byte 160,160,163,184,128,152
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	PlayerAttackHitsBox, .-PlayerAttackHitsBox
	.section	.text.PlayerHitsGripper,"ax",@progbits
	.type	PlayerHitsGripper, @function
PlayerHitsGripper:
	KFU_SAVE_ZERO 12
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 12 */
.L__stack_usage = 12
	movw r10,r24
	movw r14,r22
	movw r30,r22
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	movw r12,r24
	movw r30,r14
	ldd r17,Z+6
	cpi r17,lo8(2)
	breq .L118
	cpi r17,lo8(4)
	breq .L118
	ldi r24,lo8(-11)
	add r24,r17
	cpi r24,lo8(2)
	brlo .L118
	cpi r17,lo8(16)
	brne .L119
.L118:
	movw r8,r12
	ldi r31,6
	add r8,r31
	adc r9,__zero_reg__
	cpi r17,lo8(10)
	brne .L120
	rjmp .L134
.L119:
	movw r24,r12
	sbiw r24,4
	movw r8,r12
	ldi r18,4
	add r8,r18
	adc r9,__zero_reg__
	movw r12,r24
	cpi r17,lo8(10)
	brne .L122
	rjmp .L134
.L120:
	cpi r17,lo8(11)
	brne .+2
	rjmp .L128
	cpi r17,lo8(2)
	brne .L122
	movw r30,r14
	ldd r24,Z+8
	tst r24
	breq .L132
	ldd r24,Z+2
	cpi r24,lo8(9)
	breq .L134
	ldi r25,lo8(-4)
	add r25,r24
	cpi r25,lo8(2)
	brlo .L134
	cpi r24,lo8(7)
	brne .L132
	rjmp .L134
.L122:
	cpi r17,lo8(16)
	brne .L132
	movw r30,r14
	ldd r24,Z+2
	cpi r24,lo8(4)
	brne .L132
.L134:
	ldi r28,lo8(114)
	ldi r29,0
.L121:
	movw r24,r14
	call TomTomHeight
	cpi r17,lo8(16)
	brne .L135
	movw r30,r14
	ldd r25,Z+8
	rjmp .L125
.L135:
	ldi r25,0
.L125:
	add r24,r25
	ldi r25,0
	ldi r18,lo8(-120)
	ldi r19,0
	sub r18,r24
	sbc r19,r25
	cpi r17,lo8(12)
	breq .L136
	ldi r20,0
	ldi r21,0
	rjmp .L126
.L136:
	ldi r20,lo8(16)
	ldi r21,0
.L126:
	movw r16,r18
	sub r16,r20
	sbc r17,r21
	movw r18,r28
	sub r18,r24
	sbc r19,r25
	movw r20,r8
	movw r22,r12
	movw r24,r10
	call PlayerAttackHitsBox
/* epilogue start */
	jmp KfuRestoreZero12
.L132:
	ldi r28,lo8(98)
	ldi r29,0
	rjmp .L121
.L128:
	ldi r28,lo8(88)
	ldi r29,0
	rjmp .L121
	.size	PlayerHitsGripper, .-PlayerHitsGripper
/* #APP */
	.global scoreKillCount
.set scoreKillCount,gameSelection
/* #NOAPP */
	.comm	scorePending,3,1
	.comm	deferredScore,4,1
	.section	.text.ScoreReset,"ax",@progbits
	.type	ScoreReset, @function
ScoreReset:
	ldi r26,lo8(21)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 2) * 2)
1:
/* prologue: function */
/* frame size = 21 */
/* stack size = 23 */
.L__stack_usage = 23
	ldi r22,0
	movw r24,r28
	adiw r24,1
	call ScoreIO
	ldi r20,lo8(7)
	ldi r21,0
	ldi r22,0
	ldi r23,0
	movw r24,r28
	adiw r24,1
	call memset
	ldi r30,lo8(scorePending)
	ldi r31,hi8(scorePending)
	std Z+2,__zero_reg__
	std Z+1,__zero_reg__
	st Z,__zero_reg__
	sts deferredScore,__zero_reg__
	sts deferredScore+1,__zero_reg__
	sts deferredScore+2,__zero_reg__
	sts deferredScore+3,__zero_reg__
	sts gameSelection,__zero_reg__
	ldi r30,lo8(nativeRandom)
	ldi r31,hi8(nativeRandom)
	ldd r24,Z+5
	andi r24,lo8(1)
	std Z+5,r24
	ldi r22,lo8(1)
	movw r24,r28
	adiw r24,1
	call ScoreIO
/* epilogue start */
	adiw r28,21
	ldi r30, lo8(2)
	jmp __epilogue_restores__ + ((18 - 2) * 2)
	.size	ScoreReset, .-ScoreReset
	.section	.text.ScoreUpdate,"ax",@progbits
	.type	ScoreUpdate, @function
ScoreUpdate:
	ldi r26,lo8(21)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 4) * 2)
1:
/* prologue: function */
/* frame size = 21 */
/* stack size = 25 */
.L__stack_usage = 25
	mov r17,r24
	mov r16,r22
	ldi r22,0
	movw r24,r28
	adiw r24,1
	call ScoreIO
	cpi r16,lo8(2)
	brlo .L146
.L155:
	lds r24,gameB
	ldi r16,lo8(1)
	ldi r17,0
	add r16,r28
	adc r17,r29
	ldi r25,lo8(7)
	mul r24,r25
	add r16,r0
	adc r17,r1
	clr __zero_reg__
	subi r16,-7
	sbci r17,-1
	ldi r20,lo8(7)
	ldi r21,0
	movw r22,r16
	movw r24,r28
	adiw r24,1
	call memcmp
	cp __zero_reg__,r24
	cpc __zero_reg__,r25
	brlt .+2
	rjmp .L156
	ldi r20,lo8(7)
	ldi r21,0
	movw r22,r28
	subi r22,-1
	sbci r23,-1
	movw r24,r16
	call memcpy
	rjmp .L156
.L146:
	tst r16
	breq .L149
	lds r24,nativeRandom+5
	mov r25,r24
	lsr r25
	ldd r18,Y+2
	add r25,r18
	std Y+2,r25
	andi r24,lo8(1)
	sts nativeRandom+5,r24
	lds r24,scorePending
	andi r24,lo8(63)
	ldd r25,Y+3
	add r24,r25
	std Y+3,r24
	ldd r25,Y+4
	lds r24,scorePending+1
	add r24,r25
	std Y+4,r24
	ldd r25,Y+5
	lds r24,scorePending+2
	add r24,r25
	std Y+5,r24
	ldi r24,lo8(-128)
	sts scorePending,r24
	sts scorePending+2,__zero_reg__
	sts scorePending+1,__zero_reg__
	ldi r25,lo8(4)
	rjmp .L150
.L149:
	mov r25,r17
	swap r25
	andi r25,lo8(15)
	subi r25,lo8(-(1))
	ldi r30,lo8(1)
	ldi r31,0
	add r30,r28
	adc r31,r29
	add r30,r25
	adc r31,__zero_reg__
	andi r17,lo8(15)
	ld r24,Z
	add r17,r24
	st Z,r17
.L150:
	lds r19,scorePending
	ldi r24,0
.L154:
	mov r20,r25
	ldi r21,0
	ldi r30,lo8(1)
	ldi r31,0
	add r30,r28
	adc r31,r29
	add r30,r20
	adc r31,r21
	ld r18,Z
	add r18,r24
	tst r25
	breq .L158
	cpi r18,lo8(20)
	brlo .L152
	ori r19,lo8(64)
.L152:
	ldi r24,lo8(1)
	cpi r18,lo8(10)
	brsh .L151
.L158:
	ldi r24,0
.L151:
	cpse r24,__zero_reg__
	subi r18,lo8(-(-10))
.L153:
	ldi r30,lo8(1)
	ldi r31,0
	add r30,r28
	adc r31,r29
	add r30,r20
	adc r31,r21
	st Z,r18
	subi r25,1
	brcc .L154
	sts scorePending,r19
	cpi r16,lo8(1)
	breq .+2
	rjmp .L155
.L156:
	ldi r22,lo8(1)
	movw r24,r28
	adiw r24,1
	call ScoreIO
	ldd r24,Y+3
/* epilogue start */
	adiw r28,21
	ldi r30, lo8(4)
	jmp __epilogue_restores__ + ((18 - 4) * 2)
	.size	ScoreUpdate, .-ScoreUpdate
	.section	.text.ScoreTopTick,"ax",@progbits
	.type	ScoreTopTick, @function
ScoreTopTick:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	lds r24,scorePending
	sbrs r24,7
	rjmp .L162
	andi r24,lo8(127)
	sts scorePending,r24
	ldi r22,lo8(2)
	ldi r24,0
	call ScoreUpdate
.L162:
	ret
	.size	ScoreTopTick, .-ScoreTopTick
	.section	.text.ScoreKillBonus,"ax",@progbits
	.type	ScoreKillBonus, @function
ScoreKillBonus:
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	mov r29,r24
	movw r30,r22
	mov r17,r20
	ldd r24,Z+2
	ldd r25,Z+3
	or r24,r25
	brne .L175
	ldd r24,Z+8
	tst r24
	breq .L165
	ldi r24,lo8(2)
	rjmp .L165
.L175:
	ldi r24,lo8(4)
.L165:
	ldi r28,lo8(1)
	ldd r25,Z+13
	cpi r25,lo8(2)
	breq .L166
	ldi r28,0
.L166:
	add r28,r24
	mov r24,r29
	lsl r24
	add r24,r29
	lsl r24
	subi r24,lo8(-(112))
	add r24,r28
	ldi r25,0
	call ReadRuleByte
	cpi r24,lo8(-1)
	brne 1f
	rjmp .L164
1:
	lds r25,gameSelection
	subi r25,lo8(-(1))
	sts gameSelection,r25
	cpse r29,__zero_reg__
	rjmp .L169
	cpi r25,lo8(12)
	brne .L172
	sts gameSelection,__zero_reg__
	cpi r28,lo8(5)
	brne .L172
	ldi r24,lo8(25)
	ldi r17,0
	rjmp .L172
.L169:
	cpi r29,lo8(6)
	breq .L171
	cpi r29,lo8(8)
	brne .L172
.L171:
	lds r25,nativeRandom+2
	andi r25,lo8(3)
	add r17,r25
.L172:
	add r24,r17
	subi r24,lo8(-(-42))
	ldi r25,0
	call ReadRuleByte
	mov r30,r24
	swap r30
	andi r30,lo8(15)
	cpi r30,4
	brsh .L164
; Actors handled on the live strike field queue points for the next
; field. Regular strikes applied a field later award points directly.
	mov r18,r29
	subi r18,4
	cpi r18,11
	brlo .Lscore_defer
	cpi r29,16
	breq .Lscore_defer
	cpi r29,2
	breq .Lscore_defer
	cpi r29,1
	brne .Lscore_immediate
	lds r18,turnFlags
	sbrs r18,3
	rjmp .Lscore_immediate
.Lscore_defer:
	clr r31
	subi r30,lo8(-(deferredScore))
	sbci r31,hi8(-(deferredScore))
	rjmp .Lscore_accumulate
.Lscore_immediate:
	tst r30
	brne .L173
	lsl r24
	lds r25,nativeRandom+5
	add r24,r25
	sts nativeRandom+5,r24
	rjmp .L164
.L173:
	ldi r31,0
	subi r30,lo8(-(scorePending-1))
	sbci r31,hi8(-(scorePending-1))
.Lscore_accumulate:
	andi r24,lo8(15)
	ld r25,Z
	add r24,r25
	st Z,r24
.L164:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	ret
	.size	ScoreKillBonus, .-ScoreKillBonus
	.section	.text.KnockGripperAward,"ax",@progbits
	.type	KnockGripperAward, @function
KnockGripperAward:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	movw r28,r24
	movw r16,r22
	cpi r20,lo8(-1)
	breq .L184
	ldd r24,Y+6
	call ScoreKillBonus
.L184:
	movw r24,r28
	call TomTomHeight
	ldi r25,lo8(3)
	std Y+2,r25
	ldd r25,Y+8
	mov r18,r25
	andi r18,lo8(1)
	std Y+5,r18
	ldd r18,Y+6
	cpi r18,lo8(1)
	brne .L185
	andi r25,lo8(16)
	std Y+5,r25
	ldd r18,Y+7
	lsr r18
	lsr r18
	ldi r25,lo8(8)
	mul r18,r25
	movw r18,r0
	clr __zero_reg__
	std Y+7,r18
.L185:
	std Y+3,__zero_reg__
	neg r24
	std Y+8,r24
	ldi r24,lo8(1)
	ld r20,Y
	ldd r21,Y+1
	movw r30,r16
	ld r18,Z
	ldd r19,Z+1
	cp r20,r18
	cpc r21,r19
	brlt .L186
	ldi r24,0
.L186:
	std Y+4,r24
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	KnockGripperAward, .-KnockGripperAward
	.section	.text.KnockGripper,"ax",@progbits
	.type	KnockGripper, @function
KnockGripper:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r20,0
	jmp KnockGripperAward
	.size	KnockGripper, .-KnockGripper
	.section	.text.DirectedAxis,"ax",@progbits
	.type	DirectedAxis, @function
DirectedAxis:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldi r24,lo8(1)
	cp r30,r20
	cpc r31,r21
	brlt .L192
	cp r30,r20
	cpc r31,r21
	breq .L193
	cp r18,r30
	cpc r19,r31
	brge .L193
	ldi r24,0
.L193:
	andi r24,lo8(1)
	ret
.L192:
	cp r22,r20
	cpc r23,r21
	brge .L195
	ldi r24,0
.L195:
	ret
	.size	DirectedAxis, .-DirectedAxis
	.section	.text.PlayerHurtHitsBox,"ax",@progbits
	.type	PlayerHurtHitsBox, @function
PlayerHurtHitsBox:
	KFU_SAVE_ZERO 13
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 13 */
.L__stack_usage = 13
	movw r28,r24
	movw r8,r22
	movw r12,r20
	movw r10,r18
	mov r7,r14
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	movw r26,r24
	sbiw r24,5
	movw r22,r26
	subi r22,-5
	sbci r23,-1
	ldd r18,Y+2
	ldd r19,Y+3
	or r18,r19
	brne .L212
	ldi r18,lo8(1)
	ldd r19,Y+11
	cpi r19,lo8(10)
	breq .L199
	ldi r18,0
	rjmp .L199
.L212:
	ldi r18,lo8(1)
.L199:
	sbrs r18,0
	rjmp .L201
	ldd r24,Y+13
	cpse r24,__zero_reg__
	rjmp .L213
	ldd r18,Y+11
	cpi r18,lo8(11)
	brlo .L203
	ldi r18,lo8(10)
	rjmp .L203
.L213:
	ldi r18,lo8(4)
.L203:
	ldi r19,0
	movw r30,r18
	subi r30,lo8(-(tops.2634))
	sbci r31,hi8(-(tops.2634))
/* #APP */
 ;  269 "../combat.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	mov r20,r30
	ldi r21,0
	movw r30,r18
	subi r30,lo8(-(bottoms.2635))
	sbci r31,hi8(-(bottoms.2635))
/* #APP */
 ;  270 "../combat.h" 1
	lpm r18, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r19,0
	ldd r24,Y+7
	cpse r24,__zero_reg__
	rjmp .L215
	ldi r22,lo8(4)
	ldi r23,0
	rjmp .L204
.L215:
	ldi r22,lo8(-4)
	ldi r23,lo8(-1)
.L204:
	add r22,r26
	adc r23,r27
	movw r24,r26
	rjmp .L205
.L201:
	ldd r18,Y+8
	tst r18
	breq .L227
	ldi r18,lo8(-72)
	ldi r19,0
	ldi r20,lo8(-100)
	ldi r21,0
	rjmp .L205
.L227:
	ldd r18,Y+17
	tst r18
	breq .L217
	ldd r18,Y+19
	cpse r18,__zero_reg__
	rjmp .L217
	ldi r18,lo8(-72)
	ldi r19,0
.L225:
	ldi r20,lo8(-110)
	ldi r21,0
.L205:
	movw r14,r20
	ldi r30,47
	sub r14,r30
	sbc r15,__zero_reg__
	movw r28,r18
	sbiw r28,47
	tst r7
	breq .L207
	movw r18,r22
	movw r20,r24
	movw r22,r12
	movw r24,r8
	call DirectedAxis
	tst r24
	breq .L219
	movw r18,r28
	movw r20,r14
	movw r22,r16
	movw r24,r10
	rjmp .L226
.L207:
	movw r18,r12
	movw r20,r8
	call DirectedAxis
	tst r24
	breq .L219
	movw r18,r16
	movw r20,r10
	movw r22,r28
	movw r24,r14
.L226:
	call DirectedAxis
	rjmp .L210
.L219:
	ldi r24,0
	ldi r25,0
.L210:
	andi r24,lo8(1)
/* epilogue start */
	jmp KfuRestoreZero13
.L217:
	ldi r18,lo8(-67)
	ldi r19,0
	rjmp .L225
	.size	PlayerHurtHitsBox, .-PlayerHurtHitsBox
	.section	.text.KnifeIO,"ax",@progbits
	.type	KnifeIO, @function
KnifeIO:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  6 "../knife_io_avr.h" 1
	lds r19,playerFloor
	cpi r19,3
	brlo 1f
	movw r24,r20
	mov r20,r18
	subi r22,-5
	jmp MothIO
1: movw r30,r24
	sbrc r22,1
	rjmp 2f
	adiw r30,45
	rjmp 3f
2: ldi r30,lo8(extraKnives)
	ldi r31,hi8(extraKnives)
3: andi r22,1
	ldi r19,6
	mul r22,r19
	add r30,r0
	adc r31,r1
	clr __zero_reg__
	movw r26,r20
	tst r18
	brne 4f
	movw r24,r26
	movw r26,r30
	movw r30,r24
4: ld r0,X+
	st Z+,r0
	dec r19
	brne 4b
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	KnifeIO, .-KnifeIO
	.section	.text.ResetUpperKnives,"ax",@progbits
	.type	ResetUpperKnives, @function
ResetUpperKnives:
	lds r24,playerFloor
	cpi r24,3
	brsh 1f
	ret
1:
	push r14
	push r15
	push r17
	push r28
	push r29
	; Allocate and initialize the six-byte SPI record together.
	.rept 6
	push __zero_reg__
	.endr
	in r28,__SP_L__
	in r29,__SP_H__
/* prologue: function */
/* frame size = 6 */
/* stack size = 11 */
.L__stack_usage = 11
	movw r24,r28
	adiw r24,1
	movw r14,r24
	ldi r17,0
.L231:
	ldi r18,lo8(1)
	movw r20,r14
	mov r22,r17
	ldi r24,0
	ldi r25,0
	call KnifeIO
	subi r17,lo8(-(1))
	cpi r17,lo8(4)
	brne .L231
/* epilogue start */
; Discard the six-byte record.
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r29
	pop r28
	pop r17
	pop r15
	pop r14
	ret
	.size	ResetUpperKnives, .-ResetUpperKnives
	.section	.text.ThrowerMove,"ax",@progbits
	.type	ThrowerMove, @function
ThrowerMove:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
/* #APP */
 ;  5 "../thrower_move_avr.h" 1
	ldd r25,Z+7
	mov r18,r25
	andi r25,131
	andi r18,124
	subi r18,-68
	mov r24,r18
	andi r24,124
	or r25,r24
	std Z+7,r25
	ldi r24,16
	sbrc r18,7
	ldi r24,32
	clr r19
	ldd r25,Z+4
	tst r25
	brne 1f
	neg r24
	com r19
1: ld r25,Z
	add r24,r25
	ldd r25,Z+1
	adc r19,r25
	st Z,r24
	std Z+1,r19
 ;  0 "" 2
/* #NOAPP */
	ret
	.size	ThrowerMove, .-ThrowerMove
	.section	.progmem.data.ThrowerHeights,"a",@progbits
	.type	ThrowerHeights, @object
	.size	ThrowerHeights, 5
ThrowerHeights:
	.byte	64,64,86,86,102
	.section	.progmem.data.ThrowerWaits,"a",@progbits
	.type	ThrowerWaits, @object
	.size	ThrowerWaits, 4
ThrowerWaits:
	.byte	9,11,17,13
	.section	.text.ThrowerAI,"ax",@progbits
	.type	ThrowerAI, @function
ThrowerAI:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  9 "../thrower_ai_avr.h" 1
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
	rcall .+0
	rcall .+0
	rcall .+0
	movw r12,r24
	movw r28,r22
	movw r10,r20
	movw r8,r18
	clr r14
	movw r30,r24
1: cp r30,r28
	cpc r31,r29
	breq 2f
	adiw r30,9
	inc r14
	rjmp 1b
2: mov r17,r11
	andi r17,1
	ldd r16,Y+5
	mov r15,r16
	lsr r15
	lsr r15
	lsr r15
	andi r16,7
	sbrs r11,1
	rjmp .Lta_walk
	ldd r18,Y+8
	sbrc r18,5
	rjmp .Lta_prepare
	cpi r16,3
	brlo 3f
	rjmp .Lta_animate
3: andi r16,1
	sbrs r18,6
	rjmp .Lta_distance
	lds r19,playerFloor
	cpi r19,4
	brne 4f
	ldi r19,80
	cp r10,r19
	brlo 4f
	rjmp .Lta_stop
4: ldd r19,Y+3
	tst r19
	brne 5f
	rjmp .Lta_prepare
5: rjmp .Lta_stop
.Lta_distance: sbrc r10,7
	rjmp .Lta_walk
	ldi r19,80
	cp r10,r19
	brlo .Lta_near
	mov r19,r18
	andi r19,7
	cpi r19,1
	brne 6f
	ori r18,8
	std Y+8,r18
6: ldd r18,Y+4
	cp r17,r18
	breq 7f
	ldi r19,1
	eor r18,r19
	std Y+4,r18
7: rjmp .Lta_walk
.Lta_near: ldi r19,11
	cp r10,r19
	brsh 8f
	ldi r19,15
	std Y+3,r19
	mov r19,r17
	ldi r18,1
	eor r19,r18
	std Y+4,r19
	rjmp .Lta_walk
8: ldi r19,74
	cp r10,r19
	brsh .Lta_wait
	ldd r19,Y+3
	tst r19
	brne 9f
	rjmp .Lta_prepare
9: mov r19,r18
	andi r19,7
	breq 10f
	cpi r19,1
	brne .Lta_wait
	sbrs r18,3
	rjmp .Lta_wait
10: ldd r19,Y+4
	cp r17,r19
	brne 11f
	ldi r18,1
	eor r19,r18
	std Y+4,r19
11: rjmp .Lta_walk
.Lta_wait: mov r19,r18
	andi r19,7
	cpi r19,1
	breq 12f
	andi r18,247
	std Y+8,r18
12: ldd r19,Y+3
	tst r19
	brne 13f
	rjmp .Lta_prepare
13: ldd r19,Y+4
	cp r17,r19
	breq .Lta_stop
	rjmp .Lta_walk
.Lta_stop: std Y+4,r17
	clr r16
	rjmp .Lta_done
.Lta_prepare: movw r24,r12
	mov r22,r14
	in r20,__SP_L__
	in r21,__SP_H__
	subi r20,-1
	sbci r21,-1
	clr r18
	call KnifeIO
	in r30,__SP_L__
	in r31,__SP_H__
	ldd r18,Z+4
	tst r18
	breq 14f
	ldi r16,2
	rjmp .Lta_done
14: clr r15
	ldd r18,Y+8
	bst r18,5
	andi r18,223
	std Y+8,r18
	std Y+4,r17
	cpi r16,4
	breq .Lta_animate
	cpi r16,6
	breq .Lta_animate
	lds r18,dragonCount
	cpi r18,2
	brsh 15f
	ldi r30,lo8(ThrowerHeights)
	ldi r31,hi8(ThrowerHeights)
	lds r18,playerFloor
	add r30,r18
	adc r31,__zero_reg__
	lpm r18,Z
	rjmp 16f
15: ldi r19,102
	breq 17f
	ldi r19,128
17: mov r18,r19
16: ldi r16,3
	cp r8,r18
	brsh 18f
	ldi r16,5
18: ldi r18,14
; The opening round applies retaliation a field later.
	brtc .Lta_windup
	lds r19,turnFlags
	sbrc r19,3
	rjmp .Lta_windup
	dec r18
.Lta_windup:
	mov r15,r18
	rjmp .Lta_done
.Lta_animate: tst r15
	breq 19f
	rjmp .Lta_done
19: cpi r16,4
	breq .Lta_burst
	cpi r16,6
	breq .Lta_burst
	inc r16
	ld r24,Y
	ldd r25,Y+1
	.rept 4
	asr r25
	ror r24
	.endr
	ldd r18,Y+4
	tst r18
	breq 20f
	adiw r24,12
	rjmp 21f
20: sbiw r24,4
21: in r30,__SP_L__
	in r31,__SP_H__
	std Z+1,r24
	std Z+2,r25
	ldi r19,97
	cpi r16,6
	brne 22f
	ldi r19,121
22: std Z+3,r19
	ldi r19,1
	std Z+4,r19
	std Z+5,r18
	std Z+6,__zero_reg__
	movw r24,r12
	mov r22,r14
	movw r20,r30
	subi r20,-1
	sbci r21,-1
	ldi r18,1
	call KnifeIO
	movw r30,r12
	adiw r30,63
	ldd r18,Z+2
	ori r18,4
	std Z+2,r18
	ldi r18,14
	mov r15,r18
	rjmp .Lta_done
.Lta_burst: mov r18,r9
	andi r18,3
	ldi r30,lo8(ThrowerWaits)
	ldi r31,hi8(ThrowerWaits)
	add r30,r18
	adc r31,__zero_reg__
	lpm r18,Z
	std Y+3,r18
	call DifficultyBand
	clr r25
	subi r24,lo8(-604)
	sbci r25,hi8(-604)
	call ReadRuleByte
	ldd r18,Y+8
	mov r19,r18
	andi r19,7
	inc r19
	andi r18,248
	mov r20,r19
	andi r20,7
	or r18,r20
	mov r20,r24
	andi r20,15
	cp r19,r20
	breq 23f
	ldi r16,2
	rjmp 24f
23: swap r24
	andi r24,15
	std Y+3,r24
	ldd r19,Y+4
	ldi r20,1
	eor r19,r20
	std Y+4,r19
	andi r18,248
	clr r16
24: std Y+8,r18
	rjmp .Lta_done
.Lta_walk: ld r24,Y
	ldd r25,Y+1
	.rept 4
	asr r25
	ror r24
	.endr
	lds r19,playerFloor
	ldd r18,Y+4
	tst r18
	brne .Lta_right
	ldi r20,74
	clr r21
	sbrc r19,0
	ldi r20,16
	cpi r19,4
	brne 25f
	movw r30,r12
	adiw r30,63
	ldd r18,Z+1
	sbiw r30,63
	cpi r18,1
	brne 26f
	ldd r18,Z+38
	tst r18
	breq 25f
26: clr r20
	ldi r21,3
25: cp r24,r20
	cpc r25,r21
	brlo .Lta_edge
	rjmp .Lta_noedge
.Lta_right: ldi r20,lo8(1776)
	ldi r21,hi8(1776)
	sbrs r19,0
	rjmp 27f
	ldi r20,lo8(1712)
	ldi r21,hi8(1712)
27: cp r24,r20
	cpc r25,r21
	brlt .Lta_noedge
	cpi r24,lo8(1792)
	ldi r20,hi8(1792)
	cpc r25,r20
	brge .Lta_noedge
.Lta_edge: ldi r19,64
	rjmp 28f
.Lta_noedge: clr r19
28: ldd r18,Y+8
	andi r18,191
	or r18,r19
	std Y+8,r18
	tst r15
	brne 29f
	ldi r18,1
	eor r16,r18
	ldi r18,7
	mov r15,r18
29: tst r19
	breq 30f
	clr r16
	rjmp .Lta_done
30: movw r24,r28
	call ThrowerMove
.Lta_done: mov r18,r15
	lsl r18
	lsl r18
	lsl r18
	or r18,r16
	std Y+5,r18
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r29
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
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	ThrowerAI, .-ThrowerAI
	.section	.text.UpdateThrower,"ax",@progbits
	.type	UpdateThrower, @function
UpdateThrower:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  12 "../thrower_update_avr.h" 1
	push r12
	push r13
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
	movw r12,r24
	movw r28,r22
	ldd r18,Y+5
	cpi r18,8
	brlo 1f
	subi r18,8
	std Y+5,r18
1: lds r18,nativeRandom+4
	andi r18,15
	cpi r18,10
	brne 2f
	ldd r18,Y+3
	tst r18
	breq 2f
	dec r18
	std Y+3,r18
2: ld r24,Y
	ldd r25,Y+1
	movw r14,r24
	lds r18,publishedPlayerX
	lds r19,publishedPlayerX+1
	sub r24,r18
	sbc r25,r19
	.rept 4
	asr r25
	ror r24
	asr r15
	ror r14
	.endr
	sbrs r25,7
	rjmp 3f
	com r24
	rjmp 4f
3: subi r24,1
4: mov r16,r24
	clr r17
	ldd r18,Y+8
	sbrc r18,4
	inc r17
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call PlayerCameraAt
	sub r14,r24
	sbc r15,r25
	tst r15
	brne 5f
	ldi r18,2
	or r17,r18
5: clr r24
	clr r25
	call GetPrngNumber
	movw r24,r12
	movw r22,r28
	movw r20,r16
	lds r18,nativeRandom
	lds r19,nativeRandom+1
	pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r14
	pop r13
	pop r12
	jmp ThrowerAI
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdateThrower, .-UpdateThrower
	.section	.text.UpdateKnives,"ax",@progbits
	.type	UpdateKnives, @function
UpdateKnives:
	ldi r26,lo8(6)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 16) * 2)
1:
/* prologue: function */
/* frame size = 6 */
/* stack size = 22 */
.L__stack_usage = 22
	movw r10,r24
	movw r12,r22
	movw r24,r22
	call PlayerCamera
	movw r8,r24
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call PlayerCameraAt
	movw r6,r8
	sub r6,r24
	sbc r7,r25
	ldi r24,lo8(4)
	mov r15,r24
	movw r4,r10
	ldi r24,66
	add r4,r24
	adc r5,__zero_reg__
.L237:
	dec r15
	ldi r31,lo8(-1)
	cp r15,r31
	brne .+2
	rjmp .L258
	ldi r18,0
	movw r20,r28
	subi r20,-1
	sbci r21,-1
	mov r22,r15
	movw r24,r10
	call KnifeIO
	ldd r24,Y+4
	tst r24
	breq .L237
	ldd r18,Y+3
	ldi r19,0
	ldd r22,Y+1
	ldd r23,Y+2
	movw r16,r18
	subi r16,-4
	sbci r17,-1
	subi r18,-7
	sbci r19,-1
	movw r20,r22
	subi r20,-1
	sbci r21,-1
	add r20,r6
	adc r21,r7
	subi r22,1
	sbc r23,__zero_reg__
	add r22,r6
	adc r23,r7
	clr r14
	inc r14
	movw r24,r12
	call PlayerHurtHitsBox
	tst r24
	breq .L239
	std Y+4,__zero_reg__
	movw r30,r12
	ldd r24,Z+16
	tst r24
	brne .+2
	rjmp .L245
	ldi r22,lo8(12)
	movw r24,r12
	call DamagePlayer
	movw r30,r4
	ld r24,Z
	ori r24,lo8(4)
	st Z,r24
	movw r30,r12
	ldd r24,Z+16
	cpse r24,__zero_reg__
	rjmp .L241
	movw r24,r12
	call StartPlayerDeath
	rjmp .L245
.L241:
	movw r30,r12
	ldd r24,Z+2
	ldd r25,Z+3
	or r24,r25
	breq .L242
	movw r24,r12
	call RedirectPlayerHit
.L242:
	movw r30,r12
	ldd r24,Z+18
	ori r24,lo8(-128)
	std Z+18,r24
	ldd r24,Z+15
	andi r24,lo8(-89)
	ori r24,lo8(64)
	std Z+15,r24
	rjmp .L245
.L239:
	call DifficultyBand
	ldd r20,Y+6
	mov r30,r24
	ldi r31,0
	subi r30,lo8(-(fraction.2698))
	sbci r31,hi8(-(fraction.2698))
/* #APP */
 ;  309 "../combat.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	add r30,r20
	std Y+6,r30
	lsr r24
	ldi r25,0
	adiw r24,2
	ldi r18,lo8(1)
	ldi r19,0
	cp r30,r20
	brlo .L243
	ldi r18,0
	ldi r19,0
.L243:
	add r24,r18
	adc r25,r19
	ldd r18,Y+1
	ldd r19,Y+2
	ldd r20,Y+5
	cpse r20,__zero_reg__
	rjmp .L244
	neg r25
	neg r24
	sbc r25,__zero_reg__
.L244:
	add r24,r18
	adc r25,r19
	std Y+2,r25
	std Y+1,r24
	sbiw r24,4
	sub r24,r8
	sbc r25,r9
	cpi r24,-8
	cpc r25,__zero_reg__
	brlo .L245
	std Y+4,__zero_reg__
.L245:
	ldi r18,lo8(1)
	movw r20,r28
	subi r20,-1
	sbci r21,-1
	mov r22,r15
	movw r24,r10
	call KnifeIO
	rjmp .L237
.L258:
/* epilogue start */
	adiw r28,6
	ldi r30, lo8(16)
	jmp __epilogue_restores__ + ((18 - 16) * 2)
	.size	UpdateKnives, .-UpdateKnives
	.section	.text.StepEnemyFall,"ax",@progbits
	.type	StepEnemyFall, @function
StepEnemyFall:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  11 "../enemy_fall_avr.h" 1
	movw r26,r24
	movw r30,r24
	ldd r18,Z+3
	cpi r18,23
	brsh 1f
	inc r18
	std Z+3,r18
1: ldd r20,Z+8
	clr r21
	sbrc r20,7
	dec r21
	ldi r30,lo8(playerDeathDeltas)
	ldi r31,hi8(playerDeathDeltas)
	add r30,r18
	adc r31,__zero_reg__
	lpm r18,Z
	clr r19
	sbrc r18,7
	dec r19
	add r20,r18
	adc r21,r19
	movw r30,r26
	std Z+8,r20
	movw r26,r22
	ld r18,X
	subi r18,128
	st X,r18
	ldi r18,16
	brcs 2f
	ldi r18,32
2: ldd r19,Z+4
	tst r19
	breq 3f
	neg r18
3: clr r19
	sbrc r18,7
	dec r19
	ld r24,Z
	ldd r25,Z+1
	add r24,r18
	adc r25,r19
	std Z+1,r25
	st Z,r24
	ldi r24,1
	subi r20,81
	sbci r21,0
	brge 4f
	clr r24
4: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	StepEnemyFall, .-StepEnemyFall
	.section	.text.BeginStairExit,"ax",@progbits
	.type	BeginStairExit, @function
BeginStairExit:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  12 "../begin_stair_exit_avr.h" 1
	lds r18,playerFloor
	andi r18,1
	movw r30,r24
	adiw r30,63
	ldd r19,Z+7
	sbiw r30,27
	ldi r20,26
1: st Z+,__zero_reg__
	dec r20
	brne 1b
	mov r21,r18
	lsl r21
	lsl r21
	std Z+1,r21
	ldi r20,3
	std Z+2,r20
	ldi r20,112
	std Z+8,r20
	movw r30,r24
	adiw r30,2
	st Z,__zero_reg__
	adiw r30,34
	ldi r20,1
	tst r18
	breq 2f
	ldi r20,15
2: st Z,__zero_reg__
	std Z+1,r20
	std Z+4,r18
	ldi r20,3
	std Z+6,r20
	std Z+7,r19
	lds r20,nativeRandom+4
	andi r20,15
	ori r20,80
	sts nativeRandom+4,r20
	ldi r30,lo8(retiredGroups)
	ldi r31,hi8(retiredGroups)
	ldd r20,Z+11
	inc r20
	brne 4f
	ldi r20,12
3: st Z+,__zero_reg__
	dec r20
	brne 3b
4: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	BeginStairExit, .-BeginStairExit
	.section	.text.UpdateStairExit,"ax",@progbits
	.type	UpdateStairExit, @function
UpdateStairExit:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldd r24,Z+63
	mov r20,r24
	andi r20,lo8(4)
	sbrs r24,2
	rjmp .L262
	ldd r22,Z+36
	ldd r23,Z+37
	ldi r18,0
	ldi r19,lo8(16)
	sub r18,r22
	sbc r19,r23
	std Z+37,r19
	std Z+36,r18
	ldd r18,Z+40
	ldi r25,lo8(1)
	eor r25,r18
	std Z+40,r25
.L262:
	ldd r25,Z+61
	cpse r25,__zero_reg__
	rjmp .L263
	lds r24,nativeRandom+4
	cpi r24,lo8(16)
	brlo .+2
	rjmp .L265
	ldi r24,lo8(1)
	std Z+38,r24
	lds r24,playerFloor
	cpi r24,lo8(4)
	brne .L266
	ldi r24,lo8(10)
	movw r26,r30
	subi r26,-64
	sbci r27,-1
	st X,r24
	rjmp .L265
.L266:
	ldi r24,lo8(4)
	rjmp .L290
.L263:
	cpi r25,lo8(4)
	brne .L267
	ldi r24,lo8(1)
	rjmp .L290
.L267:
	ldd r18,Z+39
	tst r18
	breq .L268
	subi r18,lo8(-(-1))
	std Z+39,r18
	cpi r25,lo8(2)
	brne .L269
	cpse r18,__zero_reg__
	rjmp .L270
.L278:
	ldi r25,lo8(9)
	std Z+39,r25
	ldd r18,Z+41
	ldi r25,lo8(1)
	eor r25,r18
	std Z+41,r25
	movw r26,r30
	subi r26,-65
	sbci r27,-1
	ld r25,X
	ori r25,lo8(8)
	st X,r25
	rjmp .L270
.L268:
	cpi r25,lo8(2)
	breq .L278
.L269:
	cpi r25,lo8(1)
	brne .L272
	movw r26,r30
	subi r26,-70
	sbci r27,-1
	ld r24,X
	subi r24,lo8(-(-2))
	st X,r24
	ldd r18,Z+36
	ldd r19,Z+37
	subi r18,-32
	sbci r19,-1
	std Z+37,r19
	std Z+36,r18
	cpse r24,__zero_reg__
	rjmp .L265
	ldi r24,lo8(2)
.L290:
	std Z+61,r24
	rjmp .L265
.L272:
	cpi r25,lo8(3)
	brsh .L288
.L270:
	ldd r18,Z+36
	ldd r19,Z+37
	bst r24,2
	clr r24
	bld r24,0
	subi r24,lo8(-(91))
	ldi r21,lo8(16)
	mul r24,r21
	movw r24,r0
	clr __zero_reg__
	ldd r22,Z+43
	ldi r21,lo8(-128)
	add r21,r22
	std Z+43,r21
	cp r21,r22
	brsh .L273
	cp r24,r18
	cpc r25,r19
	brge .L274
	movw r22,r18
	subi r22,16
	sbc r23,__zero_reg__
	rjmp .L289
.L274:
	cp r18,r24
	cpc r19,r25
	brge .L273
	movw r22,r18
	subi r22,-16
	sbci r23,-1
.L289:
	std Z+37,r23
	std Z+36,r22
.L273:
	cp r18,r24
	cpc r19,r25
	brne .L265
	ldi r24,lo8(3)
	std Z+61,r24
	ldi r24,lo8(2)
	std Z+41,r24
	ldi r24,lo8(4)
	std Z+39,r24
	std Z+40,__zero_reg__
	rjmp .L265
.L288:
	ldd r24,Z+39
	tst r24
	breq .L291
.L265:
	tst r20
	breq .L261
	ldd r18,Z+36
	ldd r19,Z+37
	ldi r24,0
	ldi r25,lo8(16)
	sub r24,r18
	sbc r25,r19
	std Z+37,r25
	std Z+36,r24
	ldd r25,Z+40
	ldi r24,lo8(1)
	eor r24,r25
	std Z+40,r24
	ret
.L291:
	ldi r24,lo8(12)
	std Z+39,r24
	ldd r25,Z+41
	ldi r24,lo8(3)
	eor r24,r25
	std Z+41,r24
	movw r26,r30
	subi r26,-65
	sbci r27,-1
	ld r25,X
	ori r25,lo8(8)
	st X,r25
	cpi r24,lo8(1)
	brne .L265
	ldd r24,Z+44
	cpi r24,lo8(72)
	brlo .L275
	std Z+38,__zero_reg__
	ldi r24,lo8(2)
	sbiw r26,1
	st X,r24
	std Z+61,__zero_reg__
	rjmp .L265
.L275:
	subi r24,lo8(-(8))
	std Z+44,r24
	ldd r24,Z+36
	ldd r25,Z+37
	subi r24,-128
	sbc r25,__zero_reg__
	std Z+37,r25
	std Z+36,r24
	rjmp .L265
.L261:
	ret
	.size	UpdateStairExit, .-UpdateStairExit
	.section	.text.StartStaffAttack,"ax",@progbits
	.type	StartStaffAttack, @function
StartStaffAttack:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
	ldi r24,lo8(4)
	std Y+2,r24
	ldd r24,Y+6
	cpi r24,lo8(11)
	breq .L295
	ldi r18,0
	ldi r19,0
	rjmp .L293
.L295:
	ldi r18,lo8(8)
	ldi r19,0
.L293:
	lds r24,dragonCount
	cpse r24,__zero_reg__
	rjmp .L296
	ldi r24,0
	ldi r25,0
	rjmp .L294
.L296:
	ldi r24,lo8(4)
	ldi r25,0
.L294:
	add r24,r18
	adc r25,r19
	andi r22,lo8(3)
	add r24,r22
	adc r25,__zero_reg__
	subi r24,-63
	sbci r25,-2
	call ReadRuleByte
	std Y+3,r24
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	StartStaffAttack, .-StartStaffAttack
	.section	.text.StaffWalk,"ax",@progbits
	.type	StaffWalk, @function
StaffWalk:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r22
	ldd r18,Z+3
	cpse r18,__zero_reg__
	rjmp .L298
	ldi r18,lo8(9)
	std Z+3,r18
	ldd r18,Z+5
	ldd r19,Z+6
	andi r19,lo8(-9)
	cpi r19,lo8(4)
	breq .L302
	ldi r19,lo8(8)
	rjmp .L299
.L302:
	ldi r19,lo8(1)
.L299:
	eor r18,r19
	std Z+5,r18
.L298:
	movw r26,r24
	subi r26,-70
	sbci r27,-1
	ld r25,X
	ldi r24,lo8(-64)
	add r24,r25
	st X,r24
	cp r24,r25
	brsh .L297
	ld r24,Z
	ldd r25,Z+1
	ldd r18,Z+4
	cp r18,r20
	breq .L303
	ldi r18,lo8(-16)
	ldi r19,lo8(-1)
	rjmp .L301
.L303:
	ldi r18,lo8(16)
	ldi r19,0
.L301:
	add r24,r18
	adc r25,r19
	std Z+1,r25
	st Z,r24
.L297:
	ret
	.size	StaffWalk, .-StaffWalk
	.section	.text.SelectStaffAttack,"ax",@progbits
	.type	SelectStaffAttack, @function
SelectStaffAttack:
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	movw r28,r24
	mov r24,r22
	mov r17,r20
	ldd r25,Y+6
	cpi r25,lo8(11)
	breq .L307
	ldi r22,0
	rjmp .L305
.L307:
	ldi r22,lo8(2)
.L305:
	call BossAttackKind
	ldi r25,lo8(1)
	cpi r24,lo8(3)
	breq .L306
	ldi r25,0
.L306:
	std Y+8,r25
	mov r22,r17
	movw r24,r28
	call StartStaffAttack
/* epilogue start */
	pop r29
	pop r28
	pop r17
	ret
	.size	SelectStaffAttack, .-SelectStaffAttack
	.section	.text.TickStaffTimers,"ax",@progbits
	.type	TickStaffTimers, @function
TickStaffTimers:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r22
	ldd r18,Z+3
	tst r18
	breq .L312
	subi r18,lo8(-(-1))
	std Z+3,r18
.L312:
	lds r18,nativeRandom+4
	andi r18,lo8(15)
	movw r30,r24
	subi r30,-67
	sbci r31,-1
	st Z,r18
	cpi r18,lo8(10)
	brne .L311
	adiw r30,1
	ld r24,Z
	tst r24
	breq .L311
	subi r24,lo8(-(-1))
	st Z,r24
.L311:
	ret
	.size	TickStaffTimers, .-TickStaffTimers
	.section	.text.StaffCounterReaction,"ax",@progbits
	.type	StaffCounterReaction, @function
StaffCounterReaction:
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 3 */
.L__stack_usage = 3
	movw r28,r24
	mov r24,r20
	ldd r25,Y+42
	mov r20,r22
	ldi r21,0
	movw r30,r28
	subi r30,-69
	sbci r31,-1
	cpi r25,lo8(11)
	brne .L321
	cpi r20,-52
	cpc r21,__zero_reg__
	brlt .L336
	cpi r22,lo8(-27)
	brlo .L337
	ldi r25,lo8(2)
	rjmp .L322
.L336:
	ldi r25,lo8(1)
	rjmp .L322
.L337:
	ldi r25,lo8(3)
.L322:
	st Z,r25
	ldi r25,lo8(1)
	cpi r24,lo8(-88)
	brsh .L323
	ldi r25,0
.L323:
	std Y+44,r25
	ldd r25,Y+63
	sbrs r25,5
	rjmp .L324
	ldi r24,lo8(9)
	std Y+38,r24
	ldi r24,lo8(7)
	rjmp .L332
.L324:
	mov r22,r24
	movw r24,r28
	adiw r24,36
	call StartStaffAttack
	rjmp .L320
.L321:
	ldd r17,Y+38
	cpi r17,lo8(9)
	brne .L334
	ldd r18,Y+36
	ldd r19,Y+37
	ldd r25,Y+40
	cpse r25,__zero_reg__
	rjmp .L338
	ldi r26,lo8(-32)
	ldi r27,0
	rjmp .L327
.L338:
	ldi r26,lo8(32)
	ldi r27,lo8(-1)
.L327:
	add r18,r26
	adc r19,r27
	std Y+37,r19
	std Y+36,r18
	tst r25
	breq .L328
	cp r18,__zero_reg__
	sbci r19,7
	brge .L334
	ldi r18,0
	ldi r19,lo8(7)
	rjmp .L344
.L328:
	cpi r18,1
	sbci r19,20
	brlt .L334
	ldi r18,0
	ldi r19,lo8(20)
.L344:
	std Y+37,r19
	std Y+36,r18
.L334:
	cpi r20,-103
	cpc r21,__zero_reg__
	brlt .L329
	cpi r22,lo8(-27)
	brlo .L339
	ldi r25,lo8(2)
	rjmp .L330
.L339:
	ldi r25,lo8(3)
.L330:
	st Z,r25
	ldi r22,0
	call BossAttackKind
	ldi r25,lo8(1)
	cpi r24,lo8(3)
	breq .L331
	ldi r25,0
.L331:
	std Y+44,r25
	ldi r24,lo8(9)
	std Y+38,r24
	cpi r17,lo8(9)
	breq .L340
	ldi r24,lo8(16)
	rjmp .L332
.L340:
	ldi r24,lo8(28)
.L332:
	std Y+39,r24
	rjmp .L320
.L329:
	ldi r25,lo8(1)
	rjmp .L330
.L320:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	ret
	.size	StaffCounterReaction, .-StaffCounterReaction
	.section	.text.UpdateStaffAI,"ax",@progbits
	.type	UpdateStaffAI, @function
UpdateStaffAI:
	KFU_SAVE_ZERO 12
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 12 */
.L__stack_usage = 12
	movw r28,r24
	movw r10,r22
	mov r8,r20
	mov r9,r18
	movw r12,r24
	ldi r18,36
	add r12,r18
	adc r13,__zero_reg__
	movw r22,r12
	call TickStaffTimers
	ldd r17,Y+38
	cpi r17,lo8(1)
	brne .L346
	ldd r24,Y+36
	ldd r25,Y+37
	call ActorPixelX
	movw r14,r24
	movw r24,r10
	call ActorPixelX
	movw r20,r14
	sub r20,r24
	sbc r21,r25
	movw r24,r20
	sbrs r21,7
	rjmp .L347
	neg r25
	neg r24
	sbc r25,__zero_reg__
	rjmp .L348
.L347:
	sbiw r24,0
	breq .L349
.L348:
	sbiw r24,33
	brge .L349
	mov r18,r8
	ldi r19,0
	ldd r24,Y+42
	cpi r24,lo8(11)
	breq .L365
	ldi r24,lo8(-103)
	ldi r25,0
	rjmp .L350
.L365:
	ldi r24,lo8(-52)
	ldi r25,0
.L350:
	cp r18,r24
	cpc r19,r25
	brlt .L351
	ldi r21,lo8(-28)
	cp r21,r8
	brsh .L366
	ldi r17,lo8(2)
	rjmp .L351
.L366:
	ldi r17,lo8(3)
.L351:
	subi r28,-69
	sbci r29,-1
	st Y,r17
	rjmp .L375
.L349:
	ldi r20,lo8(1)
	rjmp .L376
.L346:
	cpi r17,lo8(8)
	brne .L353
	ldd r18,Y+40
	ldd r24,Y+36
	ldd r25,Y+37
	tst r18
	breq .L354
	call ActorPixelX
	rjmp .L355
.L354:
	call ActorPixelX
	ldi r18,lo8(-80)
	ldi r19,lo8(1)
	movw r20,r18
	sub r20,r24
	sbc r21,r25
	movw r24,r20
.L355:
	movw r30,r28
	subi r30,-68
	sbci r31,-1
	ld r18,Z
	tst r18
	breq .L356
	cpi r24,112
	cpc r25,__zero_reg__
	brge .L357
.L356:
	st Z,__zero_reg__
	ldi r24,lo8(1)
	rjmp .L377
.L357:
	ldi r20,0
.L376:
	movw r22,r12
	movw r24,r28
	call StaffWalk
	rjmp .L345
.L353:
	ldd r24,Y+39
	cpse r24,__zero_reg__
	rjmp .L345
	cpi r17,lo8(9)
	brne .L358
	mov r22,r16
	movw r24,r12
	call StartStaffAttack
	rjmp .L345
.L358:
	cpi r17,lo8(4)
	brne .L359
	ldi r24,lo8(7)
	std Y+38,r24
	ldd r24,Y+42
	cpi r24,lo8(11)
	breq .L367
	ldi r24,lo8(5)
	rjmp .L360
.L367:
	ldi r24,lo8(9)
.L360:
	std Y+39,r24
	subi r28,-65
	sbci r29,-1
	ld r24,Y
	ori r24,lo8(2)
	st Y,r24
	rjmp .L345
.L359:
	cpi r17,lo8(7)
	brne .L361
	call DifficultyBand
	ldi r25,lo8(5)
	std Y+38,r25
	cpi r24,lo8(3)
	brlo .L362
	ldi r24,lo8(2)
.L362:
	ldi r25,0
	ldd r18,Y+42
	cpi r18,lo8(11)
	breq .L368
	ldi r18,0
	ldi r19,0
	rjmp .L363
.L368:
	ldi r18,lo8(3)
	ldi r19,0
.L363:
	add r24,r18
	adc r25,r19
	subi r24,-86
	sbci r25,-3
	call ReadRuleByte
	std Y+39,r24
	rjmp .L345
.L361:
	cpi r17,lo8(5)
	brne .L345
	std Y+41,__zero_reg__
	movw r30,r28
	subi r30,-69
	sbci r31,-1
	ld r24,Z
	cpi r24,lo8(2)
	brlo .L364
	subi r24,lo8(-(-1))
	st Z,r24
.L375:
	mov r20,r16
	mov r22,r9
	movw r24,r12
	call SelectStaffAttack
	rjmp .L345
.L364:
	st Z,__zero_reg__
	ldi r22,lo8(80)
	mov r24,r16
	call BossWait
	movw r30,r28
	subi r30,-68
	sbci r31,-1
	st Z,r24
	ldi r24,lo8(8)
.L377:
	std Y+38,r24
.L345:
/* epilogue start */
	jmp KfuRestoreZero12
	.size	UpdateStaffAI, .-UpdateStaffAI
	.section	.text.BeginBoomerangPair,"ax",@progbits
	.type	BeginBoomerangPair, @function
BeginBoomerangPair:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
	ldd r24,Y+63
	andi r24,lo8(-13)
	mov r25,r22
	andi r25,lo8(1)
	sbrc r22,0
	ldi r25,lo8(4)
.L379:
	or r24,r25
	std Y+63,r24
	ldi r24,lo8(7)
	std Y+38,r24
	ldi r24,lo8(floorTwoWorkspace)
	ldi r25,hi8(floorTwoWorkspace)
	call StartBoomerang
	ldi r24,lo8(6)
	std Y+39,r24
	lds r22,floorTwoWorkspace+6
	lds r24,floorTwoWorkspace+2
	call BoomerangPose.isra.3
	std Y+41,r24
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	BeginBoomerangPair, .-BeginBoomerangPair
	.section	.text.UpdateBoomerangAI,"ax",@progbits
	.type	UpdateBoomerangAI, @function
UpdateBoomerangAI:
	KFU_SAVE_ZERO 11
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 11 */
.L__stack_usage = 11
	movw r28,r24
	mov r12,r20
	mov r13,r18
	movw r14,r24
	ldi r18,36
	add r14,r18
	adc r15,__zero_reg__
	movw r22,r14
	call TickStaffTimers
	lds r9,nativeBoomFastClock
	std Y+39,r9
	ldd r24,Y+44
	tst r24
	breq .L382
	subi r24,lo8(-(-1))
	std Y+44,r24
.L382:
	lds r24,boomerangWorkspaceActive
	cpi r24,lo8(-127)
	brlo .L383
	subi r24,lo8(-(-1))
	sts boomerangWorkspaceActive,r24
.L383:
	ldd r24,Y+63
	sbrs r24,1
	rjmp .L385
	mov r25,r24
	andi r25,lo8(-3)
	std Y+63,r25
	ldd r18,Y+44
	cpse r18,__zero_reg__
	rjmp .L386
	ldi r24,lo8(16)
	std Y+44,r24
	ori r25,lo8(16)
	std Y+63,r25
	rjmp .L385
.L386:
	sbrs r24,4
	rjmp .L385
	andi r24,lo8(-19)
	std Y+63,r24
	ldd r24,Y+36
	ldd r25,Y+37
	inc r25
	cpi r24,1
	ldi r19,105
	cpc r25,r19
	brlt .L432
	ldi r24,0
	ldi r25,lo8(105)
.L432:
	std Y+37,r25
	std Y+36,r24
.L385:
	ldd r10,Y+36
	ldd r11,Y+37
	movw r24,r10
	call ActorPixelX
	movw r16,r24
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call ActorPixelX
	movw r26,r16
	sub r26,r24
	sbc r27,r25
	movw r24,r26
	sbrs r27,7
	rjmp .L389
	neg r25
	neg r24
	sbc r25,__zero_reg__
.L389:
	ldd r18,Y+38
	cpi r18,lo8(1)
	brne .L390
	sbiw r24,0
	breq .L391
	cpi r24,81
	cpc r25,__zero_reg__
	brge .L391
	ldi r24,lo8(3)
	movw r30,r28
	subi r30,-69
	sbci r31,-1
	st Z,r24
	rjmp .L433
.L391:
	ldi r20,lo8(1)
	rjmp .L434
.L390:
	cpi r18,lo8(8)
	brne .L393
	movw r30,r28
	subi r30,-68
	sbci r31,-1
	ld r24,Z
	tst r24
	breq .L394
	cp r10,__zero_reg__
	ldi r27,105
	cpc r11,r27
	brlt .L395
.L394:
	st Z,__zero_reg__
	ldi r24,lo8(1)
	std Y+38,r24
	rjmp .L392
.L395:
	ldi r20,0
.L434:
	movw r22,r14
	movw r24,r28
	call StaffWalk
	rjmp .L392
.L393:
	lds r18,floorTwoWorkspace+2
	cpse r18,__zero_reg__
	rjmp .L396
	lds r19,floorTwoWorkspace+12
	cpse r19,__zero_reg__
	rjmp .L396
	movw r16,r28
	subi r16,-68
	sbci r17,-1
	movw r30,r16
	ld r18,Z
	cpse r18,__zero_reg__
	rjmp .L392
	ldd r18,Y+63
	sbrs r18,3
	rjmp .L398
.L433:
	mov r22,r12
	movw r24,r28
	call BeginBoomerangPair
	rjmp .L392
.L398:
	sbiw r24,0
	breq .L399
	cpi r24,81
	cpc r25,__zero_reg__
	brlt .L400
.L399:
	ldi r24,lo8(1)
	std Y+38,r24
	std Y+41,__zero_reg__
	rjmp .L392
.L400:
	mov r30,r13
	andi r30,lo8(3)
	ldi r31,0
	subi r30,lo8(-(wait.2789))
	sbci r31,hi8(-(wait.2789))
/* #APP */
 ;  552 "../combat.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r26,r16
	st X,r30
	ldi r24,lo8(2)
	std Y+41,r24
	movw r30,r28
	subi r30,-69
	sbci r31,-1
	ld r24,Z
	subi r24,lo8(-(-1))
	st Z,r24
	tst r24
	breq .L401
	ori r18,lo8(8)
	std Y+63,r18
	rjmp .L392
.L401:
	ldi r22,lo8(80)
	mov r24,r13
	call BossWait
	movw r30,r16
	st Z,r24
	ldi r24,lo8(8)
	std Y+38,r24
	std Y+41,__zero_reg__
	ldd r24,Y+63
	andi r24,lo8(-13)
	std Y+63,r24
	rjmp .L392
.L396:
	cpse r9,__zero_reg__
	rjmp .L402
	ldd r24,Y+63
	sbrs r24,2
	rjmp .L402
	cpi r18,lo8(3)
	brne .L402
	mov r22,r12
	ldi r24,lo8(floorTwoWorkspace+10)
	ldi r25,hi8(floorTwoWorkspace+10)
	call StartBoomerang
	ldi r24,lo8(6)
	std Y+39,r24
	lds r22,floorTwoWorkspace+16
	lds r24,floorTwoWorkspace+12
	call BoomerangPose.isra.3
	std Y+41,r24
.L402:
	ldi r16,lo8(floorTwoWorkspace)
	ldi r17,hi8(floorTwoWorkspace)
.L405:
	movw r30,r16
	ldd r24,Z+12
	tst r24
	breq .L403
	cpi r24,lo8(5)
	breq .L404
	ldd r24,Y+39
	cpse r24,__zero_reg__
	rjmp .L403
.L404:
	movw r30,r16
	ldd r22,Z+16
	ldd r24,Z+12
	call BoomerangPose.isra.3
	std Y+41,r24
.L403:
	subi r16,10
	sbc r17,__zero_reg__
	ldi r31,hi8(floorTwoWorkspace-20)
	cpi r16,lo8(floorTwoWorkspace-20)
	cpc r17,r31
	brne .L405
.L392:
	ldd r24,Y+39
	sts nativeBoomFastClock,r24
/* epilogue start */
	jmp KfuRestoreZero11
	.size	UpdateBoomerangAI, .-UpdateBoomerangAI
	.section	.text.ContactBoomerangs,"ax",@progbits
	.type	ContactBoomerangs, @function
ContactBoomerangs:
	KFU_SAVE_ZERO 14
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 14 */
.L__stack_usage = 14
	movw r16,r24
	movw r10,r22
	movw r24,r22
	call PlayerCamera
	movw r8,r24
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call PlayerCameraAt
	sub r8,r24
	sbc r9,r25
	ldi r28,lo8(floorTwoWorkspace)
	ldi r29,hi8(floorTwoWorkspace)
	movw r6,r16
	ldi r24,65
	add r6,r24
	adc r7,__zero_reg__
	ldi r24,lo8(-112)
	mov r15,r24
	movw r30,r16
	subi r30,-66
	sbci r31,-1
	movw r12,r30
.L443:
	ldd r24,Y+12
	ldi r25,lo8(-2)
	add r25,r24
	cpi r25,lo8(3)
	brsh .L437
	ldd r25,Y+19
	cp r24,r25
	breq .L439
	ldd r18,Y+15
	ldi r19,0
	ldd r22,Y+10
	ldd r23,Y+11
	movw r16,r18
	subi r16,43
	sbc r17,__zero_reg__
	subi r18,40
	sbc r19,__zero_reg__
	movw r20,r22
	subi r20,-5
	sbci r21,-1
	add r20,r8
	adc r21,r9
	subi r22,-3
	sbci r23,-1
	add r22,r8
	adc r23,r9
	clr r14
	inc r14
	movw r24,r10
	call PlayerHurtHitsBox
	tst r24
	breq .L439
	ldi r22,lo8(12)
	movw r24,r10
	call DamagePlayer
	movw r30,r10
	ldd r24,Z+16
	cpse r24,__zero_reg__
	rjmp .L441
	movw r30,r12
	ld r24,Z
	ori r24,lo8(-128)
	st Z,r24
.L441:
	ldd r24,Y+12
	std Y+19,r24
	movw r30,r12
	ld r24,Z
	ori r24,lo8(4)
	st Z,r24
	movw r24,r10
	call ReactToPlayerHit
.L439:
	lds r24,boomerangWorkspaceActive
	cpi r24,lo8(-128)
	brne .L437
	movw r30,r6
	ld r24,Z
	ori r24,lo8(4)
	st Z,r24
	sts boomerangWorkspaceActive,r15
.L437:
	sbiw r28,10
	ldi r31,hi8(floorTwoWorkspace-20)
	cpi r28,lo8(floorTwoWorkspace-20)
	cpc r29,r31
	breq .+2
	rjmp .L443
/* epilogue start */
	jmp KfuRestoreZero14
	.size	ContactBoomerangs, .-ContactBoomerangs
	.section	.text.SaveGroups,"ax",@progbits
	.type	SaveGroups, @function
SaveGroups:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r20,lo8(11)
	ldi r21,0
	ldi r24,lo8(corridorWorkspace)
	ldi r25,hi8(corridorWorkspace)
	call memcpy
	ldi r24,lo8(-1)
	sts corridorWorkspace+11,r24
	ret
	.size	SaveGroups, .-SaveGroups
	.section	.text.BeginBoomerangEncounter,"ax",@progbits
	.type	BeginBoomerangEncounter, @function
BeginBoomerangEncounter:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	movw r28,r24
	ldi r22,lo8(floorTwoWorkspace)
	ldi r23,hi8(floorTwoWorkspace)
	call SaveGroups
	movw r16,r28
	subi r16,-36
	sbci r17,-1
	ldi r20,lo8(35)
	movw r26,r16
	call KfuClearCombatBytes
	ldi r20,lo8(20)
	ldi r26,lo8(floorTwoWorkspace)
	ldi r27,hi8(floorTwoWorkspace)
	call KfuClearCombatBytes
	ldi r20,lo8(12)
	ldi r26,lo8(extraKnives)
	ldi r27,hi8(extraKnives)
	call KfuClearCombatBytes
	ldi r24,lo8(-128)
	sts boomerangWorkspaceActive,r24
	subi r28,-64
	sbci r29,-1
	ldi r24,lo8(1)
	st Y,r24
	sts playerFloor,r24
	; Combat was zeroed above. Set only the nonzero initial actor bytes.
	movw r30,r16
	ldi r25,98
	std Z+1,r25
	std Z+2,r24
	ldi r25,4
	std Z+6,r25
	ldi r25,48
	std Z+7,r25
	ldi r30,lo8(floorTwoWorkspace)
	ldi r31,hi8(floorTwoWorkspace)
	ldi r24,0
	ldi r25,lo8(-1)
	std Z+11,r25
	std Z+10,r24
	std Z+1,r25
	st Z,r24
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	BeginBoomerangEncounter, .-BeginBoomerangEncounter
	.section	.text.StepSnake,"ax",@progbits
	.type	StepSnake, @function
StepSnake:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldd r24,Z+6
	cpi r24,lo8(6)
	brne .L451
	ldd r24,Z+2
	cpi r24,lo8(4)
	brne .L452
	ldd r24,Z+3
	subi r24,lo8(-(-1))
	std Z+3,r24
	cpse r24,__zero_reg__
	rjmp .L450
	ldi r24,lo8(5)
	std Z+6,r24
	ldi r24,lo8(1)
	rjmp .L460
.L452:
	ldd r24,Z+8
	cpi r24,lo8(-86)
	brlo .L450
	ldi r24,lo8(-88)
	std Z+8,r24
	ldi r24,lo8(14)
	std Z+3,r24
	ldi r24,lo8(4)
.L460:
	std Z+2,r24
	ret
.L451:
	bst r22,3
	clr r22
	bld r22,0
	std Z+5,r22
	movw r26,r20
	ld r25,X
	ldi r24,lo8(-87)
	add r24,r25
	st X,r24
	cp r24,r25
	brlo .L458
	ldi r24,lo8(16)
	ldi r25,0
	rjmp .L456
.L458:
	ldi r24,lo8(32)
	ldi r25,0
.L456:
	ld r18,Z
	ldd r19,Z+1
	ldd r20,Z+4
	cpse r20,__zero_reg__
	rjmp .L457
	neg r25
	neg r24
	sbc r25,__zero_reg__
.L457:
	add r24,r18
	adc r25,r19
	std Z+1,r25
	st Z,r24
.L450:
	ret
	.size	StepSnake, .-StepSnake
	.section	.text.HazardPlacementRandom,"ax",@progbits
	.type	HazardPlacementRandom, @function
HazardPlacementRandom:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	cpi r24,lo8(3)
	brne .L462
	ldi r24,lo8(5)
.L462:
	mov r30,r24
	ldi r31,0
	subi r30,lo8(-(nativeRandom))
	sbci r31,hi8(-(nativeRandom))
	ldd r24,Z+1
	ret
	.size	HazardPlacementRandom, .-HazardPlacementRandom
	.section	.text.StepDragon,"ax",@progbits
	.type	StepDragon, @function
StepDragon:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
	ldd r24,Y+3
	ldd r25,Y+7
	tst r24
	brne .+2
	rjmp .L464
	subi r24,lo8(-(-1))
	std Y+3,r24
	tst r22
	breq .L466
.L465:
	mov r24,r25
	andi r24,lo8(120)
	breq .L466
	subi r25,lo8(-(-8))
	std Y+7,r25
.L466:
	ldd r25,Y+7
	mov r24,r25
	andi r24,lo8(7)
	ldd r18,Y+3
	cpse r18,__zero_reg__
	rjmp .L468
.L481:
	mov r18,r25
	andi r18,lo8(120)
	breq .L469
.L468:
	sbrs r25,7
	rjmp .L492
	cpi r24,lo8(3)
	brne .L492
	ldi r24,lo8(-122)
	std Y+7,r24
	std Y+5,__zero_reg__
	rjmp .L492
.L469:
	ldd r18,Y+5
	cpse r18,__zero_reg__
	rjmp .L473
	cpi r24,lo8(3)
	breq .L483
	ldi r24,lo8(6)
	rjmp .L474
.L483:
	ldi r24,lo8(5)
.L474:
	std Y+5,r24
	rjmp .L492
.L473:
	cpi r24,lo8(3)
	breq .L475
	ldi r19,lo8(5)
	std Y+3,r19
	rjmp .L476
.L475:
	mov r30,r18
	ldi r31,0
	subi r30,lo8(-(delays.2871))
	sbci r31,hi8(-(delays.2871))
/* #APP */
 ;  28 "../floor_two.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	std Y+3,r30
.L476:
	subi r18,lo8(-(-1))
	std Y+5,r18
	cpi r24,lo8(5)
	brne .L477
	cpse r18,__zero_reg__
	rjmp .L478
	andi r25,lo8(-128)
	ori r25,lo8(19)
	std Y+7,r25
.L478:
	ldi r24,lo8(1)
	cpi r18,lo8(3)
	brne .L492
	rjmp .L486
.L477:
	cpse r18,__zero_reg__
	rjmp .L492
	cpi r24,lo8(3)
	brne .L480
	andi r25,lo8(-128)
	ori r25,lo8(30)
	std Y+7,r25
	rjmp .L492
.L480:
	cpi r24,lo8(6)
	brne .L492
	std Y+4,__zero_reg__
	std Y+2,__zero_reg__
.L492:
	ldi r24,0
	rjmp .L486
.L464:
	cpse r22,__zero_reg__
	rjmp .L465
	mov r24,r25
	andi r24,lo8(7)
	rjmp .L481
.L486:
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	StepDragon, .-StepDragon
	.section	.text.HatchDragon,"ax",@progbits
	.type	HatchDragon, @function
HatchDragon:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldi r24,lo8(9)
	std Z+6,r24
	ldi r24,lo8(5)
	std Z+7,r24
	ldi r24,lo8(7)
	std Z+5,r24
	std Z+3,__zero_reg__
	ldi r24,lo8(-119)
	std Z+8,r24
	ret
	.size	HatchDragon, .-HatchDragon
	.section	.text.StepConfettiBall,"ax",@progbits
	.type	StepConfettiBall, @function
StepConfettiBall:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldd r24,Z+2
	cpi r24,lo8(1)
	brne .L495
	ldd r24,Z+8
	cpi r24,lo8(120)
	brlo .L504
	ldi r24,lo8(4)
	std Z+2,r24
	ldi r24,lo8(16)
	rjmp .L515
.L495:
	tst r22
	breq .L497
	ldd r24,Z+3
	tst r24
	breq .L497
	subi r24,lo8(-(-1))
.L515:
	std Z+3,r24
.L497:
	ldd r24,Z+3
	tst r24
	breq .L505
	movw r26,r18
	ld r25,X
	ldd r24,Z+4
	cpse r25,__zero_reg__
	rjmp .L498
	andi r20,lo8(16)
	sbrc r24,4
	rjmp .L506
	ldi r25,lo8(32)
	rjmp .L499
.L506:
	ldi r25,0
.L499:
	or r20,r25
	eor r24,r20
	ldi r25,lo8(3)
	rjmp .L500
.L498:
	cpi r25,lo8(1)
	brne .L500
	eor r24,r25
.L500:
	std Z+4,r24
	sbrc r24,4
	rjmp .L501
	ldd r20,Z+8
	sbrc r24,5
	rjmp .L507
	ldi r21,lo8(-1)
	rjmp .L502
.L507:
	ldi r21,lo8(1)
.L502:
	add r20,r21
	std Z+8,r20
.L501:
	ld r20,Z
	ldd r21,Z+1
	mov r22,r25
	lsr r22
	eor r24,r22
	sbrc r24,0
	rjmp .L508
	ldi r22,lo8(16)
	ldi r23,0
	rjmp .L503
.L508:
	ldi r22,lo8(-16)
	ldi r23,lo8(-1)
.L503:
	add r20,r22
	adc r21,r23
	std Z+1,r21
	st Z,r20
	subi r25,lo8(-(-1))
	movw r30,r18
	st Z,r25
.L504:
	ldi r24,0
	ret
.L505:
	ldi r24,lo8(1)
	ret
	.size	StepConfettiBall, .-StepConfettiBall
	.section	.text.BurstConfetti,"ax",@progbits
	.type	BurstConfetti, @function
BurstConfetti:
	KFU_SAVE_ZERO 9
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 9 */
.L__stack_usage = 9
	movw r16,r24
	movw r14,r22
	movw r28,r24
	movw r12,r24
	ldi r24,18
	add r12,r24
	adc r13,__zero_reg__
	clr r11
	inc r11
.L517:
	movw r30,r14
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	movw r30,r14
	ldd r18,Z+8
	sbiw r24,4
	std Y+37,r25
	std Y+36,r24
	std Y+38,r18
	std Y+39,__zero_reg__
	std Y+40,__zero_reg__
	std Y+41,r11
	adiw r28,6
	cp r28,r12
	cpc r29,r13
	brne .L517
	movw r30,r16
	subi r30,-65
	sbci r31,-1
	ld r24,Z
	ori r24,lo8(8)
	st Z,r24
/* epilogue start */
	jmp KfuRestoreZero9
	.size	BurstConfetti, .-BurstConfetti
	.section	.text.ConfettiStep,"ax",@progbits
	.type	ConfettiStep, @function
ConfettiStep:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r26,r22
	ld r20,X
	mov r30,r24
	swap r30
	andi r30,lo8(15)
	ldi r31,0
	subi r30,lo8(-(fractions.2899))
	sbci r31,hi8(-(fractions.2899))
/* #APP */
 ;  71 "../floor_two.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	add r30,r20
	st X,r30
	andi r24,lo8(15)
	ldi r25,0
	ldi r18,lo8(1)
	ldi r19,0
	cp r30,r20
	brlo .L520
	ldi r18,0
	ldi r19,0
.L520:
	movw r30,r24
	add r30,r18
	adc r31,r19
	subi r30,lo8(-(integers.2900))
	sbci r31,hi8(-(integers.2900))
/* #APP */
 ;  72 "../floor_two.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	ret
	.size	ConfettiStep, .-ConfettiStep
	.section	.text.UpdateConfetti,"ax",@progbits
	.type	UpdateConfetti, @function
UpdateConfetti:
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
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 15 */
.L__stack_usage = 15
	movw r12,r22
	movw r28,r24
	ldi r24,lo8(horizontal.2912)
	mov r8,r24
	ldi r24,hi8(horizontal.2912)
	mov r9,r24
	ldi r25,lo8(vertical.2913)
	mov r10,r25
	ldi r25,hi8(vertical.2913)
	mov r11,r25
	movw r4,r28
	ldi r24,18
	add r4,r24
	adc r5,__zero_reg__
	movw r6,r28
	ldi r30,65
	add r6,r30
	adc r7,__zero_reg__
.L528:
	ldd r24,Y+41
	tst r24
	brne .+2
	rjmp .L523
	ldd r18,Y+38
	ldi r19,0
	ldd r22,Y+36
	ldd r23,Y+37
	movw r16,r18
	subi r16,43
	sbc r17,__zero_reg__
	subi r18,40
	sbc r19,__zero_reg__
	movw r20,r22
	subi r20,-5
	sbci r21,-1
	subi r22,-3
	sbci r23,-1
	clr r14
	inc r14
	movw r24,r12
	call PlayerHurtHitsBox
	tst r24
	breq .L524
	std Y+41,__zero_reg__
	movw r30,r12
	ldd r24,Z+18
	cpse r24,__zero_reg__
	rjmp .L523
	ldi r22,lo8(19)
	movw r24,r12
	call DamagePlayer
	movw r30,r6
	ld r24,Z
	ori r24,lo8(1)
	st Z,r24
	movw r30,r12
	ldd r24,Z+16
	tst r24
	breq .L523
	movw r24,r12
	call ReactToPlayerHit
	rjmp .L523
.L524:
	movw r30,r8
/* #APP */
 ;  85 "../floor_two.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r22,r28
	subi r22,-39
	sbci r23,-1
	call ConfettiStep
	ldd r18,Y+36
	ldd r19,Y+37
	add r18,r24
	adc r19,__zero_reg__
	sbrc r24,7
	dec r19
	std Y+37,r19
	std Y+36,r18
	movw r30,r10
/* #APP */
 ;  86 "../floor_two.h" 1
	lpm r24, Z
	
 ;  0 "" 2
/* #NOAPP */
	movw r22,r28
	subi r22,-40
	sbci r23,-1
	call ConfettiStep
	ldd r25,Y+38
	add r24,r25
	std Y+38,r24
	cpi r24,lo8(-80)
	brlo .L526
.L527:
	std Y+41,__zero_reg__
	rjmp .L523
.L526:
	ldd r16,Y+36
	ldd r17,Y+37
	movw r24,r12
	call PlayerCamera
	subi r16,-8
	sbci r17,-1
	sub r16,r24
	sbc r17,r25
	cpi r16,17
	sbci r17,1
	brsh .L527
.L523:
	adiw r28,6
	ldi r24,-1
	sub r8,r24
	sbc r9,r24
	ldi r30,-1
	sub r10,r30
	sbc r11,r30
	cp r28,r4
	cpc r29,r5
	breq .+2
	rjmp .L528
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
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
	ret
	.size	UpdateConfetti, .-UpdateConfetti
	.section	.text.RetainedWalkFraction,"ax",@progbits
	.type	RetainedWalkFraction, @function
RetainedWalkFraction:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldd r25,Z+6
	subi r25,lo8(-(-5))
	cpi r25,lo8(5)
	brsh .L534
	mov r30,r22
	ldi r31,0
	subi r30,lo8(-(extraKnives+8))
	sbci r31,hi8(-(extraKnives+8))
	ld r24,Z
	ret
.L534:
	ldd r24,Z+7
	ret
	.size	RetainedWalkFraction, .-RetainedWalkFraction
	.section	.text.SpawnPuff,"ax",@progbits
	.type	SpawnPuff, @function
SpawnPuff:
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 4 */
.L__stack_usage = 4
	lds r18,corridorWorkspace+11
	tst r18
	breq .L539
	lds r18,corridorWorkspace+7
	tst r18
	breq .L540
	lds r18,corridorWorkspace+3
	cpse r18,__zero_reg__
	rjmp .L536
	ldi r28,0
	ldi r29,0
	rjmp .L537
.L539:
	ldi r28,lo8(2)
	ldi r29,0
	rjmp .L537
.L540:
	ldi r28,lo8(1)
	ldi r29,0
.L537:
	movw r16,r24
	movw r30,r24
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	movw r30,r16
	ldd r18,Z+8
	lsl r28
	rol r29
	lsl r28
	rol r29
	subi r28,lo8(-(corridorWorkspace))
	sbci r29,hi8(-(corridorWorkspace))
	sbiw r24,8
	std Y+1,r25
	st Y,r24
	std Y+2,r18
	ldi r24,lo8(19)
	std Y+3,r24
.L536:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	ret
	.size	SpawnPuff, .-SpawnPuff
	.section	.text.TickPuffs,"ax",@progbits
	.type	TickPuffs, @function
TickPuffs:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r30,lo8(corridorWorkspace)
	ldi r31,hi8(corridorWorkspace)
.L543:
	ldd r24,Z+3
	tst r24
	breq .L542
	subi r24,lo8(-(-1))
	std Z+3,r24
.L542:
	adiw r30,4
	ldi r24,hi8(corridorWorkspace+12)
	cpi r30,lo8(corridorWorkspace+12)
	cpc r31,r24
	brne .L543
/* epilogue start */
	ret
	.size	TickPuffs, .-TickPuffs
	.section	.text.HazardContact,"ax",@progbits
	.type	HazardContact, @function
HazardContact:
	KFU_SAVE_ZERO 14
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 14 */
.L__stack_usage = 14
	movw r10,r24
	movw r12,r22
	movw r28,r20
	movw r6,r18
	ldd r17,Y+8
	ldd r24,Y+6
	cpi r24,lo8(7)
	breq .L549
	movw r24,r22
	call PlayerCamera
	movw r18,r6
	subi r18,-40
	sbci r19,-1
	sub r18,r24
	sbc r19,r25
	cpi r18,80
	sbci r19,1
	brlo .+2
	rjmp .L597
.L549:
	ldd r15,Y+6
	ldi r25,lo8(9)
	cpse r15,r25
	rjmp .L577
	ldd r24,Y+7
	andi r24,lo8(7)
	cpi r24,lo8(3)
	brne .L577
	ldi r24,lo8(1)
	ldd r25,Y+5
	cpse r25,__zero_reg__
	rjmp .L551
.L577:
	ldi r24,0
.L551:
	andi r24,lo8(1)
	movw r30,r12
	ld r8,Z
	ldd r9,Z+1
	lds r25,playerFloor
	cpi r25,lo8(3)
	brne .L553
	lds r18,publishedPlayerX
	lds r19,publishedPlayerX+1
	std Z+1,r19
	st Z,r18
.L553:
	tst r24
	breq .L554
	ldd r24,Y+4
	cpse r24,__zero_reg__
	rjmp .L578
	ldi r20,0
	ldi r21,0
	rjmp .L555
.L578:
	ldi r20,lo8(36)
	ldi r21,0
.L555:
	add r20,r6
	adc r21,r7
	cpse r24,__zero_reg__
	rjmp .L579
	ldi r22,lo8(-36)
	ldi r23,lo8(-1)
	rjmp .L556
.L579:
	ldi r22,0
	ldi r23,0
.L556:
	add r22,r6
	adc r23,r7
	mov r14,__zero_reg__
	ldi r16,lo8(105)
	ldi r17,0
	ldi r18,lo8(97)
	ldi r19,0
	movw r24,r12
	call PlayerHurtHitsBox
	rjmp .L557
.L554:
	ldi r31,lo8(9)
	cp r15,r31
	breq .L580
	ldi r18,lo8(5)
	cp r15,r18
	breq .L581
	ldi r24,lo8(7)
	ldi r25,0
	rjmp .L559
.L581:
	ldi r24,lo8(16)
	ldi r25,0
.L559:
	mov r18,r17
	ldi r19,0
	subi r18,47
	sbc r19,__zero_reg__
	movw r16,r24
	add r16,r18
	adc r17,r19
	ldi r24,lo8(5)
	cp r15,r24
	breq .L582
	ldi r24,lo8(3)
	ldi r25,0
	rjmp .L560
.L582:
	ldi r24,lo8(14)
	ldi r25,0
.L560:
	add r18,r24
	adc r19,r25
	movw r20,r6
	subi r20,-4
	sbci r21,-1
	movw r22,r6
	subi r22,4
	sbc r23,__zero_reg__
	mov r14,__zero_reg__
	movw r24,r12
	call PlayerHurtHitsBox
	rjmp .L558
.L580:
	ldi r24,0
	ldi r25,0
.L558:
	andi r24,lo8(1)
.L557:
	movw r30,r12
	std Z+1,r9
	st Z,r8
	ldi r31,lo8(5)
	cpse r15,r31
	rjmp .L561
	cpse r24,__zero_reg__
	rjmp .L562
	std Y+3,__zero_reg__
	rjmp .L548
.L561:
	ldi r18,lo8(9)
	cpse r15,r18
	rjmp .L564
	ldd r25,Y+2
	cpse r24,__zero_reg__
	rjmp .L565
	andi r25,lo8(127)
	std Y+2,r25
	rjmp .L548
.L564:
	cpse r24,__zero_reg__
	rjmp .L566
	rjmp .L548
.L565:
	sbrc r25,7
	rjmp .L548
.L566:
	ldi r22,lo8(18)
	movw r24,r12
	call DamagePlayer
	movw r30,r12
	ldd r24,Z+16
	cpse r24,__zero_reg__
	rjmp .L568
	lds r24,playerFloor
	cpi r24,lo8(3)
	brne .L568
	ldi r31,lo8(9)
	cp r15,r31
	breq .L569
	ldi r18,lo8(5)
	cpse r15,r18
	rjmp .L568
.L569:
	movw r30,r10
	subi r30,-66
	sbci r31,-1
	ld r24,Z
	ori r24,lo8(-128)
	st Z,r24
.L568:
	movw r30,r10
	subi r30,-65
	sbci r31,-1
	ld r25,Z
	ldi r24,lo8(5)
	cp r15,r24
	breq .L583
	ldd r24,Y+6
	cpi r24,lo8(6)
	breq .L584
	ldi r24,lo8(1)
	ldi r18,lo8(9)
	cpse r15,r18
	rjmp .L570
	ldi r24,0
	rjmp .L570
.L583:
	ldi r24,lo8(64)
	rjmp .L570
.L584:
	ldi r24,lo8(32)
.L570:
	or r24,r25
	st Z,r24
	movw r30,r12
	ldd r24,Z+16
	tst r24
	breq .L572
	movw r24,r12
	call ReactToPlayerHit
.L572:
	ldi r31,lo8(5)
	cpse r15,r31
	rjmp .L573
	ldi r24,lo8(1)
	std Y+3,r24
	rjmp .L548
.L573:
	ldi r18,lo8(9)
	cpse r15,r18
	rjmp .L574
	ldd r24,Y+2
	ori r24,lo8(-128)
	std Y+2,r24
	rjmp .L548
.L574:
	movw r24,r28
	call SpawnPuff
.L597:
	std Y+4,__zero_reg__
	std Y+2,__zero_reg__
	rjmp .L548
.L562:
	movw r30,r12
	ldd r24,Z+2
	ldd r25,Z+3
	or r24,r25
	brne .L548
	ldd r24,Y+3
	tst r24
	brne .+2
	rjmp .L566
.L548:
/* epilogue start */
	jmp KfuRestoreZero14
	.size	HazardContact, .-HazardContact
	.section	.text.StrikeFloorTwoHazard,"ax",@progbits
	.type	StrikeFloorTwoHazard, @function
StrikeFloorTwoHazard:
	push r8
	push r9
	push r10
	push r11
	push r12
	push r13
	push r15
	push r16
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 11 */
.L__stack_usage = 11
	movw r12,r24
	movw r10,r22
	movw r28,r20
	movw r8,r18
	ldd r15,Y+6
	ldi r24,lo8(9)
	cpse r15,r24
	rjmp .L599
	ldd r22,Y+7
	ldd r24,Y+5
	call DragonHidden.isra.1
	cpse r24,__zero_reg__
	rjmp .L598
	ldi r16,lo8(20)
	ldi r17,0
	rjmp .L601
.L599:
	ldi r24,lo8(6)
	cpse r15,r24
	rjmp .L602
	ldi r24,lo8(1)
	ldd r25,Y+2
	cpi r25,lo8(4)
	brne .L629
	rjmp .L604
.L602:
	ldi r24,lo8(5)
	cp r15,r24
	brne .+2
	rjmp .L598
.L629:
	ldi r24,0
.L604:
	sbrs r24,0
	rjmp .L606
	ldi r24,lo8(6)
	cp r15,r24
	breq .L613
	rjmp .L598
.L606:
	ldi r24,lo8(7)
	cp r15,r24
	breq .L614
.L613:
	ldi r16,lo8(8)
	ldi r17,0
	rjmp .L601
.L614:
	ldi r16,lo8(16)
	ldi r17,0
.L601:
	ldd r18,Y+8
	ldi r19,0
	subi r18,47
	sbc r19,__zero_reg__
	add r16,r18
	adc r17,r19
	ldi r24,lo8(9)
	cp r15,r24
	breq .L615
	ldi r24,lo8(2)
	ldi r25,0
	rjmp .L607
.L615:
	ldi r24,lo8(16)
	ldi r25,0
.L607:
	add r18,r24
	adc r19,r25
	movw r20,r8
	subi r20,-4
	sbci r21,-1
	movw r22,r8
	subi r22,4
	sbc r23,__zero_reg__
	movw r24,r10
	call PlayerAttackHitsBox
	tst r24
	breq .L598
	ldi r24,lo8(9)
	cpse r15,r24
	rjmp .L608
	ldd r24,Y+7
	sbrs r24,7
	rjmp .L608
.L610:
	ldd r24,Y+7
	ori r24,lo8(-128)
	std Y+7,r24
	rjmp .L598
.L608:
	lds r20,throwerHit
	movw r22,r10
	ldd r24,Y+6
	call ScoreKillBonus
	lds r24,throwerHit
	tst r24
	breq .L609
	subi r24,lo8(-(1))
	sts throwerHit,r24
.L609:
	ldi r24,lo8(9)
	cp r15,r24
	breq .L610
	ldd r24,Y+3
	ori r24,lo8(-128)
	std Y+3,r24
	movw r30,r12
	subi r30,-65
	sbci r31,-1
	ld r24,Z
	ldd r25,Y+6
	cpi r25,lo8(6)
	breq .L616
	ldi r25,lo8(8)
	rjmp .L611
.L616:
	ldi r25,lo8(32)
.L611:
	or r24,r25
	st Z,r24
.L598:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r13
	pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	ret
	.size	StrikeFloorTwoHazard, .-StrikeFloorTwoHazard
	.section	.text.StepWizardHazard,"ax",@progbits
	.type	StepWizardHazard, @function
StepWizardHazard:
	KFU_SAVE_ZERO 9
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 9 */
.L__stack_usage = 9
	movw r16,r24
	movw r12,r22
	movw r28,r20
	mov r11,r18
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	movw r14,r24
	ldd r24,Y+6
	cpi r24,lo8(9)
	brne .L631
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	ldi r22,lo8(1)
	cpi r24,lo8(10)
	breq .L632
	ldi r22,0
.L632:
	movw r24,r28
	call StepDragon
	tst r24
	breq .L633
	ldi r24,lo8(1)
	ld r20,Y
	ldd r21,Y+1
	lds r18,publishedPlayerX
	lds r19,publishedPlayerX+1
	cp r18,r20
	cpc r19,r21
	brge .L634
	ldi r24,0
.L634:
	std Y+4,r24
	rjmp .L633
.L631:
	mov r20,r11
	ldi r21,0
	subi r20,lo8(-(extraKnives+8))
	sbci r21,hi8(-(extraKnives+8))
	lds r22,nativeRandom+7
	movw r24,r28
	call StepSnake
.L633:
	movw r18,r14
	movw r20,r28
	movw r22,r12
	movw r24,r16
	call HazardContact
/* epilogue start */
	jmp KfuRestoreZero9
	.size	StepWizardHazard, .-StepWizardHazard
	.section	.text.UpdateFloorTwoHazards,"ax",@progbits
	.type	UpdateFloorTwoHazards, @function
UpdateFloorTwoHazards:
	KFU_SAVE_ZERO 17
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 17 */
.L__stack_usage = 17
	movw r16,r24
	movw r12,r22
	mov r7,r20
	mov r24,r20
	andi r24,lo8(2)
	mov r5,r24
	sbrc r20,1
	rjmp .L642
	movw r24,r16
	call UpdateConfetti
.L642:
	movw r28,r16
	ldi r24,lo8(extraKnives)
	mov r14,r24
	ldi r24,hi8(extraKnives)
	mov r15,r24
	mov r6,__zero_reg__
	movw r10,r16
	ldi r30,65
	add r10,r30
	adc r11,__zero_reg__
	mov r31,r7
	andi r31,lo8(1)
	mov r7,r31
.L658:
	ldd r3,Y+2
	tst r3
	brne .+2
	rjmp .L644
	ldd r4,Y+6
	ldi r24,lo8(-5)
	add r24,r4
	cpi r24,lo8(5)
	brlo .+2
	rjmp .L644
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	movw r8,r24
	cpse r5,__zero_reg__
	rjmp .L646
	ldd r24,Y+3
	sbrs r24,7
	rjmp .L647
	movw r24,r28
	call SpawnPuff
	std Y+4,__zero_reg__
	std Y+2,__zero_reg__
	rjmp .L644
.L647:
	ldi r24,lo8(1)
	cpse r3,r24
	rjmp .L648
	ldi r30,lo8(5)
	cp r4,r30
	breq .L648
	ldi r31,lo8(9)
	cp r4,r31
	breq .L648
	movw r30,r14
	ld r25,Z
	cpse r25,__zero_reg__
	ldi r24,lo8(2)
.L649:
	subi r25,lo8(-(-1))
	movw r30,r14
	st Z,r25
	ldd r25,Y+8
	add r24,r25
	std Y+8,r24
.L648:
	ldd r24,Y+6
	cpi r24,lo8(9)
	brne .L650
	mov r22,r7
	movw r24,r28
	call StepDragon
	cpse r24,__zero_reg__
	rjmp .L651
	rjmp .L654
.L650:
	cpi r24,lo8(7)
	brne .L653
	ldi r24,0
	ldi r25,0
	call GetPrngNumber
	mov r24,r6
	call HazardPlacementRandom
	movw r18,r14
	subi r18,-4
	sbci r19,-1
	mov r20,r24
	mov r22,r7
	movw r24,r28
	call StepConfettiBall
	tst r24
	breq .L654
	movw r22,r28
	movw r24,r16
	call BurstConfetti
	movw r24,r28
	call SpawnPuff
	std Y+4,__zero_reg__
	std Y+2,__zero_reg__
	rjmp .L654
.L653:
	cpi r24,lo8(8)
	brne .L655
	ldd r24,Y+8
	cpi r24,lo8(-86)
	brlo .L654
	movw r24,r28
	call HatchDragon
	movw r30,r10
	ld r24,Z
	ori r24,lo8(16)
	rjmp .L677
.L655:
	ldd r4,Y+2
	movw r20,r14
	subi r20,-8
	sbci r21,-1
	lds r22,nativeRandom+7
	movw r24,r28
	call StepSnake
	ldi r31,lo8(4)
	cp r4,r31
	breq .L656
	ldd r24,Y+2
	cpi r24,lo8(4)
	brne .L654
	movw r30,r10
	ld r24,Z
	ori r24,lo8(32)
.L677:
	st Z,r24
	rjmp .L654
.L656:
	ldd r24,Y+6
	cpi r24,lo8(5)
	brne .L654
.L651:
	ldi r24,lo8(1)
	ld r20,Y
	ldd r21,Y+1
	movw r30,r12
	ld r18,Z
	ldd r19,Z+1
	cp r18,r20
	cpc r19,r21
	brge .L657
	ldi r24,0
.L657:
	std Y+4,r24
.L654:
	ldd r24,Y+2
	tst r24
	breq .L644
	movw r18,r8
	movw r20,r28
	movw r22,r12
	movw r24,r16
	call HazardContact
.L644:
	inc r6
	adiw r28,9
	ldi r31,-1
	sub r14,r31
	sbc r15,r31
	ldi r24,lo8(4)
	cpse r6,r24
	rjmp .L658
/* epilogue start */
	jmp KfuRestoreZero17
.L646:
	movw r18,r24
	movw r20,r28
	movw r22,r12
	movw r24,r16
	call StrikeFloorTwoHazard
	rjmp .L644
	.size	UpdateFloorTwoHazards, .-UpdateFloorTwoHazards
	.section	.text.SpawnFloorTwoHazard,"ax",@progbits
	.type	SpawnFloorTwoHazard, @function
SpawnFloorTwoHazard:
	KFU_SAVE_ZERO 18
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 18 */
.L__stack_usage = 18
	movw r8,r24
	ldi r18,68
	add r8,r18
	adc r9,__zero_reg__
	movw r26,r8
	ld r18,X
	cpse r18,__zero_reg__
	rjmp .L678
	mov r11,r20
	movw r28,r22
	movw r16,r24
	movw r24,r22
	call PlayerCamera
	cp r24,__zero_reg__
	sbci r25,3
	brlo .+2
	rjmp .L678
	movw r12,r16
	movw r30,r16
	ldi r20,lo8(3)
	mov r14,r20
	mov r15,__zero_reg__
.L696:
	ldd r24,Z+29
	cpse r24,__zero_reg__
	rjmp .L682
	ldi r24,0
	ldi r25,0
	call GetPrngNumber
	movw r30,r14
	subi r30,lo8(-(nativeRandom))
	sbci r31,hi8(-(nativeRandom))
	ld r10,Z
	mov r24,r14
	call HazardPlacementRandom
	mov r7,r24
	movw r30,r16
	ldd r24,Z+63
	cpi r24,lo8(5)
	brsh .L683
	lds r25,nativeRandom+7
	cpi r25,lo8(-8)
	brlo .L705
.L683:
	mov r24,r10
	andi r24,lo8(15)
.L705:
	ldi r25,0
	subi r24,7
	sbci r25,-2
	call ReadRuleByte
	mov r6,r24
	movw r30,r16
	ldd r24,Z+63
	subi r24,lo8(-(1))
	std Z+63,r24
	tst r11
	breq .L685
	mov r24,r7
	andi r24,lo8(15)
	ldi r25,0
	subi r24,-25
	sbci r25,-3
	call ReadRuleByte
	mov r10,r24
	mov r11,__zero_reg__
	clr r5
	inc r5
	ldd r24,Y+7
	cpse r24,__zero_reg__
	rjmp .L687
	rjmp .L706
.L685:
	mov r31,r7
	andi r31,lo8(7)
	mov r4,r31
	mov r24,r31
	ldi r25,0
	ldd r18,Y+7
	cpse r18,__zero_reg__
	rjmp .L697
	ldi r18,lo8(8)
	ldi r19,0
	rjmp .L688
.L697:
	ldi r18,0
	ldi r19,0
.L688:
	add r24,r18
	adc r25,r19
	subi r24,-9
	sbci r25,-3
	call ReadRuleByte
	mov r10,r24
	mov r11,__zero_reg__
	clr r5
	inc r5
	ldi r18,lo8(3)
	cp r18,r4
	brsh .L687
.L706:
	mov r5,__zero_reg__
.L687:
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	cpse r5,__zero_reg__
	rjmp .L690
	neg r11
	neg r10
	sbc r11,__zero_reg__
.L690:
	add r10,r24
	adc r11,r25
	movw r28,r10
	andi r28,240
	ori r28,8
	movw r10,r28
	ldi r19,4
	1:
	asr r11
	ror r10
	dec r19
	brne 1b
	movw r4,r16
	ldi r24,36
	add r4,r24
	adc r5,__zero_reg__
	mov r3,__zero_reg__
	mov r2,__zero_reg__
.L693:
	movw r30,r12
	ldd r24,Z+2
	tst r24
	breq .L691
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	ldi r18,4
	1:
	asr r25
	ror r24
	dec r18
	brne 1b
	cp r24,r10
	cpc r25,r11
	brne .L692
	clr r2
	inc r2
.L692:
	movw r30,r12
	ldd r24,Z+6
	subi r24,lo8(-(-8))
	cpi r24,lo8(2)
	brsh .L691
	inc r3
.L691:
	ldi r31,9
	add r12,r31
	adc r13,__zero_reg__
	cp r12,r4
	cpc r13,r5
	brne .L693
	cpse r2,__zero_reg__
	rjmp .L678
	cp r28,__zero_reg__
	ldi r18,7
	cpc r29,r18
	brsh .L678
	ldi r24,lo8(8)
	cpse r6,r24
	rjmp .L694
	ldi r26,lo8(1)
	cp r26,r3
	brsh .L694
	ldi r25,lo8(6)
	mov r6,r25
.L694:
	ldi r24,lo8(9)
	mul r24,r14
	movw r30,r0
	mul r24,r15
	add r31,r0
	clr __zero_reg__
	add r30,r16
	adc r31,r17
	ldi r24,4
	1:
	lsl r28
	rol r29
	dec r24
	brne 1b
	std Z+1,r29
	st Z,r28
	ldi r25,lo8(1)
	std Z+2,r25
	std Z+3,__zero_reg__
	std Z+5,__zero_reg__
	std Z+6,r6
	std Z+7,__zero_reg__
	ldi r24,lo8(56)
	std Z+8,r24
	mov r30,r7
	andi r30,lo8(3)
	ldi r31,0
	subi r30,lo8(-(waits.3000))
	sbci r31,hi8(-(waits.3000))
/* #APP */
 ;  223 "../floor_two.h" 1
	lpm r7, Z
	
 ;  0 "" 2
/* #NOAPP */
	call DifficultyBand
	mov r30,r7
	sub r30,r24
	lds r24,gameB
	cpse r24,__zero_reg__
	ldi r24,lo8(3)
.L695:
	sub r30,r24
	movw r26,r8
	st X,r30
	rjmp .L678
.L682:
	ldi r27,1
	sub r14,r27
	sbc r15,__zero_reg__
	sbiw r30,9
	ldi r18,-1
	cp r14,r18
	cpc r15,r18
	breq .+2
	rjmp .L696
.L678:
/* epilogue start */
	jmp KfuRestoreZero18
	.size	SpawnFloorTwoHazard, .-SpawnFloorTwoHazard
	.section	.text.ResetMoths,"ax",@progbits
	.type	ResetMoths, @function
ResetMoths:
	push r14
	push r15
	push r17
	push r28
	push r29
	; Allocate and initialize the six-byte SPI record together.
	.rept 6
	push __zero_reg__
	.endr
	in r28,__SP_L__
	in r29,__SP_H__
/* prologue: function */
/* frame size = 6 */
/* stack size = 11 */
.L__stack_usage = 11
	movw r24,r28
	adiw r24,1
	movw r14,r24
	ldi r17,0
.L708:
	ldi r20,lo8(1)
	mov r22,r17
	movw r24,r14
	call MothIO
	subi r17,lo8(-(1))
	cpi r17,lo8(5)
	brne .L708
/* epilogue start */
; Discard the six-byte record.
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r29
	pop r28
	pop r17
	pop r15
	pop r14
	ret
	.size	ResetMoths, .-ResetMoths
	.section	.progmem.data.mothLampPositions,"a",@progbits
	.type	mothLampPositions, @object
	.size	mothLampPositions, 4
mothLampPositions:
	.byte	34,60,90,110
	.section	.progmem.data.mothLampHeights,"a",@progbits
	.type	mothLampHeights, @object
	.size	mothLampHeights, 4
mothLampHeights:
	.byte	112,-128,-92,112
	.section	.text.StepMoth,"ax",@progbits
	.type	StepMoth, @function
StepMoth:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  17 "../step_moth_avr.h" 1
	push r10
	push r11
	push r12
	push r13
	push r14
	push r15
	push r17
	push r28
	push r29
	movw r14,r24
	movw r30,r24
	movw r28,r22
	ldd r19,Y+5
	tst r19
	breq 1f
	dec r19
	std Y+5,r19
1: lds r21,nativeRandom+4
	andi r21,15
	cpi r21,10
	brne 2f
	ldd r21,Z+3
	tst r21
	breq 2f
	dec r21
	std Z+3,r21
2: ldd r21,Z+5
	andi r21,119
	mov r22,r18
	andi r22,4
	lsl r22
	or r21,r22
	std Z+5,r21
	mov r22,r18
	andi r22,3
	cp r22,r20
	brne 3f
	rjmp .Lsm_done
3: mov r17,r21
	andi r17,7
	brne 4f
	tst r19
	breq .Lsm_first
	rjmp .Lsm_done
4: cpi r17,4
	brlo .Lsm_travel
	cpi r17,6
	brsh .Lsm_travel
	ldd r20,Y+4
	cpi r17,5
	breq .Lsm_accelerate
	subi r20,10
	brcc .Lsm_turn_move
	andi r21,120
	ori r21,5
	std Z+5,r21
	ldd r20,Z+4
	ldi r22,1
	eor r20,r22
	std Z+4,r20
	rjmp .Lsm_turn_move
.Lsm_accelerate: subi r20,-10
	brcs .Lsm_turn_move
	std Y+4,r20
	rjmp .Lsm_choose
.Lsm_turn_move: std Y+4,r20
	ldd r21,Z+7
	add r21,r20
	std Z+7,r21
	ldi r20,0
	adc r20,r1
	rcall .Lsm_move_x
	ldi r20,192
	rcall .Lsm_wobble
	rjmp .Lsm_done
.Lsm_first: ldi r18,2
	rjmp .Lsm_choose_phase
.Lsm_travel: swap r21
	andi r21,15
	mov r12,r21
	ldd r21,Z+2
	andi r21,4
	mov r13,r21
	cpi r17,6
	brne .Lsm_horizontal
	ldd r21,Z+3
	tst r21
	brne 5f
	rjmp .Lsm_choose
5: andi r18,2
	mov r11,r18
	rjmp .Lsm_wobble_clock
.Lsm_horizontal: ldi r24,lo8(573)
	rcall .Lsm_rate
	ldd r21,Z+7
	add r21,r24
	std Z+7,r21
	ldi r20,1
	adc r20,r1
	mov r11,r20
	rcall .Lsm_move_x
.Lsm_wobble_clock: ldd r20,Y+3
	add r20,r11
	cpi r20,24
	brlo 6f
	ldd r21,Z+2
	ldi r20,2
	eor r21,r20
	std Z+2,r21
	mov r20,r21
	lsr r20
	andi r20,1
6: std Y+3,r20
	ldi r24,lo8(580)
	rcall .Lsm_rate
	mov r10,r24
	cpi r17,2
	breq 7f
	ldi r24,lo8(587)
	rcall .Lsm_rate
7: cpi r17,1
	breq .Lsm_normal_wobble
	ldi r18,80
	cpi r17,2
	breq 8f
	ldi r18,120
	cpi r17,6
	brne 8f
	ldi r18,128
8: ldd r20,Y+2
	add r20,r11
	ldd r21,Z+2
	cp r20,r18
	brlo 9f
	sbrc r21,4
	rjmp 10f
	ori r21,16
	std Z+2,r21
	rjmp .Lsm_choose
10: ldi r18,4
	eor r21,r18
	std Z+2,r21
	clr r20
	bst r21,2
	bld r20,0
9: std Y+2,r20
	ld r20,Y
	add r20,r24
	st Y,r20
	brcc .Lsm_normal_wobble
	ldd r20,Z+8
	sbrc r21,2
	subi r20,2
	inc r20
	std Z+8,r20
.Lsm_normal_wobble: mov r20,r10
	lsr r20
	rcall .Lsm_wobble
	ldd r20,Z+8
	ldd r21,Z+2
	cpi r20,108
	brlo 11f
	cpi r20,180
	brlo 12f
	ori r21,6
	ldi r22,1
	rjmp 13f
11: andi r21,249
	clr r22
13: std Z+2,r21
	std Y+2,r22
12: cpi r17,6
	brne .Lsm_travel_gate
	andi r21,4
	cp r21,r13
	brne .Lsm_choose
	rjmp .Lsm_done
.Lsm_travel_gate: ldd r22,Z+3
	tst r22
	brne .Lsm_edge
	cpi r16,224
	brlo .Lsm_edge
	cpi r16,240
	brsh .Lsm_turn
	ldd r21,Z+5
	andi r21,120
	ori r21,6
	std Z+5,r21
	ldi r22,12
	std Z+3,r22
	rjmp .Lsm_done
.Lsm_edge: ldd r22,Z+1
	ldd r23,Z+4
	tst r23
	brne 14f
	cpi r22,4
	brlt .Lsm_turn
	rjmp .Lsm_done
14: cpi r22,62
	brlt .Lsm_done
.Lsm_turn: andi r21,253
	cpi r20,144
	brlo 15f
	ori r21,2
15: std Z+2,r21
	ldd r21,Z+5
	andi r21,120
	ori r21,4
	std Z+5,r21
	ldi r22,255
	std Y+4,r22
	rjmp .Lsm_done
.Lsm_choose: mov r18,r16
	andi r18,3
	brne .Lsm_choose_phase
	ldi r18,2
.Lsm_choose_phase: ldd r21,Z+5
	andi r21,120
	or r21,r18
	std Z+5,r21
	mov r18,r16
	andi r18,24
	brne 16f
	ldi r18,24
16: std Z+3,r18
	std Y+2,r1
	ldd r21,Z+2
	andi r21,250
	ldd r20,Z+8
	cpi r20,152
	brlo 17f
	ori r21,4
17: std Z+2,r21
.Lsm_done: pop r29
	pop r28
	pop r17
	pop r15
	pop r14
	pop r13
	pop r12
	pop r11
	pop r10
	ret
.Lsm_rate: ldi r25,2
	add r24,r12
	call ReadRuleByte
	movw r30,r14
	ret
.Lsm_move_x: ldd r22,Z+4
	ld r23,Z
	ldd r24,Z+1
	swap r20
	tst r22
	breq 18f
	add r23,r20
	adc r24,r1
	rjmp 19f
18: sub r23,r20
	sbc r24,r1
19: st Z,r23
	std Z+1,r24
	ret
.Lsm_wobble: ldd r22,Y+1
	add r22,r20
	std Y+1,r22
	brcc 20f
	ldd r22,Z+8
	ldd r23,Z+2
	sbrc r23,1
	subi r22,2
	inc r22
	std Z+8,r22
20: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	StepMoth, .-StepMoth
	.section	.text.BeginMagician,"ax",@progbits
	.type	BeginMagician, @function
BeginMagician:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
	ldi r20,lo8(21)
	movw r26,r24
	adiw r26,36
	call KfuClearCombatBytes
	ldi r25,lo8(98)
	std Y+37,r25
	ldi r24,lo8(1)
	std Y+38,r24
	ldi r25,lo8(12)
	std Y+42,r25
	ldi r25,lo8(48)
	std Y+43,r25
	movw r30,r28
	subi r30,-64
	sbci r31,-1
	st Z,r24
	std Y+63,__zero_reg__
	ldi r24,lo8(-100)
	std Y+54,r24
	adiw r30,6
	st Z,__zero_reg__
	sbiw r30,1
	st Z,__zero_reg__
	sbiw r30,1
	st Z,__zero_reg__
	subi r28,-67
	sbci r29,-1
	st Y,__zero_reg__
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	BeginMagician, .-BeginMagician
	.section	.text.RetireMoth,"ax",@progbits
	.type	RetireMoth, @function
RetireMoth:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  99 "../floor_four.h" 1
	movw r30,r24
	movw r26,r22
	adiw r26,2
	st X+,__zero_reg__
	ld r24,X
	andi r24,159
	cpse r20,__zero_reg__
	ori r24,96
	st X,r24
	std Z+2,__zero_reg__
	std Z+6,__zero_reg__
	std Z+3,__zero_reg__
	std Z+4,__zero_reg__
	ldi r24,128
	std Z+5,r24
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	RetireMoth, .-RetireMoth
	.section	.text.MoveMoth,"ax",@progbits
	.type	MoveMoth, @function
MoveMoth:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  22 "../move_moth_avr.h" 1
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
	push r13
	push r14
	push r15
	push r16
	push r17
	push r28
	push r29
	rcall .+0
	rcall .+0
	rcall .+0
	movw r8,r24
	movw r10,r22
	movw r12,r20
	mov r2,r18
	in r28,__SP_L__
	in r29,__SP_H__
	movw r24,r28
	adiw r24,1
	mov r22,r2
	clr r20
	call MothIO
	movw r30,r12
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	movw r6,r24
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call PlayerCameraAt
	movw r4,r6
	sub r4,r24
	sbc r5,r25
	clr r3
	mov r18,r4
	subi r18,40
	cpi r18,176
	brsh 1f
	inc r3
1: movw r30,r12
	ldd r18,Z+3
	sbrs r18,7
	rjmp .Lmm_active
	movw r24,r12
	call SpawnPuff
	rjmp .Lmm_retire
.Lmm_active: ldd r18,Z+2
	andi r18,253
	ldd r19,Y+4
	bst r19,7
	bld r18,1
	std Z+2,r18
	andi r19,31
	std Y+4,r19
	clr r15
	tst r5
	breq 2f
	mov r15,r3
2: mov r14,r15
	movw r24,r4
	subi r25,-1
	cpi r24,0
	ldi r18,3
	cpc r25,r18
	brlo 3f
	ldi r18,1
	mov r14,r18
3: clr r24
	clr r25
	call GetPrngNumber
	mov r18,r2
	cpi r18,4
	brlo 4f
	ldi r18,6
4: ldi r30,lo8(nativeRandom)
	ldi r31,hi8(nativeRandom)
	add r30,r18
	adc r31,__zero_reg__
	ld r16,Z
	movw r24,r12
	movw r22,r28
	subi r22,-1
	sbci r23,-1
	mov r20,r2
	lds r18,nativeRandom+7
	call StepMoth
	movw r30,r12
	ldd r18,Z+2
	ldd r19,Y+4
	sbrc r18,1
	ori r19,128
	tst r14
	breq 5f
	ori r19,64
5: tst r15
	breq 6f
	ori r19,32
6: std Y+4,r19
	movw r26,r8
	adiw r26,63
	adiw r26,1
	ld r19,X
	cpi r19,8
	breq .Lmm_contact
	tst r15
	breq .Lmm_contact
	rjmp .Lmm_retire
.Lmm_contact: sbrc r18,0
	rjmp .Lmm_write
	movw r30,r10
	ld r16,Z
	ldd r17,Z+1
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	st Z,r24
	std Z+1,r25
	tst r5
	breq 7f
	rjmp .Lmm_restore
7: movw r22,r6
	subi r22,4
	sbci r23,0
	movw r20,r6
	subi r20,-4
	sbci r21,-1
	movw r6,r16
	movw r30,r12
	ldd r18,Z+8
	clr r19
	subi r18,44
	sbci r19,0
	movw r16,r18
	subi r16,-4
	sbci r17,-1
	clr r14
	movw r24,r10
	call PlayerHurtHitsBox
	tst r24
	breq .Lmm_restore_world
	movw r24,r10
	ldi r22,10
	call DamagePlayer
	movw r30,r8
	adiw r30,63
	ldd r18,Z+2
	ori r18,64
	std Z+2,r18
	movw r24,r10
	call ReactToPlayerHit
	movw r24,r12
	call SpawnPuff
	movw r24,r12
	movw r22,r28
	subi r22,-1
	sbci r23,-1
	mov r20,r3
	call RetireMoth
	rjmp .Lmm_restore_world
.Lmm_restore: movw r6,r16
.Lmm_restore_world: movw r30,r10
	st Z,r6
	std Z+1,r7
	rjmp .Lmm_write
.Lmm_retire: movw r24,r12
	movw r22,r28
	subi r22,-1
	sbci r23,-1
	mov r20,r3
	call RetireMoth
.Lmm_write: movw r24,r28
	adiw r24,1
	mov r22,r2
	ldi r20,1
	call MothIO
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r0
	pop r29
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
	.size	MoveMoth, .-MoveMoth
	.section	.text.StrikeMoth,"ax",@progbits
	.type	StrikeMoth, @function
StrikeMoth:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  16 "../strike_moth_avr.h" 1
	push r8
	push r9
	push r10
	push r11
	push r16
	push r17
	push r28
	push r29
	movw r8,r24
	movw r10,r22
	movw r28,r20
	lds r18,nativeRandom+7
	sbrc r18,0
	rjmp .Lsm_return
	ldd r18,Y+3
	sbrc r18,7
	rjmp .Lsm_return
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	movw r22,r24
	subi r22,4
	sbci r23,0
	movw r20,r24
	subi r20,lo8(-4)
	sbci r21,hi8(-4)
	ldd r16,Y+8
	clr r17
	subi r16,lo8(--39)
	sbci r17,hi8(--39)
	movw r18,r16
	subi r18,6
	sbci r19,0
	movw r24,r10
	call PlayerAttackHitsBox
	tst r24
	breq .Lsm_return
	ldd r24,Y+6
	cpi r24,17
	brne .Lsm_score
	ldi r24,14
	.Lsm_score: movw r22,r10
	lds r20,throwerHit
	call ScoreKillBonus
	lds r18,throwerHit
	tst r18
	breq .Lsm_clear
	inc r18
	sts throwerHit,r18
	.Lsm_clear: lds r18,playerMomentum
	andi r18,15
	sts playerMomentum,r18
	ldd r18,Y+3
	ori r18,128
	std Y+3,r18
	movw r30,r8
	adiw r30,63
	ldd r18,Z+2
	ori r18,16
	std Z+2,r18
	.Lsm_return: pop r29
	pop r28
	pop r17
	pop r16
	pop r11
	pop r10
	pop r9
	pop r8
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	StrikeMoth, .-StrikeMoth
	.section	.text.UpdateFourthCorridor,"ax",@progbits
	.type	UpdateFourthCorridor, @function
UpdateFourthCorridor:
	ldi r26,lo8(8)
	ldi r27,0
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp __prologue_saves__+((18 - 18) * 2)
1:
/* prologue: function */
/* frame size = 8 */
/* stack size = 26 */
.L__stack_usage = 26
	movw r8,r24
	movw r6,r22
	movw r30,r24
	subi r30,-64
	sbci r31,-1
	ld r24,Z
	cpi r24,lo8(8)
	breq .+2
	rjmp .L717
	movw r26,r22
	ld r24,X+
	ld r25,X
	cp r24,__zero_reg__
	sbci r25,64
	brge .L718
	ldi r20,lo8(4)
	mov r3,r20
	adiw r30,3
	std Y+8,r31
	std Y+7,r30
	rjmp .L719
.L718:
	ldi r24,lo8(9)
	st Z,r24
	rjmp .L717
.L735:
	mov r16,r3
	ldi r17,0
	ldd r4,Y+7
	ldd r5,Y+8
	add r4,r16
	adc r5,r17
	movw r26,r4
	ld r24,X
	tst r24
	breq .L720
	subi r24,lo8(-(-1))
	st X,r24
.L719:
	dec r3
	ldi r27,lo8(-1)
	cpse r3,r27
	rjmp .L735
	rjmp .L717
.L720:
	movw r30,r16
	subi r30,lo8(-(mothLampPositions))
	sbci r31,hi8(-(mothLampPositions))
/* #APP */
 ;  160 "../floor_four.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r27,lo8(8)
	mul r30,r27
	movw r12,r0
	clr __zero_reg__
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call PlayerCameraAt
	movw r30,r12
	sub r30,r24
	sbc r31,r25
	movw r24,r30
	sbiw r24,8
	cpi r24,-16
	cpc r25,__zero_reg__
	brsh .L719
	movw r30,r8
	ldi r19,lo8(4)
	mov r14,r19
	mov r15,__zero_reg__
.L722:
	mov r2,r14
	ldd r24,Z+38
	tst r24
	breq .L745
	ldi r18,1
	sub r14,r18
	sbc r15,__zero_reg__
	sbiw r30,9
	ldi r19,-1
	cp r14,r19
	cpc r15,r19
	brne .L722
	ldi r17,lo8(5)
.L723:
	subi r17,1
	brcc .+2
	rjmp .L715
	ldi r20,0
	mov r22,r17
	movw r24,r28
	adiw r24,1
	call MothIO
	ldd r20,Y+4
	sbrs r20,6
	rjmp .L723
	bst r20,5
	clr r20
	bld r20,0
	movw r22,r28
	subi r22,-1
	sbci r23,-1
	movw r24,r8
	ldi r26,lo8(9)
	mul r17,r26
	add r24,r0
	adc r25,r1
	clr __zero_reg__
	call RetireMoth
	ldi r20,lo8(1)
	mov r22,r17
	movw r24,r28
	adiw r24,1
	call MothIO
	rjmp .L715
.L717:
	movw r30,r6
	ld r24,Z
	ldd r25,Z+1
	cpi r24,32
	sbci r25,87
	brge .+2
	rjmp .L715
	movw r24,r8
	call BeginMagician
	rjmp .L715
.L745:
	movw r10,r8
	mov r18,r14
	ldi r19,lo8(9)
	muls r18,r19
	add r10,r0
	adc r11,r1
	clr __zero_reg__
	ldi r20,0
	mov r22,r14
	movw r24,r28
	adiw r24,1
	call MothIO
	movw r30,r10
	ldd r24,Z+5
	andi r24,lo8(64)
	ldd r25,Y+4
	or r24,r25
	std Y+4,r24
	ldi r31,lo8(14)
	std Y+6,r31
	ldi r20,lo8(1)
	mov r22,r14
	movw r24,r28
	adiw r24,1
	call MothIO
	ldi r18,lo8(4)
	cp r14,r18
	breq .L746
	movw r30,r14
	subi r30,lo8(-(nativeRandom))
	sbci r31,hi8(-(nativeRandom))
	ld r24,Z
	rjmp .L744
.L746:
	lds r24,nativeRandom+6
.L744:
	andi r24,lo8(1)
	lds r15,dragonCount
	add r15,r24
	movw r24,r12
	ldi r18,4
	1:
	lsl r24
	rol r25
	dec r18
	brne 1b
	movw r30,r10
	std Z+1,r25
	st Z,r24
	ldi r18,lo8(-127)
	std Z+2,r18
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call ActorPixelX
	ldi r18,lo8(1)
	cp r24,r12
	cpc r25,r13
	brsh .L730
	ldi r18,0
.L730:
	movw r30,r10
	std Z+4,r18
	mov r24,r15
	cpi r24,lo8(7)
	brlo .L731
	ldi r24,lo8(6)
.L731:
	mov r15,r24
	swap r15
	ldi r24,lo8(-16)
	and r15,r24
	movw r30,r10
	std Z+5,r15
	ldi r18,lo8(13)
	std Z+6,r18
	movw r30,r16
	subi r30,lo8(-(mothLampHeights))
	sbci r31,hi8(-(mothLampHeights))
/* #APP */
 ;  168 "../floor_four.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	ldi r24,lo8(4)
	add r24,r30
	movw r30,r10
	std Z+8,r24
	lds r24,gameB
	cpse r24,__zero_reg__
	rjmp .L739
	ldi r24,lo8(104)
	rjmp .L732
.L739:
	ldi r24,lo8(80)
.L732:
	movw r26,r4
	st X,r24
	ldi r24,0
	ldi r25,0
	call GetPrngNumber
	rjmp .L719
.L715:
/* epilogue start */
	adiw r28,8
	ldi r30, lo8(18)
	jmp __epilogue_restores__ + ((18 - 18) * 2)
	.size	UpdateFourthCorridor, .-UpdateFourthCorridor
	.section	.text.StepMagicFire,"ax",@progbits
	.type	StepMagicFire, @function
StepMagicFire:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  26 "../magic_fire_avr.h" 1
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
	movw r28,r24
	movw r10,r22
	movw r12,r20
	mov r17,r18
	movw r30,r12
	ldd r18,Z+3
	sbrc r18,7
	rjmp .Lmf_puff_retire
	rcall .Lmf_pixel
	movw r14,r24
	movw r30,r12
	ldd r18,Z+6
	cpi r18,17
	brne .Lmf_outbound
	ldd r16,Z+5
	movw r24,r12
	call StepRegularWalk
	movw r30,r12
	std Z+5,r16
	rcall .Lmf_pixel
	movw r30,r12
	mov r18,r16
	lsr r18
	lsr r18
	andi r18,7
	cp r25,r18
	breq 1f
	rjmp .Lmf_pose
1: ldd r18,Z+3
	lsl r18
	bst r16,1
	bld r18,0
	cp r18,r24
	brlo 2f
	rjmp .Lmf_pose
2: movw r24,r12
	call SpawnPuff
	movw r30,r12
	std Z+2,r1
	rcall .Lmf_impact
	rjmp .Lmf_done
.Lmf_outbound: ld r22,Z
	ldd r23,Z+1
	ldd r18,Z+4
	tst r18
	breq 3f
	subi r22,-32
	sbci r23,-1
	rjmp 4f
3: subi r22,32
	sbci r23,0
4: st Z,r22
	std Z+1,r23
	ldd r18,Z+3
	ldd r19,Z+8
	cpi r18,1
	breq 5f
	cpi r18,2
	brne 6f
	subi r19,-2
5: inc r19
6: std Z+8,r19
	cpi r19,176
	brsh .Lmf_floor
	ldd r18,Z+5
	subi r18,2
	std Z+5,r18
	cpi r18,2
	brlo 7f
	rjmp .Lmf_pose
7: rcall .Lmf_pixel
	movw r8,r24
	rcall .Lmf_impact
	movw r24,r12
	call SpawnPuff
	movw r30,r12
	lds r18,nativeRandom
	sbrs r18,0
	rjmp .Lmf_retire
	ldd r18,Z+4
	ldi r19,1
	eor r18,r19
	std Z+4,r18
	ldi r19,17
	std Z+6,r19
	movw r24,r8
	subi r24,128
	tst r18
	brne 8f
	sbci r25,0
	rjmp 9f
8: sbci r25,255
9: andi r25,7
	lsl r25
	lsl r25
	lsr r24
	brcc 10f
	ori r25,2
10: std Z+3,r24
	std Z+5,r25
	rjmp .Lmf_contact
.Lmf_floor: rcall .Lmf_impact
	lds r18,nativeRandom
	sbrs r18,0
	rjmp .Lmf_puff_retire
	ldd r19,Z+7
	ldi r26,lo8(extraKnives+8)
	ldi r27,hi8(extraKnives+8)
	add r26,r17
	adc r27,r1
	st X,r19
	std Z+3,r1
	lds r18,nativeRandom+1
	sbrs r18,0
	rjmp .Lmf_snake
	movw r26,r28
	adiw r26,2
	ldi r20,4
11: ld r18,X
	tst r18
	breq 12f
	adiw r26,4
	ld r19,X
	cpi r19,9
	breq .Lmf_snake
	adiw r26,5
	rjmp 13f
12: adiw r26,9
13: dec r20
	brne 11b
	movw r24,r12
	call HatchDragon
	rjmp .Lmf_hazard
.Lmf_snake: ldi r18,5
	std Z+6,r18
	ldi r18,168
	std Z+8,r18
	ldd r18,Z+5
	andi r18,1
	std Z+5,r18
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call ActorPixelX
	clr r18
	cp r24,r14
	cpc r25,r15
	brlt 14f
	inc r18
14: movw r30,r12
	std Z+4,r18
.Lmf_hazard: movw r24,r28
	movw r22,r10
	movw r20,r12
	movw r18,r14
	call HazardContact
	rjmp .Lmf_done
.Lmf_pose: lds r18,nativeRandom+7
	andi r18,3
	brne .Lmf_contact
	ldd r18,Z+5
	ldi r19,1
	eor r18,r19
	std Z+5,r18
.Lmf_contact: ldd r18,Z+8
	clr r19
	subi r18,lo8(-(-44))
	sbci r19,hi8(-(-44))
	movw r16,r18
	ldi r20,4
	add r16,r20
	adc r17,r1
	movw r22,r14
	subi r22,4
	sbci r23,0
	movw r20,r14
	subi r20,-4
	sbci r21,-1
	movw r30,r10
	ld r8,Z
	ldd r9,Z+1
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	st Z,r24
	std Z+1,r25
	clr r14
	movw r24,r10
	call PlayerHurtHitsBox
	tst r24
	breq .Lmf_restore
	movw r24,r12
	call SpawnPuff
	movw r30,r12
	std Z+2,r1
	ldd r18,Z+6
	ldi r22,18
	cpi r18,17
	brne 15f
	ldi r22,10
15: movw r24,r10
	call DamagePlayer
	movw r30,r10
	ldd r18,Z+16
	tst r18
	brne 16f
	movw r30,r28
	adiw r30,63
	ldd r18,Z+3
	ori r18,128
	std Z+3,r18
16: movw r30,r12
	ldd r18,Z+6
	cpi r18,14
	brne 17f
	movw r30,r28
	adiw r30,63
	ldd r18,Z+2
	ori r18,1
	std Z+2,r18
17: movw r24,r10
	call ReactToPlayerHit
.Lmf_restore: movw r30,r10
	st Z,r8
	std Z+1,r9
	rjmp .Lmf_done
.Lmf_puff_retire: movw r24,r12
	call SpawnPuff
	movw r30,r12
.Lmf_retire: std Z+2,r1
.Lmf_done: pop r29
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
	ret
.Lmf_pixel: ld r24,Z
	ldd r25,Z+1
	jmp ActorPixelX
.Lmf_impact: movw r26,r28
	adiw r26,63
	adiw r26,2
	ld r18,X
	ori r18,16
	st X,r18
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	StepMagicFire, .-StepMagicFire
	.section	.progmem.data.magicianPhaseThreshold,"a",@progbits
	.type	magicianPhaseThreshold, @object
	.size	magicianPhaseThreshold, 4
magicianPhaseThreshold:
	.byte	0,2,8,24
	.section	.text.MagicianCast,"ax",@progbits
	.type	MagicianCast, @function
MagicianCast:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  25 "../magician_helpers_avr.h" 1
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	mov r20,r22
	mov r30,r20
	lsl r30
	lsl r30
	lsl r30
	add r30,r20
	clr r31
	add r30,r28
	adc r31,r29
	movw r16,r30
	movw r24,r30
	call RetainedWalkFraction
	movw r30,r16
	std Z+7,r24
	ldd r18,Y+36
	ldd r19,Y+37
	ldd r20,Y+40
	tst r20
	breq 1f
	inc r19
	rjmp 2f
1: dec r19
2: st Z,r18
	std Z+1,r19
	ldi r18,1
	std Z+2,r18
	ldd r18,Y+45
	subi r18,2
	std Z+3,r18
	std Z+4,r20
	subi r20,-56
	lsl r20
	std Z+5,r20
	ldi r20,14
	std Z+6,r20
	ldi r19,144
	tst r18
	breq 3f
	ldi r19,152
3: std Z+8,r19
	pop r29
	pop r28
	pop r17
	pop r16
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	MagicianCast, .-MagicianCast
	.section	.progmem.data.kfuMagicianCopyPoses,"a",@progbits
	.type	kfuMagicianCopyPoses, @object
	.size	kfuMagicianCopyPoses, 4
kfuMagicianCopyPoses:
	.byte	0,2,3,2
	.section	.text.MagicianCopy,"ax",@progbits
	.type	MagicianCopy, @function
MagicianCopy:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  50 "../magician_helpers_avr.h" 1
	movw r30,r24
	ldd r18,Z+49
	tst r18
	breq 1f
	ret
1: push r16
	push r17
	push r28
	push r29
	movw r16,r22
	movw r28,r20
	ldd r18,Y+2
	swap r18
	andi r18,15
	ldd r19,Y+3
	tst r19
	brne 2f
	ldd r20,Y+8
	tst r20
	brne .Lmgcopy_state
	ldi r19,32
	std Y+3,r19
	ldi r18,3
	rjmp .Lmgcopy_pose
2: ldi r30,lo8(magicianPhaseThreshold)
	ldi r31,hi8(magicianPhaseThreshold)
	add r30,r18
	adc r31,r1
	lpm r20,Z
	cp r19,r20
	brsh .Lmgcopy_pose
	dec r18
	brne .Lmgcopy_pose
	lds r24,nativeRandom+1
	ldi r22,96
	call BossWait
	std Y+8,r24
	clr r18
.Lmgcopy_pose: ldi r30,lo8(kfuMagicianCopyPoses)
	ldi r31,hi8(kfuMagicianCopyPoses)
	add r30,r18
	adc r31,r1
	lpm r20,Z
	std Y+5,r20
.Lmgcopy_state: swap r18
	ori r18,6
	std Y+2,r18
	movw r30,r16
	ld r20,Z
	ldd r21,Z+1
	lds r22,publishedPlayerX
	lds r23,publishedPlayerX+1
	cp r20,r22
	cpc r21,r23
	breq .Lmgcopy_done
	ldd r18,Y+5
	ldd r19,Y+8
	cpse r19,r1
	rjmp 3f
	clr r18
3: ldd r19,Z+9
	andi r19,15
	cpi r19,1
	brne 4f
	eor r18,r19
4: ldd r22,Y+7
	swap r22
	mov r23,r22
	andi r22,240
	andi r23,15
	ldd r19,Y+4
	tst r19
	breq 5f
	sub r20,r22
	sbc r21,r23
	rjmp 6f
5: add r20,r22
	adc r21,r23
6: cpi r21,64
	brge 7f
	ldi r21,64
	rjmp 8f
7: cpi r21,105
	brlt 9f
	ldi r21,105
8: clr r20
	clr r18
9: st Y,r20
	std Y+1,r21
	std Y+5,r18
.Lmgcopy_done: pop r29
	pop r28
	pop r17
	pop r16
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	MagicianCopy, .-MagicianCopy
	.section	.text.TickMagicianTimers,"ax",@progbits
	.type	TickMagicianTimers, @function
TickMagicianTimers:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  86 "../magician_helpers_avr.h" 1
	push r28
	push r29
	movw r28,r24
	movw r22,r24
	subi r22,-36
	sbci r23,-1
	call TickStaffTimers
	ldd r18,Y+47
	tst r18
	breq 99f
	dec r18
	std Y+47,r18
99:
	ldd r18,Y+48
	tst r18
	breq 99f
	dec r18
	std Y+48,r18
99:
	movw r30,r28
	adiw r30,63
	ldd r19,Z+4
	cpi r19,10
	brne 1f
	ldd r18,Y+55
	tst r18
	breq 99f
	dec r18
	std Y+55,r18
99:
	ldd r18,Y+54
	tst r18
	breq 99f
	dec r18
	std Y+54,r18
99:
	1: ldd r20,Y+63
	swap r20
	andi r20,3
	mov r30,r20
	lsl r30
	lsl r30
	lsl r30
	add r30,r20
	clr r31
	add r30,r28
	adc r31,r29
	ldd r18,Z+2
	tst r18
	breq 3f
	ldd r18,Z+6
	cpi r18,15
	brne 3f
	ldd r18,Z+3
	tst r18
	breq 2f
	dec r18
	std Z+3,r18
2: cpi r19,10
	brne 3f
	ldd r18,Y+49
	cpi r18,7
	brsh 3f
	ldd r18,Z+8
	tst r18
	breq 3f
	dec r18
	std Z+8,r18
3: pop r29
	pop r28
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	TickMagicianTimers, .-TickMagicianTimers
	.section	.progmem.data.kfuMagicianDescent,"a",@progbits
	.type	kfuMagicianDescent, @object
	.size	kfuMagicianDescent, 17
kfuMagicianDescent:
	.byte	3,3,3,3,2,2,2,2,2,1,1,1,1,1,1,1
	.byte	1
	.section	.text.MagicianHead,"ax",@progbits
	.type	MagicianHead, @function
MagicianHead:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  18 "../magician_head_avr.h" 1
	push r15
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	movw r16,r22
	mov r15,r20
	ldd r18,Y+49
	cpi r18,1
	brne 1f
	ldd r24,Y+36
	ldd r25,Y+37
	call ActorPixelX
	std Y+51,r24
	std Y+52,r25
	ldi r18,104
	std Y+53,r18
	ldi r18,16
	std Y+50,r18
	ldi r18,2
	std Y+49,r18
	ldi r18,4
	std Y+39,r18
	std Y+41,r1
	rjmp .Lmh_done
1: cpi r18,2
	brne 2f
	ldd r18,Y+39
	tst r18
	breq 3f
	rjmp .Lmh_done
3: movw r30,r16
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	ldd r20,Y+51
	ldd r21,Y+52
	cp r24,r20
	cpc r25,r21
	brge 4f
	subi r20,-1
	sbci r21,-1
	rjmp 5f
4: subi r20,1
	sbci r21,0
5: std Y+51,r20
	std Y+52,r21
	ldd r20,Y+50
	ldi r30,lo8(kfuMagicianDescent)
	ldi r31,hi8(kfuMagicianDescent)
	add r30,r20
	adc r31,r1
	lpm r18,Z
	ldd r19,Y+53
	add r19,r18
	std Y+53,r19
	cpi r19,185
	brlo 6f
	ldi r18,3
	std Y+49,r18
	rjmp 7f
6: tst r20
	breq 7f
	dec r20
	std Y+50,r20
7: ldi r18,5
	std Y+41,r18
	rjmp .Lmh_done
2: cpi r18,5
	brne .Lmh_actor
	ldd r19,Y+39
	tst r19
	brne 8f
	rjmp .Lmh_reset
8: ldi r20,2
	cpi r19,8
	brlo 9f
	ldi r20,6
9: std Y+41,r20
	rjmp .Lmh_done
.Lmh_actor: movw r30,r28
	cpi r18,7
	brsh 10f
	adiw r30,36
	rjmp .Lmh_pulse
10: ldd r20,Y+63
	swap r20
	andi r20,3
	mov r21,r20
	lsl r20
	lsl r20
	lsl r20
	add r20,r21
	add r30,r20
	adc r31,r1
	cpi r18,8
	brne .Lmh_pulse
	ld r20,Z
	ldd r21,Z+1
	ldd r22,Y+36
	ldd r23,Y+37
	cp r20,r22
	cpc r21,r23
	brlt .Lmh_pulse
	rcall .Lmh_swap
.Lmh_pulse: ldd r19,Z+3
	tst r19
	breq 11f
	rjmp .Lmh_done
11: ldd r19,Z+8
	mov r20,r19
	andi r20,7
	inc r20
	andi r19,128
	or r19,r20
	ldi r21,4
	cpi r18,4
	breq 12f
	cpi r18,7
	brne 13f
12: inc r21
13: cp r20,r21
	brne 14f
	ldi r22,128
	eor r19,r22
14: cpi r20,7
	brsh 15f
	std Z+8,r19
	ldi r19,5
	std Z+3,r19
	rjmp .Lmh_done
15: clr r19
	cpi r21,5
	breq 16f
	ldi r19,128
16: std Z+8,r19
	cpi r18,7
	brne 17f
	sbrc r15,0
	rcall .Lmh_swap
	rjmp .Lmh_reset
17: cpi r18,8
	brne 18f
	std Z+2,r1
	std Z+8,r1
	rjmp .Lmh_reset
18: cpi r18,3
	brne .Lmh_next
	ldd r19,Y+37
	andi r19,240
	cpi r19,64
	breq 19f
	movw r26,r16
	ld r20,X+
	ld r21,X
	ldd r19,Y+40
	tst r19
	brne 20f
	subi r20,lo8(-448)
	sbci r21,hi8(-448)
	rjmp 21f
20: subi r20,lo8(448)
	sbci r21,hi8(448)
21: cpi r21,105
	brlt 22f
	clr r20
	ldi r21,105
22: std Y+36,r20
	std Y+37,r21
19: ldi r19,11
	std Z+3,r19
.Lmh_next: inc r18
	std Y+49,r18
	rjmp .Lmh_done
.Lmh_reset: std Y+49,r1
	std Y+56,r1
	std Y+55,r1
	std Y+47,r1
	movw r30,r28
	adiw r30,63
	std Z+5,r1
.Lmh_done: pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	ret
.Lmh_swap: ld r20,Z
	ldd r21,Z+1
	ldd r22,Z+4
	ldd r23,Y+36
	ldd r24,Y+37
	ldd r25,Y+40
	st Z,r23
	std Z+1,r24
	std Z+4,r25
	std Y+36,r20
	std Y+37,r21
	std Y+40,r22
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	MagicianHead, .-MagicianHead
	.section	.text.UpdateMagicianAI,"ax",@progbits
	.type	UpdateMagicianAI, @function
UpdateMagicianAI:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  26 "../magician_ai_avr.h" 1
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
	movw r28,r24
	movw r8,r22
	mov r10,r20
	mov r11,r18
	call TickMagicianTimers
	ldd r24,Y+36
	ldd r25,Y+37
	call ActorPixelX
	movw r12,r24
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call ActorPixelX
	sub r12,r24
	sbc r13,r25
	brpl 1f
	neg r13
	neg r12
	sbc r13,r1
1: movw r30,r28
	adiw r30,27
	ldi r20,3
2: ldd r18,Z+2
	tst r18
	breq 3f
	sbiw r30,9
	dec r20
	brpl 2b
	ldi r20,4
3: mov r14,r20
	ldd r20,Y+63
	swap r20
	andi r20,3
	rcall .Lma_slot
	movw r16,r30
	clr r15
	ldd r18,Z+2
	tst r18
	breq .Lma_illusion_gate
	ldd r18,Z+6
	cpi r18,15
	brne .Lma_illusion_gate
	inc r15
	movw r24,r28
	movw r22,r8
	movw r20,r16
	call MagicianCopy
.Lma_illusion_gate: ldd r18,Y+49
	ldd r19,Y+47
	or r18,r19
	ldd r19,Y+54
	or r18,r19
	breq 99f
	rjmp .Lma_pending
99:
	ldd r18,Y+63
	sbrs r18,7
	rjmp .Lma_pending
	movw r30,r8
	ldd r19,Z+13
	tst r19
	brne .Lma_pending
	tst r15
	breq .Lma_illusion_new
	movw r30,r16
	std Z+8,r1
	ldi r19,2
	std Z+5,r19
	std Y+41,r19
	ldi r19,8
	std Y+49,r19
	ldi r19,48
	std Y+54,r19
	rjmp .Lma_pending
.Lma_illusion_new: mov r20,r14
	cpi r20,4
	breq .Lma_pending
	ld r22,Z
	ldd r23,Z+1
	movw r24,r12
	lsl r24
	rol r25
	lsl r24
	rol r25
	lsl r24
	rol r25
	lsl r24
	rol r25
	sub r22,r24
	sbc r23,r25
	rcall .Lma_slot
	st Z,r22
	std Z+1,r23
	ldi r19,6
	std Z+2,r19
	ldi r19,11
	std Z+3,r19
	ldi r19,1
	std Z+4,r19
	ldi r19,2
	std Z+5,r19
	std Y+41,r19
	ldi r19,15
	std Z+6,r19
	std Z+7,r12
	ldi r19,128
	std Z+8,r19
	ldi r19,7
	std Y+49,r19
	ldi r19,32
	std Y+54,r19
	andi r18,207
	swap r20
	or r18,r20
	std Y+63,r18
	std Y+56,r1
	std Y+55,r1
	std Y+47,r1
	rcall .Lma_boss
	std Z+32,r1
.Lma_pending: ldd r18,Y+49
	tst r18
	brne .Lma_head
	ldd r19,Y+63
	sbrs r19,1
	rjmp .Lma_cast_check
	andi r19,253
	std Y+63,r19
	ldd r19,Y+48
	tst r19
	breq .Lma_hit_cast
	ldd r19,Y+50
	tst r19
	breq .Lma_cast_check
	ldi r19,3
	std Y+49,r19
	rjmp .Lma_done
.Lma_hit_cast: ldi r19,16
	std Y+48,r19
	ldi r19,1
	std Y+50,r19
	ldi r19,4
	cp r14,r19
	breq 4f
	rjmp .Lma_cast_start
4: call DifficultyBand
	ldi r25,2
	subi r24,lo8(-594)
	call ReadRuleByte
	std Y+55,r24
	rjmp .Lma_done
.Lma_head: cpi r18,7
	brsh 5f
	ldd r19,Y+63
	andi r19,127
	std Y+63,r19
5: movw r24,r28
	movw r22,r8
	mov r20,r11
	call MagicianHead
	rjmp .Lma_done
.Lma_cast_check: ldd r19,Y+47
	tst r19
	breq .Lma_proximity
	ldd r20,Y+46
	ldi r30,lo8(magicianPhaseThreshold)
	ldi r31,hi8(magicianPhaseThreshold)
	add r30,r20
	adc r31,r1
	lpm r18,Z
	cp r19,r18
	brsh .Lma_cast_pose
	dec r20
	std Y+46,r20
	cpi r20,2
	brne .Lma_cast_pose
	mov r22,r14
	cpi r22,4
	brne 6f
	rjmp .Lma_done
6: movw r24,r28
	call MagicianCast
	ldd r20,Y+46
.Lma_cast_pose: clr r18
	tst r20
	breq 7f
	ldi r18,2
	cpi r20,2
	brne 7f
	ldd r19,Y+45
	ldi r18,3
	cpi r19,2
	breq 7f
	inc r18
7: std Y+41,r18
	rjmp .Lma_done
.Lma_proximity:
; NES $DA10/$DA2F cancels retreat as soon as the wizard leaves
; the visible page. Use the published camera, as in actor dispatch.
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call PlayerCameraAt
	movw r16,r24
	ldd r24,Y+36
	ldd r25,Y+37
	call ActorPixelX
	sub r24,r16
	sbc r25,r17
	ldd r18,Y+63
	andi r18,127
	tst r25
	breq .Lma_visible
	std Y+63,r18
	std Y+45,r1
	rcall .Lma_boss
	std Z+32,r1
	rjmp .Lma_walk
.Lma_visible:
	mov r19,r12
	or r19,r13
	breq 8f
	ldi r19,64
	cp r19,r12
	cpc r1,r13
	brlt 8f
	ori r18,128
8: std Y+63,r18
	rcall .Lma_boss
	ldd r19,Z+32
	clr r20
	tst r19
	breq .Lma_approach
	ldi r20,1
	ldd r21,Z+1
	cpi r21,80
	brge .Lma_mode
	ldd r21,Z+4
	tst r21
	breq .Lma_mode
	rjmp 9f
.Lma_approach: sbrs r18,7
	rjmp .Lma_mode
9: ldi r20,2
.Lma_mode: std Y+45,r20
	tst r20
	breq .Lma_walk
	ldd r18,Y+56
	tst r18
	breq .Lma_ready
	ldd r18,Y+55
	tst r18
	breq 99f
	rjmp .Lma_done
99: std Y+56,r1
	ldd r18,Z+33
	dec r18
	std Z+33,r18
	breq 10f
	mov r24,r11
	ldi r22,96
	call BossWait
	std Y+55,r24
	rjmp .Lma_done
10: ldi r18,1
	std Y+45,r18
	ldi r18,13
	sbrc r11,0
	ldi r18,19
	std Z+32,r18
	std Y+41,r1
	rjmp .Lma_back
.Lma_ready: cpi r20,1
	brne .Lma_burst
	tst r19
	breq .Lma_stop
	ldd r18,Z+1
	cpi r18,64
	brlt .Lma_stop
	cpi r18,105
	brlt .Lma_back
.Lma_stop: std Y+45,r1
	std Z+32,r1
	rjmp .Lma_done
.Lma_walk: ldi r20,1
	rjmp .Lma_step
.Lma_back: clr r20
.Lma_step: movw r24,r28
	movw r22,r30
	call StaffWalk
	rjmp .Lma_done
.Lma_burst: ldi r18,1
	mov r19,r10
	cpi r19,84
	brlo 11f
	ldi r18,3
	cpi r19,168
	brlo 11f
	dec r18
11: std Z+33,r18
	ldd r18,Y+55
	tst r18
	brne .Lma_done
	ldi r18,4
	cp r14,r18
	brne .Lma_cast_start
	ldi r18,6
	std Y+55,r18
	rjmp .Lma_done
.Lma_cast_start: std Y+55,r1
	mov r24,r11
	ldi r22,3
	call BossAttackKind
	std Y+45,r24
	ldi r18,3
	std Y+46,r18
	std Y+56,r18
	ldi r18,32
	std Y+47,r18
	ldi r18,2
	std Y+41,r18
.Lma_done: pop r29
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
	ret
.Lma_boss: movw r30,r28
	adiw r30,36
	ret
.Lma_slot: mov r30,r20
	lsl r30
	lsl r30
	lsl r30
	add r30,r20
	clr r31
	add r30,r28
	adc r31,r29
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdateMagicianAI, .-UpdateMagicianAI
	.section	.text.StrikeMagician,"ax",@progbits
	.type	StrikeMagician, @function
StrikeMagician:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  18 "../strike_magician_avr.h" 1
	push r10
	push r11
	push r12
	push r13
	push r28
	push r29
	movw r28,r24
	movw r10,r22
	movw r12,r24
	ldi r18,36
	add r12,r18
	adc r13,__zero_reg__
	lds r18,nativeRandom+7
	sbrc r18,0
	rjmp .Lms_return
	movw r30,r10
	ldd r18,Z+13
	tst r18
	breq .Lms_inactive
	ldd r18,Z+14
	tst r18
	breq .Lms_inactive
	ldd r19,Z+2
	ldd r20,Z+3
	or r19,r20
	brne .Lms_test
	cpi r18,20
	brsh .Lms_inactive
	cpi r18,13
	brsh .Lms_test
.Lms_inactive: ldd r18,Y+63
	andi r18,254
	std Y+63,r18
.Lms_test: ldd r18,Y+44
	sbrc r18,7
	rjmp .Lms_return
	movw r24,r10
	movw r22,r12
	call PlayerHitsGripper
	tst r24
	brne 1f
	rjmp .Lms_return
1: movw r30,r28
	adiw r30,63
	ldd r18,Z+2
	ori r18,1
	std Z+2,r18
	movw r30,r10
	ldd r18,Z+8
	tst r18
	breq .Lms_head
	ldd r18,Z+2
	ldd r19,Z+3
	or r18,r19
	brne .Lms_head
	ldd r18,Z+13
	cpi r18,1
	breq .Lms_damage
.Lms_head: lds r18,playerMomentum
	andi r18,15
	sts playerMomentum,r18
	ldi r18,1
	std Y+49,r18
	std Y+44,__zero_reg__
	ldd r18,Z+15
	andi r18,231
	std Z+15,r18
	rjmp .Lms_return
.Lms_damage: lds r18,playerMomentum
	andi r18,15
	ori r18,208
	sts playerMomentum,r18
	ldd r18,Y+63
	sbrc r18,0
	rjmp .Lms_return
	ori r18,3
	std Y+63,r18
	lds r18,throwerHit
	inc r18
	sts throwerHit,r18
	movw r30,r28
	adiw r30,63
	ldd r18,Z+3
	ori r18,4
	std Z+3,r18
	ldd r18,Y+43
	cpi r18,14
	brsh 2f
	clr r18
	rjmp 3f
2: subi r18,13
3: std Y+43,r18
	lds r19,playerMomentum
	andi r19,15
	sts playerMomentum,r19
	tst r18
	brne .Lms_return
	ldi r18,8
	std Z+3,r18
	movw r30,r28
	ldi r19,4
4: ldd r18,Z+6
	cpi r18,15
	brne 5f
	std Z+2,__zero_reg__
5: adiw r30,9
	dec r19
	brne 4b
	std Y+49,__zero_reg__
	movw r24,r12
	movw r22,r10
	call KnockGripper
.Lms_return: pop r29
	pop r28
	pop r13
	pop r12
	pop r11
	pop r10
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	StrikeMagician, .-StrikeMagician
	.section	.progmem.data.kfuMrXAttackTimes,"a",@progbits
	.type	kfuMrXAttackTimes, @object
	.size	kfuMrXAttackTimes, 4
kfuMrXAttackTimes:
	.byte	8,17,14,20
	.section	.progmem.data.kfuMrXDodgeHeights,"a",@progbits
	.type	kfuMrXDodgeHeights, @object
	.size	kfuMrXDodgeHeights, 6
kfuMrXDodgeHeights:
	.byte	0,3,6,7,6,4
	.section	.progmem.data.kfuMrXDodgeTimes,"a",@progbits
	.type	kfuMrXDodgeTimes, @object
	.size	kfuMrXDodgeTimes, 6
kfuMrXDodgeTimes:
	.byte	10,1,2,6,1,1
	.section	.text.UpdateMrXAI,"ax",@progbits
	.type	UpdateMrXAI, @function
UpdateMrXAI:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  25 "../mrx_ai_avr.h" 1
	push r8
	push r9
	push r10
	push r11
	push r12
	push r13
	push r15
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	movw r8,r22
	mov r10,r20
	mov r11,r18
	mov r12,r16
	mov r13,r14
	rcall .Lmx_boss
	movw r22,r30
	call TickStaffTimers
	rcall .Lmx_boss
	ldd r18,Z+31
	cpi r18,10
	brne 1f
	ldd r18,Y+48
	tst r18
	breq 1f
	dec r18
	std Y+48,r18
1: ldd r18,Y+63
	sbrs r18,1
	rjmp .Lmx_distance
	andi r18,253
	std Y+63,r18
	ldi r18,7
	std Y+45,r18
	std Y+46,r1
	std Z+3,r18
	ldi r18,21
	std Z+5,r18
	rjmp .Lmx_done
.Lmx_distance: lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call ActorPixelX
	movw r16,r24
	ldd r24,Y+36
	ldd r25,Y+37
	call ActorPixelX
	sub r24,r16
	sbc r25,r17
	brpl 2f
	neg r25
	neg r24
	sbc r25,r1
2: mov r17,r24
	dec r17
	rcall .Lmx_boss
	ldd r18,Y+45
	cpi r18,2
	brlo 3f
	rjmp .Lmx_combat
3: ldd r23,Y+47
	ldd r22,Y+49
	tst r23
	brne 4f
	ldi r23,9
	ldi r22,192
	std Y+47,r23
	std Y+49,r22
4: ldd r19,Z+5
	cpi r17,64
	brsh .Lmx_far
	ori r19,2
	std Z+5,r19
	cpi r17,32
	brsh .Lmx_move_gate
	ldd r19,Y+56
	tst r19
	breq 5f
	rjmp .Lmx_defend
5: ldi r22,85
	ldi r23,7
	rjmp .Lmx_speed
.Lmx_far: andi r19,253
	std Z+5,r19
	clr r18
	std Y+45,r1
	ldd r19,Y+46
	andi r19,1
	std Y+46,r19
	std Y+48,r1
	ldi r22,192
	ldi r23,9
.Lmx_speed: std Y+47,r23
	std Y+49,r22
.Lmx_move_gate: tst r18
	breq .Lmx_attack_gate
	ldd r19,Z+32
	tst r19
	breq .Lmx_stop
	ldd r19,Z+1
	cpi r19,7
	brge .Lmx_move
.Lmx_stop: std Z+32,r1
	std Y+45,r1
	rjmp .Lmx_done
.Lmx_attack_gate: tst r25
	brne 6f
	tst r24
	breq 6f
	cpi r24,33
	brlo .Lmx_start
6: ldd r19,Z+1
	cpi r19,16
	brlt .Lmx_move
	rjmp .Lmx_done
.Lmx_start: ldi r19,1
	mov r20,r10
	cpi r20,102
	brlo 7f
	ldi r19,3
	cpi r20,204
	brlo 7f
	dec r19
7: std Z+33,r19
	std Z+3,r1
	ldd r19,Y+48
	tst r19
	breq 8f
	rjmp .Lmx_wait
8: cpi r17,21
	brlo 9f
	ld r20,Z
	ldd r21,Z+1
	subi r20,-112
	sbci r21,-1
	st Z,r20
	std Z+1,r21
9: rjmp .Lmx_attack
.Lmx_move: ldd r19,Z+3
	tst r19
	brne 10f
	std Z+3,r23
	ldd r19,Z+5
	ldi r20,1
	eor r19,r20
	std Z+5,r19
10: ldd r19,Z+34
	add r19,r22
	std Z+34,r19
	brcs 11f
	rjmp .Lmx_done
11: ld r20,Z
	ldd r21,Z+1
	tst r18
	brne 12f
	subi r20,-16
	sbci r21,-1
	rjmp 13f
12: subi r20,16
	sbci r21,0
13: st Z,r20
	std Z+1,r21
	rjmp .Lmx_done
.Lmx_combat: cpi r18,5
	brlo 14f
	rjmp .Lmx_evade
14: ldd r19,Y+56
	tst r19
	brne 99f
	rjmp .Lmx_attack_tick
99:
	movw r30,r8
	ldd r19,Z+13
	clr r15
	cpi r19,1
	breq 15f
	ldd r19,Z+2
	ldd r20,Z+3
	or r19,r20
	ldi r20,9
	brne 16f
	ldd r19,Z+8
	ldi r20,3
	tst r19
	breq 16f
	ldi r20,6
16: mov r15,r20
15: call DifficultyBand
	ldi r19,12
	mul r24,r19
	mov r24,r0
	clr r1
	ldd r19,Y+45
	add r24,r19
	add r24,r15
	subi r24,-30
	clr r25
	call ReadRuleByte
	rcall .Lmx_boss
	lds r18,gameB
	tst r18
	brne 17f
	subi r24,25
	brcs .Lmx_attack_tick
17: cp r24,r13
	brlo .Lmx_attack_tick
.Lmx_defend: std Z+3,r1
	std Y+46,r1
	movw r26,r8
	adiw r26,8
	ld r19,X
	tst r19
	breq .Lmx_guard
	adiw r26,5
	ld r19,X
	cpi r19,1
	breq .Lmx_guard
	ldi r19,5
	std Y+45,r19
	std Y+50,r19
	ldi r19,3
	std Y+46,r19
	ldi r19,20
	std Z+5,r19
	rjmp .Lmx_done
.Lmx_guard: ldi r19,6
	std Y+45,r19
	ldi r19,13
	std Z+3,r19
	ldi r19,4
	std Z+5,r19
	ldd r19,Z+29
	ori r19,1
	std Z+29,r19
	rjmp .Lmx_done
.Lmx_attack_tick: ldd r19,Z+3
	tst r19
	breq 18f
	rjmp .Lmx_done
18: ldd r19,Z+5
	dec r19
	std Z+5,r19
	ldd r20,Y+46
	subi r20,1
	brcs .Lmx_burst
	std Y+46,r20
	ldi r30,lo8(kfuMrXAttackTimes)
	ldi r31,hi8(kfuMrXAttackTimes)
	add r30,r20
	adc r31,r1
	lpm r19,Z
	std Y+39,r19
	rjmp .Lmx_done
.Lmx_burst: std Y+46,r1
	std Z+5,r1
	ldd r19,Z+33
	dec r19
	std Z+33,r19
	breq .Lmx_retreat
	cpi r17,32
	brlo .Lmx_attack
	rjmp .Lmx_retreat
.Lmx_evade: ldd r19,Z+3
	tst r19
	breq 99f
	rjmp .Lmx_done
99: cpi r18,5
	brne .Lmx_recover
	ldd r20,Y+50
	subi r20,1
	std Y+50,r20
	brcc 19f
	rcall .Lmx_hop_back
	rjmp .Lmx_wait
19: ldi r30,lo8(kfuMrXDodgeHeights)
	ldi r31,hi8(kfuMrXDodgeHeights)
	add r30,r20
	adc r31,r1
	lpm r19,Z
	std Y+44,r19
	ldi r30,lo8(kfuMrXDodgeTimes)
	ldi r31,hi8(kfuMrXDodgeTimes)
	add r30,r20
	adc r31,r1
	lpm r19,Z
	std Y+39,r19
	ldi r19,18
	ldi r18,1
	cpi r20,3
	brne 20f
	mov r20,r12
	cpi r20,205
	brlo 20f
	inc r19
	inc r18
20: std Y+41,r19
	std Y+46,r18
	rjmp .Lmx_done
.Lmx_recover: cpi r18,6
	brne .Lmx_retreat
	movw r30,r8
	ldd r18,Z+13
	ldd r19,Z+8
	or r18,r19
	ldd r19,Z+2
	or r18,r19
	ldd r19,Z+3
	or r18,r19
	brne .Lmx_done
	rcall .Lmx_boss
.Lmx_retreat: ldi r19,4
	std Y+48,r19
	rcall .Lmx_hop_back
.Lmx_wait: std Y+56,r1
	std Y+46,r1
	ldi r19,1
	std Y+45,r19
	std Z+32,r19
	ldi r19,2
	std Y+41,r19
	rjmp .Lmx_done
.Lmx_attack: mov r24,r11
	ldi r22,4
	call BossAttackKind
	std Y+45,r24
	ldi r19,3
	std Y+46,r19
	lsl r24
	lsl r24
	std Y+41,r24
	ldi r19,20
	std Y+39,r19
.Lmx_done: pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	pop r13
	pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	ret
.Lmx_boss: movw r30,r28
	adiw r30,36
	ret
.Lmx_hop_back: ldd r21,Z+1
	cpi r21,7
	brlt 21f
	ld r20,Z
	subi r20,144
	sbci r21,0
	st Z,r20
	std Z+1,r21
21: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdateMrXAI, .-UpdateMrXAI
	.section	.progmem.data.kfuMrXContactY,"a",@progbits
	.type	kfuMrXContactY, @object
	.size	kfuMrXContactY, 8
kfuMrXContactY:
	.byte	105,109,109,113,-123,-119,109,-127
	.section	.text.UpdateMrX,"ax",@progbits
	.type	UpdateMrX, @function
UpdateMrX:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  28 "../mrx_collision_avr.h" 1
	push r12
	push r13
	push r14
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	movw r12,r22
	lds r18,nativeRandom+7
	sbrc r18,0
	rjmp .Lmc_contact
	movw r24,r12
	movw r22,r28
	subi r22,-36
	sbci r23,-1
	call PlayerHitsGripper
	tst r24
	brne 1f
	rjmp .Lmc_done
1: ldd r18,Y+56
	tst r18
	brne 2f
	ldi r18,1
	std Y+56,r18
	rjmp .Lmc_done
2: ldd r18,Y+45
	cpi r18,5
	brlo 3f
	rjmp .Lmc_done
3: ldd r20,Y+63
	sbrc r20,0
	rjmp .Lmc_done
	movw r30,r12
	ldd r18,Z+2
	ldd r19,Z+3
	or r18,r19
	ldd r19,Z+13
	breq 4f
	cpi r19,2
	breq 5f
	rjmp .Lmc_done
5: ldi r18,25
	rjmp 6f
4: ldi r18,9
	cpi r19,1
	brne 6f
	ldi r18,13
6: ldd r19,Y+43
	sub r19,r18
	brcc 7f
	clr r19
7: std Y+43,r19
	ori r20,3
	std Y+63,r20
	movw r30,r28
	adiw r30,63
	ldd r18,Z+2
	ori r18,1
	std Z+2,r18
	ldd r18,Z+3
	ori r18,4
	tst r19
	breq 8f
	std Z+3,r18
	rjmp .Lmc_done
8: ldi r18,8
	std Z+3,r18
	movw r24,r28
	adiw r24,36
	movw r22,r12
	clr r20
	call KnockGripperAward
	rjmp .Lmc_done
.Lmc_contact: movw r30,r12
	ldd r18,Z+18
	tst r18
	brne .Lmc_done
	ldd r18,Y+45
	subi r18,2
	cpi r18,4
	brsh .Lmc_done
	ldd r19,Y+46
	cpi r19,2
	brne .Lmc_done
	mov r17,r18
	ldd r24,Y+36
	ldd r25,Y+37
	call ActorPixelX
	movw r22,r24
	ldi r18,15
	sbrc r17,0
	ldi r18,8
	add r22,r18
	adc r23,r1
	movw r20,r22
	ldi r18,8
	cpi r17,3
	brne 9f
	ldi r18,24
9: add r20,r18
	adc r21,r1
	ldi r30,lo8(kfuMrXContactY)
	ldi r31,hi8(kfuMrXContactY)
	lsl r17
	add r30,r17
	adc r31,r1
	lpm r18,Z+
	lpm r16,Z
	clr r19
	clr r17
	ldi r24,1
	mov r14,r24
	movw r24,r12
	call PlayerHurtHitsBox
	tst r24
	breq .Lmc_done
	movw r24,r12
	ldi r22,12
	call DamagePlayer
	movw r30,r12
	ldd r19,Z+16
	ldi r18,4
	tst r19
	brne 10f
	ori r18,128
10: movw r30,r28
	adiw r30,63
	ldd r19,Z+3
	or r19,r18
	std Z+3,r19
	movw r24,r12
	call ReactToPlayerHit
.Lmc_done: pop r29
	pop r28
	pop r17
	pop r16
	pop r14
	pop r13
	pop r12
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdateMrX, .-UpdateMrX
	.section	.text.UpdateSnakeCorridor,"ax",@progbits
	.type	UpdateSnakeCorridor, @function
UpdateSnakeCorridor:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  10 "../snake_corridor_avr.h" 1
	push r8
	push r9
	push r10
	push r11
	push r12
	movw r8,r24
	movw r10,r22
	mov r12,r20
	lds r18,nativeRandom+4
	andi r18,15
	cpi r18,10
	brne .Lsn_hazards
	movw r30,r8
	adiw r30,63
	ldd r18,Z+5
	tst r18
	breq .Lsn_hazards
	dec r18
	std Z+5,r18
	.Lsn_hazards: lds r18,nativeRandom+7
	sbrc r18,0
	rjmp .Lsn_spawn
	movw r24,r8
	movw r22,r10
	ldi r20,2
	call UpdateFloorTwoHazards
	.Lsn_spawn: movw r24,r8
	movw r22,r10
	clr r20
	tst r12
	breq .Lsn_spawn_call
	inc r20
	.Lsn_spawn_call:
	call SpawnFloorTwoHazard
	movw r24,r10
	call PlayerCamera
	cpi r25,3
	brlo .Lsn_encounter
	movw r30,r8
	adiw r30,63
	ldi r18,6
	std Z+1,r18
	.Lsn_encounter: movw r30,r10
	ld r18,Z
	ldd r19,Z+1
	ldi r20,lo8(22304)
	ldi r21,hi8(22304)
	cp r18,r20
	cpc r19,r21
	brlt .Lsn_return
	movw r24,r8
	movw r22,r10
	call BeginBoomerangEncounter
	.Lsn_return: pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdateSnakeCorridor, .-UpdateSnakeCorridor
	.section	.text.BeginCorridor,"ax",@progbits
	.type	BeginCorridor, @function
BeginCorridor:
	push r14
	push r15
	push r17
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 5 */
.L__stack_usage = 5
	movw r28,r24
	movw r14,r22
	mov r17,r20
	sts playerFloor,r20
	mov r24,r20
	andi r24,lo8(1)
	sbrc r20,0
	ldi r24,lo8(22)
.L758:
	movw r30,r14
	std Z+9,r24
	cpi r17,lo8(1)
	brne .L759
	sts playerFloor,r17
	movw r24,r28
	call ResetCombat
	movw r30,r28
	subi r30,-64
	sbci r31,-1
	ldi r24,lo8(4)
	st Z,r24
	subi r28,-67
	sbci r29,-1
	ldi r24,lo8(10)
	st Y,r24
	ldi r24,lo8(3)
	sts floorTwoWorkspace+6,r24
	ldi r24,0
	ldi r25,lo8(4)
	movw r30,r14
	std Z+1,r25
	st Z,r24
	std Z+7,r17
	std Z+19,__zero_reg__
	rjmp .L757
.L759:
	movw r24,r28
	cpi r17,lo8(3)
	brne .L761
	call ResetCombat
	sts floorTwoWorkspace+6,r17
	call ResetMoths
	subi r28,-64
	sbci r29,-1
	ldi r24,lo8(8)
	st Y,r24
	ldi r24,0
	ldi r25,lo8(4)
	movw r30,r14
	std Z+1,r25
	st Z,r24
	ldi r24,lo8(1)
	std Z+7,r24
	rjmp .L757
.L761:
	call ResetCombat
	cpi r17,lo8(2)
	breq .L762
	cpi r17,lo8(4)
	brne .L757
.L762:
	subi r28,-64
	sbci r29,-1
	ldi r24,lo8(7)
	st Y,r24
.L757:
/* epilogue start */
	pop r29
	pop r28
	pop r17
	pop r15
	pop r14
	ret
	.size	BeginCorridor, .-BeginCorridor
	.section	.text.UpdateBoss,"ax",@progbits
	.type	UpdateBoss, @function
UpdateBoss:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  39 "../update_boss_avr.h" 1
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
	movw r8,r24
	movw r10,r22
	movw r28,r24
	adiw r28,36
	ldd r18,Y+2
	cpi r18,3
	brne 1f
	movw r24,r28
	movw r22,r8
	subi r22,-70
	sbci r23,-1
	call StepEnemyFall
	tst r24
	breq 2f
	std Y+2,__zero_reg__
2: rjmp .Lub_projectiles
1: tst r18
	brne .Lub_live
	movw r30,r10
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	lds r18,playerFloor
	sbrs r18,0
	rjmp 3f
	ldi r20,lo8(27392)
	ldi r21,hi8(27392)
; The boundary is tested on the prior field's position. Keep this
; field's actors until the stair pan actually starts.
	cp r24,r20
	cpc r25,r21
	brge 4f
	rjmp .Lub_projectiles
3: ldi r20,lo8(1280)
	ldi r21,hi8(1280)
	cp r20,r24
	cpc r21,r25
	brge 4f
	rjmp .Lub_projectiles
4: st Z,r20
	std Z+1,r21
	movw r24,r8
	movw r22,r10
	call BeginStairExit
	rjmp .Lub_projectiles
.Lub_live:
; Normalize Staff contact to the NES odd field. The opening round's
; AVR clock is one field ahead of later rounds.
	lds r17,nativeRandom+7
	ldd r18,Y+6
	cpi r18,2
	brne 99f
	lds r18,turnFlags
	sbrs r18,3
	rjmp 99f
	ldi r18,1
	eor r17,r18
99:	clr r24
	clr r25
	call GetPrngNumber
	clr r24
	clr r25
	call GetPrngNumber
	movw r30,r10
	ldd r18,Z+13
	tst r18
	breq .Lub_inactive
	ldd r18,Z+14
	tst r18
	breq .Lub_inactive
	ldd r19,Z+2
	ldd r20,Z+3
	or r19,r20
	brne .Lub_native
	cpi r18,20
	brsh .Lub_inactive
	cpi r18,13
	brsh .Lub_native
.Lub_inactive:
	mov r18,r17
	ldd r19,Y+6
	cpi r19,2
	brne 99f
	ldi r19,1
	eor r18,r19
99:	sbrc r18,0
	rjmp .Lub_native
	movw r30,r8
	ldd r18,Z+63
	andi r18,254
	std Z+63,r18
.Lub_native: lds r12,nativeRandom
	lds r13,nativeRandom+1
	lds r14,nativeRandom+2
	ldd r18,Y+6
	cpi r18,16
	brne 5f
	clr r24
	clr r25
	call GetPrngNumber
	movw r24,r8
	movw r22,r10
	call UpdateMrX
	rjmp .Lub_return
5: cpi r18,12
	brne 6f
	movw r24,r8
	movw r22,r10
	call StrikeMagician
	rjmp .Lub_return
6: cpi r18,4
	brne .Lub_staff
	movw r24,r8
	movw r22,r10
	mov r20,r13
	mov r18,r14
	call UpdateBoomerangAI
	rjmp .Lub_strike
.Lub_staff: movw r30,r8
.Lub_check_counter:
	ldd r18,Y+6
	ldd r19,Z+63
	sbrs r19,1
	rjmp .Lub_ai
	cpi r18,11
	brne .Lub_counter
	sbrc r19,5
	rjmp .Lub_counter
	ldd r18,Y+2
	cpi r18,1
	breq .Lub_counter
	cpi r18,8
	brne .Lub_ai
.Lub_counter: andi r19,253
	std Z+63,r19
	movw r24,r8
	movw r22,r28
	call TickStaffTimers
	movw r24,r8
	mov r22,r12
	mov r20,r13
	call StaffCounterReaction
	ldd r18,Y+6
	cpi r18,11
	brne .Lub_strike
	ldd r18,Y+2
	cpi r18,4
	brne .Lub_strike
	movw r24,r28
	mov r22,r14
	call StartStaffAttack
	rjmp .Lub_strike
.Lub_ai: andi r19,253
	std Z+63,r19
	ldd r18,Y+2
	cpi r18,1
	brne 7f
	ldd r18,Y+6
	cpi r18,11
	breq 7f
	ld r18,Y
	ldd r19,Y+1
	lds r20,publishedPlayerX
	lds r21,publishedPlayerX+1
	clr r24
	cp r18,r20
	cpc r19,r21
	brge 8f
	inc r24
8: std Y+4,r24
7: movw r24,r8
	lds r22,publishedPlayerX
	lds r23,publishedPlayerX+1
	mov r20,r12
	mov r18,r13
	mov r16,r14
	call UpdateStaffAI
.Lub_strike:
; Staff takes damage on the collision field and reacts on the next.
	mov r18,r17
	ldd r19,Y+6
	cpi r19,2
	brne 99f
	ldi r19,1
	eor r18,r19
99:	sbrc r18,0
	rjmp .Lub_contact
	movw r30,r10
	ldd r18,Z+2
	ldd r19,Z+3
	or r18,r19
	breq .Lub_ground_damage
	clr r15
	ldd r18,Z+13
	cpi r18,2
	brne .Lub_hit_test
	ldi r18,25
	mov r15,r18
	rjmp .Lub_hit_test
.Lub_ground_damage: ldd r18,Y+6
	ldd r19,Z+13
	cpi r18,11
	brne 9f
	ldi r18,7
	cpi r19,1
	brne 10f
	ldi r18,9
10: mov r15,r18
	rjmp .Lub_hit_test
9: cpi r18,4
	breq 11f
	cpi r19,1
	breq 11f
	ldi r18,9
	rjmp 12f
11: ldi r18,13
12: mov r15,r18
.Lub_hit_test: movw r24,r10
	movw r22,r28
	call PlayerHitsGripper
	tst r24
	brne 13f
	rjmp .Lub_contact
13: lds r18,playerMomentum
	andi r18,15
	mov r19,r15
	cpi r19,25
	brne 14f
	ldi r19,15
14: swap r19
	andi r19,240
	or r18,r19
	sts playerMomentum,r18
	movw r30,r8
	ldd r18,Z+63
	sbrc r18,0
	rjmp .Lub_contact
	ori r18,1
	std Z+63,r18
	adiw r30,63
	ldd r18,Z+2
	ori r18,1
	std Z+2,r18
	ldd r18,Z+3
	ori r18,4
	std Z+3,r18
	lds r18,throwerHit
	inc r18
	sts throwerHit,r18
	ldd r18,Y+7
	cp r15,r18
	brlo 15f
	clr r18
	rjmp 16f
15: sub r18,r15
16: std Y+7,r18
	tst r18
	brne .Lub_queue_counter
	ldi r18,8
	std Z+3,r18
	movw r24,r28
	movw r22,r10
	call KnockGripper
	rjmp .Lub_clear_memo
.Lub_queue_counter:
	movw r30,r8
	ldd r18,Z+63
	ori r18,2
	ldd r19,Y+6
	cpi r19,11
	brne 17f
	andi r18,223
	movw r26,r10
	adiw r26,2
	ld r19,X+
	ld r20,X
	or r19,r20
	breq 17f
	ori r18,32
17: std Z+63,r18
.Lub_clear_memo: lds r18,playerMomentum
	andi r18,15
	sts playerMomentum,r18
	ldd r18,Y+6
	cpi r18,4
	breq .Lub_contact
	rjmp .Lub_return
.Lub_contact: ldd r18,Y+6
	cpi r18,4
	brne 18f
	rjmp .Lub_projectiles
18: ldd r18,Y+2
	cpi r18,7
	breq 19f
	rjmp .Lub_projectiles
; Staff contact and the queued counter reaction run on the NES odd field.
19:	ldd r19,Y+6
	cpi r19,2
	brne .Lub_later_contact
	sbrc r17,0
	rjmp .Lub_projectiles
	rjmp .Lub_contact_box
.Lub_later_contact:
	sbrs r17,0
	rjmp .Lub_projectiles
.Lub_contact_box:
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	movw r16,r24
	ldd r18,Y+4
	ldd r19,Y+6
	ldi r22,lo8(-28)
	ldi r23,hi8(-28)
	tst r18
	breq 20f
	ldi r22,18
	clr r23
	cpi r19,11
	brne 20f
	ldi r22,8
20: add r22,r16
	adc r23,r17
	ldi r20,28
	clr r21
	tst r18
	brne 21f
	ldi r20,lo8(-18)
	ldi r21,hi8(-18)
	cpi r19,11
	brne 21f
	ldi r20,lo8(-8)
21: add r20,r16
	adc r21,r17
	ldi r18,97
	ldd r19,Y+8
	tst r19
	breq 22f
	subi r18,-16
22: clr r19
	movw r16,r18
	subi r16,-8
	sbci r17,-1
	ldi r24,1
	mov r14,r24
	movw r30,r10
	ldd r24,Z+18
	tst r24
	breq 23f
	rjmp .Lub_projectiles
23: movw r24,r10
	call PlayerHurtHitsBox
	tst r24
	brne 24f
	rjmp .Lub_projectiles
24: ldi r24,8
	ldd r18,Y+6
	cpi r18,11
	brne 25f
	ldi r24,12
25: call PlayerDamageAmount
	lds r18,playerMomentum
	swap r18
	andi r18,15
	cpi r18,15
	brne 26f
	ldi r18,25
26: add r24,r18
	mov r22,r24
	movw r24,r10
	call ApplyPlayerDamage
	movw r30,r10
	ldd r18,Z+16
	ldi r19,4
	tst r18
	brne 27f
	ori r19,128
27: movw r30,r8
	adiw r30,63
	ldd r18,Z+3
	or r18,r19
	std Z+3,r18
	movw r24,r10
	call ReactToPlayerHit
.Lub_projectiles: ldd r18,Y+6
	cpi r18,4
	brne .Lub_return
	movw r24,r8
	movw r22,r10
	call ContactBoomerangs
.Lub_return: pop r29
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
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdateBoss, .-UpdateBoss
	.section	.text.GripperCanGrabAt,"ax",@progbits
	.type	GripperCanGrabAt, @function
GripperCanGrabAt:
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
	movw r30,r22
	ldd r24,Y+16
	tst r24
	breq .L778
	ldd r24,Z+6
	cpi r24,lo8(10)
	brne .L777
	ldd r25,Z+2
	cpi r25,lo8(1)
	breq .L771
	cpi r25,lo8(10)
	brne .L777
.L771:
	ldd r25,Z+3
	bst r25,6
	clr r25
	bld r25,0
	rjmp .L770
.L777:
	ldi r25,0
.L770:
	mov r18,r25
	andi r18,lo8(1)
	sbrc r25,0
	rjmp .L778
	cpi r24,lo8(10)
	brne .L772
	ldd r24,Y+2
	ldd r25,Y+3
	cpi r24,113
	sbci r25,1
	brge .L769
.L772:
	movw r14,r20
	movw r28,r30
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	movw r16,r24
	movw r24,r14
	call ActorPixelX
	sub r16,r24
	sbc r17,r25
	ldd r24,Y+4
	cpse r24,__zero_reg__
	rjmp .L779
	ldi r24,lo8(-3)
	ldi r25,lo8(-1)
	rjmp .L773
.L779:
	ldi r24,lo8(5)
	ldi r25,0
.L773:
	add r16,r24
	adc r17,r25
	ldi r18,lo8(1)
	cpi r16,4
	cpc r17,__zero_reg__
	brlo .L769
.L778:
	ldi r18,0
.L769:
	mov r24,r18
/* epilogue start */
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(6)
	jmp __epilogue_restores__ + ((18 - 6) * 2)
	.size	GripperCanGrabAt, .-GripperCanGrabAt
	.section	.text.StepTomTom,"ax",@progbits
	.type	StepTomTom, @function
StepTomTom:
	KFU_SAVE_ZERO 11
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 11 */
.L__stack_usage = 11
	movw r10,r24
	movw r12,r22
	movw r28,r20
	movw r14,r18
	ldd r25,Y+6
	ldd r24,Y+3
	cpi r25,lo8(10)
	brne .L803
	ldd r25,Y+2
	cpi r25,lo8(1)
	breq .L785
	cpi r25,lo8(10)
	brne .L803
.L785:
	bst r24,6
	clr r25
	bld r25,0
	rjmp .L784
.L803:
	ldi r25,0
.L784:
	sbrs r25,0
	rjmp .L786
	andi r24,lo8(63)
	ldi r25,lo8(1)
	ldd r18,Y+7
	cpi r18,lo8(-120)
	brlo .L787
	ldi r25,0
.L787:
	add r24,r25
	clr r9
	inc r9
	add r9,r24
	ldi r18,lo8(55)
	cp r18,r9
	brsh .L788
	std Y+3,__zero_reg__
	rjmp .L783
.L788:
	mov r25,r9
	ori r25,lo8(64)
	std Y+3,r25
	ldi r25,lo8(-23)
	add r25,r24
	cpi r25,lo8(8)
	brlo .L790
	ldi r25,lo8(13)
	cp r25,r9
	brlo .L791
	mov r24,r9
	rjmp .L813
.L791:
	ldi r30,lo8(23)
	cp r30,r9
	brlo .L793
	subi r24,lo8(-(17))
	rjmp .L792
.L793:
	ldi r31,lo8(41)
	cp r31,r9
	brlo .L794
	ldi r24,lo8(72)
	sub r24,r9
	rjmp .L792
.L794:
	ldi r24,lo8(57)
	ldi r25,0
	sub r24,r9
	sbc r25,__zero_reg__
.L813:
	lsl r24
.L792:
	ldd r25,Y+8
	andi r25,lo8(-127)
	lsl r24
	or r24,r25
	std Y+8,r24
.L790:
	movw r24,r28
	call TomTomHeight
	ldi r25,0
	ldi r16,lo8(-128)
	ldi r17,0
	sub r16,r24
	sbc r17,r25
	ldi r18,lo8(120)
	ldi r19,0
	sub r18,r24
	sbc r19,r25
	movw r20,r14
	subi r20,-4
	sbci r21,-1
	movw r22,r14
	subi r22,4
	sbc r23,__zero_reg__
	mov r14,__zero_reg__
	movw r24,r12
	call PlayerHurtHitsBox
	cpse r24,__zero_reg__
	rjmp .L795
	ldd r24,Y+5
	andi r24,lo8(127)
	rjmp .L814
.L795:
	movw r30,r10
	subi r30,-65
	sbci r31,-1
	ld r24,Z
	ori r24,lo8(1)
	st Z,r24
	movw r30,r12
	ldd r24,Z+8
	cpse r24,__zero_reg__
	rjmp .L796
	ldi r20,0
	movw r22,r12
	movw r24,r28
	call KnockGripperAward
	rjmp .L783
.L796:
	ldd r24,Y+5
	sbrc r24,7
	rjmp .L783
	ldi r22,lo8(5)
	movw r24,r12
	call DamagePlayer
	movw r24,r12
	call ReactToPlayerHit
	ldi r24,lo8(56)
	sub r24,r9
	ori r24,lo8(-64)
	std Y+3,r24
	ldd r24,Y+5
	ori r24,lo8(-128)
.L814:
	std Y+5,r24
	rjmp .L783
.L786:
	sbrs r24,7
	rjmp .L783
	lds r24,playerFloor
	cpi r24,lo8(4)
	brne .L799
	ld r24,Y
	ldd r25,Y+1
	cp r24,__zero_reg__
	sbci r25,48
	brlt .L783
.L799:
	movw r30,r12
	ld r24,Z
	ldd r25,Z+1
	call ActorPixelX
	sub r14,r24
	sbc r15,r25
	sbrs r15,7
	rjmp .L800
	neg r15
	neg r14
	sbc r15,__zero_reg__
	rjmp .L801
.L800:
	cp r14,__zero_reg__
	cpc r15,__zero_reg__
	breq .L783
.L801:
	ldi r31,51
	cp r14,r31
	cpc r15,__zero_reg__
	brge .L783
	std Y+3,__zero_reg__
	ldi r18,47
	cp r14,r18
	cpc r15,__zero_reg__
	brlt .L783
	movw r30,r12
	ldd r24,Z+8
	tst r24
	breq .L783
	ldi r24,lo8(64)
	std Y+3,r24
	ldd r24,Y+8
	andi r24,lo8(-127)
	std Y+8,r24
.L783:
/* epilogue start */
	jmp KfuRestoreZero11
	.size	StepTomTom, .-StepTomTom
	.section	.text.RedirectRegulars,"ax",@progbits
	.type	RedirectRegulars, @function
RedirectRegulars:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  10 "../redirect_regulars_avr.h" 1
	movw r26,r24
	movw r30,r24
	clr r18
	clr r19
	ldi r22,4
	.Lrr_count: ldd r23,Z+2
	tst r23
	breq .Lrr_count_next
	ldd r24,Z+6
	cpi r24,15
	brne .Lrr_regular
	ldi r19,1
	.Lrr_regular: cpi r24,2
	brlo .Lrr_increment
	cpi r24,10
	brne .Lrr_count_next
	.Lrr_increment: inc r18
	.Lrr_count_next: adiw r30,9
	dec r22
	brne .Lrr_count
	ldi r20,2
	lds r23,dragonCount
	tst r23
	breq .Lrr_redirect
	lds r23,playerFloor
	cpi r23,4
	brne .Lrr_redirect
	cpi r18,3
	brsh .Lrr_redirect
	mov r20,r18
	dec r20
	.Lrr_redirect: movw r30,r26
	ldi r22,4
	.Lrr_loop: cp r20,r18
	brsh .Lrr_gate
	ldd r24,Z+6
	tst r24
	breq .Lrr_candidate
	cpi r24,10
	brne .Lrr_next
	.Lrr_candidate: ldd r23,Z+2
	cpi r23,1
	breq .Lrr_turn
	cpi r23,10
	breq .Lrr_turn
	cpi r23,3
	brne .Lrr_next
	.Lrr_turn: ldd r24,Z+8
	cpi r23,3
	brne .Lrr_flee
	ldd r24,Z+5
	rjmp .Lrr_face
	.Lrr_flee: ldi r25,10
	std Z+2,r25
	.Lrr_face: andi r24,1
	std Z+4,r24
	dec r18
	.Lrr_next: adiw r30,9
	dec r22
	brne .Lrr_loop
	.Lrr_gate: clr r24
	lds r23,dragonCount
	tst r23
	breq .Lrr_return
	lds r23,playerFloor
	cpi r23,4
	breq .Lrr_return
	cpi r18,2
	brsh .Lrr_return
	tst r19
	brne .Lrr_return
	ldi r24,1
	.Lrr_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	RedirectRegulars, .-RedirectRegulars
	.section	.text.GroupSpawn,"ax",@progbits
	.type	GroupSpawn, @function
GroupSpawn:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  15 "../group_spawn_avr.h" 1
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
	movw r8,r24
	movw r10,r22
	mov r12,r20
	movw r28,r18
	mov r13,r16
	ldd r18,Y+3
	tst r18
	breq 99f
rjmp .Lgs_none
99:
	ldd r18,Y+4
	tst r18
	brne 99f
rjmp .Lgs_remaining
99:
	dec r18
	std Y+4,r18
	rjmp .Lgs_none
	.Lgs_remaining: ld r18,Y
	tst r18
	breq 99f
rjmp .Lgs_pattern
99:
	lds r18,playerFloor
	ldi r19,74
	mul r18,r19
	movw r24,r0
	clr __zero_reg__
	ldd r18,Y+6
	add r24,r18
	adc r25,__zero_reg__
	call ReadGroupByte
	sbrc r24,2
	rjmp .Lgs_none
	mov r18,r12
	andi r18,12
	mov r19,r24
	andi r19,3
	brne 99f
rjmp .Lgs_class
99:
	ori r18,16
	.Lgs_class: std Y+2,r18
	lsr r24
	lsr r24
	lsr r24
	andi r24,7
	std Y+1,r24
	ldi r18,3
	lds r19,dragonCount
	tst r19
	breq 99f
rjmp .Lgs_four
99:
	lds r19,playerFloor
	cpi r19,2
	brsh 99f
rjmp .Lgs_count
99:
	.Lgs_four: ldi r18,4
	.Lgs_count: st Y,r18
	rjmp .Lgs_none
	.Lgs_pattern: dec r18
	mov r14,r18
	ldd r19,Y+5
	ldi r18,2
	tst r19
	brne 99f
rjmp .Lgs_bit
99:
	ldd r18,Y+1
	.Lgs_bit: lsl r18
	lsl r18
	add r18,r14
	mov r12,r18
	lsr r18
	lsr r18
	lsr r18
	mov r24,r18
	clr r25
	subi r24,lo8(-403)
	sbci r25,hi8(-403)
	call ReadGroupByte
	mov r18,r12
	andi r18,7
	.Lgs_shift: tst r18
	brne 99f
rjmp .Lgs_face
99:
	lsr r24
	dec r18
	rjmp .Lgs_shift
	.Lgs_face: andi r24,1
	movw r30,r10
	ldd r18,Z+7
	eor r24,r18
	mov r15,r24
	movw r24,r10
	call PlayerCamera
	movw r16,r24
	ldd r18,Y+8
	mov r19,r18
	andi r18,3
	movw r30,r8
	.Lgs_last: tst r18
	brne 99f
rjmp .Lgs_visible
99:
	adiw r30,9
	dec r18
	rjmp .Lgs_last
	.Lgs_visible: ldd r18,Z+2
	tst r18
	brne 99f
rjmp .Lgs_attempt_init
99:
	sbrc r19,7
	rjmp .Lgs_none
	.Lgs_attempt_init: ldi r18,2
	mov r12,r18
	.Lgs_attempt: tst r15
	brne 99f
rjmp .Lgs_left
99:
	ldi r20,lo8(1376)
	ldi r21,hi8(1376)
	sbrs r13,0
	rjmp .Lgs_right_limit
	ldi r20,lo8(960)
	ldi r21,hi8(960)
	.Lgs_right_limit: cp r16,r20
	cpc r17,r21
	brlt 99f
rjmp .Lgs_next
99:
	rjmp .Lgs_blockers
	.Lgs_left: ldi r20,lo8(640)
	ldi r21,hi8(640)
	sbrs r13,0
	rjmp .Lgs_left_limit
	ldi r20,lo8(160)
	ldi r21,hi8(160)
	.Lgs_left_limit: cp r16,r20
	cpc r17,r21
	brge 99f
rjmp .Lgs_next
99:
	.Lgs_blockers: movw r30,r8
	ldi r20,4
	.Lgs_block_loop: ldd r18,Z+2
	tst r18
	brne 99f
rjmp .Lgs_block_next
99:
	ldd r19,Z+6
	cpi r19,1
	breq 99f
rjmp .Lgs_block_next
99:
	ldd r19,Z+8
	cpi r18,3
	breq 99f
rjmp .Lgs_block_edge
99:
	ldd r19,Z+5
	.Lgs_block_edge: swap r19
	andi r19,1
	cp r19,r15
	breq 99f
rjmp .Lgs_next
99:
	.Lgs_block_next: adiw r30,9
	dec r20
	breq 99f
rjmp .Lgs_block_loop
99:
	movw r30,r8
	adiw r30,27
	ldi r18,3
	.Lgs_slot: ldd r19,Z+2
	tst r19
	brne 99f
rjmp .Lgs_allocate
99:
	sbiw r30,9
	dec r18
	brpl .Lgs_slot
	rjmp .Lgs_none
	.Lgs_allocate: mov r13,r18
	ldd r18,Y+5
	tst r18
	brne 99f
rjmp .Lgs_default_delay
99:
	ldd r18,Y+2
	or r18,r14
	andi r18,31
	mov r24,r18
	clr r25
	subi r24,lo8(-371)
	sbci r25,hi8(-371)
	call ReadGroupByte
	rjmp .Lgs_delay
	.Lgs_default_delay: ldi r24,56
	.Lgs_delay: std Y+3,r24
	ld r18,Y
	dec r18
	st Y,r18
	breq 99f
rjmp .Lgs_published
99:
	call DifficultyBand
	lds r18,playerFloor
	lsl r18
	lsl r18
	clr r25
	add r24,r18
	adc r25,__zero_reg__
	subi r24,lo8(-406)
	sbci r25,hi8(-406)
	call ReadGroupByte
; The NES attract loop bypasses the Game A batch delay independently of
; the title difficulty, which still controls player damage.
	lds r18,turnFlags
	sbrc r18,2
	rjmp .Lgs_pause
	lds r18,gameB
	tst r18
	breq 99f
rjmp .Lgs_pause
99:
	subi r24,-48
	.Lgs_pause: std Y+4,r24
	.Lgs_published: std Y+8,r13
	mov r24,r13
	lsl r24
	or r24,r15
	rjmp .Lgs_return
	.Lgs_next: ldi r18,1
	eor r15,r18
	dec r12
	breq 99f
rjmp .Lgs_attempt
99:
	.Lgs_none: ldi r24,255
	.Lgs_return:
	pop r29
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
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	GroupSpawn, .-GroupSpawn
	.section	.text.AdvanceGroupColumn,"ax",@progbits
	.type	AdvanceGroupColumn, @function
AdvanceGroupColumn:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	tst r24
	breq .L817
	lds r25,corridorWorkspace+11
	cpi r25,lo8(-1)
	breq .L822
	ldi r30,lo8(floorTwoWorkspace)
	ldi r31,hi8(floorTwoWorkspace)
	rjmp .L819
.L822:
	ldi r30,lo8(corridorWorkspace)
	ldi r31,hi8(corridorWorkspace)
.L819:
	ldd r25,Z+7
	add r24,r25
	sbrs r24,7
	rjmp .L820
	ldd r24,Z+6
	subi r24,lo8(-(-1))
	std Z+6,r24
	ldi r24,lo8(26)
	std Z+5,r24
	ldi r24,lo8(23)
	rjmp .L821
.L820:
	cpi r24,lo8(24)
	brlo .L821
	subi r24,lo8(-(-24))
	ldd r25,Z+6
	subi r25,lo8(-(1))
	std Z+6,r25
	ldi r25,lo8(26)
	std Z+5,r25
.L821:
	std Z+7,r24
.L817:
	ret
	.size	AdvanceGroupColumn, .-AdvanceGroupColumn
	.section	.text.GroupQuota,"ax",@progbits
	.type	GroupQuota, @function
GroupQuota:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  9 "../group_quota_avr.h" 1
	call DifficultyBand
	lds r18,playerFloor
	lsl r18
	lsl r18
	clr r25
	add r24,r18
	adc r25,__zero_reg__
	subi r24,lo8(-335)
	sbci r25,hi8(-335)
	call ReadRuleByte
	lds r18,playerFloor
	tst r18
	breq .Lgq_return
	lds r18,gameB
	tst r18
	brne .Lgq_return
	subi r24,-2
	.Lgq_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	GroupQuota, .-GroupQuota
	.section	.text.SpawnKnifeThrower,"ax",@progbits
	.type	SpawnKnifeThrower, @function
SpawnKnifeThrower:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  8 "../spawn_knife_quota_avr.h" 1
	push r28
	push r29
	ldi r28,lo8(floorTwoGroups)
	ldi r29,hi8(floorTwoGroups)
	lds r18,retiredGroups+11
	cpi r18,255
	brne .Lkq_bank
	ldi r28,lo8(retiredGroups)
	ldi r29,hi8(retiredGroups)
	.Lkq_bank: andi r22,1
	adiw r28,9
	add r28,r22
	adc r29,__zero_reg__
	ld r18,Y
	dec r18
	st Y,r18
	brne .Lkq_no
	call GroupQuota
	st Y,r24
	ldi r24,1
	rjmp .Lkq_return
	.Lkq_no: clr r24
	.Lkq_return:
	pop r29
	pop r28
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	SpawnKnifeThrower, .-SpawnKnifeThrower
	.section	.text.SpawnRegular,"ax",@progbits
	.type	SpawnRegular, @function
SpawnRegular:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  19 "../spawn_regular_avr.h" 1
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
	movw r8,r24
	movw r10,r22
	mov r16,r20
	mov r17,r18
	movw r28,r24
	mov r18,r20
	.Lsp_actor: tst r18
	brne 99f
rjmp .Lsp_camera
99:
	adiw r28,9
	dec r18
	rjmp .Lsp_actor
	.Lsp_camera: movw r24,r10
	call PlayerCamera
	movw r14,r24
	tst r17
	brne 99f
rjmp .Lsp_left
99:
	subi r24,lo8(-266)
	sbci r25,hi8(-266)
	rjmp .Lsp_position
	.Lsp_left: sbiw r24,10
	.Lsp_position: lsl r24
	rol r25
	lsl r24
	rol r25
	lsl r24
	rol r25
	lsl r24
	rol r25
	st Y,r24
	std Y+1,r25
	ldi r18,1
	std Y+2,r18
	lds r18,playerFloor
	tst r18
	brne 99f
rjmp .Lsp_fraction
99:
	clr r24
	clr r25
	call GetPrngNumber
	.Lsp_fraction: movw r24,r28
	mov r22,r16
	call RetainedWalkFraction
	std Y+7,r24
	ldi r30,lo8(floorTwoGroups)
	ldi r31,hi8(floorTwoGroups)
	lds r18,retiredGroups+11
	cpi r18,255
	breq 99f
rjmp .Lsp_group
99:
	ldi r30,lo8(retiredGroups)
	ldi r31,hi8(retiredGroups)
	.Lsp_group: ldd r18,Z+6
	add r18,r17
	cpi r18,75
	brsh 99f
rjmp .Lsp_column
99:
	ldi r18,74
	.Lsp_column: lds r19,playerFloor
	ldi r20,74
	mul r19,r20
	movw r24,r0
	clr __zero_reg__
	add r24,r18
	adc r25,__zero_reg__
	call ReadGroupByte
	mov r18,r24
	sbrs r24,7
	rjmp .Lsp_fixed_kind
	ldi r30,lo8(nativeRandom)
	ldi r31,hi8(nativeRandom)
	add r30,r16
	adc r31,__zero_reg__
	ld r18,Z
	andi r18,1
	rjmp .Lsp_kind
	.Lsp_fixed_kind: andi r18,64
	.Lsp_kind: ldi r19,0
	tst r18
	brne 99f
rjmp .Lsp_kind_ready
99:
	ldi r19,10
	.Lsp_kind_ready: std Y+6,r19
	ldi r18,1
	mov r12,r18
	lds r18,playerFloor
	cpi r18,4
	breq 99f
rjmp .Lsp_quota
99:
	ldi r18,0
	ldi r19,2
	cp r14,r18
	cpc r15,r19
	brlt 99f
rjmp .Lsp_quota
99:
	clr r12
	rjmp .Lsp_pack
	.Lsp_quota: movw r24,r8
	mov r22,r17
	ldi r18,1
	eor r22,r18
	call SpawnKnifeThrower
	tst r24
	brne 99f
rjmp .Lsp_pack
99:
	ldi r18,1
	std Y+6,r18
	.Lsp_pack: ldd r18,Y+6
	cpi r18,1
	breq 99f
rjmp .Lsp_timer
99:
	ldd r19,Y+7
	andi r19,248
	lsr r19
	ori r19,2
	std Y+7,r19
	.Lsp_timer: std Y+3,__zero_reg__
	cpi r18,10
	breq 99f
rjmp .Lsp_edges
99:
	lds r18,playerFloor
	cpi r18,2
	brsh 99f
rjmp .Lsp_jump
99:
	clr r24
	clr r25
	call GetPrngNumber
	.Lsp_jump: 
	call DifficultyBand
	lsl r24
	lsl r24
	lds r18,playerFloor
	dec r18
	or r24,r18
	mov r13,r24
	tst r12
	brne 99f
rjmp .Lsp_edges
99:
	tst r13
	brne 99f
rjmp .Lsp_edges
99:
	mov r24,r13
	clr r25
	subi r24,lo8(-426)
	sbci r25,hi8(-426)
	call ReadGroupByte
	ldi r30,lo8(nativeRandom)
	ldi r31,hi8(nativeRandom)
	add r30,r16
	adc r31,__zero_reg__
	ld r18,Z
	cp r18,r24
	brsh 99f
rjmp .Lsp_edges
99:
	ldi r18,128
	std Y+3,r18
	.Lsp_edges: ldi r18,1
	eor r18,r17
	std Y+4,r18
	ldd r19,Y+6
	cpi r19,1
	breq 99f
rjmp .Lsp_walker
99:
	swap r18
	std Y+8,r18
	std Y+5,__zero_reg__
	rjmp .Lsp_return
	.Lsp_walker: std Y+8,r17
	ldi r18,5
	std Y+5,r18
	.Lsp_return:
	pop r29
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
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	SpawnRegular, .-SpawnRegular
	.section	.text.PlayerHitsPriorStrike,"ax",@progbits
	.type	PlayerHitsPriorStrike, @function
PlayerHitsPriorStrike:
	push r28
	push r29
	movw r28,r24
	lds r20,priorStrike
	mov r18,r20
	andi r18,3
	breq .Lhps_miss
	ld r18,Y
	push r18
	ldd r18,Y+1
	push r18
	lds r18,publishedPlayerX
	st Y,r18
	lds r18,publishedPlayerX+1
	std Y+1,r18
	ldd r18,Y+7
	push r18
	ldd r18,Y+13
	push r18
	ldd r18,Y+14
	push r18
	clr r18
	bst r20,2
	bld r18,0
	std Y+7,r18
	andi r20,3
	std Y+13,r20
	ldi r18,14
	std Y+14,r18
	call PlayerHitsGripper
	pop r18
	std Y+14,r18
	pop r18
	std Y+13,r18
	pop r18
	std Y+7,r18
	pop r18
	std Y+1,r18
	pop r18
	st Y,r18
	rjmp .Lhps_return
.Lhps_miss:
	clr r24
.Lhps_return:
	pop r29
	pop r28
	ret
	.size	PlayerHitsPriorStrike, .-PlayerHitsPriorStrike

	.section	.text.StrikeRegular,"ax",@progbits
	.type	StrikeRegular, @function
StrikeRegular:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  8 "../strike_regular_avr.h" 1
	push r8
	push r9
	push r10
	push r11
	push r16
	push r17
	push r28
	push r29
	movw r8,r24
	movw r10,r22
	movw r28,r20
; Later rounds start with the opposite NES strike phase. Keep the
; stage clock used by hazards and align only regular strikes here.
	lds r18,nativeRandom+7
	clr r16
	ldd r19,Y+6
	cpi r19,10
	breq .Lsr_live_phase
	lds r19,turnFlags
	sbrs r19,3
	rjmp .Lsr_collision_phase
	ldd r19,Y+6
	cpi r19,1
	breq .Lsr_live_phase
	ldi r19,1
	eor r18,r19
	rjmp .Lsr_collision_phase
.Lsr_live_phase:
; Tom-Tom and later-round throwers latch the current strike before
; the next actor tick can move, retaliate, or release a knife.
	inc r16
.Lsr_collision_phase:
	sbrc r18,0
	rjmp .Lsr_false
	ldd r18,Y+2
	cpi r18,2
	brne 99f
	rjmp .Lsr_false
99:
	tst r16
	breq .Lsr_prior_attack
	movw r30,r10
	ldd r17,Z+13
	clr r16
	movw r24,r10
	movw r22,r28
	call PlayerHitsGripper
	rjmp .Lsr_test_result
.Lsr_prior_attack:
	lds r17,priorStrike
	mov r18,r17
	andi r18,3
	brne .Lsr_active
	rjmp .Lsr_false
.Lsr_active:
	ldd r18,Y+2
; Use the pre-walk position for a strike that can replace walking with
; the first fall step. An airborne punch leaves the target walking.
	clr r16
	cpi r18,1
	brne .Lsr_test
	ldd r18,Y+6
	tst r18
	brne .Lsr_test
	mov r18,r17
	andi r18,3
	cpi r18,1
	brne .Lsr_walk_delta
	movw r30,r10
	ldd r18,Z+2
	ldd r19,Z+3
	or r18,r19
	brne .Lsr_test
.Lsr_walk_delta:
	ldi r16,-16
	ldd r18,Y+7
	cpi r18,136
	brsh .Lsr_direction
	ldi r16,-32
.Lsr_direction:
	ldd r18,Y+4
	tst r18
	brne .Lsr_rewind
	neg r16
.Lsr_rewind:
	mov r18,r16
	rcall .Lsr_offset
.Lsr_test:
	andi r17,3
	movw r24,r10
	movw r22,r28
	call PlayerHitsPriorStrike
.Lsr_test_result:
	tst r24
	brne .Lsr_hit
	tst r16
	brne .Lsr_restore_walk
	rjmp .Lsr_false
.Lsr_restore_walk:
	mov r18,r16
	neg r18
	rcall .Lsr_offset
	rjmp .Lsr_false
.Lsr_hit:
	tst r16
	breq .Lsr_result
	ldd r18,Y+7
	subi r18,-120
	std Y+7,r18
.Lsr_result:
	ldi r16,1
	movw r30,r10
	ldd r18,Z+2
	ldd r19,Z+3
	or r18,r19
	breq .Lsr_memo
	cpi r17,1
	brne .Lsr_memo
	clr r16
	.Lsr_memo: lds r18,playerMomentum
	andi r18,15
	mov r19,r16
	swap r19
	or r18,r19
	sts playerMomentum,r18
	movw r30,r8
	adiw r30,63
	ldd r18,Z+2
	ori r18,1
	std Z+2,r18
	ldd r18,Y+6
	cpi r18,1
	brne .Lsr_knock
	lds r18,throwerHit
	tst r18
	brne .Lsr_false
	tst r16
	breq .Lsr_thrower
	ldd r18,Y+7
	andi r18,3
	cpi r18,2
	brlo .Lsr_knock
	.Lsr_thrower: ldd r18,Y+7
	sub r18,r16
	std Y+7,r18
	ldd r18,Y+8
	ori r18,32
	std Y+8,r18
	rjmp .Lsr_scored
	.Lsr_knock: tst r16
	breq .Lsr_scored
; The attack that scored may already have ended in the current pose.
	movw r30,r10
	ldd r18,Z+13
	std Z+13,r17
	mov r17,r18
	movw r24,r28
	movw r22,r10
	lds r20,throwerHit
	call KnockGripperAward
	movw r30,r10
	std Z+13,r17
	ldd r18,Y+6
	cpi r18,2
	brsh .Lsr_scored
	tst r18
	breq .Lsr_first_fall
	lds r18,turnFlags
	sbrc r18,3
	rjmp .Lsr_scored
.Lsr_first_fall:
	movw r24,r28
	movw r22,r28
	subi r22,-7
	sbci r23,-1
	call StepEnemyFall
	.Lsr_scored: lds r18,throwerHit
	inc r18
	sts throwerHit,r18
	lds r18,playerMomentum
	andi r18,15
	sts playerMomentum,r18
	movw r30,r8
	adiw r30,63
	ld r18,Z
	ori r18,1
	st Z,r18
	ldi r24,1
	rjmp .Lsr_return
	.Lsr_false: clr r24
	.Lsr_return: pop r29
	pop r28
	pop r17
	pop r16
	pop r11
	pop r10
	pop r9
	pop r8
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.Lsr_offset:
	clr r19
	sbrc r18,7
	dec r19
	ld r20,Y
	ldd r21,Y+1
	add r20,r18
	adc r21,r19
	st Y,r20
	std Y+1,r21
	ret
.size	StrikeRegular, .-StrikeRegular
	.section	.text.ReadGrabInput,"ax",@progbits
	.type	ReadGrabInput, @function
ReadGrabInput:
	KFU_SAVE_ZERO 8
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 8 */
.L__stack_usage = 8
	movw r30,r24
	movw r28,r22
	sbrc r21,6
	rjmp .L830
	ldd r24,Y+16
	tst r24
	brne .+2
	rjmp .L830
	ldd r24,Y+17
	cpse r24,__zero_reg__
	rjmp .L830
	ldd r24,Y+13
	cpse r24,__zero_reg__
	rjmp .L830
	ldd r24,Y+2
	ldd r25,Y+3
	or r24,r25
	breq .+2
	rjmp .L830
	ldd r24,Y+15
	andi r24,lo8(96)
	breq .+2
	rjmp .L830
	ldd r24,Y+19
	cpse r24,__zero_reg__
	rjmp .L834
.L836:
	std Z+58,__zero_reg__
	std Z+59,__zero_reg__
	rjmp .L830
.L834:
	ldd r24,Z+58
	subi r24,lo8(-(1))
	std Z+58,r24
	sbrs r24,7
	rjmp .L835
	std Z+59,__zero_reg__
	std Z+58,__zero_reg__
	rjmp .L830
.L835:
	movw r22,r20
	ldi r25,6
	1:
	lsr r23
	ror r22
	dec r25
	brne 1b
	mov r18,r22
	andi r18,lo8(3)
	movw r22,r20
	lsr r23
	ror r22
	lsr r23
	ror r22
	andi r22,lo8(12)
	or r22,r18
	movw r18,r20
	ldi r21,4
	1:
	lsr r19
	ror r18
	dec r21
	brne 1b
	andi r18,lo8(16)
	or r18,r22
	andi r20,lo8(1)
	swap r20
	lsl r20
	andi r20,lo8(-32)
	or r20,r18
	ldd r25,Z+60
	mov r18,r25
	andi r18,lo8(-64)
	or r18,r20
	std Z+60,r18
	tst r20
	breq .L830
	andi r25,lo8(63)
	cp r20,r25
	breq .L830
	ldd r25,Z+59
	subi r25,lo8(-(1))
	std Z+59,r25
	cpi r25,lo8(4)
	brlo .L830
	cpi r24,lo8(72)
	brsh .L836
	movw r16,r28
	movw r28,r30
	movw r14,r30
	movw r12,r30
	ldi r24,36
	add r12,r24
	adc r13,__zero_reg__
.L838:
	movw r30,r14
	ldd r24,Z+2
	cpi r24,lo8(2)
	brne .L837
	ldi r20,lo8(-1)
	movw r22,r16
	movw r24,r14
	call KnockGripperAward
.L837:
	ldi r31,9
	add r14,r31
	adc r15,__zero_reg__
	cp r14,r12
	cpc r15,r13
	brne .L838
	movw r30,r16
	std Z+19,__zero_reg__
	ldi r24,lo8(2)
	std Y+59,r24
.L830:
/* epilogue start */
	jmp KfuRestoreZero8
	.size	ReadGrabInput, .-ReadGrabInput
	.section	.text.StepRegularWalk,"ax",@progbits
	.type	StepRegularWalk, @function
StepRegularWalk:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
/* #APP */
 ;  995 "../combat.h" 1
	ldd r18,Z+7
	subi r18,120
	std Z+7,r18
	ldi r19,16
	brcs 1f
	ldi r19,32
1: ldi r20,0
	ldd r18,Z+4
	cpse r18,r1
	rjmp 2f
	neg r19
	ser r20
2: ld r24,Z
	ldd r25,Z+1
	add r24,r19
	adc r25,r20
	std Z+1,r25
	st Z,r24
	ldd r18,Z+5
	inc r18
	mov r19,r18
	andi r19,127
	cpi r19,12
	brne 3f
	andi r18,128
3: std Z+5,r18
 ;  0 "" 2
/* #NOAPP */
	ret
	.size	StepRegularWalk, .-StepRegularWalk
	.section	.text.MoveRegulars,"ax",@progbits
	.type	MoveRegulars, @function
MoveRegulars:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  42 "../move_regulars_avr.h" 1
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
	movw r8,r24
	movw r10,r22
	movw r30,r22
	ldd r18,Z+16
	tst r18
	brne .Lmr_alive
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,1
	brne 1f
	sbiw r30,63
	ldd r18,Z+42
	cpi r18,12
	brne 1f
	call TickMagicianTimers
1: rjmp .Lmr_return
.Lmr_alive: movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	subi r18,2
	cpi r18,3
	brsh 2f
	rjmp .Lmr_return
2: clr r12
	clr r13
	movw r28,r8
.Lmr_loop: movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	subi r18,8
	ldi r19,4
	cpi r18,2
	brsh 3f
	inc r19
3: cp r12,r19
	brlo 4f
	rjmp .Lmr_boss
4: ldd r18,Y+2
	tst r18
	brne 5f
	rjmp .Lmr_next
5: ldd r19,Y+6
	cpi r19,13
	brne 6f
	movw r24,r8
	movw r22,r10
	movw r20,r28
	mov r18,r12
	call MoveMoth
	rjmp .Lmr_next
6: subi r19,5
	cpi r19,5
	brsh 7f
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,6
	brne 8f
	rjmp .Lmr_next
8: movw r24,r8
	movw r22,r10
	movw r20,r28
	mov r18,r12
	call StepWizardHazard
	rjmp .Lmr_next
7: ldd r19,Y+6
	cpi r19,15
	brne 9f
	rjmp .Lmr_next
9: cpi r19,14
	breq 10f
	cpi r19,17
	brne 11f
10: movw r24,r8
	movw r22,r10
	movw r20,r28
	mov r18,r12
	call StepMagicFire
	rjmp .Lmr_next
11: cpi r18,3
	brne 12f
	movw r24,r28
	movw r22,r28
	subi r22,-7
	sbci r23,-1
	call StepEnemyFall
	tst r24
	breq 13f
	std Y+2,__zero_reg__
	ldi r18,20
	mul r12,r18
	ldi r18,120
	add r18,r0
	clr __zero_reg__
	std Y+3,r18
13: rjmp .Lmr_next
12: cpi r19,1
	brne 14f
	movw r24,r8
	movw r22,r28
	movw r20,r10
	call UpdateThrower
	rjmp .Lmr_next
14: ldd r19,Y+8
	sbrs r19,7
	rjmp .Lmr_live
	cpi r18,1
	breq 15f
	cpi r18,10
	brne 16f
15: movw r24,r28
	call StepRegularWalk
16: std Y+2,__zero_reg__
	ldi r18,60
	std Y+3,r18
	rjmp .Lmr_next
.Lmr_live: cpi r18,1
	breq 17f
	cpi r18,10
	breq 17f
	rjmp .Lmr_count
17: clr r16
	cpi r18,1
	brne 18f
	movw r24,r10
	movw r22,r28
	lds r20,publishedPlayerX
	lds r21,publishedPlayerX+1
	call GripperCanGrabAt
	mov r16,r24
18: ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	movw r14,r24
	ldd r18,Y+6
	tst r18
	brne .Lmr_walk
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call ActorPixelX
	movw r18,r14
	sub r18,r24
	sbc r19,r25
	sbrs r19,7
	rjmp 19f
	com r19
	neg r18
	sbci r19,-1
19: subi r18,1
	mov r17,r18
	lds r24,publishedPlayerX
	lds r25,publishedPlayerX+1
	call PlayerCameraAt
	movw r18,r14
	sub r18,r24
	sbc r19,r25
	tst r19
	brne .Lmr_walk
	cpi r17,64
	brsh .Lmr_walk
	ldd r18,Y+5
	ori r18,128
	std Y+5,r18
.Lmr_walk: movw r24,r28
	call StepRegularWalk
	ldd r18,Y+6
	cpi r18,10
	brne .Lmr_rebound
	movw r24,r8
	movw r22,r10
	movw r20,r28
	movw r18,r14
	call StepTomTom
.Lmr_rebound: lds r18,playerFloor
	cpi r18,4
	brne .Lmr_attach
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,1
	brne 20f
	sbiw r30,63
	ldd r18,Z+38
	tst r18
	breq .Lmr_attach
20: ld r18,Y
	ldd r19,Y+1
	subi r19,32
	cpi r18,128
	ldi r20,1
	cpc r19,r20
	brsh .Lmr_attach
	ldd r18,Y+8
	andi r18,1
	std Y+4,r18
.Lmr_attach: tst r16
	breq .Lmr_count
	ldi r18,8
	ldd r19,Y+4
	movw r30,r8
	ldi r20,4
21: ldd r21,Z+2
	cpi r21,2
	brne 22f
	ldd r21,Z+4
	cp r21,r19
	brne 22f
	subi r18,-4
22: adiw r30,9
	dec r20
	brne 21b
	ldi r20,16
	mul r18,r20
	movw r24,r0
	clr __zero_reg__
	tst r19
	breq 23f
	com r25
	neg r24
	sbci r25,-1
23: movw r30,r10
	ld r18,Z
	ldd r19,Z+1
	add r24,r18
	adc r25,r19
	st Y,r24
	std Y+1,r25
	ldi r18,2
	std Y+2,r18
	std Z+6,__zero_reg__
.Lmr_count: ldd r18,Y+2
	cpi r18,2
	brne .Lmr_next
	inc r13
.Lmr_next: adiw r28,9
	inc r12
	rjmp .Lmr_loop
.Lmr_boss: movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,1
	brne .Lmr_player
	sbiw r30,63
	ldd r18,Z+38
	tst r18
	breq .Lmr_player
	cpi r18,3
	breq .Lmr_player
	ldd r18,Z+42
	cpi r18,12
	brne 24f
	movw r24,r8
	movw r22,r10
	lds r20,nativeRandom
	lds r18,nativeRandom+1
	lds r16,nativeRandom+2
	call UpdateMagicianAI
	rjmp .Lmr_player
24: cpi r18,16
	brne .Lmr_player
	movw r24,r8
	movw r22,r10
	lds r20,nativeRandom
	lds r18,nativeRandom+1
	lds r16,nativeRandom+3
	lds r14,nativeRandom+6
	call UpdateMrXAI
	movw r30,r8
	ldd r18,Z+45
	cpi r18,4
	ldi r18,1
	brne 25f
	ldi r18,4
25: std Z+38,r18
.Lmr_player: movw r30,r10
	std Z+19,r13
	ldd r18,Z+16
	tst r18
	brne .Lmr_return
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,1
	brne 26f
	sbiw r30,63
	ldd r18,Z+38
	cpi r18,3
	brne 26f
	movw r24,r8
	movw r22,r10
	call UpdateBoss
26: movw r24,r10
	call StartPlayerDeath
	movw r24,r10
	call StepPlayerDeath
	movw r30,r10
	ldd r18,Z+15
	ori r18,64
	std Z+15,r18
.Lmr_return: pop r29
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
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	MoveRegulars, .-MoveRegulars
	.section	.text.UpdateCombatState,"ax",@progbits
	.type	UpdateCombatState, @function
UpdateCombatState:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  61 "../update_combat_state_avr.h" 1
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
	movw r8,r24
	movw r10,r22
	movw r12,r20
	movw r28,r24
	ldd r18,Y+62
	inc r18
	std Y+62,r18
	movw r30,r10
	ldd r18,Z+16
	tst r18
	breq 99f
	rjmp .Lcs_alive
	99:
	ldd r18,Z+2
	ldd r19,Z+3
	ldi r20,lo8(-1295)
	ldi r21,hi8(-1295)
	cp r18,r20
	cpc r19,r21
	brlt 99f
	rjmp .Lcs_return
	99:
	std Z+7,__zero_reg__
	ldd r18,Y+61
	tst r18
	breq 99f
	rjmp .Lcs_defeat_tick
	99:
	ldi r18,1
	std Y+61,r18
	rjmp .Lcs_return
	.Lcs_defeat_tick: lds r19,nativeRandom+4
	andi r19,15
	cpi r19,10
	breq 99f
	rjmp .Lcs_return
	99:
	inc r18
	std Y+61,r18
	cpi r18,17
	brsh 99f
	rjmp .Lcs_return
	99:
	movw r24,r10
	call ResetPlayer
	movw r24,r8
	call ResetCombat
	rjmp .Lcs_return
	.Lcs_alive:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,2
	brne 99f
	rjmp .Lcs_return
	99:
	cpi r18,3
	breq 99f
	rjmp .Lcs_not_stair
	99:
	movw r24,r8
	call UpdateStairExit
	rjmp .Lcs_return
	.Lcs_not_stair: cpi r18,4
	breq 99f
	rjmp .Lcs_fourth
	99:
	movw r24,r8
	movw r22,r10
	mov r20,r12
	andi r20,24
	call UpdateSnakeCorridor
	rjmp .Lcs_return
	.Lcs_fourth: cpi r18,8
	brne 99f
	rjmp .Lcs_fourth_eight
	99:
	cpi r18,9
	breq 99f
	rjmp .Lcs_six_gate
	99:
	rjmp .Lcs_fourth_call
	.Lcs_fourth_eight: ldi r18,128
	or r12,r18
	.Lcs_fourth_call:
	movw r24,r8
	movw r22,r10
	call UpdateFourthCorridor
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,1
	brne 99f
	rjmp .Lcs_regular
	99:
	.Lcs_six_gate:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,6
	breq 99f
	rjmp .Lcs_five
	99:
	lds r18,publishedPlayerX
	lds r19,publishedPlayerX+1
	ldi r20,lo8(22288)
	ldi r21,hi8(22288)
	cp r18,r20
	cpc r19,r21
	brge 99f
	rjmp .Lcs_six_update
	99:
	ldi r18,128
	or r12,r18
	.Lcs_six_update: lds r18,nativeRandom+7
	sbrc r18,0
	rjmp .Lcs_six_reveal
	movw r24,r8
	movw r22,r10
	ldi r20,2
	call UpdateFloorTwoHazards
	.Lcs_six_reveal: mov r18,r12
	andi r18,192
	cpi r18,128
	breq 99f
	rjmp .Lcs_five
	99:
	movw r24,r8
	movw r22,r10
	call BeginBoomerangEncounter
	rjmp .Lcs_regular
	.Lcs_five:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,5
	breq 99f
	rjmp .Lcs_approach
	99:
	lds r18,publishedPlayerX
	lds r19,publishedPlayerX+1
	ldi r20,lo8(6401)
	ldi r21,hi8(6401)
	cp r18,r20
	cpc r19,r21
	brlt 99f
	rjmp .Lcs_regular
	99:
	ldi r18,128
	or r12,r18
	sbrc r12,6
	rjmp .Lcs_regular
	movw r24,r8
	ldi r22,lo8(floorTwoGroups)
	ldi r23,hi8(floorTwoGroups)
	call SaveGroups
	movw r30,r8
	adiw r30,63
	ldi r18,1
	std Z+1,r18
	st Z,__zero_reg__
	std Z+6,__zero_reg__
	std Z+7,__zero_reg__
	movw r30,r8
	adiw r30,36
	st Z,__zero_reg__
	ldi r18,14
	std Z+1,r18
	ldi r18,1
	std Z+2,r18
	std Z+3,__zero_reg__
	std Z+4,r18
	std Z+5,__zero_reg__
	ldi r19,2
	lds r18,playerFloor
	cpi r18,4
	brne 99f
	rjmp .Lcs_mrx_kind
	99:
	cpi r18,2
	breq 99f
	rjmp .Lcs_set_kind
	99:
	ldi r19,11
	rjmp .Lcs_set_kind
	.Lcs_mrx_kind: ldi r19,16
	.Lcs_set_kind: std Z+6,r19
	ldi r19,48
	std Z+7,r19
	std Z+8,__zero_reg__
	cpi r18,4
	breq 99f
	rjmp .Lcs_regular
	99:
	adiw r30,9
	ldi r18,12
	.Lcs_clear_magic: st Z+,__zero_reg__
	dec r18
	breq 99f
	rjmp .Lcs_clear_magic
	99:
	rjmp .Lcs_regular
	.Lcs_approach:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	tst r18
	brne 99f
	rjmp .Lcs_approach_x
	99:
	cpi r18,7
	breq 99f
	rjmp .Lcs_boss
	99:
	.Lcs_approach_x: movw r30,r10
	ld r18,Z
	ldd r19,Z+1
	ldi r20,lo8(6401)
	ldi r21,hi8(6401)
	cp r18,r20
	cpc r19,r21
	brlt 99f
	rjmp .Lcs_boss
	99:
	movw r30,r8
	adiw r30,63
	ldi r18,5
	std Z+1,r18
	.Lcs_boss:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,1
	breq 99f
	rjmp .Lcs_regular
	99:
	movw r24,r8
	movw r22,r10
	call UpdateBoss
	.Lcs_regular: movw r30,r10
	ldd r18,Z+16
	tst r18
	brne 99f
	rjmp .Lcs_return
	99:
	movw r24,r10
	call PlayerCamera
	movw r14,r24
	clr r17
	sbrc r12,7
	rjmp .Lcs_redirect
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,1
	breq 99f
	rjmp .Lcs_spawn_gate
	99:
	movw r30,r8
	ldd r18,Z+38
	tst r18
	brne 99f
	rjmp .Lcs_spawn_gate
	99:
	.Lcs_redirect: movw r24,r8
	call RedirectRegulars
	ldi r17,1
	eor r17,r24
	.Lcs_spawn_gate:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,3
	brne 99f
	rjmp .Lcs_publish
	99:
	cpi r18,8
	brne 99f
	rjmp .Lcs_publish
	99:
	cpi r18,1
	breq 99f
	rjmp .Lcs_choose_groups
	99:
	lds r19,retiredGroups+11
	cpi r19,255
	brne 99f
	rjmp .Lcs_choose_groups
	99:
	movw r30,r8
	ldd r18,Z+42
	cpi r18,12
	breq 99f
	rjmp .Lcs_publish
	99:
	.Lcs_choose_groups: ldi r18,lo8(floorTwoGroups)
	ldi r19,hi8(floorTwoGroups)
	lds r20,retiredGroups+11
	cpi r20,255
	breq 99f
	rjmp .Lcs_group_chosen
	99:
	ldi r18,lo8(retiredGroups)
	ldi r19,hi8(retiredGroups)
	.Lcs_group_chosen: movw r12,r18
	lds r16,playerFloor
	andi r16,1
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	tst r18
	breq 99f
	rjmp .Lcs_group_gate
	99:
	clr r24
	clr r25
	call GetPrngNumber
	.Lcs_group_gate: tst r17
	breq 99f
	rjmp .Lcs_group_publish
	99:
	movw r24,r8
	movw r22,r10
	lds r20,nativeRandom+3
	movw r18,r12
	call GroupSpawn
	cpi r24,255
	brne 99f
	rjmp .Lcs_group_publish
	99:
	mov r18,r24
	mov r20,r24
	lsr r20
	mov r18,r24
	andi r18,1
	movw r24,r8
	movw r22,r10
	call SpawnRegular
	.Lcs_group_publish: movw r30,r12
	ldd r18,Z+8
	andi r18,3
	std Z+8,r18
	movw r28,r8
	.Lcs_group_actor: tst r18
	brne 99f
	rjmp .Lcs_group_pixel
	99:
	adiw r28,9
	dec r18
	rjmp .Lcs_group_actor
	.Lcs_group_pixel: ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	sub r24,r14
	sbc r25,r15
	tst r25
	brne 99f
	rjmp .Lcs_publish
	99:
	movw r30,r12
	ldd r18,Z+8
	ori r18,128
	std Z+8,r18
	.Lcs_publish: movw r28,r8
	ldi r16,4
	.Lcs_publish_loop: ldd r18,Y+2
	cpi r18,3
	brne 99f
	rjmp .Lcs_publish_next
	99:
	ldd r18,Y+6
	tst r18
	brne 99f
	rjmp .Lcs_publish_actor
	99:
	cpi r18,10
	breq 99f
	rjmp .Lcs_publish_next
	99:
	.Lcs_publish_actor: ldd r18,Y+8
	andi r18,127
	std Y+8,r18
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	sub r24,r14
	sbc r25,r15
	adiw r24,40
	subi r24,lo8(336)
	sbci r25,hi8(336)
	brsh 99f
	rjmp .Lcs_publish_next
	99:
	ldd r18,Y+8
	ori r18,128
	std Y+8,r18
	.Lcs_publish_next: adiw r28,9
	dec r16
	breq 99f
	rjmp .Lcs_publish_loop
	99:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	subi r18,8
	cpi r18,2
	brlo 99f
	rjmp .Lcs_strikes
	99:
	ldd r18,Y+2
	tst r18
	brne 99f
	rjmp .Lcs_boss_inactive
	99:
	ldd r18,Y+6
	cpi r18,13
	breq 99f
	rjmp .Lcs_boss_inactive
	99:
	movw r24,r8
	movw r22,r10
	movw r20,r28
	call StrikeMoth
	rjmp .Lcs_strikes
	.Lcs_boss_inactive: ldd r18,Y+5
	sbrs r18,7
	rjmp .Lcs_strikes
	ori r18,64
	std Y+5,r18
	.Lcs_strikes: movw r28,r8
	adiw r28,36
	ldi r16,4
	clr r17
	.Lcs_strike_loop: sbiw r28,9
	ldd r18,Y+2
	tst r18
	breq 99f
	rjmp .Lcs_strike_live
	99:
	ldd r18,Y+5
	sbrs r18,7
	rjmp .Lcs_strike_next
	ori r18,64
	std Y+5,r18
	rjmp .Lcs_strike_next
	.Lcs_strike_live: cpi r18,3
	brne 99f
	rjmp .Lcs_strike_next
	99:
	ldd r18,Y+6
	subi r18,5
	cpi r18,5
	brlo 99f
	rjmp .Lcs_strike_other
	99:
	movw r30,r8
	adiw r30,63
	ldd r18,Z+1
	cpi r18,6
	brne 99f
	rjmp .Lcs_strike_next
	99:
	lds r18,nativeRandom+7
	sbrc r18,0
	rjmp .Lcs_strike_next
	ld r24,Y
	ldd r25,Y+1
	call ActorPixelX
	movw r18,r24
	movw r24,r8
	movw r22,r10
	movw r20,r28
	call StrikeFloorTwoHazard
	rjmp .Lcs_strike_next
	.Lcs_strike_other: ldd r18,Y+6
	cpi r18,13
	brne 99f
	rjmp .Lcs_strike_moth
	99:
	cpi r18,14
	brne 99f
	rjmp .Lcs_strike_moth
	99:
	cpi r18,17
	breq 99f
	rjmp .Lcs_strike_illusion
	99:
	.Lcs_strike_moth:
	movw r24,r8
	movw r22,r10
	movw r20,r28
	call StrikeMoth
	rjmp .Lcs_strike_next
	.Lcs_strike_illusion: cpi r18,15
	brne 99f
	rjmp .Lcs_strike_next
	99:
	movw r24,r8
	movw r22,r10
	movw r20,r28
	call StrikeRegular
	ldd r18,Y+2
	cpi r18,2
	breq 99f
	rjmp .Lcs_strike_next
	99:
	inc r17
	.Lcs_strike_next: dec r16
	breq 99f
	rjmp .Lcs_strike_loop
	99:
	movw r30,r10
	std Z+19,r17
	.Lcs_return:
; Clear the hit count after applying the preceding field's strike.
; The inactive recovery field can separate two attacks held in a row.
	movw r30,r10
	ldd r18,Z+13
	tst r18
	breq .Lcs_clear_hit
	ldd r18,Z+14
	tst r18
	breq .Lcs_clear_hit
	ldd r19,Z+2
	ldd r20,Z+3
	or r19,r20
	brne .Lcs_restore
	subi r18,13
	cpi r18,7
	brlo .Lcs_restore
.Lcs_clear_hit:
	sts throwerHit,__zero_reg__
.Lcs_restore:
	pop r29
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
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdateCombatState, .-UpdateCombatState
	.section	.text.BeginCombat,"ax",@progbits
	.type	BeginCombat, @function
BeginCombat:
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
	movw r28,r22
	ldd r18,Y+16
	movw r30,r24
	subi r30,-66
	sbci r31,-1
	st Z,__zero_reg__
	sbiw r30,1
	st Z,__zero_reg__
	tst r18
	breq .L850
	movw r16,r20
	movw r14,r24
	adiw r24,57
	call UpdateGripDrain.isra.2
	ldd r24,Y+16
	tst r24
	breq .L861
	movw r30,r14
	subi r30,-64
	sbci r31,-1
	ld r24,Z
	andi r24,lo8(-3)
	cpi r24,lo8(4)
	brne .L861
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	ldi r20,lo8(1)
	cpi r24,lo8(10)
	breq .L852
	ldi r20,0
.L852:
	movw r22,r28
	movw r24,r14
	call UpdateFloorTwoHazards
.L861:
	ld r20,Y
	ldd r21,Y+1
	add r16,r20
	adc r17,r21
	std Y+1,r17
	st Y,r16
	ldd r24,Y+16
	cpse r24,__zero_reg__
	rjmp .L849
	movw r24,r28
	call StartPlayerDeath
	movw r24,r28
	call StepPlayerDeath
	ldd r24,Y+15
	ori r24,lo8(64)
	std Y+15,r24
	rjmp .L849
.L850:
	ld r16,Y
	ldd r17,Y+1
	add r20,r16
	adc r21,r17
	std Y+1,r21
	st Y,r20
.L849:
/* epilogue start */
	in r28,__SP_L__
	in r29,__SP_H__
	ldi r30, lo8(6)
	jmp __epilogue_restores__ + ((18 - 6) * 2)
	.size	BeginCombat, .-BeginCombat
	.section	.progmem.data.demoInputs,"a",@progbits
	.type	demoInputs, @object
demoInputs:
	.include ".build/attract-inputs.inc"
	.size demoInputs, .-demoInputs
	.comm	oldPadState,2,1
	.comm	padState,2,1
	.section	.bss.spriteFrameInfo,"aw",@nobits
	.type	spriteFrameInfo, @object
	.size	spriteFrameInfo, 4
spriteFrameInfo:
	.zero	4
.global	KfuPalette
	.section	.progmem.data.KfuPalette,"a",@progbits
	.type	KfuPalette, @object
	.size	KfuPalette, 158
KfuPalette:
	.byte	0,0,0,7,0,14,0,32,0,52,0,57,0,103,0,-125
	.byte	0,-81,0,-73,0,-39,0,-29,0,-10,0,-3,0,-1,7,0
	.byte	7,7,7,57,7,-81,14,0,14,14,14,52,14,-73,14,-39
	.byte	14,-10,32,0,32,32,32,-3,52,0,52,14,52,52,52,-73
	.byte	57,0,57,7,57,57,57,-81,103,0,103,103,103,-125,103,-39
	.byte	103,-29,103,-10,-125,0,-125,103,-125,-125,-125,-39,-125,-29,-125,-10
	.byte	-81,0,-81,7,-81,-81,-73,0,-73,14,-73,52,-73,-73,-39,0
	.byte	-39,14,-39,103,-39,-125,-39,-39,-39,-29,-39,-10,-29,0,-29,103
	.byte	-29,-125,-29,-39,-29,-29,-29,-10,-10,0,-10,103,-10,-125,-10,-39
	.byte	-10,-29,-10,-10,-3,0,-3,32,-3,-3,-1,0,-1,-1
.global	KfuSpriteBluePairs
	.section	.progmem.data.KfuSpriteBluePairs,"a",@progbits
	.type	KfuSpriteBluePairs, @object
	.size	KfuSpriteBluePairs, 144
KfuSpriteBluePairs:
	.byte	118,114,120,116,78,74,80,76,-126,126,-124,-128,90,86,92,88
	.byte	118,114,122,110,78,74,82,72,-114,-118,-110,-120,20,12,24,0
	.byte	118,114,-64,-68,78,74,-76,-78,-50,-54,-46,-56,-86,-90,-82,-92
	.byte	118,-60,-62,-58,-72,-76,-78,-74,-80,-84,52,-82,-64,-68,-70,-66
	.byte	118,-86,-90,-88,-92,100,98,-94,-98,36,32,34,-96,70,66,68
	.byte	118,-88,114,122,-94,-98,-96,-92,78,-90,74,82,-114,-86,-118,-110
	.byte	118,-86,-72,-70,-92,100,-76,-74,-80,-82,-84,-78,-64,-66,-68,-62
	.byte	118,114,110,-90,78,74,72,-82,20,12,0,2,-98,-84,30,32
	.byte	118,-86,110,-90,-92,100,96,98,20,16,0,2,-98,36,30,32
.global	KfuGripperFloorPairs
	.section	.progmem.data.KfuGripperFloorPairs,"a",@progbits
	.type	KfuGripperFloorPairs, @object
	.size	KfuGripperFloorPairs, 32
KfuGripperFloorPairs:
	.byte	0,12,22,14,72,74,80,76,124,126,-124,-128,84,86,92,88
	.byte	74,74,80,76,74,74,80,76,126,126,-124,-128,86,86,92,88
.global	KfuExtraPairs
	.section	.progmem.data.KfuExtraPairs,"a",@progbits
	.type	KfuExtraPairs, @object
	.size	KfuExtraPairs, 172
KfuExtraPairs:
	.byte	0,10,0,-16,10,0,10,10,10,103,10,-125,10,-39,10,-29
	.byte	10,-16,10,-10,103,10,103,-16,-125,10,-125,-16,-73,-39,-39,10
	.byte	-39,-73,-39,-16,-29,10,-29,-16,-16,0,-16,10,-16,103,-16,-125
	.byte	-16,-39,-16,-29,-16,-16,-16,-10,-10,10,-10,-16,29,29,29,103
	.byte	29,-39,29,-10,103,29,-39,29,-10,29,7,-39,57,-39,-81,57
	.byte	-81,-39,-39,7,-39,57,-39,-81,32,55,32,95,32,-39,55,32
	.byte	55,55,55,95,55,-39,95,32,95,55,95,95,95,-39,-39,32
	.byte	-39,55,-39,95,7,-39,57,-39,-81,57,-81,-39,-39,7,-39,57
	.byte	-39,-81,28,28,28,-81,28,-39,28,-11,-81,28,-81,-11,-39,28
	.byte	-39,-11,-11,28,-11,-81,-11,-39,-11,-11,7,-39,57,-39,-81,57
	.byte	-81,-39,-39,7,-39,57,-39,-81,7,103,103,7
.global	KfuExtraPages
	.section	.progmem.data.KfuExtraPages,"a",@progbits
	.type	KfuExtraPages, @object
	.size	KfuExtraPages, 10
KfuExtraPages:
	.byte	0,30,74,21,60,7,116,19,-102,9
.global	KfuSpriteColorRanks
	.section	.progmem.data.KfuSpriteColorRanks,"a",@progbits
	.type	KfuSpriteColorRanks, @object
	.size	KfuSpriteColorRanks, 27
KfuSpriteColorRanks:
	.byte	1,4,2,1,5,0,1,7,6,19,10,20,13,8,12,18
	.byte	1,5,13,17,21,1,0,8,13,0,8
.global	KfuColorRank
	.section	.progmem.data.KfuColorRank,"a",@progbits
	.type	KfuColorRank, @object
	.size	KfuColorRank, 128
KfuColorRank:
	.byte	0,-1,-1,-1,-1,-1,-1,8,-1,-1,6,2,-1,-1,9,-1
	.byte	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,18,17,-1,-1
	.byte	-1,-1,10,-1,-1,13,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
	.byte	-1,-1,-1,-1,19,-1,-1,11,-1,-1,12,-1,14,-1,-1,-1
	.byte	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
	.byte	-1,-1,-1,-1,3,-1,-1,-1,-1,-1,20,-1,-1,-1,-1,-1
	.byte	-1,1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,4,-1,-1
	.byte	16,-1,15,-1,-1,-1,-1,-1,-1,5,21,-1,-1,-1,-1,7
.global	KfuRankColors
	.section	.progmem.data.KfuRankColors,"a",@progbits
	.type	KfuRankColors, @object
	.size	KfuRankColors, 22
KfuRankColors:
	.byte	0,103,-125,-39,-29,-10,10,-16,7,14,32,52,57,-81,-73,-3
	.byte	-1,28,29,55,95,-11
.global	KfuCommonPairIndex
	.section	.progmem.data.KfuCommonPairIndex,"a",@progbits
	.type	KfuCommonPairIndex, @object
	.size	KfuCommonPairIndex, 36
KfuCommonPairIndex:
	.byte	0,12,14,20,22,24,72,74,76,78,80,82,84,86,88,90
	.byte	92,94,110,114,116,118,120,122,124,126,-128,-126,-124,-122,-120,-118
	.byte	-116,-114,-112,-110
.global	KfuPairRows
	.section	.progmem.data.KfuPairRows,"a",@progbits
	.type	KfuPairRows, @object
	.size	KfuPairRows, 34
KfuPairRows:
	.byte	0,-113,72,6,84,-122,110,7,124,6,-120,-122,0,0,0,0
	.byte	30,-124,38,-122,50,-125,56,-124,64,-124,96,-125,102,-124,-108,-125
	.byte	-102,-126
.global	KfuMaskOffsets
	.section	.progmem.data.KfuMaskOffsets,"a",@progbits
	.type	KfuMaskOffsets, @object
	.size	KfuMaskOffsets, 99
KfuMaskOffsets:
	.byte	0,0,0,1,0,0,2,3,4,5,0,0,6,7,8,9
	.byte	1,1,0,0,10,6,8,6,8,2,2,2,3,4,5,1
	.byte	11,11,12,12,12,13,14,15,16,17,18,18,18,19,18,18
	.byte	20,21,20,20,22,23,23,23,24,25,26,27,28,29,29,30
	.byte	30,31,31,0,0,32,32,0,0,10,33,10,0,0,32,0
	.byte	34,34,35,34,0,0,36,0,37,38,0,0,0,39,0,39
	.byte	40,30,30
.global	KfuReverseNibble
	.section	.text.kfu4_tail,"a",@progbits
	.type	KfuReverseNibble, @object
	.size	KfuReverseNibble, 16
KfuReverseNibble:
	.byte	0,8,4,12,2,10,6,14,1,9,5,13,3,11,7,15
.global	KfuEnemyRowMasks
	.section	.progmem.data.KfuEnemyRowMasks,"a",@progbits
	.type	KfuEnemyRowMasks, @object
	.size	KfuEnemyRowMasks, 164
KfuEnemyRowMasks:
	.byte	48,51,51,8,96,102,3,16,50,51,51,8,32,103,102,8
	.byte	48,115,51,8,32,102,103,8,54,51,51,8,80,-49,-52,24
	.byte	96,51,115,8,0,-4,-52,24,48,51,35,8,49,0,0,8
	.byte	51,0,0,8,112,34,6,12,0,16,51,4,0,16,17,4
	.byte	0,32,35,12,0,51,1,4,49,51,51,8,-12,-52,-52,24
	.byte	49,51,35,8,-52,-4,-116,24,102,118,38,16,0,48,3,4
	.byte	0,99,38,12,0,99,102,12,0,115,38,12,0,115,102,12
	.byte	0,115,103,12,0,49,19,4,3,0,0,8,1,0,0,4
	.byte	96,103,102,16,-128,-17,68,24,0,51,51,8,0,-52,-2,24
	.byte	116,71,68,16,16,51,51,8,96,102,3,8,16,17,17,8
	.byte	32,51,1,4
.global	KfuWalkCoverage
	.section	.progmem.data.KfuWalkCoverage,"a",@progbits
	.type	KfuWalkCoverage, @object
	.size	KfuWalkCoverage, 96
KfuWalkCoverage:
	.word	14043
	.word	14043
	.word	30427
	.word	30683
	.word	30427
	.word	30682
	.word	32731
	.word	32730
	.word	32755
	.word	32734
	.word	32754
	.word	32758
	.word	32242
	.word	32182
	.word	32246
	.word	32182
	.word	14043
	.word	14043
	.word	14043
	.word	14299
	.word	14043
	.word	14298
	.word	14299
	.word	14298
	.word	11763
	.word	10206
	.word	28146
	.word	28150
	.word	28146
	.word	28086
	.word	28150
	.word	28086
	.word	14043
	.word	14043
	.word	30427
	.word	30427
	.word	30463
	.word	30427
	.word	32694
	.word	32475
	.word	32694
	.word	32475
	.word	32694
	.word	32475
	.word	32182
	.word	32191
	.word	32182
	.word	32182
.global	KfuWalkCosts
	.section	.progmem.data.KfuWalkCosts,"a",@progbits
	.type	KfuWalkCosts, @object
	.size	KfuWalkCosts, 48
KfuWalkCosts:
	.byte	10,10,11,12,11,11,13,12,13,13,12,13,11,11,12,11
	.byte	10,10,10,11,10,10,11,10,10,10,10,11,10,10,11,10
	.byte	10,10,11,11,13,11,12,12,12,12,12,12,11,13,11,11
.global	KfuWalkPatterns
	.section	.progmem.data.KfuWalkPatterns,"a",@progbits
	.type	KfuWalkPatterns, @object
	.size	KfuWalkPatterns, 38
KfuWalkPatterns:
	.byte	1,2,3,4,5,6,7,8,9,10,1,2,3,4,5,6
	.byte	11,12,13,14,15,16,17,18,19,20,7,8,9,10,21,22
	.byte	23,24,25,26,27,28
.global	KfuEnemyPatternMap
	.section	.progmem.data.KfuEnemyPatternMap,"a",@progbits
	.type	KfuEnemyPatternMap, @object
	.size	KfuEnemyPatternMap, 213
KfuEnemyPatternMap:
	.byte	0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15
	.byte	16,17,18,19,20,21,22,23,24,25,26,27,28,29,-83,3
	.byte	4,5,6,11,12,13,14,7,8,9,10,30,-82,-27,-81,-26
	.byte	31,32,-80,-79,-25,33,-24,34,35,36,37,38,39,-78,-23,40
	.byte	-77,41,42,-22,43,44,2,45,46,47,6,7,8,9,10,11
	.byte	12,13,14,-76,-75,48,49,-81,50,31,32,-80,-21,-74,-73,51
	.byte	52,-72,34,35,36,37,38,39,-71,53,54,55,56,57,58,59
	.byte	-20,-70,-69,-19,60,61,22,23,24,25,26,27,28,22,23,24
	.byte	25,26,27,28,-18,-68,-67,62,63,64,65,66,67,68,-66,-65
	.byte	-64,69,-17,70,-63,-62,-61,71,72,-82,-27,-81,-26,31,32,7
	.byte	8,9,10,11,12,13,-80,-79,-25,33,-24,34,35,36,37,38
	.byte	39,-78,-23,40,73,41,42,-22,43,21,22,23,24,25,26,27
	.byte	28,74,75,-60,-16,-15,-14,-13,-59,-58,-57,-12,-11,-10,-9,76
	.byte	77,-8,-7,-56,-55
.global	KfuPlayerPatternMap
	.section	.progmem.data.KfuPlayerPatternMap,"a",@progbits
	.type	KfuPlayerPatternMap, @object
	.size	KfuPlayerPatternMap, 107
KfuPlayerPatternMap:
	.byte	0,-18,-68,-67,62,63,64,65,66,67,68,-66,-65,-64,69,-17
	.byte	70,-63,-62,-61,14,-54,-53,78,79,80,81,82,83,84,85,86
	.byte	87,2,-52,88,89,-51,90,91,92,-6,93,94,-50,95,96,97
	.byte	98,99,100,101,102,103,104,105,106,107,108,109,110,-5,-49,111
	.byte	112,113,114,115,-48,116,-4,-47,-46,-3,-45,117,118,119,120,-44
	.byte	-70,-43,121,-2,122,123,124,125,-42,-1,126,-41,-40,127,21,22
	.byte	-128,-127,25,26,27,28,-39,-126,-125,-124,-123
.global	KfuHazardPatternMap
	.section	.progmem.data.KfuHazardPatternMap,"a",@progbits
	.type	KfuHazardPatternMap, @object
	.size	KfuHazardPatternMap, 239
KfuHazardPatternMap:
	.byte	0,-38,-37,-36,-35,-34,-33,-32,-31,-122,-121,-120,-119,-118,-117,-116
	.byte	-115,-114,-30,-113,-29,-112,-111,-28,-110,-109,-108,-107,-106,-105,-104,-103
	.byte	-102,-101,-100,-99,-98,-97,-96,9,10,-95,-94,13,14,-93,-92,-91
	.byte	-90,-89,-88,-87,-86,-85,-84,11,12,13,14,15,16,17,18,19
	.byte	20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35
	.byte	36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51
	.byte	52,53,54,55,56,57,58,59,60,61,62,0,1,2,3,63
	.byte	64,-18,-68,-67,62,63,64,65,66,65,66,-66,-65,-64,69,-17
	.byte	70,-63,67,68,69,70,71,72,73,81,74,75,76,-54,77,78
	.byte	79,80,78,85,86,91,92,79,93,94,80,95,96,81,82,87
	.byte	2,-52,88,89,-51,90,83,99,100,101,102,84,85,86,87,88
	.byte	89,90,91,92,93,94,95,96,97,98,99,-40,127,21,22,-128
	.byte	-127,25,26,27,28,100,101,102,103,104,-8,-56,4,5,6,7
	.byte	8,9,10,15,16,17,18,19,20,11,12,13,14,1,2,3
	.byte	4,105,32,-80,106,107,100,108,109,110,111,0,1,2,3
.global	KfuHazardPatternHigh
	.section	.progmem.data.KfuHazardPatternHigh,"a",@progbits
	.type	KfuHazardPatternHigh, @object
	.size	KfuHazardPatternHigh, 30
KfuHazardPatternHigh:
	.byte	0,0,0,0,0,0,-128,-1,-1,-1,-1,-1,-1,-1,1,6
	.byte	-4,-35,-128,100,64,-8,-1,7,-32,-13,7,0,-14,127
.global	KfuEnemyWalkMirrors
	.section	.progmem.data.KfuEnemyWalkMirrors,"a",@progbits
	.type	KfuEnemyWalkMirrors, @object
	.size	KfuEnemyWalkMirrors, 464
KfuEnemyWalkMirrors:
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,-13,0,-1,-64,-1,-64,-3,-64,117,64,119,0,85,64
	.byte	0,0,0,0,0,3,0,15,0,15,0,15,0,13,0,13
	.byte	85,0,85,0,84,0,-12,0,-1,0,-1,0,-1,0,-1,0
	.byte	0,3,0,3,0,0,0,15,0,43,0,-85,0,-86,2,-86
	.byte	-1,0,-1,16,-1,17,94,-107,126,-107,86,-108,88,0,88,0
	.byte	10,-85,10,-85,10,-81,10,-81,10,-85,2,-87,2,-87,0,-23
	.byte	-96,0,-88,0,-86,0,-86,0,-86,-128,-86,-128,-86,-96,-86,-96
	.byte	2,-86,2,-86,0,-86,2,-86,2,-86,2,-118,10,-94,10,-88
	.byte	-86,-96,42,-128,41,0,5,64,5,127,15,-4,15,-16,3,0
	.byte	42,-88,42,-96,42,-96,21,-96,-43,-128,-12,0,63,0,15,-16
	.byte	-96,0,-96,0,-88,0,-88,0,-86,0,-86,0,-86,0,-86,0
	.byte	2,-86,2,-86,2,-86,0,-86,0,42,0,10,0,2,0,10
	.byte	-86,0,-88,0,-88,0,-96,0,-96,0,64,0,-16,0,-4,0
	.byte	0,42,0,-22,0,-22,0,-38,0,-11,0,53,0,63,0,15
	.byte	0,0,48,0,-4,0,-4,0,-36,0,84,0,112,0,84,0
	.byte	0,80,1,87,1,87,10,95,10,-81,10,-73,10,-105,42,-107
	.byte	0,0,80,0,64,0,64,0,-16,0,-16,0,-4,0,-4,0
	.byte	42,-75,42,-75,42,-91,10,-81,10,-86,14,-86,14,-86,15,-86
	.byte	-4,0,-4,0,-4,0,-4,0,-16,0,-16,0,-16,0,-16,0
	.byte	15,-21,15,-1,15,-1,3,-1,3,-1,3,-1,3,-1,15,-1
	.byte	0,80,0,69,4,68,5,85,1,85,0,84,0,84,0,84
	.byte	12,0,63,16,-11,84,-9,80,-11,65,-11,69,-3,85,-11,80
	.byte	-86,84,-22,-92,-6,-88,-6,-96,-2,-128,-4,0,-4,0,-4,0
	.byte	49,87,43,-33,42,-1,-86,-65,-86,-65,-86,-65,-106,-65,21,-65
	.byte	-6,-88,106,-86,90,-86,90,-86,91,-86,107,-86,-82,-86,-82,-108
	.byte	-42,-1,21,85,21,85,21,85,5,90,0,41,0,10,0,2
	.byte	-128,0,-96,0,-88,0,-91,0,-107,64,53,80,63,-4,0,-1
	.byte	2,86,3,86,3,-42,0,-10,0,62,0,63,0,15,0,0
.global	KfuSparsePatterns
	.section	.progmem.data.KfuSparsePatterns,"a",@progbits
	.type	KfuSparsePatterns, @object
	.size	KfuSparsePatterns, 884
KfuSparsePatterns:
	.byte	80,85,-64,-96,-8,-8,114,112,0,0,-88,-86,63,-1,-86,-85
	.byte	23,53,85,0,-86,-86,21,21,5,7,63,63,-1,-1,85,85
	.byte	-96,-88,-88,-88,-96,96,80,-4,0,-4,15,-16,63,-4,42,-86
	.byte	0,0,84,117,-64,-16,-88,-2,126,92,-128,92,64,31,-109,95
	.byte	-88,87,-86,23,0,0,0,-88,3,15,15,0,0,0,0,0
	.byte	85,21,15,63,60,-16,-16,-64,-64,0,0,-1,15,-16,63,-16
	.byte	-1,-4,-11,127,10,0,15,3,0,0,0,0,0,0,0,-11
	.byte	-24,-86,-86,-128,-86,-128,0,0,-128,-66,63,-1,3,-1,3,-43
	.byte	93,0,0,84,-64,-16,-16,0,0,0,0,0,0,60,-1,-1
	.byte	63,-1,0,0,0,0,84,85,-64,-16,-16,-16,112,112,112,0
	.byte	-86,-86,85,5,7,63,58,42,-22,-22,-86,-86,63,63,-9,-43
	.byte	29,85,21,21,85,85,-16,-4,-4,-4,-36,92,92,112,-86,-86
	.byte	1,3,14,10,42,42,42,42,-86,-86,59,10,10,42,42,-86
	.byte	-86,-86,85,85,-86,-88,-88,-96,-128,-128,-128,-96,-86,-94,-86,42
	.byte	42,10,2,15,63,0,0,-11,-8,-6,-2,-64,15,-5,0,0
	.byte	-81,10,2,85,2,102,-90,-86,42,10,95,5,85,-128,-103,-128
	.byte	-102,-86,-88,-96,-32,11,48,-86,-75,42,-75,48,0,0,32,36
	.byte	32,10,8,0,0,0,0,0,24,8,8,10,32,0,0,0
	.byte	0,0,0,-86,63,63,-9,-43,0,0,0,0,0,85,-16,-4
	.byte	-4,-4,0,0,0,0,-12,3,21,85,85,81,85,20,21,0
	.byte	-86,-86,-6,42,42,42,10,10,10,15,-85,10,10,-86,-86,10
	.byte	21,21,20,0,0,-96,3,3,0,0,0,0,0,0,31,0
	.byte	5,-16,63,-64,-1,0,0,0,0,-128,63,0,0,0,0,0
	.byte	0,0,0,64,-16,0,0,0,0,0,0,0,85,85,-4,-4
	.byte	-4,-36,92,92,112,-86,0,-24,-1,-1,3,-33,0,0,0,0
	.byte	0,-3,21,85,85,81,85,20,21,0,64,-43,-64,-48,-48,-44
	.byte	-42,-128,0,0,63,0,5,-82,1,110,1,110,0,0,0,-1
	.byte	15,-64,63,-16,63,-4,-11,116,0,-128,3,0,0,0,0,0
	.byte	0,0,-96,-6,13,23,125,-41,1,-41,3,125,80,-11,112,-44
	.byte	125,-41,-41,64,125,-64,-81,10,3,125,1,-41,-41,125,23,13
	.byte	95,5,125,-64,-41,64,-41,125,-44,112,-96,-6,5,21,-11,-3
	.byte	1,127,1,94,80,-11,80,84,90,106,-87,64,-91,64,-81,10
	.byte	1,90,1,106,-87,-91,21,5,95,5,-75,64,-3,64,127,95
	.byte	84,80,80,85,-64,-64,-16,-16,80,80,0,0,65,85,80,-64
	.byte	-16,-40,96,-128,0,0,-88,2,4,87,87,3,0,0,0,0
	.byte	85,117,37,-22,-2,-86,-2,126,92,-128,92,0,85,-43,120,122
	.byte	106,-2,-24,-22,-86,-86,-128,0,-48,-65,4,86,-88,22,-86,22
	.byte	-86,6,-86,-86,21,-11,-128,-128,32,-88,-86,-86,-128,-86,-128,0
	.byte	85,-11,112,112,64,-16,-21,-22,-86,-128,-86,-128,-22,47,2,10
	.byte	106,1,90,5,90,1,90,72,85,-81,-64,-16,-4,63,15,-64
	.byte	3,-16,-4,63,-128,-1,-1,3,-1,15,-1,15,87,1,117,0
	.byte	-128,-1,2,5,90,-1,90,-3,90,1,74,0,-24,-69,-1,-1
	.byte	3,-33,3,87,119,1,85,85,-86,-66,42,10,10,3,65,1
	.byte	85,1,85,95,-64,-1,15,80,63,-100,63,-1,13,127,3,127
	.byte	80,-65,56,-22,-6,-64,-1,-64,-61,-32,-4,0,-88,-2,5,26
	.byte	37,106,1,106,1,90,2,85,84,-3,80,-92,88,-87,-87,64
	.byte	-91,64,85,-128,-1,3,15,-12,63,-3,61,61,-16,15,-64,3
	.byte	87,85,15,64,61,-3,-12,-12,-4,60,15,0,-64,-1,-64,3
	.byte	-16,15,61,61,63,-3,15,-12,-85,-86,1,-16,124,127,31,31
	.byte	63,60,-16,0,118,-82,8,2,9,-128,2,40,-128,-88,-92,2
	.byte	-70,-99,2,-92,-128,-88,40,2,9,-128,2,8,80,-1,-88,-86
	.byte	-86,-128,-86,-88,-86,-86,-86,-86,-64,-1,63,-16,63,-4,-9,-4
	.byte	-43,-4,29,-36,-81,42,10,-92,2,-105,-105,7,15,12,12,0
	.byte	-86,-6,63,-9,-43,29,85,21,20,21,80,13,85,-43,-16,112
	.byte	112,112,-64,-96,-85,-85,-64,0,-1,10,-10,-86,-11,-86,54,-86
	.byte	10,-86,-86,10
.global	KfuEnemyInterleaved
	.section	.progmem.data.KfuEnemyInterleaved,"a",@progbits
	.type	KfuEnemyInterleaved, @object
	.size	KfuEnemyInterleaved, 640
KfuEnemyInterleaved:
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,-49,3,-1,3,-1,3,127,1,93,0,-35,1,85
	.byte	0,0,0,0,-64,0,-16,0,-16,0,-16,0,112,0,112,0
	.byte	0,85,0,85,0,21,0,31,0,-1,0,-1,0,-1,0,-1
	.byte	-64,0,-64,0,0,0,-16,0,-24,0,-22,0,-86,0,-86,-128
	.byte	0,-1,4,-1,68,-1,86,-75,86,-67,22,-107,0,37,0,37
	.byte	-22,-96,-22,-96,-6,-96,-6,-96,-22,-96,106,-128,106,-128,107,0
	.byte	0,10,0,42,0,-86,0,-86,2,-86,2,-86,10,-86,10,-86
	.byte	-86,-128,-86,-128,-86,0,-86,-128,-86,-128,-94,-128,-118,-96,42,-96
	.byte	10,-86,2,-88,0,104,1,80,-3,80,63,-16,15,-16,0,-64
	.byte	42,-88,10,-88,10,-88,10,84,2,87,0,31,0,-4,15,-16
	.byte	0,10,0,10,0,42,0,42,0,-86,0,-86,0,-86,0,-86
	.byte	-86,-128,-86,-128,-86,-128,-86,0,-88,0,-96,0,-128,0,-96,0
	.byte	0,-86,0,42,0,42,0,10,0,10,0,1,0,15,0,63
	.byte	-88,0,-85,0,-85,0,-89,0,95,0,92,0,-4,0,-16,0
	.byte	0,0,0,12,0,63,0,63,0,55,0,21,0,13,0,21
	.byte	5,0,-43,64,-43,64,-11,-96,-6,-96,-34,-96,-42,-96,86,-88
	.byte	0,0,0,5,0,1,0,1,0,15,0,15,0,63,0,63
	.byte	94,-88,94,-88,90,-88,-6,-96,-86,-96,-86,-80,-86,-80,-86,-16
	.byte	0,63,0,63,0,63,0,63,0,15,0,15,0,15,0,15
	.byte	-21,-16,-1,-16,-1,-16,-1,-64,-1,-64,-1,-64,-1,-64,-1,-16
	.byte	5,0,81,0,17,16,85,80,85,64,21,0,21,0,21,0
	.byte	0,48,4,-4,21,95,5,-33,65,95,81,95,85,127,5,95
	.byte	21,-86,26,-85,42,-81,10,-81,2,-65,0,63,0,63,0,63
	.byte	-43,76,-9,-24,-1,-88,-2,-86,-2,-86,-2,-86,-2,-106,-2,84
	.byte	42,-81,-86,-87,-86,-91,-86,-91,-86,-27,-86,-23,-86,-70,22,-70
	.byte	-1,-105,85,84,85,84,85,84,-91,80,104,0,-96,0,-128,0
	.byte	0,2,0,10,0,42,0,90,1,86,5,92,63,-4,-1,0
	.byte	-107,-128,-107,-64,-105,-64,-97,0,-68,0,-4,0,-16,0,0,0
	.byte	40,0,2,0,0,80,1,-41,7,-42,5,82,0,8,0,-96
	.byte	0,0,0,0,0,0,-64,0,-1,0,101,-16,102,-65,22,64
	.byte	40,63,2,15,0,83,1,-41,7,-42,5,82,0,8,0,-96
	.byte	-4,0,-68,-16,-1,92,-17,95,-1,-1,101,0,102,-128,22,64
	.byte	0,0,0,0,0,0,0,-120,0,42,0,-103,10,-91,2,85
	.byte	2,85,10,-91,0,-103,0,42,0,-120,0,0,0,0,0,0
	.byte	32,0,-88,8,10,32,-86,-88,-91,-102,-87,86,102,89,85,85
	.byte	85,85,102,89,-87,86,-91,-102,-86,-88,10,32,-88,8,32,0
	.byte	0,0,0,0,0,0,40,0,-120,-128,-86,96,102,-104,85,86
	.byte	85,86,102,-104,-86,96,-120,-128,40,0,0,0,0,0,0,0
	.byte	0,0,0,0,1,-64,7,-32,15,96,2,-128,0,0,0,0
	.section	.data.kfu4_state,"aw",@progbits
	.type	sceneTileBank, @object
	.size	sceneTileBank, 2
sceneTileBank:
	.zero	2
.global	spriteColors
	.type	spriteColors, @object
	.size	spriteColors, 4
spriteColors:
	.zero	4
