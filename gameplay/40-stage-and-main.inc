	.section	.text.MergeDeferredScore,"ax",@progbits
	.type	MergeDeferredScore, @function
MergeDeferredScore:
	ldi r26,lo8(deferredScore)
	ldi r27,hi8(deferredScore)
	ld r24,X
	tst r24
	breq 1f
	lsl r24
	lds r25,nativeRandom+5
	add r24,r25
	sts nativeRandom+5,r24
1:	st X+,__zero_reg__
	ldi r30,lo8(scorePending)
	ldi r31,hi8(scorePending)
	ldi r18,3
2:	ld r24,X
	ld r25,Z
	add r24,r25
	st Z+,r24
	st X+,__zero_reg__
	dec r18
	brne 2b
	ret
	.size	MergeDeferredScore, .-MergeDeferredScore

	.section	.text.CommitGameplayScore,"ax",@progbits
	.type	CommitGameplayScore, @function
CommitGameplayScore:
	lds r18,turnFlags
	sbrc r18,2
	ret
	lds r25,scorePending+1
	lds r24,scorePending+2
	or r24,r25
	lds r25,scorePending
	andi r25,lo8(127)
	or r24,r25
	lds r25,nativeRandom+5
	andi r25,lo8(-2)
	or r24,r25
	breq 1f
	ldi r22,1
	clr r24
	call ScoreUpdate
1:	jmp AwardExtraLife
	.size	CommitGameplayScore, .-CommitGameplayScore

	.section	.text.DrawLevel,"ax",@progbits
	.type	DrawLevel, @function
DrawLevel:
; Private to main: r2-r17 and Y are not live across either call.
; Keep the 93-byte local layout without a saved-register frame.
	ldi r18,46
1:	rcall .+0
	dec r18
	brne 1b
	push r0
	in r28,__SP_L__
	in r29,__SP_H__

/* prologue: function */
/* frame size = 93 */
/* stack size = 93 */
.L__stack_usage = 93
	mov r16,r24
	ldi r22,0
	ldi r24,lo8(38)
	call SetRenderingParameters
	call ResetNativeRandom
	ldi r24,0
	call StepNativeRandomGated
; The power-on round runs its first collision check before the first
; ordinary attack result is applied. Match that alternating-field phase.
	ldi r24,2
	sts nativeRandom+7,r24
	adiw r28,92-62
	std Y+63,__zero_reg__
	std Y+62,__zero_reg__
	sbiw r28,92-62
	lds r24,gameSelection
	mov r25,r24
	andi r25,lo8(2)
	and r16,r16
	breq 2f
	clr r24
	ldi r25,4
2:	sts turnFlags,r25
	andi r24,lo8(1)
	sts gameB,r24
	sts dragonCount,__zero_reg__
	call ScoreReset
	ldi r24,lo8(session)
	ldi r25,hi8(session)
	call SessionStart
	lds r24,turnFlags
	sbrs r24,1
	rjmp .L1486
	cpse r16,__zero_reg__
	rjmp .L1486
	call InitTurns
.L1486:
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call ResetPlayer
	movw r24,r28
	adiw r24,1
	call ResetCombat
	ldi r24,lo8(playerBgTiles)
	ldi r25,hi8(playerBgTiles)
	sts middle_tile_table+1,r25
	sts middle_tile_table,r24
	ldi r24,0
	call SetUserRamTilesCount
	call DrawHud
	ldi r22,lo8(48)
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	call DrawPlayerHealth
	call RestoreBackground
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	movw r22,r24
	call DrawBackgroundBands
	cpse r16,__zero_reg__
	rjmp .L1487
	ldi r24,0
	call DrawRoundBanner
.L1487:
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	movw r22,r24
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call DrawPlayer
	ldi r22,lo8(-88)
	ldi r24,lo8(38)
	call SetRenderingParameters
	tst r16
	breq .L1488
	call AudioStop
	rjmp .L1489
.L1488:
	ldi r24,0
	call AudioStartEntrance
	ldi r24,lo8(40)
	ldi r25,lo8(1)
	call WaitEndingFields
.L1489:
	clr r6
	inc r6
	mov r7,__zero_reg__
.L1490:
	lds r12,secondPad
	lds r13,secondPad+1
	mov r24,r7
	call WaitGameplayField
	call UpdatePads
/* #APP */
 ;  947 "../KungFu.c" 1
	.global KfuGameplayDispatchStart
KfuGameplayDispatchStart:
 ;  0 "" 2
/* #NOAPP */
	lds r24,turnFlags
	sbrc r24,0
	rjmp .L1491
	lds r12,oldPadState
	lds r13,oldPadState+1
.L1491:
	tst r16
	brne 1f
	rjmp .L1492
1:
	lds r24,padState
	lds r25,padState+1
	or r24,r25
	breq .L1493
	call AudioStop
	ldi r24,lo8(8)
	ldi r25,0
	call Pressed
	mov r17,r24
	rjmp .L1724
.L1493:
	cpse r6,__zero_reg__
	rjmp .L1492
	clr r12
	clr r13
	adiw r28,88-63
	ldd r18,Y+63
	sbiw r28,88-63
	tst r18
	brne .Ldemo_input
	adiw r28,74-62
	ldd r18,Y+62
	ldd r19,Y+63
	sbiw r28,74-62
	ldi r20,lo8(-1279)
	ldi r21,hi8(-1279)
	cp r18,r20
	cpc r19,r21
	brge .L1492
	rjmp .L1496
.Ldemo_input:
	adiw r28,92-62
	ldd r18,Y+62
	ldd r19,Y+63
	mov r20,r18
	or r20,r19
	brne .Ldemo_read
; NES demo RNG and collision phase at the first consumed input field.
	ldi r30,lo8(nativeRandom)
	ldi r31,hi8(nativeRandom)
	ldi r20,254
	st Z,r20
	ldi r20,107
	std Z+1,r20
	ldi r20,151
	std Z+2,r20
	ldi r20,64
	std Z+3,r20
	ldi r20,110
	std Z+6,r20
	ldi r20,146
	std Z+7,r20
.Ldemo_read:
	ldi r30,lo8(demoInputs)
	ldi r31,hi8(demoInputs)
	add r30,r18
	adc r31,__zero_reg__
	lpm r12,Z+
	tst r19
	brne .Ldemo_consume
	lpm r19,Z
	tst r19
	brne .Ldemo_consume
	sbiw r28,92-62
	rjmp .L1496
.Ldemo_consume:
	bst r12,1
	bld r13,0
	clt
	bld r12,1
	dec r19
	brne .Ldemo_save
	subi r18,-2
.Ldemo_save:
	std Y+62,r18
	std Y+63,r19
	sbiw r28,92-62
.L1492:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(10)
	brne .L1598
.L1498:
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	sts floorTwoWorkspace+10,r24
	ldi r24,lo8(118)
	ldi r25,lo8(91)
	call PlaySequence
	lds r24,dragonCount
	subi r24,lo8(-(1))
	sts dragonCount,r24
	ldi r24,lo8(-1)
	sts session+4,r24
	ldi r17,lo8(1)
	rjmp .L1515
.L1598:
	ldi r17,0
.L1497:
.L1515:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(2)
	breq .L1499
	cpse r17,__zero_reg__
	rjmp .L1500
	rjmp .L1727
.L1499:
	cpse r17,__zero_reg__
	rjmp .L1500
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	call TallyScore
	lds r24,session+4
	sbrs r24,0
	rjmp .L1502
	ldi r24,lo8(125)
	ldi r25,lo8(-87)
	call PlaySequence
	rjmp .L1502
.L1727:
	cpse r6,__zero_reg__
	rjmp .L1504
	lds r22,padState
	lds r23,padState+1
	mov r24,r7
	call StepPause
	mov r7,r24
.L1504:
	ldi r24,lo8(4)
	ldi r25,0
	call Pressed
	tst r24
	breq .L1505
	ldi r24,lo8(1)
	call AudioStartEntrance
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call ResetPlayer
	ldi r24,lo8(22)
	adiw r28,81-63
	std Y+63,r24
	sbiw r28,81-63
	movw r24,r28
	adiw r24,1
	call ResetCombat
	ldi r24,lo8(session)
	ldi r25,hi8(session)
	call SessionStart
	sts dragonCount,__zero_reg__
	call ScoreReset
	lds r24,turnFlags
	andi r24,lo8(2)
	sts turnFlags,r24
	tst r24
	brne .+2
	rjmp .L1599
	call InitTurns
	rjmp .L1599
.L1505:
	mov r18,r7
	andi r18,lo8(-65)
	mov r4,r18
	breq .L1728
	mov r17,r6
	rjmp .L1503
.L1728:
	tst r6
	brne .+2
	rjmp .L1506
	adiw r28,72-62
	ldd r14,Y+62
	ldd r15,Y+63
	sbiw r28,72-62
	lds r24,session+4
	sbrs r24,0
	rjmp .L1507
	ldi r24,0
	ldi r25,lo8(112)
	sub r24,r14
	sbc r25,r15
	adiw r28,72-62
	std Y+63,r25
	std Y+62,r24
	sbiw r28,72-62
	adiw r28,79-63
	ldd r25,Y+63
	sbiw r28,79-63
	ldi r24,lo8(1)
	eor r24,r25
	adiw r28,79-63
	std Y+63,r24
	sbiw r28,79-63
.L1507:
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call UpdatePlayerEntrance
	mov r17,r24
	tst r16
	brne .+2
	rjmp .L1729
.L1508:
	lds r24,session+4
	sbrs r24,0
	rjmp .L1509
	adiw r28,72-62
	ldd r18,Y+62
	ldd r19,Y+63
	sbiw r28,72-62
	ldi r24,0
	ldi r25,lo8(112)
	sub r24,r18
	sbc r25,r19
	adiw r28,72-62
	std Y+63,r25
	std Y+62,r24
	sbiw r28,72-62
	adiw r28,79-63
	ldd r25,Y+63
	sbiw r28,79-63
	ldi r24,lo8(1)
	eor r24,r25
	adiw r28,79-63
	std Y+63,r24
	sbiw r28,79-63
.L1509:
	adiw r28,72-62
	ldd r24,Y+62
	ldd r25,Y+63
	sbiw r28,72-62
	sub r24,r14
	sbc r25,r15
	call ActorPixelX
	call AdvanceGroupColumn
.L1495:
	adiw r28,72-62
	ldd r24,Y+62
	ldd r25,Y+63
	sbiw r28,72-62
	sts publishedPlayerX+1,r25
	sts publishedPlayerX,r24
/* #APP */
 ;  1132 "../KungFu.c" 1
	.global KfuGameplayStateReady
KfuGameplayStateReady:
 ;  0 "" 2
/* #NOAPP */
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(3)
	brne .+2
	rjmp .L1612
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	movw r14,r24
.L1573:
	call RestoreBackground
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(3)
	breq .+2
	rjmp .L1613
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	ldd r18,Y+62
	tst r18
	brne .+2
	rjmp .L1614
	adiw r28,64-63
	ldd r18,Y+63
	sbiw r28,64-63
	sbrs r18,2
	rjmp .L1576
	adiw r28,71-63
	ldd r20,Y+63
	sbiw r28,71-63
	ldi r18,lo8(112)
	ldi r19,0
	sub r18,r20
	sbc r19,__zero_reg__
.L1575:
	movw r12,r18
	add r12,r24
	adc r13,r25
.L1574:
	movw r22,r12
	movw r24,r12
	call DrawBackgroundBands
	tst r16
	brne .+2
	rjmp .L1730
.L1578:
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	tst r24
	brne .+2
	rjmp .L1731
.L1579:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(3)
	breq .L1580
	movw r24,r14
	call DrawMothLamps
.L1580:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(3)
	breq .+2
	rjmp .L1732
.L1581:
	ldd r25,Y+62
	tst r25
	brne .+2
	rjmp .L1733
.L1583:
	lds r24,playerFloor
	cpi r24,lo8(4)
	breq .+2
	rjmp .L1734
.L1584:
	movw r22,r14
	movw r24,r28
	adiw r24,1
	call DrawGrippers
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(3)
	brne .+2
	rjmp .L1735
.L1588:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(1)
	breq .+2
	rjmp .L1589
	ldd r22,Y+44
.L1590:
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	call DrawPlayerHealth
	call DrawSessionHud
	tst r6
	breq .L1503
	cpse r17,__zero_reg__
	rjmp .L1503
	lds r24,session+4
	sbrc r24,0
	rjmp .L1620
	ldi r24,lo8(86)
.L1591:
	call WaitAudioVsync
	lds r25,nativeRandom+5
	ldi r24,lo8(1)
	eor r24,r25
	sts nativeRandom+5,r24
	adiw r28,87-63
	ldd r25,Y+63
	sbiw r28,87-63
	ori r25,lo8(32)
	adiw r28,87-63
	std Y+63,r25
	sbiw r28,87-63
	sbrc r24,0
	call ScoreTopTick
.L1592:
	call UpdatePads
	tst r16
	brne .+2
	rjmp .L1736
.L1621:
	ldi r20,lo8(64)
	mov r7,r20
.L1503:
	mov r6,r17
	rjmp .L1490
.L1729:
	adiw r28,81-63
	ldd r24,Y+63
	sbiw r28,81-63
	andi r24,lo8(15)
	cpi r24,lo8(6)
	breq .+2
	rjmp .L1508
	ldi r22,lo8(8)
	ldi r24,lo8(1)
	call AudioRequest
	rjmp .L1508
.L1506:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(3)
	breq .+2
	rjmp .L1510
	adiw r28,67-63
	std Y+63,__zero_reg__
	sbiw r28,67-63
	adiw r28,66-63
	std Y+63,__zero_reg__
	sbiw r28,66-63
	ldd r15,Y+62
	cpse r15,__zero_reg__
	rjmp .L1511
	lds r24,nativeRandom+4
	cpi r24,lo8(16)
	brlo .L1511
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call AdvancePlayerExitHold
.L1511:
	movw r24,r28
	adiw r24,1
	call UpdateStairExit
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(10)
	brne .+2
	rjmp .L1498
	cpse r16,__zero_reg__
	rjmp .L1512
	ldi r19,lo8(1)
	cpse r15,r19
	rjmp .L1513
	ldd r24,Y+62
	cpi r24,lo8(2)
	brne .L1513
	ldi r22,lo8(4)
	ldi r24,lo8(3)
	call AudioRequest
.L1513:
	adiw r28,66-63
	ldd r22,Y+63
	sbiw r28,66-63
	andi r22,lo8(15)
	ldi r24,lo8(1)
	call AudioRequest
	adiw r28,66-63
	ldd r22,Y+63
	sbiw r28,66-63
	swap r22
	andi r22,lo8(15)
	ldi r24,lo8(4)
	call AudioRequest
.L1512:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(2)
	breq .+2
	rjmp .L1726
	cpse r16,__zero_reg__
	rjmp .L1496
	call RestoreBackground
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	adiw r28,64-63
	ldd r18,Y+63
	sbiw r28,64-63
	sbrc r18,2
	rjmp .L1602
	ldi r18,lo8(-112)
	ldi r19,lo8(-1)
	rjmp .L1514
.L1602:
	ldi r18,lo8(112)
	ldi r19,0
.L1514:
	add r24,r18
	adc r25,r19
	movw r22,r24
	call DrawBackgroundBands
	adiw r28,64-63
	ldd r24,Y+63
	sbiw r28,64-63
	ldi r22,0
	bst r24,2
	clr r24
	bld r24,0
	call DrawStairs
	ldi r22,lo8(4)
	ldi r24,0
	call AudioRequest
	rjmp .L1515
.L1510:
	adiw r28,88-63
	ldd r5,Y+63
	sbiw r28,88-63
	adiw r28,86-63
	ldd r17,Y+63
	sbiw r28,86-63
	adiw r28,72-62
	ldd r14,Y+62
	ldd r15,Y+63
	sbiw r28,72-62
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PreparePlayerGameplay
	movw r10,r24
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	tst r24
	brne .+2
	rjmp .L1516
	adiw r28,72-62
	ldd r24,Y+62
	ldd r25,Y+63
	sbiw r28,72-62
	cp r14,r24
	cpc r15,r25
	brne .+2
	rjmp .L1516
	adiw r28,65-63
	ldd r18,Y+63
	sbiw r28,65-63
	cpi r18,lo8(1)
	breq .L1603
	ldi r20,lo8(36)
	ldi r21,0
	rjmp .L1517
.L1603:
	ldi r20,lo8(45)
	ldi r21,0
.L1517:
	ldi r30,lo8(1)
	ldi r31,0
	add r30,r28
	adc r31,r29
	add r20,r30
	adc r21,r31
	movw r26,r30
.L1518:
	cp r26,r20
	cpc r27,r21
	brsh .L1516
	movw r30,r26
	ldd r18,Z+2
	tst r18
	breq .L1519
	ldd r18,Z+6
	mov r30,r18
	ldi r31,0
	subi r30,lo8(-(ranges.2503))
	sbci r31,hi8(-(ranges.2503))
/* #APP */
 ;  99 "../combat.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	ld r18,X+
	ld r19,X
	sbiw r26,1
	sub r18,r14
	sbc r19,r15
	ldi r23,lo8(1)
	cp __zero_reg__,r18
	cpc __zero_reg__,r19
	brlt .L1520
	ldi r23,0
.L1520:
	ldi r22,lo8(1)
	cp r14,r24
	cpc r15,r25
	brlt .L1521
	ldi r22,0
.L1521:
	cpse r23,r22
	rjmp .L1519
	sbrs r19,7
	rjmp .L1522
	neg r19
	neg r18
	sbc r19,__zero_reg__
	rjmp .L1523
.L1522:
	cp r18,__zero_reg__
	cpc r19,__zero_reg__
	breq .L1519
.L1523:
	ldi r22,lo8(16)
	mul r30,r22
	movw r30,r0
	clr __zero_reg__
	cp r30,r18
	cpc r31,r19
	brge .L1524
.L1519:
	adiw r26,9
	rjmp .L1518
.L1524:
	adiw r28,72-62
	std Y+63,r15
	std Y+62,r14
	sbiw r28,72-62
	adiw r28,82-63
	ldd r24,Y+63
	sbiw r28,82-63
	subi r24,lo8(-(-32))
	adiw r28,82-63
	std Y+63,r24
	sbiw r28,82-63
.L1516:
	adiw r28,72-62
	ldd r24,Y+62
	ldd r25,Y+63
	sbiw r28,72-62
	sub r24,r14
	sbc r25,r15
	call ActorPixelX
	call AdvanceGroupColumn
	adiw r28,72-62
	ldd r8,Y+62
	ldd r9,Y+63
	sbiw r28,72-62
	cp r14,r8
	cpc r15,r9
	breq .L1526
	lds r24,playerMomentum
	andi r24,lo8(-16)
	mov r18,r24
	ori r18,lo8(6)
	adiw r28,87-63
	ldd r25,Y+63
	sbiw r28,87-63
	andi r25,lo8(16)
	mov r24,r25
	ldi r25,0
	asr r25
	ror r24
	or r24,r18
	sts playerMomentum,r24
.L1526:
	lds r24,playerFloor
	cpi r24,lo8(4)
	brne .L1527
	tst r5
	breq .L1527
	cp r14,r8
	cpc r15,r9
	brne .L1528
	adiw r28,87-63
	ldd r24,Y+63
	sbiw r28,87-63
	andi r24,lo8(24)
	brne .L1529
.L1528:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(1)
	brne .L1530
	ldd r24,Y+44
	tst r24
	breq .L1604
.L1530:
	cp r8,__zero_reg__
	ldi r24,25
	cpc r9,r24
	brlt .L1605
.L1604:
	ldi r24,0
	rjmp .L1531
.L1605:
	ldi r24,lo8(64)
.L1531:
	ldd r18,Y+61
	mov r25,r18
	andi r25,lo8(63)
	or r25,r24
	std Y+61,r25
	eor r24,r18
	andi r24,lo8(64)
	mov r4,r24
.L1529:
	mov r24,r4
	ldi r25,0
	lsl r24
	rol r25
	or r10,r24
	or r11,r25
.L1527:
	adiw r28,72-62
	std Y+63,r15
	std Y+62,r14
	sbiw r28,72-62
	movw r20,r12
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call CombatFacingMask
	or r12,r24
	or r13,r25
	movw r20,r8
	sub r20,r14
	sbc r21,r15
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call BeginCombat
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call MoveRegulars
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(1)
	brne .L1532
	ldd r24,Y+43
	cpi r24,lo8(12)
	brne .L1532
	ldd r24,Y+50
	tst r24
	breq .L1532
	set
	bld r13,6
.L1532:
	movw r24,r10
	clr r24
	andi r25,48
	cp r24,__zero_reg__
	sbci r25,48
	breq .L1533
	movw r20,r12
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call ReadGrabInput
.L1533:
	call MergeDeferredScore
	movw r18,r10
	ldi r20,0
	ldi r21,0
	movw r22,r12
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call ReadPlayerGameplay
	movw r12,r24
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	tst r24
	breq .L1536
	ori r17,lo8(-128)
	lds r25,session+2
	mov r24,r25
	andi r24,lo8(63)
	ldi r18,lo8(16)
	add r18,r24
	andi r25,lo8(64)
	cpi r18,lo8(52)
	brlo .L1537
	subi r24,lo8(-(-36))
	rjmp .L1538
.L1537:
	mov r24,r18
.L1538:
	or r24,r25
	sts session+2,r24
	cpi r18,lo8(52)
	brlo .L1536
	lds r24,session
	lds r25,session+1
	sbiw r24,0
	breq .L1539
	sbiw r24,1
	sts session+1,r25
	sts session,r24
	cpi r24,-113
	sbci r25,1
	brne .L1536
	ldi r22,lo8(2)
	ldi r24,0
	call AudioRequest
	rjmp .L1536
.L1539:
	adiw r28,88-63
	std Y+63,__zero_reg__
	sbiw r28,88-63
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call StartPlayerDeath
.L1536:
	cpse r5,__zero_reg__
	rjmp .L1540
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	movw r14,r24
.L1540:
	lds r24,playerFloor
	sbrs r24,0
	rjmp .L1541
	lds r24,corridorWorkspace+11
	cpi r24,lo8(-1)
	breq .L1541
	call TickPuffs
.L1541:
	adiw r28,88-63
	ldd r11,Y+63
	sbiw r28,88-63
	cpse r11,__zero_reg__
	rjmp .L1542
	adiw r28,87-63
	ldd r24,Y+63
	sbiw r28,87-63
	sbrc r24,6
	rjmp .L1543
.L1542:
	movw r20,r12
	andi r20,127
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call UpdateCombatState
	tst r11
	breq .L1543
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	cpse r24,__zero_reg__
	rjmp .L1543
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call StartPlayerDeath
.L1543:
; Commit scores from regular strikes after applying the prior collision.
	call CommitGameplayScore
	movw r24,r12
	andi r24,192
	clr r25
	cpi r24,-64
	cpc r25,__zero_reg__
	brne .L1545
	clr r13
	ldd r24,Y+61
	sbrc r24,6
	rjmp .L1606
	ldi r24,0
	ldi r25,lo8(72)
	rjmp .L1546
.L1606:
	ldi r24,0
	ldi r25,lo8(-1)
.L1546:
	or r12,r24
	or r13,r25
.L1545:
	movw r22,r12
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call FinishPlayerGameplay
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	cpse r24,__zero_reg__
	rjmp .L1547
	ldd r24,Y+62
	cpi r24,lo8(7)
	brne .L1547
	call AudioDeathLaugh
.L1547:
	sbrs r17,7
	rjmp .L1549
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	cpi r24,lo8(1)
	brne .L1550
	ldd r24,Y+43
	cpi r24,lo8(4)
	brne .L1550
	ldd r24,Y+39
	tst r24
	breq .L1607
	ldd r24,Y+37
	ldd r25,Y+38
	call ActorPixelX
	rjmp .L1551
.L1607:
	ldi r24,0
	ldi r25,lo8(127)
.L1551:
	movw r22,r24
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call MoveBoomerangs.isra.0.constprop.6
.L1550:
	adiw r28,65-63
	ldd r24,Y+63
	sbiw r28,65-63
	andi r24,lo8(-3)
	cpi r24,lo8(4)
	breq .L1549
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call UpdateKnives
.L1549:
	movw r18,r12
	andi r18,64
	clr r19
	sbrc r12,6
	rjmp .L1556
	mov r24,r17
	mov __tmp_reg__,r17
	lsl r0
	sbc r25,r25
	com r24
	com r25
	sbrc r25,7
	rjmp .L1556
	lds r25,nativeRandom+5
	ldi r24,lo8(1)
	eor r24,r25
	sts nativeRandom+5,r24
	sbrc r24,0
	rjmp .L1556
	lds r24,nativeRandom+4
	cpi r24,lo8(16)
	brsh .L1556
	adiw r28,65-63
	ldd r25,Y+63
	sbiw r28,65-63
	cpi r25,lo8(1)
	brne .L1556
	ldd r25,Y+44
	ldi r20,lo8(-1)
	add r20,r25
	cpi r20,lo8(47)
	brsh .L1556
	subi r25,lo8(-(1))
	std Y+44,r25
	ori r24,lo8(-48)
	sts nativeRandom+4,r24
.L1556:
	sbrs r17,7
	rjmp .L1558
	or r18,r19
	brne .L1558
	lds r24,nativeRandom+5
	sbrc r24,0
	call ScoreTopTick
.L1558:
	adiw r28,86-63
	ldd r18,Y+63
	sbiw r28,86-63
	tst r18
	breq .L1553
	andi r17,lo8(127)
	breq .L1559
	ldi r19,0
	mov r24,r17
	ldi r25,0
	sbiw r24,1
	cp r18,r24
	cpc r19,r25
	breq .L1553
.L1559:
	adiw r28,85-63
	ldd r24,Y+63
	sbiw r28,85-63
	cpi r24,lo8(1)
	breq .L1609
	adiw r28,74-62
	ldd r24,Y+62
	ldd r25,Y+63
	sbiw r28,74-62
	or r24,r25
	brne .L1610
	ldi r22,lo8(2)
	rjmp .L1560
.L1609:
	ldi r22,lo8(32)
	rjmp .L1560
.L1610:
	ldi r22,lo8(1)
.L1560:
	ldi r24,lo8(2)
	call AudioRequest
.L1553:
	adiw r28,66-63
	ldd r22,Y+63
	sbiw r28,66-63
	andi r22,lo8(15)
	ldi r24,lo8(1)
	call AudioRequest
	adiw r28,66-63
	ldd r22,Y+63
	sbiw r28,66-63
	swap r22
	andi r22,lo8(15)
	ldi r24,lo8(4)
	call AudioRequest
	adiw r28,67-63
	ldd r22,Y+63
	sbiw r28,67-63
	andi r22,lo8(127)
	ldi r24,lo8(2)
	call AudioRequest
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	tst r5
	brne .+2
	rjmp .L1561
	cpse r24,__zero_reg__
	rjmp .L1726
	adiw r28,67-63
	ldd r25,Y+63
	sbiw r28,67-63
	sbrs r25,7
	rjmp .L1563
	lds r24,session+4
	subi r24,lo8(-(1))
.L1563:
	call AudioDefeat
	rjmp .L1726
.L1599:
	ldi r17,lo8(1)
	mov r7,__zero_reg__
	rjmp .L1495
.L1612:
	mov r14,__zero_reg__
	mov r15,__zero_reg__
	rjmp .L1573
.L1576:
	adiw r28,71-63
	ldd r18,Y+63
	sbiw r28,71-63
	ldi r19,0
	subi r18,112
	sbc r19,__zero_reg__
	rjmp .L1575
.L1614:
	ldi r18,0
	ldi r19,0
	rjmp .L1575
.L1613:
	movw r12,r14
	rjmp .L1574
.L1730:
	tst r6
	brne .+2
	rjmp .L1578
	ldi r24,lo8(1)
	eor r24,r17
	call DrawRoundBanner
	rjmp .L1578
.L1731:
	lds r24,session+3
	cpi r24,lo8(1)
	breq .+2
	rjmp .L1579
	ldd r24,Y+62
	cpi r24,lo8(16)
	breq .+2
	rjmp .L1579
	ldi r24,lo8(19)
	sts free_tile_index,r24
	rjmp .L1579
.L1732:
	cpi r24,lo8(10)
	brne .L1582
	rjmp .L1581
.L1733:
	cpi r24,lo8(3)
	breq .+2
	rjmp .L1583
	movw r22,r12
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call DrawPlayer
	rjmp .L1583
.L1734:
	ldd r24,Y+62
	tst r24
	brne .+2
	rjmp .L1584
	adiw r28,64-63
	ldd r24,Y+63
	sbiw r28,64-63
	adiw r28,71-63
	ldd r22,Y+63
	sbiw r28,71-63
	bst r24,2
	clr r24
	bld r24,0
	call DrawStairs
	rjmp .L1584
.L1582:
	cpse r17,__zero_reg__
	rjmp .L1585
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	tst r24
	breq .L1616
	adiw r28,72-62
	ldd r24,Y+62
	ldd r25,Y+63
	sbiw r28,72-62
	call ActorPixelX
	sub r24,r14
	sbc r25,r15
	cpi r24,-128
	cpc r25,__zero_reg__
	brne .L1616
	adiw r28,74-62
	ldd r24,Y+62
	ldd r25,Y+63
	sbiw r28,74-62
	or r24,r25
	breq .L1617
	ldi r24,lo8(1)
	adiw r28,91-63
	ldd r25,Y+63
	sbiw r28,91-63
	tst r25
	breq .L1586
.L1616:
	ldi r24,0
	rjmp .L1586
.L1617:
	ldi r24,lo8(1)
.L1586:
	sbrs r24,0
	rjmp .L1585
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call DrawPlayerBackground
	rjmp .L1584
.L1585:
	movw r22,r14
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call DrawPlayer
	rjmp .L1584
.L1735:
	ldd r24,Y+62
	cpi r24,lo8(3)
	breq .+2
	rjmp .L1588
	movw r24,r12
	call RestoreCeilingOcclusion
	rjmp .L1588
.L1589:
	cpi r24,lo8(3)
	breq .L1619
	cpi r24,lo8(10)
	breq .L1619
	ldi r22,lo8(48)
	rjmp .L1590
.L1619:
	ldi r22,0
	rjmp .L1590
.L1620:
	ldi r24,lo8(85)
	rjmp .L1591
.L1736:
	ldi r22,lo8(1)
	ldi r24,0
	call AudioRequest
	rjmp .L1621
.L1496:
	call AudioStop
	ldi r17,0
	rjmp .L1724
.L1502:
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	ldi r25,0
	adiw r24,12
	call WaitEndingFields
	ldi r24,lo8(15)
	ldi r25,0
	call WaitEndingFields
	call ResetNativeRandom
	lds r24,session+4
	sbrc r24,0
	rjmp .L1594
	ldi r24,lo8(1)
	call WaitAudioVsync
.L1594:
	.global KfuFloorAdvance
KfuFloorAdvance:
; Restarts use the regular round's strike phase, including floor one
; after the ending and on a lost life.
	lds r18,turnFlags
	ori r18,8
	sts turnFlags,r18
	lds r24,session+4
	subi r24,lo8(-(1))
	sts session+4,r24
	ldi r24,lo8(session)
	ldi r25,hi8(session)
	call SessionResetTimer
	ldi r24,lo8(1)
	call AudioStartEntrance
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call ResetPlayer
	movw r24,r28
	adiw r24,1
	call ResetCombat
	lds r20,session+4
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call BeginCorridor
/* #APP */
 ;  989 "../KungFu.c" 1
	.global KfuEntranceBegin
KfuEntranceBegin:
 ;  0 "" 2
/* #NOAPP */
	ldi r22,0
	ldi r24,lo8(38)
	call SetRenderingParameters
	ldi r24,lo8(stageTiles)
	ldi r25,hi8(stageTiles)
	call SceneSetTable
	ldi r24,lo8(playerBgTiles)
	ldi r25,hi8(playerBgTiles)
	sts middle_tile_table+1,r25
	sts middle_tile_table,r24
	call DrawHud
	ldi r22,lo8(48)
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	call DrawPlayerHealth
	call RestoreBackground
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	movw r22,r24
	call DrawBackgroundBands
	ldi r24,0
	call DrawRoundBanner
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call PlayerCamera
	movw r22,r24
	movw r24,r28
	subi r24,-72
	sbci r25,-1
	call DrawPlayer
	ldi r22,lo8(-88)
	ldi r24,lo8(38)
	call SetRenderingParameters
/* #APP */
 ;  1000 "../KungFu.c" 1
	.global KfuEntrancePublished
KfuEntrancePublished:
 ;  0 "" 2
/* #NOAPP */
	ldi r17,lo8(1)
	rjmp .L1503
.L1561:
	tst r24
	brne .+2
	rjmp .L1726
	lds r24,session+3
	tst r24
	breq .L1564
	subi r24,lo8(-(-1))
	sts session+3,r24
.L1564:
	lds r24,session+3
	tst r24
	breq .L1565
	ldi r24,lo8(session)
	ldi r25,hi8(session)
	call SessionResetTimer
	ldi r24,lo8(1)
	call SwitchTurn
.L1566:
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	ldi r25,0
	adiw r24,12
	call WaitEndingFields
	ldi r24,lo8(15)
	ldi r25,0
	call WaitEndingFields
	call ResetNativeRandom
	lds r24,session+4
	sbrs r24,0
	rjmp .L1572
	ldi r24,lo8(1)
	call WaitAudioVsync
.L1572:
	.global KfuRetryEntranceBegin
KfuRetryEntranceBegin:
	lds r18,turnFlags
	ori r18,8
	sts turnFlags,r18
	ldi r24,lo8(1)
	call AudioStartEntrance
	lds r20,session+4
	movw r22,r28
	subi r22,-72
	sbci r23,-1
	movw r24,r28
	adiw r24,1
	call BeginCorridor
	lds r24,turnFlags
	sbrs r24,1
	rjmp .L1611
	call DrawHud
	ldi r22,lo8(48)
	adiw r28,88-63
	ldd r24,Y+63
	sbiw r28,88-63
	call DrawPlayerHealth
.L1611:
	ldi r17,lo8(1)
	rjmp .L1495
.L1726:
	ldi r17,0
	rjmp .L1495
.L1565:
	lds r24,session+4
	sts playerFloor,r24
	ldi r24,0
	call SwitchTurn
	mov r17,r24
	ldi r22,0
	movw r24,r14
	call DrawGameOver
	ldi r22,lo8(16)
	ldi r24,0
	call AudioRequest
	clr r12
	inc r12
	mov r13,__zero_reg__
.L1596:
	ldi r24,lo8(1)
	call WaitAudioVsync
	call UpdatePads
	ldi r19,1
	cp r12,r19
	cpc r13,__zero_reg__
	brne .L1567
	ldi r22,lo8(1)
	movw r24,r14
	call DrawGameOver
	tst r17
	breq .L1571
.L1568:
	ldi r18,-1
	sub r12,r18
	sbc r13,r18
	rjmp .L1596
.L1567:
	cpse r17,__zero_reg__
	rjmp .L1570
.L1571:
	ldi r24,lo8(8)
	ldi r25,0
	call Pressed
	cpse r24,__zero_reg__
	rjmp .L1569
.L1570:
	ldi r22,-116
	cp r12,r22
	ldi r22,1
	cpc r13,r22
	brne .L1568
.L1569:
	ldi r24,lo8(1)
	call SwitchTurn
	mov r17,r24
	cpse r24,__zero_reg__
	rjmp .L1566
	ldi r24,0
	call SetVRAM
	ldi r22,lo8(-39)
	ldi r24,0
	call FillRamTile
	ldi r24,lo8(23)
	call WaitAudioVsync
	ldi r22,0
	ldi r24,0
	call FillRamTile
	ldi r24,lo8(2)
	call WaitAudioVsync
	call AudioStop
	rjmp .L1724
.L1500:
	lds r24,nativeRandom+4
	andi r24,lo8(15)
	ldi r25,0
	adiw r24,23
	call WaitEndingFields
	ldi r24,lo8(15)
	ldi r25,0
	call WaitEndingFields
	call ResetNativeRandom
	rjmp .L1594
.L1724:
	mov r24,r17
/* epilogue start */
	ldi r18,46
1:	pop r0
	pop r0
	dec r18
	brne 1b
	pop r0
	ret
	.size	DrawLevel, .-DrawLevel
	.section	.text.startup.main,"ax",@progbits
.global	main
	.type	main, @function
main:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	ldi r24,lo8(-31)
	ldi r25,lo8(-84)
	call GetPrngNumber
	ldi r24,lo8(titleTiles)
	ldi r25,hi8(titleTiles)
	call SceneSetTable
	call AudioStop
.L1740:
	ldi r22,0
	ldi r24,lo8(38)
	call SetRenderingParameters
	call VoiceInit
	mov r28,r24
	call ScenePaletteReset
	ldi r24,0
	call SetVRAM
	ldi r22,0
	ldi r24,0
	call FillRamTile
	ldi r22,lo8(-80)
	ldi r24,lo8(38)
	call SetRenderingParameters
	tst r28
	breq .L1738
	ldi r28,lo8(1)
	rjmp .L1742
.L1738:
	call DrawAssetError
.L1741:
	ldi r24,lo8(1)
	call WaitAudioVsync
	call UpdatePads
	ldi r24,lo8(8)
	ldi r25,0
	call Pressed
	tst r24
	breq .L1741
	rjmp .L1740
.L1746:
	lds r24,turnFlags
	andi r24,lo8(2)
	lds r25,gameB
	or r24,r25
	sts gameSelection,r24
	ldi r24,0
	call DrawLevel
	clr r28
.L1742:
	ldi r22,lo8(-80)
	ldi r24,lo8(38)
	call SetRenderingParameters
	mov r24,r28
	call Title
	call DrawLevel
	ldi r28,0
	tst r24
	breq .L1742
	rjmp .L1746
	.size	main, .-main
	.section	.progmem.data.ranges.2503,"a",@progbits
	.type	ranges.2503, @object
	.size	ranges.2503, 18
ranges.2503:
	.byte	0,8,8,0,8,0,0,0,0,0,0,10,13,0,0,13
	.byte	18,0
	.section	.progmem.data.waits.3225,"a",@progbits
	.type	waits.3225, @object
	.size	waits.3225, 8
waits.3225:
	.byte	7,6,6,5,5,4,4,3
	.section	.progmem.data.horizontal.2912,"a",@progbits
	.type	horizontal.2912, @object
	.size	horizontal.2912, 3
horizontal.2912:
	.byte	0,35,40
	.section	.progmem.data.vertical.2913,"a",@progbits
	.type	vertical.2913, @object
	.size	vertical.2913, 3
vertical.2913:
	.byte	18,49,49
	.section	.progmem.data.tops.2634,"a",@progbits
	.type	tops.2634, @object
	.size	tops.2634, 11
tops.2634:
	.byte	-113,-118,-122,-126,124,127,-126,-122,-118,-113,-78
	.section	.progmem.data.bottoms.2635,"a",@progbits
	.type	bottoms.2635, @object
	.size	bottoms.2635, 11
bottoms.2635:
	.byte	-78,-81,-84,-88,-96,-92,-88,-84,-81,-78,4
	.section	.progmem.data.fractions.2899,"a",@progbits
	.type	fractions.2899, @object
	.size	fractions.2899, 4
fractions.2899:
	.byte	0,33,76,-26
	.section	.progmem.data.integers.2900,"a",@progbits
	.type	integers.2900, @object
	.size	integers.2900, 10
integers.2900:
	.byte	0,1,2,3,4,0,-1,-2,-3,-4
	.section	.progmem.data.delays.2871,"a",@progbits
	.type	delays.2871, @object
	.size	delays.2871, 6
delays.2871:
	.byte	0,2,2,2,12,3
	.section	.progmem.data.recovery.2773,"a",@progbits
	.type	recovery.2773, @object
	.size	recovery.2773, 6
recovery.2773:
	.byte	8,6,5,8,7,5
	.section	.progmem.data.thresholds.2049,"a",@progbits
	.type	thresholds.2049, @object
	.size	thresholds.2049, 32
thresholds.2049:
	.byte	-128,-1,-103,-1,-103,-1,-103,-1,-88,-1,-88,-1,-128,-1,84,-1
	.byte	-90,-52,-90,-52,-103,-52,-128,-88,84,-88,84,-88,84,-88,84,-88
	.section	.progmem.data.windup.2736,"a",@progbits
	.type	windup.2736, @object
	.size	windup.2736, 16
windup.2736:
	.byte	14,16,24,19,13,15,21,19,19,20,22,21,16,17,19,18
	.section	.progmem.data.wait.2789,"a",@progbits
	.type	wait.2789, @object
	.size	wait.2789, 4
wait.2789:
	.byte	3,5,6,3
	.section	.progmem.data.thresholds.2302,"a",@progbits
	.type	thresholds.2302, @object
	.size	thresholds.2302, 16
thresholds.2302:
	.byte	102,-103,-26,0,76,-106,-29,0,51,102,-77,0,26,52,-102,0
	.section	.progmem.data.poses.2317,"a",@progbits
	.type	poses.2317, @object
	.size	poses.2317, 20
poses.2317:
	.byte	2,3,3,3,2,2,3,3,5,4,4,5,5,5,4,4
	.byte	5,5,3,2
	.section	.progmem.data.waits.3000,"a",@progbits
	.type	waits.3000, @object
	.size	waits.3000, 4
waits.3000:
	.byte	10,11,9,10
	.section	.progmem.data.moving.2999,"a",@progbits
	.type	moving.2999, @object
	.size	moving.2999, 16
moving.2999:
	.byte	96,72,48,72,96,120,-112,72,-112,24,80,72,96,120,0,48
	.section	.progmem.data.stationary.2998,"a",@progbits
	.type	stationary.2998, @object
	.size	stationary.2998, 16
stationary.2998:
	.byte	72,48,24,48,24,48,48,24,24,48,48,24,48,24,48,72
	.section	.progmem.data.kinds.2997,"a",@progbits
	.type	kinds.2997, @object
	.size	kinds.2997, 16
kinds.2997:
	.byte	6,8,7,6,8,6,8,7,6,8,6,8,7,6,8,6
	.section	.progmem.data.curve.2328,"a",@progbits
	.type	curve.2328, @object
	.size	curve.2328, 18
curve.2328:
	.byte	0,1,2,3,5,5,3,2,1,0,0,0,1,2,2,1
	.byte	0,0
	.section	.progmem.data.fraction.2698,"a",@progbits
	.type	fraction.2698, @object
	.size	fraction.2698, 4
fraction.2698:
	.byte	32,96,0,-128
	.section	.text.DragonHidden.isra.1,"ax",@progbits
	.type	DragonHidden.isra.1, @function
DragonHidden.isra.1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	andi r22,lo8(7)
	cpi r22,lo8(5)
	brne .L1748
	ldi r25,lo8(1)
	cpi r24,lo8(4)
	brsh .L1749
	ldi r25,0
.L1749:
	mov r24,r25
	rjmp .L1750
.L1748:
	cpi r22,lo8(6)
	brne .L1752
	ldi r25,lo8(-1)
	add r25,r24
	ldi r24,lo8(1)
	cpi r25,lo8(4)
	brlo .L1750
.L1752:
	ldi r24,0
.L1750:
	andi r24,lo8(1)
	ret
	.size	DragonHidden.isra.1, .-DragonHidden.isra.1
	.section	.text.UpdateGripDrain.isra.2,"ax",@progbits
	.type	UpdateGripDrain.isra.2, @function
UpdateGripDrain.isra.2:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r26,r24
	movw r28,r22
	ld r24,X
	tst r24
	breq .L1754
	subi r24,lo8(-(-1))
	st X,r24
.L1754:
	ld r24,X
	cpse r24,__zero_reg__
	rjmp .L1753
	ldd r24,Y+19
	tst r24
	breq .L1753
	ldd r25,Y+16
	tst r25
	breq .L1753
; Both group pacing and grip drain use NES $6b. Knife damage uses $53.
	lds r25,turnFlags
	sbrc r25,2
	rjmp .L1759
	lds r25,gameB
	cpse r25,__zero_reg__
	rjmp .L1759
	ldi r30,0
	ldi r31,0
	rjmp .L1758
.L1759:
	ldi r30,lo8(4)
	ldi r31,0
.L1758:
	add r30,r24
	adc r31,__zero_reg__
	subi r30,lo8(-(waits.3225-1))
	sbci r31,hi8(-(waits.3225-1))
/* #APP */
 ;  825 "../combat.h" 1
	lpm r30, Z
	
 ;  0 "" 2
/* #NOAPP */
	st X,r30
	ldi r22,lo8(1)
	movw r24,r28
	call SubtractPlayerHealth
	ldd r24,Y+16
	tst r24
	breq .L1753
	ldd r24,Y+2
	ldd r25,Y+3
	or r24,r25
	breq .L1753
	movw r24,r28
	call ReactToPlayerHit
.L1753:
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	UpdateGripDrain.isra.2, .-UpdateGripDrain.isra.2
	.section	.text.BoomerangPose.isra.3,"ax",@progbits
	.type	BoomerangPose.isra.3, @function
BoomerangPose.isra.3:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	cpi r22,lo8(3)
	brsh .L1777
	mov r25,r22
	lsl r25
	lsl r25
	add r22,r25
	rjmp .L1776
.L1777:
	ldi r22,lo8(15)
.L1776:
	ldi r25,0
	add r24,r22
	adc r25,__zero_reg__
	subi r24,-40
	sbci r25,-3
	jmp ReadRuleByte
	.size	BoomerangPose.isra.3, .-BoomerangPose.isra.3
	.section	.text.DrawPuff.constprop.4,"ax",@progbits
	.type	DrawPuff.constprop.4, @function
DrawPuff.constprop.4:
	push r28
	push r29
/* prologue: function */
/* frame size = 0 */
/* stack size = 2 */
.L__stack_usage = 2
	movw r28,r24
	ldi r18,lo8(120)
	ldi r19,0
	movw r20,r24
	ldi r22,lo8(-58)
	ldi r24,lo8(-63)
	call BlitSpriteRaw
	movw r20,r28
	subi r20,8
	sbc r21,__zero_reg__
	ldi r18,lo8(120)
	ldi r19,0
	ldi r22,lo8(-58)
	ldi r24,lo8(-64)
	call BlitSpriteRaw
/* epilogue start */
	pop r29
	pop r28
	ret
	.size	DrawPuff.constprop.4, .-DrawPuff.constprop.4
	.section	.text.TitleSetTile.constprop.5,"ax",@progbits
	.type	TitleSetTile.constprop.5, @function
TitleSetTile.constprop.5:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	mov r20,r22
	ldi r18,lo8(1)
	mov r22,r24
	ldi r24,lo8(7)
	jmp MenuSetTile
	.size	TitleSetTile.constprop.5, .-TitleSetTile.constprop.5
	.section	.text.MoveBoomerangs.isra.0.constprop.6,"ax",@progbits
	.type	MoveBoomerangs.isra.0.constprop.6, @function
MoveBoomerangs.isra.0.constprop.6:
	KFU_SAVE_ZERO 8
1:
/* prologue: function */
/* frame size = 0 */
/* stack size = 8 */
.L__stack_usage = 8
	movw r14,r24
	movw r12,r22
	ldi r28,0
	ldi r29,0
.L1782:
	movw r24,r14
	call PlayerCamera
	movw r16,r24
	lds r18,nativeRandom+7
	lds r20,nativeBoomFastClock
	movw r22,r12
	movw r24,r28
	subi r24,lo8(-(floorTwoWorkspace+10))
	sbci r25,hi8(-(floorTwoWorkspace+10))
	call StepBoomerang
	cpse r24,__zero_reg__
	sts nativeBoomFastClock,r24
.L1781:
	sbiw r28,10
	cpi r28,-20
	ldi r24,-1
	cpc r29,r24
	brne .L1782
/* epilogue start */
	jmp KfuRestoreZero8
	.size	MoveBoomerangs.isra.0.constprop.6, .-MoveBoomerangs.isra.0.constprop.6
	.ident	"GCC: (GNU) 5.4.0"
.global __do_copy_data
.global __do_clear_bss
