	.section	.text.DifficultyBand,"ax",@progbits
	.type	DifficultyBand, @function
DifficultyBand:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  4 "../difficulty_band_avr.h" 1
	lds r24,dragonCount
	cpi r24,3
	brlo .Ldb_return
	ldi r24,3
	.Ldb_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	DifficultyBand, .-DifficultyBand
	.section	.text.BossAttackKind,"ax",@progbits
	.type	BossAttackKind, @function
BossAttackKind:
; ReadRuleByte (including its guarded SPI path) preserves r20:r21.
; Keep the random byte and byte-sized table index there, with no spills.
	mov r20,r24
	mov r21,r22
	tst r21
	breq .Lbak_base
	dec r21
	lsl r21
	lsl r21
	lsl r21
.Lbak_base:
	call DifficultyBand
	lsl r24
	add r21,r24
	mov r24,r21
	clr r25
	call ReadRuleByte
	cp r20,r24
	brlo .Lbak_two
	mov r24,r21
	inc r24
	call ReadRuleByte
	cp r20,r24
	brlo .Lbak_three
	cpi r20,255
	breq .Lbak_three
	ldi r24,4
	ret
.Lbak_two:
	ldi r24,2
	ret
.Lbak_three:
	ldi r24,3
	ret
	.size	BossAttackKind, .-BossAttackKind
	.section	.text.BossWait,"ax",@progbits
	.type	BossWait, @function
BossWait:
; DifficultyBand only writes r24. Form the byte-sized index in volatile
; registers, then return straight through the guarded rule reader.
	andi r24,3
	add r22,r24
	mov r20,r22
	call DifficultyBand
	lsl r24
	lsl r24
	add r24,r20
	clr r25
	jmp ReadRuleByte
	.size	BossWait, .-BossWait
	.section	.progmem.data.playerJumpTicks,"a",@progbits
	.type	playerJumpTicks, @object
	.size	playerJumpTicks, 11
playerJumpTicks:
	.byte	1,2,2,3,3,12,3,2,2,2,2
	.section	.progmem.data.playerJumpY,"a",@progbits
	.type	playerJumpY, @object
	.size	playerJumpY, 11
playerJumpY:
	.byte	-121,-124,124,120,116,108,112,116,120,124,-124
	.comm	playerMomentum,1,1
	.comm	priorStrike,1,1
	.section	.bss.playerFloor,"aw",@nobits
	.type	playerFloor, @object
	.size	playerFloor, 1
playerFloor:
	.zero	1
	.section	.bss.publishedPlayerX,"aw",@nobits
	.type	publishedPlayerX, @object
	.size	publishedPlayerX, 2
publishedPlayerX:
	.zero	2
	.section	.text.ResetPlayer,"ax",@progbits
	.type	ResetPlayer, @function
ResetPlayer:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldi r24,lo8(20)
	movw r26,r30
	0:
	st X+,__zero_reg__
	dec r24
	brne 0b
	sts playerFloor,__zero_reg__
	sts playerMomentum,__zero_reg__
	sts priorStrike,__zero_reg__
	ldi r24,0
	ldi r25,lo8(108)
	std Z+1,r25
	st Z,r24
	ldi r24,lo8(48)
	std Z+16,r24
	ret
	.size	ResetPlayer, .-ResetPlayer
	.section	.text.ActorPixelX,"ax",@progbits
	.type	ActorPixelX, @function
ActorPixelX:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  92 "../player.h" 1
	sbrc r25,7
	adiw r24,15
	swap r24
	andi r24,15
	swap r25
	eor r24,r25
	andi r25,15
	eor r24,r25
	sbrc r25,3
	ori r25,240
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	ActorPixelX, .-ActorPixelX
	.section	.text.PlayerCameraAt,"ax",@progbits
	.type	PlayerCameraAt, @function
PlayerCameraAt:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  98 "../player.h" 1
	call ActorPixelX
	lds r18,playerFloor
	ldi r20,64
	sbrc r18,0
	ldi r20,0
	clr r21
	subi r24,128
	sbci r25,0
	cp r24,r20
	cpc r25,r21
	brlt 1f
	subi r20,lo8(-1472)
	sbci r21,hi8(-1472)
	cp r20,r24
	cpc r21,r25
	brge 2f
1: movw r24,r20
2: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	PlayerCameraAt, .-PlayerCameraAt
	.section	.text.PlayerCamera,"ax",@progbits
	.type	PlayerCamera, @function
PlayerCamera:
/* prologue: function */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
	movw r30,r24
	ldd r18,Z+16
	tst r18
	breq .L17
	ld r24,Z
	ldd r25,Z+1
	jmp PlayerCameraAt
.L17:
	movw r30,r24
	ldd r24,Z+4
	ldd r25,Z+5
	ret
	.size	PlayerCamera, .-PlayerCamera
	.section	.text.StartPlayerDeath,"ax",@progbits
	.type	StartPlayerDeath, @function
StartPlayerDeath:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  7 "../start_player_death_avr.h" 1
	push r28
	push r29
	movw r28,r24
	ld r24,Y
	ldd r25,Y+1
	call PlayerCameraAt
	std Y+4,r24
	std Y+5,r25
	ld r18,Y
	ldd r19,Y+1
	ldd r20,Y+7
	tst r20
	brne 99f
rjmp .Lsd_right
99:
	subi r18,64
	sbci r19,0
	rjmp .Lsd_position
	.Lsd_right: subi r18,lo8(-64)
	sbci r19,hi8(-64)
	.Lsd_position: st Y,r18
	std Y+1,r19
	ldd r18,Y+2
	ldd r19,Y+3
	subi r18,128
	sbci r19,0
	std Y+2,r18
	std Y+3,r19
	std Y+11,__zero_reg__
	std Y+13,__zero_reg__
	std Y+14,__zero_reg__
	std Y+19,__zero_reg__
	std Y+9,__zero_reg__
	pop r29
	pop r28
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	StartPlayerDeath, .-StartPlayerDeath
	.section	.text.StepPlayerDeath,"ax",@progbits
	.type	StepPlayerDeath, @function
StepPlayerDeath:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  6 "../step_player_death_avr.h" 1
	movw r26,r24
	movw r30,r24
	ldd r20,Z+2
	ldd r21,Z+3
	ldi r18,lo8(-1295)
	ldi r19,hi8(-1295)
	cp r20,r18
	cpc r21,r19
	brge 99f
rjmp .Lpd_return
99:
	ldd r18,Z+11
	cpi r18,23
	brlo 99f
rjmp .Lpd_index
99:
	inc r18
	std Z+11,r18
	.Lpd_index: ldi r30,lo8(playerDeathDeltas)
	ldi r31,hi8(playerDeathDeltas)
	add r30,r18
	adc r31,__zero_reg__
	lpm r18,Z
	clr r19
	sbrc r18,7
	ser r19
	lsl r18
	rol r19
	lsl r18
	rol r19
	lsl r18
	rol r19
	lsl r18
	rol r19
	sub r20,r18
	sbc r21,r19
	movw r30,r26
	std Z+2,r20
	std Z+3,r21
	.Lpd_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	StepPlayerDeath, .-StepPlayerDeath
	.section	.text.LoadPlayerJumpStep,"ax",@progbits
	.type	LoadPlayerJumpStep, @function
LoadPlayerJumpStep:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  6 "../load_player_jump_avr.h" 1
	movw r26,r24
	movw r30,r24
	ldd r20,Z+2
	ldd r21,Z+3
	ldd r18,Z+11
	ldi r30,lo8(playerJumpY)
	ldi r31,hi8(playerJumpY)
	add r30,r18
	adc r31,__zero_reg__
	lpm r19,Z
	ldi r22,135
	clr r23
	sub r22,r19
	sbc r23,__zero_reg__
	lsl r22
	rol r23
	lsl r22
	rol r23
	lsl r22
	rol r23
	lsl r22
	rol r23
	movw r30,r26
	std Z+2,r22
	std Z+3,r23
	cpi r18,5
	breq 99f
rjmp .Llj_velocity
99:
	clr r20
	clr r21
	rjmp .Llj_store
	.Llj_velocity: sub r20,r22
	sbc r21,r23
	.Llj_store: std Z+4,r20
	std Z+5,r21
	ldi r30,lo8(playerJumpTicks)
	ldi r31,hi8(playerJumpTicks)
	add r30,r18
	adc r31,__zero_reg__
	lpm r24,Z
	movw r30,r26
	std Z+12,r24
	tst r18
	brne 99f
rjmp .Llj_landed
99:
	dec r18
	std Z+11,r18
	clr r24
	rjmp .Llj_return
	.Llj_landed: std Z+2,__zero_reg__
	std Z+3,__zero_reg__
	std Z+4,__zero_reg__
	std Z+5,__zero_reg__
	std Z+6,__zero_reg__
	ldi r24,1
	.Llj_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	LoadPlayerJumpStep, .-LoadPlayerJumpStep
	.section	.text.SubtractPlayerHealth,"ax",@progbits
	.type	SubtractPlayerHealth, @function
SubtractPlayerHealth:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  6 "../subtract_player_health_avr.h" 1
	lds r18,playerMomentum
	andi r18,15
	sts playerMomentum,r18
	movw r30,r24
	ldd r18,Z+16
	tst r18
	breq .Lsh_return
	andi r18,127
	sub r18,r22
	brmi .Lsh_dead
	tst r18
	brne .Lsh_store
	ldi r18,128
	rjmp .Lsh_store
	.Lsh_dead: clr r18
	.Lsh_store: std Z+16,r18
	.Lsh_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	SubtractPlayerHealth, .-SubtractPlayerHealth
	.section	.text.PlayerDamageAmount,"ax",@progbits
	.type	PlayerDamageAmount, @function
PlayerDamageAmount:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  7 "../player_damage_amount_avr.h" 1
	lds r18,gameB
	tst r18
	breq .Lda_return
	clr r25
	subi r24,lo8(-485)
	sbci r25,hi8(-485)
	call ReadRuleByte
	.Lda_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	PlayerDamageAmount, .-PlayerDamageAmount
	.section	.text.ApplyPlayerDamage,"ax",@progbits
	.type	ApplyPlayerDamage, @function
ApplyPlayerDamage:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  7 "../apply_player_damage_avr.h" 1
	push r28
	push r29
	movw r28,r24
	call SubtractPlayerHealth
	ldi r18,45
	std Y+18,r18
	pop r29
	pop r28
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	ApplyPlayerDamage, .-ApplyPlayerDamage
	.section	.text.DamagePlayer,"ax",@progbits
	.type	DamagePlayer, @function
DamagePlayer:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  8 "../damage_player_avr.h" 1
	push r28
	push r29
	movw r28,r24
	mov r24,r22
	call PlayerDamageAmount
	mov r22,r24
	movw r24,r28
	call ApplyPlayerDamage
	pop r29
	pop r28
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	DamagePlayer, .-DamagePlayer
	.section	.progmem.data.kfuHitRedirectSteps,"a",@progbits
	.type	kfuHitRedirectSteps, @object
	.size	kfuHitRedirectSteps, 6
kfuHitRedirectSteps:
	.byte	4,4,4,3,2,0
	.section	.text.RedirectPlayerHit,"ax",@progbits
	.type	RedirectPlayerHit, @function
RedirectPlayerHit:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  7 "../redirect_player_hit_avr.h" 1
	movw r26,r24
	movw r30,r24
	ldd r18,Z+11
	cpi r18,4
	brsh 99f
rjmp .Lrh_return
99:
	ldd r19,Z+13
	tst r19
	brne 99f
rjmp .Lrh_clamp
99:
	ldi r18,4
	.Lrh_clamp: cpi r18,10
	brsh 99f
rjmp .Lrh_table
99:
	ldi r18,9
	.Lrh_table: subi r18,4
	ldi r30,lo8(kfuHitRedirectSteps)
	ldi r31,hi8(kfuHitRedirectSteps)
	add r30,r18
	adc r31,__zero_reg__
	lpm r18,Z
	movw r30,r26
	std Z+11,r18
	std Z+12,__zero_reg__
	.Lrh_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	RedirectPlayerHit, .-RedirectPlayerHit
	.section	.text.ReactToPlayerHit,"ax",@progbits
	.type	ReactToPlayerHit, @function
ReactToPlayerHit:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  8 "../react_player_hit_avr.h" 1
	push r28
	push r29
	movw r28,r24
	ldd r18,Y+16
	tst r18
	brne 99f
rjmp .Lrp_return
99:
	ldi r18,16
	ldd r19,Y+8
	tst r19
	brne 99f
rjmp .Lrp_pose
99:
	clr r18
	.Lrp_pose: std Y+9,r18
	std Y+6,__zero_reg__
	ldd r18,Y+2
	ldd r19,Y+3
	or r18,r19
	breq 99f
rjmp .Lrp_air
99:
	ldd r18,Y+11
	cpi r18,10
	breq 99f
rjmp .Lrp_ground
99:
	.Lrp_air: ldd r18,Y+12
	tst r18
	brne 99f
rjmp .Lrp_redirect
99:
	dec r18
	std Y+12,r18
	.Lrp_redirect: movw r24,r28
	call RedirectPlayerHit
	ldd r18,Y+12
	tst r18
	breq 99f
rjmp .Lrp_clear_hurt
99:
	ldd r18,Y+13
	tst r18
	brne 99f
rjmp .Lrp_load
99:
	ldi r18,3
	std Y+11,r18
	std Y+12,r18
	std Y+4,__zero_reg__
	std Y+5,__zero_reg__
	rjmp .Lrp_clear_hurt
	.Lrp_load: movw r24,r28
	call LoadPlayerJumpStep
	tst r24
	brne 99f
rjmp .Lrp_clear_hurt
99:
	ldi r18,34
	std Y+9,r18
	ldi r18,2
	std Y+12,r18
	.Lrp_clear_hurt: std Y+17,__zero_reg__
	rjmp .Lrp_commit
	.Lrp_ground: ldi r18,10
	std Y+17,r18
	.Lrp_commit: std Y+13,__zero_reg__
	std Y+14,__zero_reg__
	ldd r18,Y+15
	ori r18,64
	std Y+15,r18
	.Lrp_return:
	pop r29
	pop r28
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	ReactToPlayerHit, .-ReactToPlayerHit
	.section	.text.TickPlayerClock,"ax",@progbits
	.type	TickPlayerClock, @function
TickPlayerClock:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  6 "../tick_player_clock_avr.h" 1
	movw r30,r24
	ldd r18,Z+9
	mov r19,r18
	andi r19,15
	brne 99f
rjmp .Ltc_hurt
99:
	dec r18
	std Z+9,r18
	.Ltc_hurt: ldd r18,Z+17
	tst r18
	brne 99f
rjmp .Ltc_grace
99:
	dec r18
	std Z+17,r18
	.Ltc_grace: ldd r18,Z+18
	tst r18
	brne 99f
rjmp .Ltc_return
99:
	dec r18
	std Z+18,r18
	.Ltc_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	TickPlayerClock, .-TickPlayerClock
	.section	.text.BeginPlayerStep,"ax",@progbits
	.type	BeginPlayerStep, @function
BeginPlayerStep:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  19 "../begin_player_step_avr.h" 1
	push r8
	push r9
	push r10
	push r11
	push r12
	push r13
	push r16
	push r28
	push r29
	movw r28,r24
	movw r8,r22
	mov r16,r18
	andi r16,1
	ldd r18,Y+15
	mov r19,r18
	lsr r19
	lsr r19
	lsr r19
	andi r19,3
	mov r10,r19
	sbrc r16,0
	rjmp .Lbp_poll
	sbrc r18,5
	rjmp .Lbp_prior
	.Lbp_poll: ori r16,2
	.Lbp_prior: ldd r19,Y+14
	tst r19
	brne 99f
rjmp .Lbp_stance
99:
	ori r16,4
	.Lbp_stance: ldd r20,Y+8
	tst r20
	brne 99f
rjmp .Lbp_recovery
99:
	ori r16,8
	.Lbp_recovery: ldd r20,Y+13
	tst r20
	brne 99f
rjmp .Lbp_buttons
99:
	cpi r19,13
	brlo 99f
rjmp .Lbp_buttons
99:
	ldd r20,Y+2
	ldd r21,Y+3
	or r20,r21
	breq 99f
rjmp .Lbp_buttons
99:
	ori r16,16
	.Lbp_buttons: mov r19,r9
	andi r19,1
	bst r8,0
	bld r19,1
	mov r11,r19
	ori r19,4
	and r18,r19
	std Y+15,r18
	ldd r18,Y+16
	tst r18
	breq 99f
rjmp .Lbp_alive
99:
	std Y+15,r11
	std Y+13,__zero_reg__
	std Y+14,__zero_reg__
	std Y+9,__zero_reg__
	movw r24,r28
	call StepPlayerDeath
	rjmp .Lbp_stopped
	.Lbp_alive: ldd r18,Y+17
	tst r18
	brne 99f
rjmp .Lbp_face
99:
	ldd r18,Y+19
	tst r18
	brne 99f
rjmp .Lbp_stopped
99:
	.Lbp_face: sbrs r16,1
	rjmp .Lbp_up
	ldd r18,Y+2
	ldd r19,Y+3
	ldd r20,Y+4
	ldd r21,Y+5
	or r18,r19
	or r18,r20
	or r18,r21
	breq 99f
rjmp .Lbp_up
99:
	sbrc r9,7
	rjmp .Lbp_up
	sbrs r9,6
	rjmp .Lbp_face_input
	sbrs r16,2
	rjmp .Lbp_up
	.Lbp_face_input: sbrc r8,6
	std Y+7,__zero_reg__
	sbrs r8,7
	rjmp .Lbp_up
	ldi r18,1
	std Y+7,r18
	.Lbp_up: clr r13
	sbrs r8,4
	rjmp .Lbp_grab
	ldi r18,4
	mov r13,r18
	.Lbp_grab: ldd r18,Y+19
	tst r18
	brne 99f
rjmp .Lbp_direction
99:
	mov r18,r8
	andi r18,32
	mov r8,r18
	clr r9
	std Y+6,__zero_reg__
	.Lbp_direction: clr r12
	sbrs r16,1
	rjmp .Lbp_pending
	sbrc r9,6
	rjmp .Lbp_pending
	sbrs r8,6
	rjmp .Lbp_right
	ldi r18,255
	mov r12,r18
	.Lbp_right: sbrs r8,7
	rjmp .Lbp_air
	ldi r18,1
	mov r12,r18
	rjmp .Lbp_air
	.Lbp_pending: mov r18,r10
	cpi r18,1
	brne 99f
rjmp .Lbp_pending_right
99:
	cpi r18,2
	breq 99f
rjmp .Lbp_air
99:
	ldi r18,255
	mov r12,r18
	rjmp .Lbp_air
	.Lbp_pending_right: ldi r18,1
	mov r12,r18
	.Lbp_air: ldd r18,Y+2
	ldd r19,Y+3
	cp __zero_reg__,r18
	cpc __zero_reg__,r19
	brge 99f
rjmp .Lbp_set_air
99:
	ldd r18,Y+4
	ldd r19,Y+5
	or r18,r19
	brne 99f
rjmp .Lbp_ground_stance
99:
	.Lbp_set_air: ori r16,32
	std Y+8,__zero_reg__
	rjmp .Lbp_stance_change
	.Lbp_ground_stance: sbrs r16,1
	rjmp .Lbp_stance_change
	sbrs r16,2
	rjmp .Lbp_poll_down
	sbrs r16,4
	rjmp .Lbp_stance_change
	sbrc r16,3
	rjmp .Lbp_stance_change
	.Lbp_poll_down: clr r18
	sbrc r8,5
	ldi r18,1
	std Y+8,r18
	.Lbp_stance_change: ldd r18,Y+8
	clr r19
	sbrc r16,3
	inc r19
	cp r18,r19
	brne 99f
rjmp .Lbp_jump_gate
99:
	ori r16,64
	sbrs r16,2
	rjmp .Lbp_jump_gate
	std Y+13,__zero_reg__
	std Y+14,__zero_reg__
	.Lbp_jump_gate: sbrs r16,1
	rjmp .Lbp_chain
	sbrc r16,5
	rjmp .Lbp_chain
	ldd r18,Y+14
	tst r18
	brne 99f
rjmp .Lbp_jump_poll
99:
	sbrs r16,4
	rjmp .Lbp_chain
	.Lbp_jump_poll: clr r20
	tst r13
	brne 99f
rjmp .Lbp_jump_latch
99:
	ldd r18,Y+15
	sbrc r18,2
	rjmp .Lbp_jump_latch
	ldd r18,Y+19
	tst r18
	breq 99f
rjmp .Lbp_jump_latch
99:
	sbrc r9,6
	rjmp .Lbp_jump_latch
	ldi r20,1
	.Lbp_jump_latch: ldd r18,Y+15
	andi r18,3
	or r18,r13
	std Y+15,r18
	tst r20
	brne 99f
rjmp .Lbp_chain
99:
	std Y+8,__zero_reg__
	std Y+13,__zero_reg__
	std Y+14,__zero_reg__
	ldi r18,10
	std Y+11,r18
	std Y+12,__zero_reg__
	mov r18,r12
	sbrc r16,0
	rjmp .Lbp_takeoff_direction
	clr r18
	mov r19,r10
	cpi r19,1
	brne 99f
rjmp .Lbp_takeoff_right
99:
	cpi r19,2
	breq 99f
rjmp .Lbp_takeoff_direction
99:
	ldi r18,255
	rjmp .Lbp_takeoff_direction
	.Lbp_takeoff_right: ldi r18,1
	.Lbp_takeoff_direction: std Y+6,r18
	tst r18
	breq 99f
rjmp .Lbp_takeoff_air
99:
	lds r19,playerMomentum
	mov r20,r19
	andi r20,7
	brne 99f
rjmp .Lbp_takeoff_air
99:
	ldi r18,1
	sbrc r19,3
	ldi r18,255
	std Y+6,r18
	.Lbp_takeoff_air: ori r16,32
	.Lbp_chain: sbrc r16,5
	rjmp .Lbp_air_latch
	sbrs r16,4
	rjmp .Lbp_air_latch
	ldd r18,Y+13
	tst r18
	brne 99f
rjmp .Lbp_air_latch
99:
	ldi r19,2
	cpi r18,1
	breq 99f
rjmp .Lbp_chain_button
99:
	ldi r19,1
	.Lbp_chain_button: cp r11,r19
	breq 99f
rjmp .Lbp_air_latch
99:
	ori r16,128
	.Lbp_air_latch: sbrs r16,1
	rjmp .Lbp_accept
	sbrs r16,5
	rjmp .Lbp_accept
	ldd r18,Y+13
	tst r18
	breq 99f
rjmp .Lbp_accept
99:
	ldd r18,Y+11
	cpi r18,4
	brne 99f
rjmp .Lbp_accept
99:
	cpi r18,5
	brne 99f
rjmp .Lbp_accept
99:
	cpi r18,10
	brne 99f
rjmp .Lbp_accept
99:
	ldd r18,Y+15
	andi r18,4
	or r18,r11
	std Y+15,r18
	.Lbp_accept: sbrs r16,1
	rjmp .Lbp_context
	ldd r18,Y+17
	tst r18
	breq 99f
rjmp .Lbp_context
99:
	sbrc r16,6
	rjmp .Lbp_context
	sbrs r16,2
	rjmp .Lbp_accept_air
	sbrs r16,7
	rjmp .Lbp_context
	.Lbp_accept_air: sbrs r16,5
	rjmp .Lbp_accept_block
	ldd r18,Y+13
	tst r18
	breq 99f
rjmp .Lbp_context
99:
	ldd r18,Y+11
	cpi r18,4
	brne 99f
rjmp .Lbp_accept_block
99:
	cpi r18,5
	breq 99f
rjmp .Lbp_context
99:
	.Lbp_accept_block: sbrc r9,6
	rjmp .Lbp_block
	ldd r18,Y+19
	tst r18
	breq 99f
rjmp .Lbp_block
99:
	ldd r18,Y+15
	com r18
	and r18,r11
	brne 99f
rjmp .Lbp_context
99:
	ldi r19,1
	sbrc r18,1
	ldi r19,2
	std Y+13,r19
	ldd r18,Y+15
	or r18,r11
	std Y+15,r18
	ldi r19,22
	sbrs r16,5
	rjmp .Lbp_ground_timer
	ldi r18,4
	std Y+11,r18
	ldi r19,8
	rjmp .Lbp_timer
	.Lbp_ground_timer: sbrc r16,7
	ldi r19,20
	.Lbp_timer: std Y+14,r19
	rjmp .Lbp_context
	.Lbp_block: ldd r18,Y+15
	or r18,r11
	std Y+15,r18
	.Lbp_context: clr r24
	sbrc r16,2
	ori r24,1
	sbrc r16,6
	ori r24,2
	sbrc r16,5
	ori r24,4
	tst r12
	brne 99f
rjmp .Lbp_return
99:
	brmi .Lbp_left_context
	ori r24,8
	rjmp .Lbp_return
	.Lbp_left_context: ori r24,16
	rjmp .Lbp_return
	.Lbp_stopped: ldi r24,32
	.Lbp_return:
	pop r29
	pop r28
	pop r16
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
	.size	BeginPlayerStep, .-BeginPlayerStep
	.section	.text.FinishPlayerStep,"ax",@progbits
	.type	FinishPlayerStep, @function
FinishPlayerStep:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  11 "../finish_player_step_avr.h" 1
	push r15
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	mov r16,r22
	mov r17,r20
	ldd r18,Y+15
	sbrs r18,6
	rjmp .Lfp_eligible
	ldd r18,Y+18
	sbrs r18,7
	rjmp .Lfp_hit_clear
	andi r18,127
	std Y+18,r18
	movw r24,r28
	call ReactToPlayerHit
	.Lfp_hit_clear: ldd r18,Y+15
	andi r18,191
	std Y+15,r18
	rjmp .Lfp_zero
	.Lfp_eligible: sbrc r16,5
	rjmp .Lfp_zero
	ldd r18,Y+16
	tst r18
	brne 99f
rjmp .Lfp_zero
99:
	mov r18,r16
	andi r18,24
	mov r15,r18
	ldd r18,Y+14
	tst r18
	brne 99f
rjmp .Lfp_clear_attack
99:
	dec r18
	std Y+14,r18
	breq 99f
rjmp .Lfp_air
99:
	ldd r19,Y+2
	ldd r20,Y+3
	or r19,r20
	brne 99f
rjmp .Lfp_clear_attack
99:
	std Y+13,__zero_reg__
	ldi r19,4
	std Y+12,r19
	ldi r19,3
	std Y+11,r19
	.Lfp_clear_attack: std Y+13,__zero_reg__
	.Lfp_air: sbrs r16,2
	rjmp .Lfp_ground
	clr r15
	ldd r18,Y+6
	tst r18
	brne 99f
rjmp .Lfp_air_attack
99:
	brmi .Lfp_air_left
	ldi r18,8
	mov r15,r18
	rjmp .Lfp_air_attack
	.Lfp_air_left: ldi r18,16
	mov r15,r18
	.Lfp_air_attack: ldd r18,Y+13
	tst r18
	brne 99f
rjmp .Lfp_jump_timer
99:
	std Y+4,__zero_reg__
	std Y+5,__zero_reg__
	rjmp .Lfp_move
	.Lfp_jump_timer: ldd r18,Y+12
	tst r18
	brne 99f
rjmp .Lfp_load_jump
99:
	dec r18
	std Y+12,r18
	breq 99f
rjmp .Lfp_move
99:
	.Lfp_load_jump: movw r24,r28
	call LoadPlayerJumpStep
	tst r24
	brne 99f
rjmp .Lfp_move
99:
	clr r15
	rjmp .Lfp_move
	.Lfp_ground: ldd r18,Y+8
	ldd r19,Y+14
	or r18,r19
	breq 99f
rjmp .Lfp_stop_direction
99:
	mov r18,r16
	andi r18,3
	brne 99f
rjmp .Lfp_move
99:
	.Lfp_stop_direction: clr r15
	.Lfp_move: tst r15
	brne 99f
rjmp .Lfp_bounds
99:
	tst r17
	brne 99f
rjmp .Lfp_bounds
99:
	ldd r18,Y+10
	subi r18,-32
	std Y+10,r18
	ldi r20,16
	ldi r21,0
	tst r18
	breq 99f
rjmp .Lfp_position
99:
	ldi r20,32
	.Lfp_position: mov r18,r15
	cpi r18,8
	brne 99f
rjmp .Lfp_add
99:
	com r21
	neg r20
	sbci r21,-1
	.Lfp_add: ld r18,Y
	ldd r19,Y+1
	add r18,r20
	adc r19,r21
	st Y,r18
	std Y+1,r19
	lds r18,playerMomentum
	andi r18,240
	ori r18,6
	mov r19,r15
	cpi r19,16
	breq 99f
rjmp .Lfp_momentum
99:
	ori r18,8
	.Lfp_momentum: sts playerMomentum,r18
	.Lfp_bounds: tst r17
	brne 99f
rjmp .Lfp_pose
99:
	ld r18,Y
	ldd r19,Y+1
	ldi r20,lo8(384)
	ldi r21,hi8(384)
	cp r18,r20
	cpc r19,r21
	brge 99f
rjmp .Lfp_clamp
99:
	ldi r20,lo8(28288)
	ldi r21,hi8(28288)
	cp r20,r18
	cpc r21,r19
	brlt 99f
rjmp .Lfp_pose
99:
	.Lfp_clamp: st Y,r20
	std Y+1,r21
	.Lfp_pose: sbrc r16,2
	rjmp .Lfp_air_pose
	sbrc r16,1
	rjmp .Lfp_stance_pose
	sbrs r16,0
	rjmp .Lfp_walk
	ldd r18,Y+14
	tst r18
	breq 99f
rjmp .Lfp_walk
99:
	ldi r18,34
	ldd r19,Y+8
	tst r19
	brne 99f
rjmp .Lfp_store_pose
99:
	ldi r18,2
	rjmp .Lfp_store_pose
	.Lfp_walk: tst r15
	brne 99f
rjmp .Lfp_idle
99:
	ldd r18,Y+9
	mov r19,r18
	andi r19,15
	breq 99f
rjmp .Lfp_return
99:
	ldi r19,16
	eor r18,r19
	andi r18,16
	ori r18,6
	rjmp .Lfp_store_pose
	.Lfp_idle: ldd r18,Y+13
	tst r18
	breq 99f
rjmp .Lfp_air_pose
99:
	sbrs r16,0
	rjmp .Lfp_return
	.Lfp_air_pose: ldi r18,32
	rjmp .Lfp_store_pose
	.Lfp_stance_pose: clr r18
	.Lfp_store_pose: std Y+9,r18
	.Lfp_return: mov r24,r15
	rjmp .Lfp_end
	.Lfp_zero: clr r24
	.Lfp_end:
	pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	FinishPlayerStep, .-FinishPlayerStep
	.section	.text.PlayerDispatchState,"ax",@progbits
	.type	PlayerDispatchState, @function
PlayerDispatchState:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  6 "../player_dispatch_state_avr.h" 1
	movw r30,r24
	ldd r18,Z+2
	ldd r19,Z+3
	or r18,r19
	breq .Lps_ground
	ldd r24,Z+11
	subi r24,-3
	rjmp .Lps_attack
	.Lps_ground: ldd r18,Z+13
	tst r18
	breq .Lps_walk
	clr r24
	ldd r18,Z+14
	cpi r18,13
	brlo .Lps_attack
	inc r24
	cpi r18,20
	brlo .Lps_attack
	inc r24
	rjmp .Lps_attack
	.Lps_walk: ldd r24,Z+9
	swap r24
	andi r24,15
	.Lps_attack: ldd r18,Z+13
	swap r18
	or r24,r18
	ldd r18,Z+17
	tst r18
	breq .Lps_face
	ldd r18,Z+8
	tst r18
	brne .Lps_face
	ori r24,48
	.Lps_face: ldd r18,Z+7
	tst r18
	breq .Lps_crouch
	ori r24,64
	.Lps_crouch: ldd r18,Z+8
	tst r18
	breq .Lps_return
	ori r24,128
	.Lps_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	PlayerDispatchState, .-PlayerDispatchState
	.section	.text.PreparePlayerGameplay,"ax",@progbits
	.type	PreparePlayerGameplay, @function
PreparePlayerGameplay:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  8 "../prepare_player_gameplay_avr.h" 1
	push r15
	push r16
	push r17
	push r28
	push r29
	movw r28,r24
	ldd r18,Y+15
	mov r16,r18
	andi r16,32
	lsl r16
	lsr r18
	lsr r18
	lsr r18
	andi r18,3
	mov r15,r18
	movw r24,r28
	call PlayerDispatchState
	mov r17,r24
	tst r15
	brne 99f
rjmp .Lpp_bounds
99:
	ldd r18,Y+16
	tst r18
	brne 99f
rjmp .Lpp_bounds
99:
	ldd r18,Y+17
	ldd r19,Y+19
	or r18,r19
	breq 99f
rjmp .Lpp_bounds
99:
	ldd r18,Y+10
	subi r18,-32
	std Y+10,r18
	ldi r20,16
	clr r21
	tst r18
	breq 99f
rjmp .Lpp_direction
99:
	ldi r20,32
	.Lpp_direction: mov r18,r15
	cpi r18,1
	brne 99f
rjmp .Lpp_add
99:
	com r21
	neg r20
	sbci r21,-1
	.Lpp_add: ld r18,Y
	ldd r19,Y+1
	add r18,r20
	adc r19,r21
	st Y,r18
	std Y+1,r19
	.Lpp_bounds: ld r18,Y
	ldd r19,Y+1
	ldi r20,lo8(384)
	ldi r21,hi8(384)
	cp r18,r20
	cpc r19,r21
	brge 99f
rjmp .Lpp_clamp
99:
	ldi r20,lo8(28288)
	ldi r21,hi8(28288)
	cp r20,r18
	cpc r21,r19
	brlt 99f
rjmp .Lpp_tick
99:
	.Lpp_clamp: st Y,r20
	std Y+1,r21
	.Lpp_tick: movw r24,r28
	call TickPlayerClock
	mov r24,r16
	mov r25,r17
	pop r29
	pop r28
	pop r17
	pop r16
	pop r15
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	PreparePlayerGameplay, .-PreparePlayerGameplay
	.section	.text.ReadPlayerGameplay,"ax",@progbits
	.type	ReadPlayerGameplay, @function
ReadPlayerGameplay:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  19 "../player_wrappers_avr.h" 1
	movw r30,r24
	ldd r21,Z+15
	sbrc r21,6
	rjmp 1f
	mov r20,r19
	andi r20,48
	cpi r20,48
	brne 2f
	ldd r20,Z+16
	tst r20
	breq 2f
1: andi r23,1
	bst r22,0
	bld r23,1
	ori r23,196
	and r21,r23
	std Z+15,r21
	movw r24,r18
	ori r24,32
	ret
2: push r16
	push r17
	movw r16,r18
	clr r18
	call BeginPlayerStep
	or r24,r16
	mov r25,r17
	pop r17
	pop r16
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	ReadPlayerGameplay, .-ReadPlayerGameplay
	.section	.text.FinishPlayerGameplay,"ax",@progbits
	.type	FinishPlayerGameplay, @function
FinishPlayerGameplay:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  52 "../player_wrappers_avr.h" 1
	push r17
	push r28
	push r29
	movw r28,r24
	mov r17,r23
; NES collision observes the pre-animation attack. Keep its active pose and
; facing for regular strikes applied during the next gameplay field.
	ldd r18,Y+13
	ldd r19,Y+14
	tst r19
	breq .Lfpg_clear_strike
	ldd r20,Y+2
	ldd r21,Y+3
	or r20,r21
	brne .Lfpg_strike_facing
	subi r19,13
	cpi r19,7
	brlo .Lfpg_strike_facing
.Lfpg_clear_strike:
	clr r18
.Lfpg_strike_facing:
	ldd r19,Y+7
	lsl r19
	lsl r19
	or r18,r19
	sts priorStrike,r18
	andi r22,63
	clr r20
	call FinishPlayerStep
	ldd r21,Y+15
	or r21,r24
	std Y+15,r21
	movw r24,r28
	call PlayerDispatchState
	cp r17,r24
	breq 1f
	ldd r21,Y+15
	ori r21,32
	std Y+15,r21
1: pop r29
	pop r28
	pop r17
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	FinishPlayerGameplay, .-FinishPlayerGameplay
	.section	.text.UpdatePlayerEntrance,"ax",@progbits
	.type	UpdatePlayerEntrance, @function
UpdatePlayerEntrance:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  65 "../player_wrappers_avr.h" 1
	movw r30,r24
	ld r18,Z
	ldd r19,Z+1
	cpi r19,0x68
	brlt 3f
	std Z+15,r1
	std Z+7,r1
	ldd r20,Z+10
	subi r20,-32
	std Z+10,r20
	ldi r21,16
	brne 1f
	ldi r21,32
1: sub r18,r21
	sbc r19,r1
	st Z,r18
	std Z+1,r19
	ldd r20,Z+9
	mov r21,r20
	andi r21,15
	breq 2f
	dec r20
	dec r21
	brne 4f
2: ldi r21,16
	eor r20,r21
	andi r20,16
	ori r20,6
4: std Z+9,r20
	ldi r24,1
	cpi r19,0x68
	brge 5f
3: std Z+9,r1
	clr r24
5: ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	UpdatePlayerEntrance, .-UpdatePlayerEntrance
	.section	.text.AdvancePlayerExitHold,"ax",@progbits
	.type	AdvancePlayerExitHold, @function
AdvancePlayerExitHold:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  82 "../player_wrappers_avr.h" 1
	push r28
	push r29
	movw r28,r24
	call TickPlayerClock
	movw r24,r28
	clr r22
	clr r20
	ldd r18,Y+14
	cpse r18,r1
	ori r22,1
	ldd r18,Y+2
	ldd r19,Y+3
	or r18,r19
	breq 1f
	ori r22,4
1: call FinishPlayerStep
	ldd r18,Y+2
	ldd r19,Y+3
	or r18,r19
	ldd r19,Y+13
	or r18,r19
	ldd r19,Y+8
	or r18,r19
	brne 2f
	std Y+9,r1
2: pop r29
	pop r28
	ret
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	AdvancePlayerExitHold, .-AdvancePlayerExitHold
	.section	.progmem.data.kfuPlayerJumpFrames,"a",@progbits
	.type	kfuPlayerJumpFrames, @object
	.size	kfuPlayerJumpFrames, 10
kfuPlayerJumpFrames:
	.byte	10,11,17,18,12,19,18,17,11,10
	.section	.text.PlayerFrame,"ax",@progbits
	.type	PlayerFrame, @function
PlayerFrame:
/* prologue: naked */
/* frame size = 0 */
/* stack size = 0 */
.L__stack_usage = 0
/* #APP */
 ;  7 "../player_frame_avr.h" 1
	movw r30,r24
	ldd r24,Z+15
	sbrs r24,7
	rjmp .Lpf_live
	andi r24,31
	rjmp .Lpf_return
	.Lpf_live: ldd r18,Z+16
	tst r18
	brne 99f
rjmp .Lpf_dead
99:
	ldd r18,Z+17
	tst r18
	breq .Lpf_air
	ldd r18,Z+8
	tst r18
	brne 99f
rjmp .Lpf_hurt
99:
	.Lpf_air: ldd r18,Z+2
	ldd r19,Z+3
	cp __zero_reg__,r18
	cpc __zero_reg__,r19
	brge .Lpf_ground
	ldd r18,Z+13
	cpi r18,1
	brne 99f
rjmp .Lpf_jump_punch
99:
	cpi r18,2
	brne 99f
rjmp .Lpf_jump_kick
99:
	ldd r18,Z+11
	ldi r30,lo8(kfuPlayerJumpFrames)
	ldi r31,hi8(kfuPlayerJumpFrames)
	add r30,r18
	adc r31,__zero_reg__
	lpm r24,Z
	rjmp .Lpf_return
	.Lpf_ground: ldd r18,Z+13
	ldd r19,Z+14
	cpi r19,20
	brsh .Lpf_windup
	tst r18
	breq .Lpf_stance
	cpi r19,13
	brsh .Lpf_stance
	.Lpf_windup: ldd r19,Z+8
	tst r19
	breq .Lpf_standing_windup
	ldi r24,8
	cpi r18,2
	brne .Lpf_return
	ldi r24,6
	rjmp .Lpf_return
	.Lpf_standing_windup: ldi r24,3
	cpi r18,1
	brne .Lpf_return
	ldi r24,2
	rjmp .Lpf_return
	.Lpf_stance: ldd r19,Z+8
	tst r19
	breq .Lpf_stand
	ldi r24,9
	cpi r18,1
	breq .Lpf_return
	ldi r24,7
	cpi r18,2
	breq .Lpf_return
	ldi r24,8
	rjmp .Lpf_return
	.Lpf_stand: ldi r24,4
	cpi r18,1
	breq .Lpf_return
	ldi r24,5
	cpi r18,2
	breq .Lpf_return
	ldd r24,Z+9
	swap r24
	andi r24,15
	rjmp .Lpf_return
	.Lpf_jump_punch: ldi r24,13
	rjmp .Lpf_return
	.Lpf_jump_kick: ldi r24,14
	rjmp .Lpf_return
	.Lpf_dead: ldi r24,16
	rjmp .Lpf_return
	.Lpf_hurt: ldi r24,15
	.Lpf_return:
	ret
	
 ;  0 "" 2
/* epilogue start */
/* #NOAPP */
	.size	PlayerFrame, .-PlayerFrame
.global	dragonFireTiles
	.section	.progmem.data.dragonFireTiles,"a",@progbits
	.type	dragonFireTiles, @object
	.size	dragonFireTiles, 8
dragonFireTiles:
	.byte	-52,-51,-50,-49,-50,-49,-48,-47
.global	dragonEffectOffsets
	.section	.progmem.data.dragonEffectOffsets,"a",@progbits
	.type	dragonEffectOffsets, @object
	.size	dragonEffectOffsets, 13
dragonEffectOffsets:
	.byte	0,4,9,15,22,29,36,43,50,57,64,71,78
.global	dragonEffects
	.section	.progmem.data.dragonEffects,"a",@progbits
	.type	dragonEffects, @object
	.size	dragonEffects, 83
dragonEffects:
	.byte	2,29,-57,-56,3,21,-57,-55,-56,4,13,-57,-55,-55,-56,5
	.byte	5,-57,-55,-55,-55,-56,5,5,-54,-54,-54,-54,-54,5,5,-54
	.byte	-54,-54,-54,-54,5,5,-53,-53,-53,-53,-53,5,5,-53,-53,-53
	.byte	-53,-53,5,5,-54,-54,-54,-54,-54,5,5,-57,-55,-55,-55,-56
	.byte	5,5,-54,-54,-54,-54,-54,5,5,-53,-53,-53,-53,-53,3,13
	.byte	-53,-53,-53
.global	boomerangTiles
	.section	.progmem.data.boomerangTiles,"a",@progbits
	.type	boomerangTiles, @object
	.size	boomerangTiles, 4
boomerangTiles:
	.byte	-53,-52,-51,-50
.global	gripperAnchorX
	.section	.progmem.data.gripperAnchorX,"a",@progbits
	.type	gripperAnchorX, @object
	.size	gripperAnchorX, 99
gripperAnchorX:
	.byte	8,8,8,16,8,8,8,8,8,8,8,8,8,24,8,24
	.byte	16,16,8,8,8,8,8,8,8,8,8,8,8,8,8,16
	.byte	8,8,8,8,8,12,4,4,12,4,8,8,8,24,8,8
	.byte	8,24,8,8,16,4,4,4,12,12,12,12,12,4,4,8
	.byte	8,4,4,8,8,16,16,8,8,8,24,8,8,8,16,8
	.byte	8,8,24,8,8,8,16,8,8,8,8,8,8,8,8,8
	.byte	4,8,8
.global	gripperTileCounts
	.section	.progmem.data.gripperTileCounts,"a",@progbits
	.type	gripperTileCounts, @object
	.size	gripperTileCounts, 99
gripperTileCounts:
	.byte	10,10,10,8,10,10,11,10,11,10,10,10,12,12,11,11
	.byte	8,8,10,10,9,12,11,12,11,11,11,11,10,11,10,8
	.byte	3,3,4,4,4,7,5,3,4,5,11,11,11,13,11,11
	.byte	10,13,10,10,12,4,4,4,7,8,8,9,10,6,6,2
	.byte	2,1,1,10,10,11,11,10,10,9,10,9,10,10,11,10
	.byte	8,8,11,8,10,10,10,10,9,8,10,10,10,5,10,5
	.byte	6,2,2
.global	gripperFrames
	.section	.progmem.data.gripperFrames,"a",@progbits
	.type	gripperFrames, @object
	.size	gripperFrames, 2970
gripperFrames:
	.byte	0,0,0,0,0,1,2,0,0,0,3,4,0,0,0,5
	.byte	6,0,0,0,7,8,0,0,0,9,10,0,0,0,0,0
	.byte	0,0,0,1,2,0,0,0,3,4,0,0,0,5,6,0
	.byte	0,0,11,12,0,0,0,13,14,0,0,0,0,0,0,0
	.byte	0,15,16,0,0,0,17,18,0,0,0,19,20,0,0,0
	.byte	7,8,0,0,0,9,10,0,0,0,0,0,0,0,0,0
	.byte	21,22,0,0,0,23,24,0,0,0,25,26,0,0,27,28
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,29,30,0
	.byte	0,0,31,32,0,0,0,33,34,0,0,0,35,36,0,0
	.byte	0,37,38,0,0,0,0,0,0,0,0,29,30,0,0,0
	.byte	31,32,0,0,0,33,34,0,0,0,39,40,0,0,0,41
	.byte	42,0,0,0,0,43,0,0,0,44,45,0,0,0,46,47
	.byte	0,0,0,48,49,0,0,0,35,36,0,0,0,37,50,0
	.byte	0,0,0,0,0,0,0,0,51,0,0,0,52,53,54,0
	.byte	0,0,55,56,0,0,0,57,58,0,0,0,59,60,0,0
	.byte	0,0,0,0,0,44,61,0,0,0,46,62,0,0,0,48
	.byte	63,64,0,0,35,36,0,0,0,37,50,0,0,0,0,0
	.byte	0,0,0,0,51,0,0,0,0,65,54,0,0,0,66,56
	.byte	0,0,67,68,58,0,0,0,59,60,0,0,0,0,0,0
	.byte	0,69,70,0,0,0,71,72,0,0,0,73,74,0,0,0
	.byte	75,76,0,0,0,77,78,0,0,0,0,0,0,0,0,69
	.byte	70,0,0,0,71,72,0,0,0,73,74,0,0,0,79,80
	.byte	0,0,0,81,82,0,0,0,0,83,84,0,0,85,86,0
	.byte	0,0,87,88,0,0,0,89,90,0,0,0,79,80,0,0
	.byte	0,81,91,0,0,0,0,0,0,0,0,92,0,93,0,0
	.byte	94,95,96,97,0,0,0,98,99,0,0,0,100,101,0,0
	.byte	0,102,103,0,0,0,0,0,0,0,83,84,0,0,104,105
	.byte	0,0,0,106,107,0,0,0,108,109,0,0,0,102,110,111
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,112,113
	.byte	0,114,115,116,117,0,0,0,108,109,0,0,0,102,110,111
	.byte	0,0,0,0,0,0,21,118,0,0,0,119,120,0,0,0
	.byte	121,122,0,0,123,124,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,21,125,0,0,0,126,127,0,0,0,-128,-127
	.byte	0,0,-126,-125,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,-124,-123,0,0,0,-122,-121,0,0,0,-120,-119,0,0,0
	.byte	-118,-117,0,0,0,-116,-115,0,0,0,0,0,0,0,0,-114
	.byte	-113,0,0,0,-112,-111,0,0,0,-110,-109,0,0,0,-108,-107
	.byte	0,0,0,-106,38,0,0,0,0,0,0,0,0,-124,-123,0
	.byte	0,0,-122,-121,0,0,0,-120,-119,0,0,0,-105,-117,0,0
	.byte	0,0,-115,0,0,0,0,83,84,0,0,85,86,0,0,0
	.byte	87,88,0,0,0,89,90,0,0,0,79,80,0,0,0,81
	.byte	91,0,0,0,0,0,0,0,0,0,83,84,0,0,104,105
	.byte	0,0,0,106,107,0,0,0,108,109,0,0,0,102,110,111
	.byte	0,0,0,83,84,0,0,85,86,0,0,0,87,88,0,0
	.byte	0,89,90,0,0,0,79,80,0,0,0,81,91,0,0,0
	.byte	0,0,0,0,0,0,83,84,0,0,104,105,0,0,0,106
	.byte	107,0,0,0,108,109,0,0,0,102,110,111,0,0,0,-104
	.byte	0,0,0,-103,-102,0,0,0,-101,-100,0,0,0,-99,-98,0
	.byte	0,0,-97,-96,0,0,0,-95,-94,0,0,0,0,-104,0,0
	.byte	0,-103,-102,0,0,0,-101,-100,0,0,0,-99,-98,0,0,0
	.byte	-93,-92,0,0,0,-91,-90,0,0,0,0,-104,0,0,0,-103
	.byte	-102,0,0,0,-101,-100,0,0,0,-99,-98,0,0,0,-97,-96
	.byte	0,0,0,-95,-94,0,0,0,0,0,0,0,0,0,-89,0
	.byte	0,0,-88,-87,-86,0,0,0,-85,-84,0,0,0,-83,-82,0
	.byte	0,0,-81,-80,0,0,0,0,0,0,0,-103,-79,0,0,0
	.byte	-101,-78,0,0,0,-99,-77,-76,0,0,-93,-92,0,0,0,-91
	.byte	-90,0,0,0,0,0,0,0,0,0,-89,0,0,0,0,-75
	.byte	-86,0,0,0,-74,-84,0,0,-73,-72,-82,0,0,0,-81,-80
	.byte	0,0,0,0,0,0,0,0,-71,-70,0,0,0,-69,-68,0
	.byte	0,0,-67,-66,0,0,-65,-64,0,0,0,0,0,0,0,0
	.byte	-63,0,0,0,0,-62,-61,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,-60,0
	.byte	0,0,0,-62,-59,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,-58,-57,0,0
	.byte	0,-56,-55,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,1,2,0,0,0,3
	.byte	4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,5,6,0,0,0,7,8,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,9,10,11,0,0
	.byte	0,12,0,0,0,0,13,0,0,0,0,14,15,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,16,0,0,0,0,17,18,0,0,0,19,20,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,16,0,0,0,0,21,0,0,0,0,22,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	16,0,0,0,23,24,0,0,0,0,22,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,25,26,0,0,0,27,28,0
	.byte	0,0,29,0,0,0,0,0,0,0,0,0,30,0,0,0
	.byte	0,31,32,0,0,0,33,34,0,0,0,35,36,0,0,0
	.byte	37,38,0,0,0,39,40,0,0,0,30,0,0,0,0,31
	.byte	32,0,0,0,33,34,0,0,0,35,36,0,0,0,41,42
	.byte	0,0,0,43,44,0,0,0,30,0,0,0,0,31,32,0
	.byte	0,0,45,46,0,0,0,35,47,0,0,0,37,48,0,0
	.byte	0,49,50,0,0,0,0,0,51,0,0,52,53,54,55,0
	.byte	0,0,56,57,0,0,0,58,59,0,0,0,37,48,0,0
	.byte	0,49,50,0,30,0,0,0,0,31,32,0,0,0,45,46
	.byte	0,0,0,35,47,0,0,0,37,48,0,0,0,49,50,0
	.byte	0,0,30,0,0,0,0,31,32,0,0,0,45,46,0,0
	.byte	0,35,47,0,0,0,37,48,0,0,0,49,50,0,0,0
	.byte	30,0,0,0,0,31,32,0,0,0,45,46,0,0,0,60
	.byte	47,0,0,0,61,48,0,0,0,0,50,0,0,0,0,0
	.byte	62,63,0,0,0,64,65,0,0,0,66,34,0,67,68,69
	.byte	36,0,0,0,70,48,0,0,0,0,50,0,30,0,0,0
	.byte	0,31,32,0,0,0,45,46,0,0,0,60,47,0,0,0
	.byte	61,48,0,0,0,0,50,0,0,0,30,0,0,0,0,31
	.byte	32,0,0,0,45,46,0,0,0,60,47,0,0,0,61,48
	.byte	0,0,0,0,50,0,0,0,0,71,72,0,0,0,31,32
	.byte	0,0,0,33,34,0,0,73,74,36,0,0,0,37,75,0
	.byte	0,0,39,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,76,77,0,0,0,78,79,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,80,81,0,0,0,82,83,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,84,85,0,0,0,86,87,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,88,89,0,0,0,0
	.byte	90,91,0,0,0,92,93,0,0,0,94,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,88,89,0,0,0,0,90,91
	.byte	0,0,0,92,93,0,0,0,95,96,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,88,89,0,0,0,97,90,91,0,0
	.byte	0,92,93,0,0,0,94,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,98,99,0,0,0,100,101,102,0,0,0,92
	.byte	93,0,0,0,95,96,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,98,99,0,0,0,103,101,102,0,0,104,92,93,0
	.byte	0,0,95,96,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	105,0,0,0,0,90,91,0,0,0,92,93,0,0,0,94
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,106,0
	.byte	0,0,0,90,91,0,0,0,92,93,0,0,0,94,0,0
	.byte	0,0,107,108,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	109,110,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,111,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,112,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,113
	.byte	114,0,0,0,115,116,0,0,0,117,118,0,0,0,119,120
	.byte	0,0,0,121,122,0,0,0,0,0,0,0,0,123,124,0
	.byte	0,0,125,126,0,0,0,127,-128,0,0,0,-127,-126,0,0
	.byte	0,-125,-124,0,0,0,0,0,0,0,0,0,123,124,0,0
	.byte	-123,-122,-121,0,0,0,-120,-119,0,0,0,-118,-117,0,0,0
	.byte	-116,122,0,0,0,0,0,0,0,0,123,124,0,0,-123,-122
	.byte	-121,0,0,0,-120,-119,0,0,0,-118,-117,0,0,0,122,-116
	.byte	0,0,0,0,0,0,0,-115,-114,0,0,0,-113,-112,0,0
	.byte	0,-111,-119,0,0,0,119,120,0,0,0,121,122,0,0,0
	.byte	0,0,0,0,0,-115,-114,0,0,0,-110,-112,0,0,0,-111
	.byte	-119,0,0,0,-118,-117,0,0,0,-116,122,0,0,0,0,0
	.byte	0,0,0,-115,-114,0,0,0,-110,-112,0,0,0,-109,-119,0
	.byte	0,0,-108,-117,0,0,0,0,122,0,0,0,0,0,0,0
	.byte	0,0,0,0,-107,0,-106,-105,-104,-103,0,0,-102,-101,-100,0
	.byte	0,0,-99,0,0,0,0,-98,0,0,0,0,0,0,0,-115
	.byte	-114,0,0,0,-110,-112,0,0,0,-109,-119,0,0,0,-108,-117
	.byte	0,0,0,0,122,0,0,0,0,0,0,0,0,-115,-114,0
	.byte	0,0,-110,-112,0,0,0,-111,-119,0,0,0,-118,-117,0,0
	.byte	0,-116,122,0,0,0,0,0,0,0,0,-115,-114,0,0,0
	.byte	-110,-112,0,0,0,-111,-119,0,0,0,-118,-117,0,0,0,-116
	.byte	122,0,0,0,0,0,0,0,0,0,-97,-96,0,0,-95,-94
	.byte	-93,0,0,0,-92,-91,0,0,0,-118,-117,0,0,0,-116,122
	.byte	0,0,0,0,0,0,0,-115,-114,0,0,0,-110,-112,0,0
	.byte	0,-111,-119,0,0,0,-118,-117,0,0,0,-116,122,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,-115,-114,0,0,0,-110
	.byte	-112,0,0,0,-109,-119,0,0,0,-116,-90,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,-97,-96,0,0,0,-89,-88,0
	.byte	0,0,-87,-86,0,0,0,-116,-85,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,-97,-96,0,0,0,-89,-88,0
	.byte	0,-84,-87,-86,0,-83,-82,-81,-85,0,0,0,0,0,0,0
	.byte	0,0,0,0,-97,-96,0,0,0,-89,-88,0,0,0,-87,-86
	.byte	0,0,0,-116,-85,0,0,0,0,0,0,0,0,123,124,0
	.byte	0,0,125,126,0,0,0,127,-128,0,0,0,-127,-126,0,0
	.byte	0,-80,-79,0,0,0,0,0,0,0,0,123,124,0,0,0
	.byte	125,126,0,0,0,127,-128,0,0,0,-127,-126,0,0,0,-80
	.byte	-79,0,0,0,0,0,-107,0,0,-78,-77,-76,0,0,-75,-74
	.byte	-73,0,0,0,0,-72,0,0,0,0,-71,0,0,0,0,-70
	.byte	0,0,0,0,0,0,0,123,124,0,0,0,125,126,0,0
	.byte	0,127,-128,0,0,0,-127,-126,0,0,0,-80,-79,0,0,0
	.byte	0,0,0,0,0,-69,0,0,0,0,-68,116,0,0,0,117
	.byte	118,0,0,0,-127,-126,0,0,0,-125,-124,0,0,0,0,0
	.byte	0,0,0,0,-67,-66,0,0,0,-65,-64,0,0,0,-63,-62
	.byte	0,0,-61,-60,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,-45,-44,0,0,0,-43,-42,0,0,0,-41,-40,0,0,0
	.byte	-39,-38,0,0,0,-37,-36,0,0,0,0,0,0,0,0,-35
	.byte	-34,0,0,0,-33,-32,0,0,0,-31,-30,0,0,0,-39,-38
	.byte	0,0,0,-37,-29,0,0,0,0,0,0,0,0,-35,-34,0
	.byte	0,0,-33,-32,0,0,0,-31,-30,0,0,0,-39,-38,0,0
	.byte	0,-37,-29,0,0,0,0,0,0,0,0,-35,0,0,0,0
	.byte	-33,0,0,0,0,-31,0,0,0,0,-39,0,0,0,0,-37
	.byte	0,0,0,0,0,0,0,0,0,-35,-34,0,0,0,-33,-32
	.byte	0,0,0,-31,-30,0,0,0,-28,-38,0,0,0,-27,-29,0
	.byte	0,0,0,0,0,0,0,-35,0,0,0,0,-33,0,0,0
	.byte	0,-31,0,0,0,0,-28,0,0,0,0,-27,0,0,0,0
	.byte	0,0,0,0,0,0,-26,0,0,0,-25,-24,0,0,0,-23
	.byte	-22,0,0,0,94,0,0,0,0,0,0,0,0,0,-21,-20
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,-19,-18,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0
.global	gripperMaskOffsets
	.section	.progmem.data.gripperMaskOffsets,"a",@progbits
	.type	gripperMaskOffsets, @object
	.size	gripperMaskOffsets, 198
gripperMaskOffsets:
	.byte	0,1,0,1,0,1,2,3,0,1,0,1,4,5,6,7
	.byte	8,9,10,11,0,1,0,1,12,13,14,15,16,17,18,19
	.byte	2,3,2,3,0,1,0,1,20,21,12,13,16,17,12,13
	.byte	16,17,4,5,4,5,4,5,6,7,8,9,10,11,2,3
	.byte	22,23,22,23,24,25,24,25,24,25,26,27,28,29,30,31
	.byte	32,33,34,35,36,37,36,37,36,37,38,39,36,37,36,37
	.byte	40,41,42,43,40,41,40,41,44,45,46,47,46,47,46,47
	.byte	48,49,50,51,52,53,54,55,56,57,58,59,58,59,60,61
	.byte	60,61,62,63,62,63,0,1,0,1,64,65,64,65,0,1
	.byte	0,1,20,21,66,67,20,21,0,1,0,1,64,65,0,1
	.byte	68,69,68,69,70,71,68,69,0,1,0,1,72,73,0,1
	.byte	74,75,2,3,0,1,0,1,0,1,76,77,0,1,76,77
	.byte	78,79,60,61,60,61
.global	gripperRowMasks
	.section	.progmem.data.gripperRowMasks,"a",@progbits
	.type	gripperRowMasks, @object
	.size	gripperRowMasks, 480
gripperRowMasks:
	.byte	0,3,3,3,3,3,0,24,24,24,24,24,0,6,6,6
	.byte	3,0,0,12,12,12,24,0,2,3,3,3,3,3,8,24
	.byte	24,24,24,24,0,2,7,6,6,6,0,8,28,12,12,12
	.byte	0,3,3,7,3,3,0,24,24,28,24,24,0,2,6,6
	.byte	7,6,0,8,12,12,28,12,6,3,3,3,3,3,12,24
	.byte	24,24,24,24,0,5,15,12,12,12,0,20,30,6,6,6
	.byte	0,6,3,3,3,7,0,12,24,24,24,28,0,0,12,15
	.byte	12,28,0,0,6,30,6,7,0,3,3,3,3,2,0,24
	.byte	24,24,24,8,1,3,0,0,0,0,16,24,0,0,0,0
	.byte	3,3,0,0,0,0,24,24,0,0,0,0,0,7,2,2
	.byte	6,0,0,28,8,8,12,0,0,0,0,1,3,3,0,0
	.byte	0,16,24,24,0,0,0,1,1,1,0,0,0,16,16,16
	.byte	0,0,0,2,3,2,0,0,0,8,24,8,0,0,3,3
	.byte	1,0,0,0,24,24,16,0,1,3,3,3,3,3,16,24
	.byte	24,24,24,24,4,15,12,12,12,12,4,30,6,6,6,6
	.byte	1,3,3,3,3,2,16,24,24,24,24,8,12,12,12,15
	.byte	12,8,6,6,6,30,6,2,6,6,6,7,6,2,12,12
	.byte	12,28,12,8,0,0,0,3,3,0,0,0,0,24,24,0
	.byte	0,0,3,6,6,2,0,0,24,12,12,8,0,0,3,6
	.byte	6,6,0,0,24,12,12,12,0,0,3,7,6,2,0,0
	.byte	24,28,12,8,0,0,3,7,6,6,0,0,24,28,12,12
	.byte	0,0,3,7,7,6,0,0,24,28,28,12,0,0,1,3
	.byte	3,1,0,0,16,24,24,16,3,0,0,0,0,0,24,0
	.byte	0,0,0,0,1,0,0,0,0,0,16,0,0,0,0,0
	.byte	0,6,7,6,6,6,0,12,28,12,12,12,0,8,15,14
	.byte	4,4,0,2,30,14,4,4,0,0,3,3,3,3,0,0
	.byte	24,24,24,24,0,0,12,12,14,15,0,0,6,6,14,30
	.byte	4,7,7,4,4,4,4,28,28,4,4,4,0,1,3,3
	.byte	3,3,0,16,24,24,24,24,0,1,1,1,1,1,0,16
	.byte	16,16,16,16,0,2,3,3,1,0,0,8,24,24,16,0
.global	gripperColumnOffsets
	.section	.progmem.data.gripperColumnOffsets,"a",@progbits
	.type	gripperColumnOffsets, @object
	.size	gripperColumnOffsets, 100
gripperColumnOffsets:
	.byte	0,2,4,6,9,11,13,15,18,21,24,26,28,31,35,38
	.byte	43,46,49,51,53,55,58,61,64,67,69,71,73,76,79,82
	.byte	85,87,89,91,93,95,98,100,101,103,105,107,109,111,115,117
	.byte	119,121,125,127,-127,-124,-122,-120,-118,-115,-112,-109,-106,-103,-101,-99
	.byte	-97,-95,-94,-93,-91,-89,-86,-83,-81,-79,-77,-73,-71,-69,-67,-64
	.byte	-62,-60,-58,-54,-52,-50,-48,-45,-43,-41,-38,-36,-34,-32,-31,-29
	.byte	-28,-26,-24,-22
.global	gripperFrameColumns
	.section	.progmem.data.gripperFrameColumns,"a",@progbits
	.type	gripperFrameColumns, @object
	.size	gripperFrameColumns, 468
gripperFrameColumns:
	.byte	-76,-92,16,-92,-71,-92,-66,-92,27,-92,-58,-92,33,48,-50,-124
	.byte	-112,100,34,-92,3,-92,-42,-92,-25,-92,63,-92,44,-64,-4,40
	.byte	9,-92,-3,-120,63,-92,54,-92,69,44,7,49,-9,-92,-3,-120
	.byte	77,-92,72,-92,-96,-92,8,-91,31,-91,83,-64,24,33,38,69
	.byte	43,41,89,-92,95,-120,101,-120,-91,-92,24,-91,65,45,57,45
	.byte	105,-120,61,-119,28,53,70,49,-108,-124,67,101,113,48,-46,-124
	.byte	71,101,114,-92,-128,-92,127,-91,-124,-91,-101,-124,-128,-92,31,-91
	.byte	83,-64,24,33,101,-120,-91,-92,24,-91,31,-91,83,-64,24,33
	.byte	101,-120,-91,-92,24,-91,-100,-91,-116,-63,-95,-91,-110,-63,-100,-91
	.byte	-116,-63,-71,41,-68,-91,-58,-119,-95,-91,123,-92,-85,44,-84,48
	.byte	-63,-91,-58,-119,-118,48,-50,-123,-81,100,-41,65,-39,37,-116,64
	.byte	-38,37,-37,65,-35,65,-76,64,16,64,-74,64,18,64,31,36
	.byte	20,-124,24,-124,-61,108,-57,80,-114,108,-49,48,-53,108,32,104
	.byte	-110,72,-37,-64,4,-92,39,-64,59,-92,-31,-64,-20,-92,-4,36
	.byte	10,36,-15,-64,11,-92,-31,-64,-20,-92,-31,-64,-20,-92,50,-96
	.byte	-20,-92,7,45,-6,44,68,-96,1,-63,50,-96,-20,-92,50,-96
	.byte	-20,-92,79,44,13,-63,19,-95,75,76,81,76,11,77,-92,76
	.byte	29,77,31,77,85,40,36,-119,88,76,85,40,40,-119,88,108
	.byte	94,72,36,-119,88,76,91,72,44,-119,108,108,99,104,44,-119
	.byte	108,108,48,-119,88,76,52,-119,88,76,-89,32,103,32,-88,32
	.byte	-87,32,28,33,105,32,56,-91,65,-91,70,-91,-105,-92,-128,40
	.byte	85,-91,90,-91,-128,40,80,-91,95,-91,-124,-92,113,-91,100,-91
	.byte	118,-91,109,-123,118,-91,-125,41,-98,72,-104,-119,-119,101,109,-123
	.byte	118,-91,100,-91,118,-91,100,-91,118,-91,-96,41,-90,-91,-77,-91
	.byte	100,-91,118,-91,105,-119,123,-119,-85,-119,-72,-119,-65,53,-57,81
	.byte	-81,-119,-72,-119,-85,-119,-72,-119,75,-91,119,-92,75,-91,119,-92
	.byte	-54,69,-52,69,-86,-64,75,-91,119,-92,-46,-91,111,-120,-39,49
	.byte	-119,-124,-79,100,-33,-91,-28,-91,-23,-91,-13,-91,-23,-91,-13,-91
	.byte	-23,-91,-18,-91,-13,-91,-18,-91,-5,105,-8,101,-2,33,0,32
	.byte	1,32,2,32
.global	gripperColumns
	.section	.progmem.data.gripperColumns,"a",@progbits
	.type	gripperColumns, @object
	.size	gripperColumns, 511
gripperColumns:
	.byte	-20,-19,-18,30,32,34,36,38,40,51,53,55,57,59,48,50
	.byte	2,4,6,8,10,12,13,14,11,0,0,15,17,19,7,9
	.byte	25,27,29,31,33,35,37,30,31,33,35,41,43,45,47,49
	.byte	36,50,30,31,45,60,61,62,63,36,50,32,34,36,42,44
	.byte	46,48,35,37,62,64,66,69,70,72,74,76,78,69,71,73
	.byte	75,77,79,83,86,88,90,80,91,93,96,98,100,102,88,97
	.byte	99,101,103,98,103,104,106,108,102,112,116,108,102,93,96,116
	.byte	118,-126,-124,-122,-120,-118,-116,124,126,-128,-126,-79,-78,-77,-92,-90
	.byte	-123,-121,-119,-117,-115,-113,-111,119,121,-67,-65,-63,-60,-62,16,21
	.byte	22,24,26,28,21,119,121,124,126,-128,-126,-124,-122,-120,-105,-102
	.byte	69,71,73,79,81,83,105,107,109,110,-107,-76,-73,-72,-71,-70
	.byte	-68,-66,-64,-62,1,3,5,7,9,1,3,5,11,13,2,4
	.byte	6,12,14,16,17,19,16,18,20,8,10,16,24,22,21,23
	.byte	25,28,21,126,-128,-125,29,31,33,39,41,30,31,33,35,37
	.byte	39,30,31,45,35,37,49,30,32,34,40,42,32,46,47,48
	.byte	50,51,54,56,58,37,49,51,65,66,68,59,52,54,56,58
	.byte	60,63,65,34,36,48,50,67,70,72,74,80,82,71,31,33
	.byte	74,37,39,72,32,34,36,75,84,0,0,0,111,84,86,85
	.byte	87,89,79,81,89,90,92,94,89,90,92,95,99,101,92,95
	.byte	105,90,92,94,106,90,92,94,113,115,117,119,121,113,117,109
	.byte	110,114,116,118,120,122,123,125,127,-127,-125,123,125,127,-127,-80
	.byte	123,-122,-120,-118,122,123,-122,-120,-118,-116,124,-121,-119,-117,122,124
	.byte	-121,-119,-117,-116,-115,-110,-111,-118,-116,-115,-110,-109,-116,-115,-110,-109
	.byte	-108,-114,-112,-119,120,122,-114,-112,-119,-117,122,-114,-112,-119,-90,-114
	.byte	-112,-110,-108,-106,-113,-111,-109,-107,38,-107,-103,-100,-104,-102,-100,-98
	.byte	-96,-94,-104,-102,-100,-98,-92,-90,-104,-101,-99,-98,-103,-101,-99,-97
	.byte	-95,-103,-101,-99,-93,-91,-97,-94,-92,-118,-116,-97,-89,-87,-116,-97
	.byte	-89,-87,-81,-96,-93,-91,-117,122,-96,-88,-86,-85,-89,-87,-85,-83
	.byte	-81,-89,-75,-74,-72,-81,-86,-84,-82,-80,-78,-75,-77,-74,-71,-69
	.byte	-67,-64,-69,-68,117,-127,-125,-63,-62,-61,-59,-58,-56,-57,-55,-45
	.byte	-43,-41,-39,-37,-44,-42,-40,-38,-36,-35,-33,-31,-39,-37,-35,-33
	.byte	-31,-28,-27,-34,-32,-30,-38,-29,-26,-24,-22,-25,-23,94,-21
.global	gripperTiles
	.section	.progmem.data.gripperTiles,"a",@progbits
	.type	gripperTiles, @object
	.size	gripperTiles, 13632
gripperTiles:
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,-125,40,-125,-125
	.byte	40,40,40,-125,-125,-125,-125,-125,40,40,40,-125,-125,-125,-125,-125
	.byte	40,40,40,-125,103,-125,-125,-125,40,40,40,103,103,103,-125,103
	.byte	40,40,40,40,-125,103,-125,103,40,40,40,103,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	-125,40,40,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	-125,-125,40,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	103,-125,40,40,40,40,40,40,103,-125,40,40,40,40,40,40
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,-125,-125
	.byte	40,40,40,40,-125,-125,-125,-125,40,40,40,40,-125,-125,-125,-125
	.byte	40,40,40,40,-125,-125,-125,-125,40,40,40,40,-125,-125,-125,-125
	.byte	-125,40,40,40,40,40,40,40,-125,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	-125,-29,-29,40,40,40,40,40,-125,-29,-29,-29,40,40,40,40
	.byte	-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29,-29,40,40,40
	.byte	40,40,40,40,-125,-125,-125,-125,40,40,103,40,-125,-125,-125,-125
	.byte	103,40,103,40,-125,-125,-125,-125,103,103,103,-29,-29,-125,103,103
	.byte	103,103,103,-29,-29,-125,-125,103,40,103,103,-29,-29,103,103,103
	.byte	40,40,40,40,40,-29,103,103,40,40,40,40,40,-29,103,103
	.byte	-125,-29,-29,-29,-29,-29,40,40,-125,-29,-29,-29,-29,-29,40,40
	.byte	-125,-125,-29,-29,-29,-29,40,40,-125,-125,-29,-29,-29,-29,40,40
	.byte	-125,-29,-29,-29,-29,-29,40,40,103,-29,-29,-29,-29,40,40,40
	.byte	103,-29,-29,-29,-29,40,40,40,103,-29,-29,-125,40,40,40,40
	.byte	40,40,40,40,40,40,-29,-29,40,40,40,40,40,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-29
	.byte	40,40,-29,-29,-29,-29,-29,-29,40,40,-29,-29,-29,-29,-29,-29
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-29,40,40,40
	.byte	-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29,-29,40,40,40
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,40,-29,-29,40,40,40
	.byte	-29,40,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-29,40,40
	.byte	40,40,-29,-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,40
	.byte	40,40,40,40,103,-29,-29,40,40,40,40,103,103,103,40,40
	.byte	-125,-125,-125,103,103,103,40,40,40,-125,-125,-125,-125,-125,40,40
	.byte	40,40,-125,-125,-125,-125,40,40,40,40,40,40,-125,40,40,40
	.byte	40,-29,-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-29,40
	.byte	40,40,-29,-29,-29,-29,-29,40,40,40,-29,-29,103,103,103,40
	.byte	40,40,40,-29,103,103,103,-125,40,40,40,40,40,103,-125,-125
	.byte	40,40,40,40,-125,-125,-125,40,40,40,-125,-125,-125,-125,40,40
	.byte	40,40,40,40,40,40,-29,-29,40,40,40,40,40,40,-29,-29
	.byte	40,40,40,40,40,-29,-29,-29,40,40,40,40,40,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-29,40,40,40
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,40,40,40,40
	.byte	-29,-29,-29,40,40,40,40,40,-29,-29,40,40,40,40,40,40
	.byte	-29,40,40,40,40,40,40,40,-29,-29,40,40,40,40,40,40
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,40,-29,-29,-29
	.byte	40,40,40,40,40,-29,-29,-29,40,40,40,40,40,40,-29,-29
	.byte	40,40,40,40,40,40,-29,-29,40,40,40,40,40,40,40,103
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	-29,-29,-29,40,40,40,40,40,-29,-29,-29,-125,40,40,40,40
	.byte	-29,-29,-29,-125,40,40,40,40,-29,-29,103,-125,40,40,40,40
	.byte	103,103,-125,-125,40,40,40,40,103,103,-125,40,40,40,40,40
	.byte	-125,-125,-125,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,-125,40
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	40,40,40,40,40,-125,103,-125,40,40,40,40,40,103,103,103
	.byte	40,40,40,40,40,40,-125,103,40,40,40,40,40,103,103,103
	.byte	40,40,103,103,40,40,40,40,-125,103,103,103,103,40,40,40
	.byte	-125,103,103,103,103,40,40,40,-125,-125,103,103,-29,-29,40,40
	.byte	-125,-125,-29,-29,-29,-29,40,40,-125,103,-125,-29,-29,-29,40,40
	.byte	-125,103,103,-29,-29,-29,40,40,103,103,103,-29,-29,-29,-29,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,40,103,40,40,40,40,40,40,40,103
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,40,-125,-125
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	103,103,-125,-29,-29,-29,-29,40,103,103,-125,-29,-29,-29,-29,40
	.byte	103,103,-29,-29,-29,-29,-29,40,-125,-125,-29,-29,-29,-29,40,40
	.byte	-29,-29,-29,-29,-29,-29,40,40,-29,-29,-29,-29,-29,-125,40,40
	.byte	-29,-29,-29,-29,-29,-125,40,40,-29,-29,-29,-29,-125,-125,40,40
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,40,-125,-125
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,40,-125,-125
	.byte	-125,-29,-29,-125,-125,-125,40,40,-125,-125,-125,-125,-125,-125,40,40
	.byte	-125,-125,-125,-125,-125,-125,40,40,-125,-125,-125,-125,-125,40,40,40
	.byte	-125,-125,-125,-125,-125,40,40,40,-125,-125,-125,-125,-125,40,40,40
	.byte	-125,-125,-125,-125,-125,40,40,40,-125,-125,-125,-125,-125,-125,40,40
	.byte	40,40,103,103,40,40,40,40,103,103,40,103,40,40,40,40
	.byte	40,103,40,103,40,103,40,40,103,103,103,103,103,103,40,40
	.byte	103,103,103,103,103,40,40,40,40,103,103,103,40,40,40,40
	.byte	40,103,103,103,40,40,40,40,40,103,103,103,40,40,40,40
	.byte	40,40,40,40,40,-125,40,40,40,40,103,40,-125,-125,-125,40
	.byte	40,103,103,103,103,103,-125,-125,40,40,103,103,-125,103,-125,-125
	.byte	103,40,40,103,103,103,-125,-125,103,103,40,103,103,103,-125,-125
	.byte	103,103,103,103,103,-125,-125,-125,40,40,103,103,103,103,-125,-125
	.byte	40,103,103,103,-29,-29,-29,-29,40,103,-29,-29,-29,-29,-29,-125
	.byte	40,-29,-29,-29,-29,-29,-125,-125,40,40,-29,-29,-29,-29,-125,-125
	.byte	40,40,40,-29,-29,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	-125,103,103,103,103,40,-125,40,-125,-125,103,-125,-125,-29,-29,40
	.byte	-125,-125,-125,-125,-29,-29,-29,40,-125,-125,-125,-29,-29,-29,-29,-29
	.byte	-125,-125,-125,-29,-29,-29,-29,-29,-125,-125,-125,-29,-29,-29,-29,-29
	.byte	-125,-125,-125,-29,-29,103,103,-29,-125,-125,-125,-29,103,103,103,40
	.byte	40,-29,-29,-29,-29,-29,-125,-125,-29,-29,-29,-29,-29,-29,-29,103
	.byte	-29,-29,-29,-29,-29,-29,103,103,-29,-29,-29,-29,-29,-29,103,103
	.byte	-29,-29,-29,-29,-125,-29,103,103,-29,-29,-29,-29,-125,-29,-29,103
	.byte	-29,-29,-29,-29,-29,-125,-29,-29,40,103,103,-29,-29,-125,-29,-29
	.byte	-125,-125,-125,-125,-29,103,103,-125,103,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,103,40,103,103,103,103,103,103,103,40
	.byte	-29,-29,103,103,103,103,40,40,103,-29,-29,40,40,40,40,40
	.byte	-29,-29,40,40,40,40,40,40,-29,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,-29,40,40,40,40,40,40,-29,-29
	.byte	40,40,40,40,40,-29,-29,-29,40,40,40,40,103,103,-29,-29
	.byte	40,40,40,103,103,103,103,-29,40,40,103,103,103,103,-125,40
	.byte	40,-125,-125,-125,-125,-125,-125,40,-125,-125,-125,-125,40,40,40,40
	.byte	-29,103,103,103,-29,40,40,40,-29,103,103,103,-125,40,40,40
	.byte	-29,103,103,-125,-125,40,40,40,-29,103,-125,-125,40,40,40,40
	.byte	-29,-125,-125,40,40,40,40,40,-125,-125,-125,40,40,40,40,40
	.byte	-125,-125,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,0,0,0,0
	.byte	40,40,40,0,0,0,0,0,40,40,40,-10,-10,-10,-10,-10
	.byte	40,40,40,-10,-10,-10,0,0,40,40,40,40,103,103,0,103
	.byte	40,40,40,40,0,103,103,103,40,40,40,103,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	0,40,40,40,40,40,40,40,-10,-10,40,40,40,40,40,40
	.byte	0,0,-10,40,40,40,40,40,0,0,-10,40,40,40,40,40
	.byte	103,0,40,-10,40,40,40,40,103,0,40,40,40,40,40,40
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	0,40,40,40,40,40,40,40,0,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,0,0,40,40,40,40,40,40
	.byte	0,-10,-10,40,40,40,40,40,0,-10,-10,-10,40,40,40,40
	.byte	-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	40,40,40,40,0,0,0,0,40,40,103,40,0,0,0,0
	.byte	103,40,103,40,0,0,0,0,103,103,103,-10,-10,0,103,103
	.byte	103,103,103,-10,-10,0,0,103,40,103,103,-10,-10,103,103,103
	.byte	40,40,40,40,40,-10,103,103,40,40,40,40,40,-10,103,103
	.byte	0,-10,-10,-10,-10,-10,40,40,0,-10,-10,-10,-10,-10,40,40
	.byte	0,0,-10,-10,-10,-10,40,40,0,0,-10,-10,-10,-10,40,40
	.byte	0,-10,-10,-10,-10,-10,40,40,103,-10,-10,-10,-10,40,40,40
	.byte	103,-10,-10,-10,-10,40,40,40,103,-10,-10,0,40,40,40,40
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,40,40,40,40
	.byte	-10,-10,-10,40,40,40,40,40,-10,-10,40,40,40,40,40,40
	.byte	-10,40,40,40,40,40,40,40,-10,-10,40,40,40,40,40,40
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,40,40,40,103
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,0,0,0
	.byte	-10,-10,-10,40,40,40,40,40,-10,-10,-10,0,40,40,40,40
	.byte	-10,-10,-10,0,40,40,40,40,-10,-10,103,0,40,40,40,40
	.byte	103,103,0,0,40,40,40,40,103,103,0,40,40,40,40,40
	.byte	0,0,0,40,40,40,40,40,0,0,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,40,-10,-10,40,40,40
	.byte	-10,40,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,40
	.byte	40,40,40,40,103,-10,-10,40,40,40,40,103,103,103,40,40
	.byte	0,0,0,103,103,103,40,40,40,0,0,0,0,0,40,40
	.byte	40,40,0,0,0,0,40,40,40,40,40,40,0,40,40,40
	.byte	40,-10,-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40
	.byte	40,40,-10,-10,-10,-10,-10,40,40,40,-10,-10,103,103,103,40
	.byte	40,40,40,-10,103,103,103,0,40,40,40,40,40,103,0,0
	.byte	40,40,40,40,0,0,0,40,40,40,0,0,0,0,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,0,40,-10,-10,-10,40
	.byte	40,40,103,0,-10,-10,40,40,40,40,103,103,0,40,40,40
	.byte	40,103,103,103,103,0,40,40,40,103,103,103,103,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,40,-10,-10,-10,0,40,40,40,40,40,103,103,0
	.byte	40,40,40,40,40,0,103,103,40,40,40,40,103,103,103,103
	.byte	40,-10,103,103,40,40,40,40,0,-10,-10,-10,40,40,40,40
	.byte	0,0,0,-10,40,40,40,40,-10,-10,-10,-10,40,40,40,40
	.byte	0,0,0,-10,40,40,40,40,103,0,0,-10,40,40,40,40
	.byte	103,103,0,40,-10,40,40,40,103,103,0,40,40,40,40,40
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,103,103
	.byte	40,40,40,40,40,40,103,103,40,40,40,40,40,40,103,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	103,0,-10,40,40,40,40,40,103,0,-10,-10,40,40,40,40
	.byte	103,-10,-10,-10,40,40,40,40,0,0,0,-10,40,40,40,40
	.byte	0,-10,-10,40,40,40,40,40,0,-10,-10,-10,40,40,40,40
	.byte	-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	40,40,103,40,0,0,0,0,103,103,103,40,0,0,0,0
	.byte	40,103,103,-10,-10,-10,-10,-10,40,103,103,-10,-10,-10,-10,-10
	.byte	40,103,103,-10,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,40,40,0,0
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,0,40,40,40
	.byte	-10,-10,-10,-10,0,40,40,40,-10,-10,-10,0,0,40,40,40
	.byte	-10,-10,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	-10,-10,40,40,40,40,40,40,-10,-10,-10,40,40,40,40,40
	.byte	-10,-10,-10,40,40,40,40,40,-10,-10,-10,40,40,40,40,40
	.byte	-10,-10,40,40,40,40,40,40,103,-10,40,40,40,40,40,40
	.byte	103,103,40,40,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,0,0,0,0,40,40
	.byte	40,0,0,0,0,0,0,40,40,-10,-10,-10,-10,-10,-10,-10
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,103,40,40,40,40,40,103,103,103,-10,-10,-10,-10,40
	.byte	40,103,103,-10,-10,-10,-10,-10,40,103,103,-10,-10,-10,-10,-10
	.byte	40,40,103,-10,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	40,-10,-10,-10,0,0,0,0,40,40,103,103,0,103,0,0
	.byte	40,40,0,103,103,103,103,0,40,103,103,103,103,103,0,0
	.byte	-10,-10,103,103,103,103,0,0,-10,-10,103,103,103,103,103,-10
	.byte	-10,-10,-10,-10,103,103,0,-10,-10,-10,-10,-10,103,0,0,-10
	.byte	-10,40,40,40,40,40,40,40,-10,40,40,40,40,40,40,40
	.byte	40,-10,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	-10,-10,-10,40,40,40,40,40,-10,-10,-10,-10,40,40,40,40
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,0,0,0,0,0,40,-10,-10,0,0,0,0,0
	.byte	40,40,40,0,0,0,0,0,40,40,40,0,0,0,0,0
	.byte	40,40,40,0,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	-10,-10,-10,-10,-10,-10,40,40,0,-10,-10,-10,-10,-10,40,40
	.byte	0,0,-10,-10,-10,-10,-10,40,0,0,0,-10,-10,-10,-10,40
	.byte	0,0,-10,-10,-10,-10,-10,40,0,0,-10,-10,-10,-10,40,40
	.byte	0,-10,-10,-10,-10,-10,40,40,0,103,103,-10,-10,40,40,40
	.byte	40,40,40,-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,-10,-10,-10,-10,-10,-10,-10
	.byte	-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,40
	.byte	-10,-10,-10,-10,-10,-10,-10,40,-10,-10,-10,-10,-10,-10,40,40
	.byte	103,103,103,103,40,40,40,40,-10,103,103,103,-10,40,40,40
	.byte	-10,103,103,-10,-10,40,40,40,-10,-10,-10,-10,40,40,40,40
	.byte	-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10,-10,40
	.byte	-10,-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40
	.byte	40,-10,-10,-10,-10,40,40,40,40,40,-10,103,-10,40,40,40
	.byte	40,40,103,103,103,0,40,40,40,40,103,103,0,0,40,40
	.byte	40,0,0,0,0,40,40,40,0,0,0,0,40,40,40,40
	.byte	-10,-10,-10,-10,-10,-10,-10,40,-10,-10,-10,-10,-10,-10,-10,40
	.byte	40,-10,-10,-10,-10,-10,103,40,40,40,-10,-10,-10,103,103,0
	.byte	40,40,40,-10,103,103,103,0,40,40,40,40,40,103,0,0
	.byte	40,40,40,40,0,0,0,40,40,40,40,0,0,0,40,40
	.byte	40,40,40,40,40,40,40,40,0,40,40,40,40,40,40,40
	.byte	0,0,40,40,40,40,40,40,-10,-10,-10,40,40,40,40,40
	.byte	0,0,0,-10,40,40,40,40,103,0,0,-10,40,40,40,40
	.byte	103,103,0,40,-10,40,40,40,103,103,0,40,40,40,40,40
	.byte	103,0,40,40,40,40,40,40,103,0,40,40,40,40,40,40
	.byte	103,40,40,40,40,40,40,40,0,0,40,40,40,40,40,40
	.byte	0,-10,-10,0,40,40,40,40,0,-10,-10,-10,40,40,40,40
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,0,-10,40,40
	.byte	-10,-10,-10,-10,0,-10,-10,-10,-10,-10,-10,-10,0,-10,-10,-10
	.byte	-10,-10,-10,-10,0,-10,-10,-10,-10,-10,-10,0,0,-10,-10,103
	.byte	-10,-10,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,-10,103,40,0,40,40,40,40
	.byte	103,103,0,0,-10,-10,-10,40,103,103,103,0,-10,-10,-10,-10
	.byte	40,103,103,0,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,-10,-10,-10,0,0,0,0,40,40,103,103,0,103,0,0
	.byte	40,40,0,103,103,103,103,0,40,103,103,103,103,103,0,0
	.byte	40,40,103,103,103,103,0,0,40,40,103,103,103,103,103,-10
	.byte	40,40,40,40,103,103,0,0,40,40,40,40,103,0,0,0
	.byte	40,40,40,0,0,0,0,0,40,40,40,0,0,0,0,0
	.byte	40,40,40,0,0,0,0,0,40,40,-10,0,0,0,0,0
	.byte	40,40,-10,0,0,0,0,0,40,-10,-10,-10,0,0,0,0
	.byte	-10,-10,-10,-10,0,0,0,0,-10,-10,-10,-10,0,0,0,0
	.byte	40,40,40,40,40,40,40,-10,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,103,-10,-10,-10,40,40,40,103,103,103,-10,-10
	.byte	40,40,103,103,103,103,-10,-10,40,40,40,103,103,103,-10,-10
	.byte	40,40,40,40,103,40,-10,40,40,40,40,40,40,40,40,40
	.byte	-10,-10,-10,-10,-10,0,0,-10,-10,-10,-10,40,-10,-10,-10,-10
	.byte	-10,-10,40,-10,-10,-10,-10,-10,-10,40,-10,-10,-10,-10,-10,-10
	.byte	40,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10,-10
	.byte	-10,-10,-10,-10,-10,-10,-10,40,-10,-10,-10,-10,-10,-10,40,40
	.byte	40,40,40,40,10,10,10,10,40,40,40,10,10,10,10,10
	.byte	40,40,10,10,10,10,10,10,40,40,10,10,103,103,103,10
	.byte	40,10,40,103,103,10,103,103,10,10,40,40,10,-16,103,10
	.byte	10,10,40,103,103,103,103,10,10,10,40,103,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	10,40,40,40,40,40,40,40,10,10,40,40,40,40,40,40
	.byte	10,10,40,40,40,40,40,40,10,10,40,40,40,40,40,40
	.byte	103,10,40,40,40,40,40,40,103,10,40,40,40,40,40,40
	.byte	10,10,40,40,103,103,103,103,10,10,40,40,103,103,103,103
	.byte	10,10,40,40,40,103,103,103,10,10,40,40,40,103,10,10
	.byte	10,10,40,40,10,10,10,10,10,10,40,40,10,10,10,10
	.byte	10,10,40,40,10,10,10,10,10,10,40,40,10,10,10,10
	.byte	10,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	10,10,10,40,40,40,40,40,10,10,-16,-16,40,40,40,40
	.byte	10,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,-16,-16,-16,40,40,-16,-16,-16,-16,-16,-16,40,40
	.byte	10,10,40,40,10,10,10,10,10,10,103,40,10,10,10,10
	.byte	103,10,103,40,10,10,10,10,103,103,103,-16,-16,10,103,103
	.byte	103,103,103,-16,-16,10,10,103,40,103,103,-16,-16,103,103,103
	.byte	40,40,40,40,40,-16,103,103,40,40,40,40,40,-16,103,103
	.byte	10,-16,-16,-16,-16,-16,40,40,10,-16,-16,-16,-16,-16,40,40
	.byte	10,10,-16,-16,-16,-16,40,40,10,10,-16,-16,-16,-16,40,40
	.byte	10,-16,-16,-16,-16,-16,40,40,103,-16,-16,-16,-16,40,40,40
	.byte	103,-16,-16,-16,-16,40,40,40,103,-16,-16,10,40,40,40,40
	.byte	40,40,40,40,40,40,-16,-16,40,40,40,40,40,-16,-16,-16
	.byte	40,40,40,40,-16,-16,-16,-16,40,40,40,40,-16,-16,-16,-16
	.byte	40,40,40,-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16
	.byte	40,40,-16,-16,-16,-16,-16,-16,40,40,-16,-16,-16,-16,-16,-16
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,-16,40,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,40,-16,-16,40,40,40
	.byte	-16,40,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40
	.byte	40,40,-16,-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,40
	.byte	40,40,40,40,103,-16,-16,40,40,40,40,103,103,103,40,40
	.byte	10,10,10,103,103,103,40,40,40,10,10,10,10,10,40,40
	.byte	40,40,10,10,10,10,40,40,40,40,40,40,10,40,40,40
	.byte	40,-16,-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40
	.byte	40,40,-16,-16,-16,-16,-16,40,40,40,-16,-16,103,103,103,40
	.byte	40,40,40,-16,103,103,103,10,40,40,40,40,40,103,10,10
	.byte	40,40,40,40,10,10,10,40,40,40,10,10,10,10,40,40
	.byte	40,40,40,40,40,40,-16,-16,40,40,40,40,40,40,-16,-16
	.byte	40,40,40,40,40,-16,-16,-16,40,40,40,40,40,-16,-16,-16
	.byte	40,40,40,40,-16,-16,-16,-16,40,40,40,40,-16,-16,-16,-16
	.byte	40,40,40,40,-16,-16,-16,-16,40,40,40,40,-16,-16,-16,-16
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,40,40,40,40
	.byte	-16,-16,-16,40,40,40,40,40,-16,-16,40,40,40,40,40,40
	.byte	-16,40,40,40,40,40,40,40,-16,-16,40,40,40,40,40,40
	.byte	40,40,40,40,-16,-16,-16,-16,40,40,40,40,40,-16,-16,-16
	.byte	40,40,40,40,40,-16,-16,-16,40,40,40,40,40,40,-16,-16
	.byte	40,40,40,40,40,40,-16,-16,40,40,40,40,40,40,40,103
	.byte	40,40,40,40,40,40,10,10,40,40,40,40,40,10,10,10
	.byte	-16,-16,-16,40,40,40,40,40,-16,-16,-16,10,40,40,40,40
	.byte	-16,-16,-16,10,40,40,40,40,-16,-16,103,10,40,40,40,40
	.byte	103,103,10,10,40,40,40,40,103,103,10,40,40,40,40,40
	.byte	10,10,10,40,40,40,40,40,10,10,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,10
	.byte	40,40,40,40,40,40,10,10,40,40,40,40,40,40,10,10
	.byte	40,40,10,10,40,40,40,40,40,10,10,10,40,40,40,40
	.byte	40,10,10,40,40,40,40,40,10,10,40,40,40,40,40,40
	.byte	10,10,40,40,40,40,40,40,10,40,40,40,40,40,40,40
	.byte	10,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,10,10,10,10,40,40,40,10,10,10,10,10
	.byte	40,40,10,10,10,10,10,10,40,40,10,10,103,103,103,10
	.byte	40,40,40,103,103,10,103,103,40,40,40,40,10,-16,103,10
	.byte	40,40,40,103,103,103,103,10,40,40,40,103,103,103,103,103
	.byte	40,40,40,40,40,10,10,40,40,40,40,40,10,10,10,40
	.byte	10,40,40,40,10,10,40,40,10,10,40,10,10,10,40,40
	.byte	10,10,103,10,10,40,40,40,10,10,103,103,10,40,40,40
	.byte	103,10,103,103,103,40,40,40,103,10,103,103,103,40,40,40
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,103,103
	.byte	40,40,40,40,40,40,103,103,40,40,40,40,40,40,103,10
	.byte	40,40,40,40,40,10,10,10,40,40,40,40,40,10,10,10
	.byte	40,40,40,40,10,10,10,10,40,40,40,40,10,10,10,10
	.byte	10,-16,-16,-16,-16,40,40,40,-16,10,-16,-16,-16,40,40,40
	.byte	10,10,10,-16,40,40,40,40,10,10,10,10,40,40,40,40
	.byte	10,-16,-16,-16,40,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	40,40,103,40,10,10,10,10,103,103,103,40,10,10,10,10
	.byte	40,103,103,-16,-16,-16,-16,-16,40,103,103,-16,-16,-16,-16,-16
	.byte	40,103,103,-16,-16,-16,-16,-16,40,40,40,40,-16,-16,-16,-16
	.byte	40,40,40,40,40,40,-16,-16,40,40,40,40,40,40,10,10
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,10,40,40,40
	.byte	-16,-16,-16,-16,10,40,40,40,-16,-16,-16,10,10,40,40,40
	.byte	-16,-16,10,10,10,40,40,40,10,10,10,10,10,40,40,40
	.byte	-16,-16,40,40,40,40,40,40,-16,-16,-16,40,40,40,40,40
	.byte	-16,-16,-16,40,40,40,40,40,-16,-16,-16,40,40,40,40,40
	.byte	-16,-16,40,40,40,40,40,40,103,-16,40,40,40,40,40,40
	.byte	103,103,40,40,40,40,40,40,10,10,10,40,40,40,40,40
	.byte	10,40,40,40,40,40,40,40,10,10,40,40,40,40,40,40
	.byte	10,10,10,40,40,40,40,40,40,10,10,10,40,40,40,40
	.byte	40,40,10,10,10,40,40,40,40,40,40,10,10,10,40,40
	.byte	40,40,40,40,10,10,10,40,40,40,40,40,40,10,10,10
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,10,10,10,10,40,40,40,10,10,10,10,10,40,40
	.byte	10,10,10,10,10,10,10,40,10,10,103,103,103,10,10,10
	.byte	40,40,40,40,40,40,10,10,40,40,40,40,40,40,40,10
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	10,40,40,40,40,40,40,40,10,10,103,103,40,40,40,40
	.byte	10,10,10,103,40,40,40,40,40,103,10,103,103,-16,-16,40
	.byte	40,103,103,103,-16,-16,-16,-16,40,40,103,103,-16,-16,-16,-16
	.byte	40,40,40,-16,-16,-16,-16,-16,40,40,40,40,40,-16,-16,-16
	.byte	40,103,103,10,103,103,10,10,40,40,10,-16,103,10,10,10
	.byte	40,103,103,103,103,10,103,10,40,103,103,103,103,103,103,10
	.byte	-16,40,-16,-16,103,103,10,40,-16,-16,103,103,103,103,10,10
	.byte	-16,-16,103,-16,10,10,10,10,-16,-16,-16,-16,10,10,10,10
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	10,-16,-16,40,40,40,40,40,-16,-16,-16,-16,40,40,40,40
	.byte	-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,10,10,10,10,10,40,-16,-16,10,10,10,10,10
	.byte	40,40,40,10,10,10,10,10,40,40,40,10,10,10,10,10
	.byte	40,40,40,10,10,10,10,10,40,40,40,40,10,10,10,10
	.byte	40,40,40,40,10,10,10,10,40,40,40,40,10,10,10,10
	.byte	-16,-16,-16,-16,-16,-16,40,40,10,-16,-16,-16,-16,-16,40,40
	.byte	10,10,-16,-16,-16,-16,-16,40,10,10,10,-16,-16,-16,-16,40
	.byte	10,10,-16,-16,-16,-16,-16,40,10,10,-16,-16,-16,-16,40,40
	.byte	10,-16,-16,-16,-16,-16,40,40,10,103,103,-16,-16,40,40,40
	.byte	40,40,40,-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16
	.byte	40,40,-16,-16,-16,-16,-16,-16,40,-16,-16,-16,-16,-16,-16,-16
	.byte	-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,40
	.byte	-16,-16,-16,-16,-16,-16,-16,40,-16,-16,-16,-16,-16,-16,40,40
	.byte	103,103,103,103,40,40,40,40,-16,103,103,103,-16,40,40,40
	.byte	-16,103,103,-16,-16,40,40,40,-16,-16,-16,-16,40,40,40,40
	.byte	-16,-16,-16,-16,40,40,40,40,-16,-16,-16,-16,-16,40,40,40
	.byte	-16,-16,-16,-16,-16,-16,40,40,-16,-16,-16,-16,-16,-16,-16,40
	.byte	-16,-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,40,40
	.byte	40,-16,-16,-16,-16,40,40,40,40,40,-16,103,-16,40,40,40
	.byte	40,40,103,103,103,10,40,40,40,40,103,103,10,10,40,40
	.byte	40,10,10,10,10,40,40,40,10,10,10,10,40,40,40,40
	.byte	-16,-16,-16,-16,-16,-16,-16,40,-16,-16,-16,-16,-16,-16,-16,40
	.byte	40,-16,-16,-16,-16,-16,103,40,40,40,-16,-16,-16,103,103,10
	.byte	40,40,40,-16,103,103,103,10,40,40,40,40,40,103,10,10
	.byte	40,40,40,40,10,10,10,40,40,40,40,10,10,10,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,10,10,10
	.byte	40,40,40,40,10,10,10,10,40,40,40,10,10,10,10,10
	.byte	40,40,40,10,10,103,103,103,40,40,40,40,103,103,10,103
	.byte	40,40,40,40,40,10,10,40,40,40,40,40,10,10,10,40
	.byte	40,40,40,40,10,10,40,40,10,40,40,10,10,10,40,40
	.byte	10,103,103,10,10,40,40,40,10,10,103,103,10,40,40,40
	.byte	10,10,10,103,103,40,40,40,103,10,10,103,103,40,40,40
	.byte	40,40,40,-16,-16,10,-16,103,40,40,-16,-16,103,103,103,103
	.byte	40,40,-16,-16,103,103,103,103,40,40,-16,-16,-16,103,103,103
	.byte	40,40,-16,-16,-16,103,103,103,40,40,40,-16,-16,-16,103,10
	.byte	40,40,40,40,-16,-16,10,10,40,40,40,40,40,103,103,103
	.byte	10,10,10,40,40,40,40,40,10,103,10,40,40,40,40,40
	.byte	103,103,10,40,40,40,40,40,103,10,40,10,10,10,40,40
	.byte	103,10,10,-16,-16,10,10,40,10,10,-16,-16,-16,-16,10,10
	.byte	10,-16,-16,-16,-16,-16,-16,10,10,-16,-16,-16,-16,-16,-16,10
	.byte	40,40,40,40,-16,103,103,103,40,40,-16,-16,-16,103,103,103
	.byte	40,-16,-16,-16,-16,-16,103,103,40,-16,-16,-16,-16,-16,-16,103
	.byte	-16,-16,-16,-16,-16,-16,-16,10,-16,-16,-16,-16,-16,-16,-16,10
	.byte	-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16
	.byte	103,-16,-16,-16,-16,-16,-16,10,103,-16,-16,-16,-16,-16,-16,10
	.byte	-16,-16,-16,-16,-16,-16,-16,10,-16,-16,-16,-16,-16,-16,-16,10
	.byte	-16,-16,-16,-16,-16,-16,10,10,10,10,-16,-16,-16,10,10,-16
	.byte	10,10,10,10,10,10,-16,-16,-16,-16,-16,-16,-16,-16,-16,-16
	.byte	40,-16,-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16,-16
	.byte	40,40,-16,-16,-16,-16,-16,-16,40,40,40,-16,-16,-16,-16,-16
	.byte	40,40,40,-16,-16,-16,-16,-16,40,40,40,40,-16,-16,-16,-16
	.byte	40,40,40,40,-16,-16,-16,-16,40,40,40,40,40,-16,-16,40
	.byte	40,40,10,40,40,40,40,40,40,40,10,10,40,40,40,40
	.byte	-16,103,103,10,40,40,40,40,-16,103,103,10,10,40,40,40
	.byte	-16,-16,103,103,10,40,40,40,-16,40,103,103,10,40,40,40
	.byte	40,40,40,103,10,40,40,40,40,40,10,10,10,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,10,10,10,10
	.byte	40,40,40,10,10,10,10,10,40,40,10,10,10,10,10,10
	.byte	40,40,10,10,103,103,103,10,40,40,40,103,103,10,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,10,40,40,40,40,40,40,40
	.byte	10,10,40,40,40,40,40,40,10,10,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,10,10,10,10,10,10,10,10
	.byte	40,10,10,10,10,10,10,10,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,-16
	.byte	40,40,103,103,103,103,-16,-16,10,10,10,10,103,103,-16,-16
	.byte	10,10,10,103,103,103,-16,-16,40,40,40,103,103,40,-16,-16
	.byte	40,40,40,40,10,-16,103,10,40,40,40,103,103,103,103,10
	.byte	40,40,40,103,103,103,103,103,-16,-16,-16,40,-16,-16,103,103
	.byte	-16,-16,-16,-16,103,103,103,103,-16,-16,-16,-16,103,10,103,10
	.byte	-16,-16,-16,-16,-16,10,10,10,-16,-16,-16,-16,-16,103,103,103
	.byte	10,10,40,40,40,40,40,40,103,10,40,40,40,40,40,40
	.byte	103,10,40,40,40,40,40,40,103,40,10,10,40,40,40,40
	.byte	10,10,10,10,10,10,40,40,10,10,10,-16,-16,10,10,40
	.byte	10,10,-16,-16,-16,-16,10,40,10,-16,-16,-16,-16,-16,10,40
	.byte	40,40,40,40,40,0,40,40,40,40,103,40,0,0,0,40
	.byte	40,103,103,103,103,103,0,0,40,40,103,103,0,103,0,0
	.byte	103,40,40,103,103,103,0,0,103,103,40,103,103,103,0,0
	.byte	103,103,103,103,103,0,0,0,40,40,103,103,103,103,0,0
	.byte	40,103,103,103,-10,-10,-10,-10,40,103,-10,-10,-10,-10,-10,0
	.byte	40,-10,-10,-10,-10,-10,0,0,40,40,-10,-10,-10,-10,0,0
	.byte	40,40,40,-10,-10,0,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,0,0,0
	.byte	0,103,103,103,103,40,0,40,0,0,103,0,0,-10,-10,40
	.byte	0,0,0,0,-10,-10,-10,40,0,0,0,-10,-10,-10,-10,-10
	.byte	0,0,0,-10,-10,-10,-10,-10,0,0,0,-10,-10,-10,-10,-10
	.byte	0,0,0,-10,-10,103,103,-10,0,0,0,-10,103,103,103,40
	.byte	40,-10,-10,-10,-10,-10,0,0,-10,-10,-10,-10,-10,-10,-10,103
	.byte	-10,-10,-10,-10,-10,-10,103,103,-10,-10,-10,-10,-10,-10,103,103
	.byte	-10,-10,-10,-10,0,-10,103,103,-10,-10,-10,-10,0,-10,-10,103
	.byte	-10,-10,-10,-10,-10,0,-10,-10,40,103,103,-10,-10,0,-10,-10
	.byte	0,0,0,0,-10,103,103,0,103,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,103,40,103,103,103,103,103,103,103,40
	.byte	-10,-10,103,103,103,103,40,40,103,-10,-10,40,40,40,40,40
	.byte	-10,-10,40,40,40,40,40,40,-10,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,-10,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,103,103,-10,-10
	.byte	40,40,40,103,103,103,103,-10,40,40,103,103,103,103,0,40
	.byte	40,0,0,0,0,0,0,40,0,0,0,0,40,40,40,40
	.byte	-10,103,103,103,-10,40,40,40,-10,103,103,103,0,40,40,40
	.byte	-10,103,103,0,0,40,40,40,-10,103,0,0,40,40,40,40
	.byte	-10,0,0,40,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	0,0,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,10,40,40,40,40,103,40,10,10,10,40
	.byte	40,103,103,103,103,103,10,10,40,40,103,103,10,103,10,10
	.byte	103,40,40,103,103,103,10,10,103,103,40,103,103,103,10,10
	.byte	103,103,103,103,103,10,10,10,40,40,103,103,103,103,10,10
	.byte	40,103,103,103,-16,-16,-16,-16,40,103,-16,-16,-16,-16,-16,10
	.byte	40,-16,-16,-16,-16,-16,10,10,40,40,-16,-16,-16,-16,10,10
	.byte	40,40,40,-16,-16,10,10,10,40,40,40,40,40,10,10,10
	.byte	40,40,40,40,40,10,10,10,40,40,40,40,40,10,10,10
	.byte	10,103,103,103,103,40,10,40,10,10,103,10,10,-16,-16,40
	.byte	10,10,10,10,-16,-16,-16,40,10,10,10,-16,-16,-16,-16,-16
	.byte	10,10,10,-16,-16,-16,-16,-16,10,10,10,-16,-16,-16,-16,-16
	.byte	10,10,10,-16,-16,103,103,-16,10,10,10,-16,103,103,103,40
	.byte	40,-16,-16,-16,-16,-16,10,10,-16,-16,-16,-16,-16,-16,-16,103
	.byte	-16,-16,-16,-16,-16,-16,103,103,-16,-16,-16,-16,-16,-16,103,103
	.byte	-16,-16,-16,-16,10,-16,103,103,-16,-16,-16,-16,10,-16,-16,103
	.byte	-16,-16,-16,-16,-16,10,-16,-16,40,103,103,-16,-16,10,-16,-16
	.byte	10,10,10,10,-16,103,103,10,103,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,103,40,103,103,103,103,103,103,103,40
	.byte	-16,-16,103,103,103,103,40,40,103,-16,-16,40,40,40,40,40
	.byte	-16,-16,40,40,40,40,40,40,-16,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,-16,40,40,40,40,40,40,-16,-16
	.byte	40,40,40,40,40,-16,-16,-16,40,40,40,40,103,103,-16,-16
	.byte	40,40,40,103,103,103,103,-16,40,40,103,103,103,103,10,40
	.byte	40,10,10,10,10,10,10,40,10,10,10,10,40,40,40,40
	.byte	-16,103,103,103,-16,40,40,40,-16,103,103,103,10,40,40,40
	.byte	-16,103,103,10,10,40,40,40,-16,103,10,10,40,40,40,40
	.byte	-16,10,10,40,40,40,40,40,10,10,10,40,40,40,40,40
	.byte	10,10,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,0,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,0,0,103,0,0
	.byte	40,40,40,0,103,103,103,0,40,40,40,40,103,0,103,0
	.byte	40,40,40,103,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,0,40,40,40,40,40,40,40
	.byte	0,0,40,40,40,40,40,40,0,0,40,40,40,40,40,40
	.byte	0,0,40,40,40,40,40,40,103,0,40,40,40,40,40,40
	.byte	103,0,40,40,40,40,40,40,103,0,40,40,40,40,40,40
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,103,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,0,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,0,-10,-10,-10,40,40,40,40,0,-10,-10,-10
	.byte	0,40,40,40,40,40,40,40,0,-10,40,40,40,40,40,40
	.byte	-10,-10,-10,-10,40,40,40,40,-10,-10,0,0,0,40,40,40
	.byte	-10,0,0,0,0,0,40,40,-10,0,0,0,0,0,40,40
	.byte	-10,0,0,0,0,0,0,40,-10,0,0,0,0,103,103,40
	.byte	40,40,40,0,0,-10,-10,-10,40,40,40,0,0,-10,-10,-10
	.byte	40,40,40,103,103,0,-10,-10,40,40,40,103,103,103,-10,-10
	.byte	40,40,40,103,103,103,40,-10,103,103,103,103,103,40,40,0
	.byte	103,103,103,103,40,40,0,-10,103,103,103,40,40,0,-10,0
	.byte	-10,-10,0,0,103,103,103,103,-10,-10,-10,0,103,103,103,103
	.byte	-10,-10,-10,-10,-10,103,103,103,-10,-10,-10,-10,-10,40,103,103
	.byte	-10,0,0,0,0,40,103,103,0,-10,-10,-10,-10,103,103,103
	.byte	-10,-10,-10,-10,103,103,103,40,-10,-10,-10,-10,103,103,103,40
	.byte	40,40,40,40,0,40,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,40
	.byte	40,40,40,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40
	.byte	0,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,40,40,40,40,-10,40,-10,-10,40,40,40,40
	.byte	40,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	-10,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10,-10,40,40
	.byte	40,40,-10,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10,40
	.byte	40,40,40,40,103,-10,-10,40,40,40,40,103,103,103,40,40
	.byte	0,0,0,103,103,103,40,40,40,0,0,0,0,0,40,40
	.byte	40,40,0,0,0,0,40,40,40,40,40,40,0,40,40,40
	.byte	40,-10,-10,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40
	.byte	40,40,-10,-10,-10,103,40,40,40,40,-10,-10,103,103,103,40
	.byte	40,40,40,40,103,103,103,0,40,40,40,40,103,103,0,0
	.byte	40,40,40,0,0,0,0,40,40,40,0,0,0,0,40,40
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,0,0,103,0,40,40,40,40,0,103,103,103
	.byte	40,40,40,40,40,103,0,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,103,103
	.byte	0,0,40,40,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	0,0,0,40,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	0,103,0,40,40,40,40,40,103,103,0,40,40,40,40,40
	.byte	103,103,0,40,40,40,40,40,103,0,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,103,40,40,40,40,40,40,40,0
	.byte	40,40,40,40,40,40,0,-10,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	103,0,40,40,40,40,40,40,-10,-10,-10,40,40,40,40,40
	.byte	-10,0,0,-10,40,40,40,40,0,0,0,0,-10,40,40,40
	.byte	0,0,0,0,-10,40,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,103,103,0,40,40,40
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,40,40,40,0
	.byte	40,40,40,40,103,40,40,103,40,40,40,103,103,103,103,103
	.byte	40,40,40,103,103,103,103,103,40,40,40,40,103,103,0,0
	.byte	0,103,103,103,0,40,40,40,-10,103,103,103,-10,40,40,40
	.byte	-10,103,103,103,-10,40,40,40,103,103,103,103,0,40,40,40
	.byte	103,103,103,-10,-10,40,40,40,103,103,103,-10,-10,40,40,40
	.byte	103,103,-10,-10,-10,40,40,40,-10,-10,-10,-10,-10,40,40,40
	.byte	40,40,40,40,40,0,-10,0,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	-10,-10,-10,-10,40,40,40,40,-10,-10,-10,40,40,40,40,40
	.byte	-10,-10,-10,40,40,40,40,40,-10,-10,40,40,40,40,40,40
	.byte	-10,40,40,40,40,40,40,40,-10,40,40,40,40,40,40,40
	.byte	-10,40,40,40,40,40,40,40,-10,-10,40,40,40,40,40,40
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,40,-10,-10,-10,40,40,40,40,40,40,-10,-10
	.byte	40,40,40,40,40,40,40,-10,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,-10,-10,-10,-10,-10,-10,-10,40,-10,-10,-10,-10,-10,40,40
	.byte	40,-10,-10,-10,-10,-10,40,40,40,40,103,103,103,40,40,40
	.byte	103,0,103,103,103,0,103,103,0,0,0,0,0,0,103,103
	.byte	40,40,40,40,95,95,40,40,40,40,40,40,40,95,95,40
	.byte	40,40,40,40,40,40,95,95,40,40,40,40,40,40,95,95
	.byte	40,40,55,95,40,95,95,95,40,40,55,55,95,95,95,55
	.byte	40,55,55,55,55,95,55,40,40,55,55,55,55,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,95,95,95
	.byte	40,40,40,40,95,95,95,95,40,40,40,40,32,32,32,32
	.byte	40,40,40,40,32,32,32,95,40,40,40,40,40,55,55,95
	.byte	40,40,40,40,40,95,55,55,40,40,40,40,55,55,55,55
	.byte	40,32,55,55,40,40,40,40,95,32,32,32,40,40,40,40
	.byte	95,95,95,32,40,40,40,40,32,32,32,32,40,40,40,40
	.byte	95,95,95,32,40,40,40,40,55,95,95,32,40,40,40,40
	.byte	55,55,95,40,32,40,40,40,55,55,95,40,40,40,40,40
	.byte	40,40,40,40,40,55,55,55,40,40,40,40,40,55,55,55
	.byte	40,40,40,40,40,40,55,55,40,40,40,40,40,40,55,95
	.byte	40,40,40,40,40,95,95,95,40,40,40,40,40,95,95,95
	.byte	40,40,40,40,95,95,95,95,40,40,40,40,95,95,95,95
	.byte	55,95,32,40,40,40,40,40,55,95,32,32,40,40,40,40
	.byte	55,32,32,32,40,40,40,40,95,95,95,32,40,40,40,40
	.byte	95,32,32,40,40,40,40,40,95,32,32,32,40,40,40,40
	.byte	32,32,32,32,40,40,40,40,32,32,32,32,32,40,40,40
	.byte	40,40,55,40,95,95,95,95,55,55,55,40,95,95,95,95
	.byte	40,55,55,32,32,32,32,32,40,55,55,32,32,32,32,32
	.byte	40,55,55,32,32,32,32,32,40,40,40,40,32,32,32,32
	.byte	40,40,40,40,40,40,32,32,40,40,40,40,40,40,95,95
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,32,40,40,40
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,95,40,40,40
	.byte	32,32,32,32,95,40,40,40,32,32,32,95,95,40,40,40
	.byte	32,32,95,95,95,40,40,40,95,95,95,95,95,40,40,40
	.byte	40,40,40,40,40,40,32,32,40,40,40,40,40,32,32,32
	.byte	40,40,40,40,32,32,32,32,40,40,40,40,32,32,32,32
	.byte	40,40,40,32,32,32,32,32,40,40,40,32,32,32,32,32
	.byte	40,40,32,32,32,32,32,32,40,40,32,32,32,32,32,32
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,32,40,40,40
	.byte	32,32,32,32,40,40,40,40,32,32,32,32,32,40,40,40
	.byte	32,32,32,32,32,40,40,40,32,32,40,32,32,40,40,40
	.byte	32,40,32,32,32,32,40,40,40,32,32,32,32,32,40,40
	.byte	40,40,32,32,32,32,32,32,40,40,40,32,32,32,32,40
	.byte	40,40,40,40,55,32,32,40,40,40,40,55,55,55,40,40
	.byte	95,95,95,55,55,55,40,40,40,95,95,95,95,95,40,40
	.byte	40,40,95,95,95,95,40,40,40,40,40,40,95,40,40,40
	.byte	40,32,32,32,32,32,32,40,40,40,32,32,32,32,32,40
	.byte	40,40,32,32,32,32,32,40,40,40,32,32,55,55,55,40
	.byte	40,40,40,32,55,55,55,95,40,40,40,40,40,55,95,95
	.byte	40,40,40,40,95,95,95,40,40,40,95,95,95,95,40,40
	.byte	40,40,40,40,40,40,32,32,40,40,40,40,40,40,32,32
	.byte	40,40,40,40,40,32,32,32,40,40,40,40,40,32,32,32
	.byte	40,40,40,40,32,32,32,32,40,40,40,40,32,32,32,32
	.byte	40,40,40,40,32,32,32,32,40,40,40,40,32,32,32,32
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,32,40,40,40
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,40,40,40,40
	.byte	32,32,32,40,40,40,40,40,32,32,40,40,40,40,40,40
	.byte	32,40,40,40,40,40,40,40,32,32,40,40,40,40,40,40
	.byte	40,40,40,40,32,32,32,32,40,40,40,40,40,32,32,32
	.byte	40,40,40,40,40,32,32,32,40,40,40,40,40,40,32,32
	.byte	40,40,40,40,40,40,32,32,40,40,40,40,40,40,40,55
	.byte	40,40,40,40,40,40,95,95,40,40,40,40,40,95,95,95
	.byte	32,32,40,40,40,40,40,40,32,32,32,40,40,40,40,40
	.byte	32,32,32,40,40,40,40,40,32,32,32,40,40,40,40,40
	.byte	32,32,40,40,40,40,40,40,55,32,40,40,40,40,40,40
	.byte	55,55,40,40,40,40,40,40,95,95,95,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,95,95,95,95,40,40
	.byte	40,95,95,95,95,95,95,40,40,32,32,32,32,32,32,32
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,55,40,40,40,40,40,55,55,55,32,32,32,32,40
	.byte	40,55,55,32,32,32,32,32,40,55,55,32,32,32,32,32
	.byte	40,40,55,32,32,32,32,32,40,40,40,40,32,32,32,32
	.byte	40,32,32,32,95,95,95,95,40,40,55,55,95,55,95,95
	.byte	40,40,95,55,55,55,55,95,40,55,55,55,55,55,95,95
	.byte	32,32,55,55,55,55,95,95,32,32,55,55,55,55,55,32
	.byte	32,32,32,32,55,55,95,32,32,32,32,32,55,95,95,32
	.byte	32,40,40,40,40,40,40,40,32,40,40,40,40,40,40,40
	.byte	40,32,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	32,32,32,40,40,40,40,40,32,32,32,32,40,40,40,40
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,32,40,40,40
	.byte	32,32,32,95,95,95,95,95,40,32,32,95,95,95,95,95
	.byte	40,40,40,95,95,95,95,95,40,40,40,95,95,95,95,95
	.byte	40,40,40,95,95,95,95,95,40,40,40,40,95,95,95,95
	.byte	40,40,40,40,95,95,95,95,40,40,40,40,95,95,95,95
	.byte	32,32,32,32,32,32,40,40,95,32,32,32,32,32,40,40
	.byte	95,95,32,32,32,32,32,40,95,95,95,32,32,32,32,40
	.byte	95,95,32,32,32,32,32,40,95,95,32,32,32,32,40,40
	.byte	95,32,32,32,32,32,40,40,95,55,55,32,32,40,40,40
	.byte	40,40,40,32,32,32,32,32,40,40,40,32,32,32,32,32
	.byte	40,40,32,32,32,32,32,32,40,32,32,32,32,32,32,32
	.byte	32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,40
	.byte	32,32,32,32,32,32,32,40,32,32,32,32,32,32,40,40
	.byte	55,55,55,55,40,40,40,40,32,55,55,55,32,40,40,40
	.byte	32,55,55,32,32,40,40,40,32,32,32,32,40,40,40,40
	.byte	32,32,32,32,40,40,40,40,32,32,32,32,32,40,40,40
	.byte	32,32,32,32,32,32,40,40,32,32,32,32,32,32,32,40
	.byte	32,32,32,32,32,32,40,40,40,32,32,32,32,32,40,40
	.byte	40,32,32,32,32,40,40,40,40,40,32,55,32,40,40,40
	.byte	40,40,55,55,55,95,40,40,40,40,55,55,95,95,40,40
	.byte	40,95,95,95,95,40,40,40,95,95,95,95,40,40,40,40
	.byte	32,32,32,32,32,32,32,40,32,32,32,32,32,32,32,40
	.byte	40,32,32,32,32,32,55,40,40,40,32,32,32,55,55,95
	.byte	40,40,40,32,55,55,55,95,40,40,40,40,40,55,95,95
	.byte	40,40,40,40,95,95,95,40,40,40,40,95,95,95,40,40
	.byte	40,40,40,40,40,40,40,40,95,40,40,40,40,40,40,40
	.byte	95,95,40,40,40,40,40,40,32,32,32,40,40,40,40,40
	.byte	95,95,95,32,40,40,40,40,55,95,95,32,40,40,40,40
	.byte	55,55,95,40,32,40,40,40,55,55,95,40,40,40,40,40
	.byte	55,95,40,40,40,40,40,40,55,95,40,40,40,40,40,40
	.byte	55,40,40,40,40,40,40,40,95,95,40,40,40,40,40,40
	.byte	95,32,32,95,40,40,40,40,95,32,32,32,40,40,40,40
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,32,40,40,40
	.byte	32,32,32,32,32,40,40,40,32,32,32,32,95,32,40,40
	.byte	32,32,32,32,95,32,32,32,32,32,32,32,95,32,32,32
	.byte	32,32,32,32,95,32,32,32,32,32,32,95,95,32,32,55
	.byte	32,32,95,95,95,40,40,40,95,95,95,95,95,40,40,40
	.byte	40,40,40,40,95,95,40,40,40,40,40,95,95,95,95,40
	.byte	55,55,95,95,55,55,95,95,55,55,55,95,40,55,55,95
	.byte	55,55,55,40,40,40,55,95,55,55,40,40,40,40,95,95
	.byte	40,40,40,40,40,95,95,40,40,40,40,40,95,95,40,40
	.byte	40,32,32,32,95,95,95,95,40,40,55,55,95,55,95,95
	.byte	40,40,95,55,55,55,55,95,40,55,55,55,55,55,95,95
	.byte	40,40,55,55,55,55,95,95,40,40,55,55,55,55,55,32
	.byte	40,40,40,40,55,55,95,95,40,40,40,40,55,95,95,95
	.byte	40,40,40,95,95,95,95,95,40,40,40,95,95,95,95,95
	.byte	40,40,40,95,95,95,95,95,40,40,32,95,95,95,95,95
	.byte	40,40,32,95,95,95,95,95,40,32,32,32,95,95,95,95
	.byte	32,32,32,32,95,95,95,95,32,32,32,32,95,95,95,95
	.byte	40,40,40,40,40,40,40,32,40,40,40,40,40,40,32,32
	.byte	40,40,40,40,55,32,32,32,40,40,40,55,55,55,32,32
	.byte	40,40,55,55,55,55,32,32,40,40,40,55,55,55,32,32
	.byte	40,40,40,40,55,40,32,40,40,40,40,40,40,40,40,40
	.byte	32,32,32,32,32,95,95,32,32,32,32,40,32,32,32,32
	.byte	32,32,40,32,32,32,32,32,32,40,32,32,32,32,32,32
	.byte	40,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32
	.byte	32,32,32,32,32,32,32,40,32,32,32,32,32,32,40,40
	.byte	40,40,55,55,40,40,40,40,55,55,40,55,40,40,40,40
	.byte	40,55,40,55,40,55,40,40,55,55,55,55,55,55,40,40
	.byte	55,55,55,55,55,40,40,40,40,55,55,55,40,40,40,40
	.byte	40,55,55,55,40,40,40,40,40,55,55,55,40,40,40,40
	.byte	40,40,40,40,40,95,40,40,40,40,55,40,95,95,95,40
	.byte	40,55,55,55,55,55,95,95,40,40,55,55,95,55,95,95
	.byte	55,40,40,55,55,55,95,95,55,55,40,55,55,55,95,95
	.byte	55,55,55,55,55,95,95,95,40,40,55,55,55,55,95,95
	.byte	40,55,55,55,32,32,32,32,40,55,32,32,32,32,32,95
	.byte	40,32,32,32,32,32,95,95,40,40,32,32,32,32,95,95
	.byte	40,40,40,32,32,95,95,95,40,40,40,40,40,95,95,95
	.byte	40,40,40,40,40,95,95,95,40,40,40,40,40,95,95,95
	.byte	95,55,55,55,55,40,95,40,95,95,55,95,95,32,32,40
	.byte	95,95,95,95,32,32,32,40,95,95,95,32,32,32,32,32
	.byte	95,95,95,32,32,32,32,32,95,95,95,32,32,32,32,32
	.byte	95,95,95,32,32,55,55,32,95,95,95,32,55,55,55,40
	.byte	40,32,32,32,32,32,95,95,32,32,32,32,32,32,32,55
	.byte	32,32,32,32,32,32,55,55,32,32,32,32,32,32,55,55
	.byte	32,32,32,32,95,32,55,55,32,32,32,32,95,32,32,55
	.byte	32,32,32,32,32,95,32,32,40,55,55,32,32,95,32,32
	.byte	95,95,95,95,32,55,55,95,55,55,55,55,55,55,55,40
	.byte	55,55,55,55,55,55,55,40,55,55,55,55,55,55,55,40
	.byte	32,32,55,55,55,55,40,40,55,32,32,40,40,40,40,40
	.byte	32,32,40,40,40,40,40,40,32,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,32,40,40,40,40,40,40,32,32
	.byte	40,40,40,40,40,32,32,32,40,40,40,40,55,55,32,32
	.byte	40,40,40,55,55,55,55,32,40,40,55,55,55,55,95,40
	.byte	40,95,95,95,95,95,95,40,95,95,95,95,40,40,40,40
	.byte	32,55,55,55,32,40,40,40,32,55,55,55,95,40,40,40
	.byte	32,55,55,95,95,40,40,40,32,55,95,95,40,40,40,40
	.byte	32,95,95,40,40,40,40,40,95,95,95,40,40,40,40,40
	.byte	95,95,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	57,57,57,-81,-81,40,40,40,40,57,57,7,-81,57,40,40
	.byte	7,40,57,57,57,57,40,40,40,7,7,7,57,57,57,40
	.byte	40,40,40,57,57,57,57,40,40,57,57,57,57,57,57,40
	.byte	40,40,40,40,-81,57,57,40,40,40,40,-81,-81,57,40,40
	.byte	40,40,-81,-81,57,40,40,40,40,-81,-81,57,40,40,40,40
	.byte	40,-81,-81,57,57,40,40,57,40,-81,-81,-81,57,7,7,57
	.byte	40,40,-81,-81,-81,57,57,57,40,40,40,-81,-81,-81,-81,57
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	57,57,7,40,40,40,40,40,57,57,7,7,40,40,40,40
	.byte	57,57,57,7,57,40,40,40,40,40,57,57,57,57,7,57
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,57,57,-81,-81,40,40
	.byte	40,57,57,57,7,-81,57,40,40,57,57,57,57,57,57,57
	.byte	40,40,57,-81,-81,57,57,57,40,40,40,57,-81,57,57,57
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,57,7,40,40,40,40,40,57,7,7,7,40,40,40,40
	.byte	57,57,7,7,57,40,40,40,57,57,57,57,57,40,40,40
	.byte	57,40,40,57,57,7,40,40,40,40,40,40,57,57,57,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,55,55
	.byte	40,40,40,40,40,55,32,32,40,40,40,40,40,32,55,55
	.byte	40,40,40,40,55,32,32,32,40,40,40,55,55,32,32,32
	.byte	40,40,40,55,55,55,32,32,40,40,40,32,55,55,55,55
	.byte	40,40,40,40,40,40,40,40,55,55,40,40,40,40,40,40
	.byte	32,32,55,40,40,40,40,40,55,55,32,40,40,40,40,40
	.byte	32,32,32,55,40,40,40,40,32,32,32,55,55,40,40,40
	.byte	32,32,55,55,55,40,40,40,55,55,55,55,32,40,40,40
	.byte	40,40,40,32,55,55,55,55,40,40,40,32,55,32,55,32
	.byte	40,40,40,40,32,32,55,32,40,40,40,40,32,32,32,32
	.byte	40,40,40,40,40,32,32,32,40,40,40,40,40,40,32,32
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	55,55,55,55,32,40,40,40,32,55,32,55,32,40,40,40
	.byte	32,55,32,32,40,40,40,40,32,32,32,32,40,40,40,40
	.byte	32,32,32,40,40,40,40,40,32,32,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,0,40,40,-10,-10,-10,-10,-10,0,103,103
	.byte	40,-10,-10,-10,-10,0,103,103,40,40,40,40,40,0,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,95,95,95,95,55,40,40,95,95,95,95,95,95,55
	.byte	40,95,95,55,40,95,95,55,95,95,40,40,40,40,95,95
	.byte	95,40,40,40,40,40,40,95,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,95,95,55,40,40,40,40,95,95,55,40,40,40,40
	.byte	95,95,95,55,40,40,40,40,95,95,55,40,40,40,40,40
	.byte	95,95,55,40,40,40,40,40,95,95,95,40,40,40,40,40
	.byte	40,95,95,40,40,40,40,40,40,40,95,95,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,95,40,40,40,40,40,40,95
	.byte	95,95,40,40,40,40,95,95,40,95,95,55,40,95,95,55
	.byte	40,95,95,95,95,95,95,55,40,40,95,95,95,95,55,40
	.byte	40,40,40,55,95,95,40,40,40,40,40,40,55,95,95,40
	.byte	40,40,40,40,55,95,95,95,40,40,40,40,40,55,95,95
	.byte	40,40,40,40,40,55,95,95,40,40,40,40,40,95,95,95
	.byte	40,40,40,40,40,95,95,40,40,40,40,40,95,95,40,40
	.byte	103,40,40,40,40,-10,-10,-10,40,103,40,40,-10,0,-10,-10
	.byte	40,40,103,103,-10,-10,-10,0,40,40,40,103,-10,-10,0,103
	.byte	40,40,-10,-10,-10,-10,103,-10,40,-10,-10,-10,-10,-10,-10,-10
	.byte	-10,-10,-10,0,103,-10,103,-10,-10,-10,0,103,-10,-10,-10,-10
	.byte	-10,-10,0,103,-10,-10,-10,-10,-10,-10,-10,0,103,-10,103,-10
	.byte	40,-10,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,103,-10
	.byte	40,40,40,103,-10,-10,0,103,40,40,103,103,-10,-10,-10,0
	.byte	40,103,40,40,-10,0,-10,-10,103,40,40,40,40,-10,-10,-10
	.byte	40,40,40,40,40,40,-10,40,40,40,40,-10,40,40,40,40
	.byte	40,40,-10,103,-10,40,40,40,40,40,40,-10,40,40,40,40
	.byte	40,40,40,40,40,-10,-10,40,-10,40,40,40,-10,-10,-10,40
	.byte	40,40,40,40,-10,-10,103,40,40,40,40,40,40,40,40,-10
	.byte	40,40,40,40,40,40,40,-10,40,40,40,40,-10,-10,103,40
	.byte	-10,40,40,40,-10,-10,-10,40,40,40,40,40,40,-10,-10,40
	.byte	40,40,40,-10,40,40,40,40,40,40,-10,103,-10,40,40,40
	.byte	40,40,40,-10,40,40,40,40,40,40,40,40,40,40,-10,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,-10,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,-10,-10,40,40,40,40
	.byte	40,40,40,40,40,40,-10,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,-10,40
	.byte	40,40,-10,-10,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,-10,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
.global	gripperPalettes
	.section	.progmem.data.gripperPalettes,"a",@progbits
	.type	gripperPalettes, @object
	.size	gripperPalettes, 36
gripperPalettes:
	.byte	40,103,-29,-125,40,103,-10,0,40,103,-16,10,40,55,32,95
	.byte	40,-81,7,57,40,29,103,-10,40,-81,28,-11,40,103,0,7
	.byte	40,-81,0,7
.global	gripperTilePalettes
	.section	.progmem.data.gripperTilePalettes,"a",@progbits
	.type	gripperTilePalettes, @object
	.size	gripperTilePalettes, 107
gripperTilePalettes:
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,16,17
	.byte	17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17
	.byte	17,17,33,34,34,34,34,34,34,34,34,34,34,34,34,34
	.byte	34,34,34,34,34,34,34,34,34,34,34,17,17,17,33,34
	.byte	34,34,17,17,17,17,17,17,17,17,17,17,51,51,51,51
	.byte	51,51,51,51,51,51,51,51,51,51,51,51,51,51,51,51
	.byte	67,68,68,51,51,49,51,19,17,17,1
.global	gripperTiles2bpp
	.section	.progmem.data.gripperTiles2bpp,"a",@progbits
	.type	gripperTiles2bpp, @object
	.size	gripperTiles2bpp, 3408
gripperTiles2bpp:
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,11,11,31,31,31,31,31,23,31,2,15,10,31,0
	.byte	0,0,0,0,-128,-128,-64,-64,-64,-64,-64,-64,-64,64,-64,64
	.byte	15,0,15,0,7,0,7,3,15,15,15,15,15,15,15,15
	.byte	-128,-128,-128,-128,0,0,-64,-64,-128,-32,-128,-16,0,-16,0,-8
	.byte	15,15,47,15,-81,15,-25,28,-25,30,103,24,3,4,3,4
	.byte	-128,-4,-128,-4,-64,-4,-64,-4,-128,-4,-128,120,-128,120,-112,112
	.byte	0,3,0,7,0,15,0,15,0,31,0,31,0,63,0,63
	.byte	0,-8,0,-8,0,-16,0,-8,0,-8,0,-40,0,-68,0,124
	.byte	0,63,0,30,8,6,28,0,-4,-32,124,124,60,60,8,8
	.byte	0,126,0,62,0,62,14,48,15,17,7,3,14,14,60,60
	.byte	0,3,0,3,0,7,0,7,0,15,0,15,0,15,0,15
	.byte	0,-8,0,-8,0,-8,0,-16,0,-32,0,-64,0,-128,0,-64
	.byte	0,15,0,7,0,7,0,3,0,3,1,0,3,3,7,7
	.byte	0,-32,16,-16,16,-16,48,-48,-16,48,-32,32,-32,-32,-64,-64
	.byte	0,0,2,2,7,7,7,7,7,5,7,0,3,2,7,0
	.byte	48,0,-8,-128,-8,-128,-16,-52,-64,-4,-32,-68,-32,-100,-32,30
	.byte	0,0,3,0,1,0,1,0,3,3,3,3,7,7,7,7
	.byte	-32,62,-32,62,-64,62,-64,-4,0,-4,4,-4,4,-4,12,-4
	.byte	7,7,7,7,7,7,7,7,3,3,3,3,3,3,3,3
	.byte	-100,-4,-4,-4,-4,-4,-8,-8,-8,-8,-8,-8,-8,-8,-4,-4
	.byte	48,0,-48,0,84,0,-4,0,-8,0,112,0,112,0,112,0
	.byte	4,4,46,14,127,3,63,11,-97,3,-33,3,-1,7,63,3
	.byte	112,15,65,63,3,127,3,63,7,31,7,7,7,7,7,7
	.byte	-6,-126,-8,-34,-16,-2,-32,-1,-32,-1,-32,-1,-26,-7,-18,-16
	.byte	3,127,1,-2,3,-4,3,-4,11,-4,9,-2,4,-1,100,31
	.byte	-9,-7,-2,0,-2,0,-2,0,60,-64,-128,96,0,-64,0,-128
	.byte	0,1,0,3,0,7,12,3,30,1,62,2,126,126,-16,-16
	.byte	112,-120,120,-120,120,-104,112,-80,96,-32,-32,-32,-64,-64,0,0
	.byte	0,0,15,15,31,31,0,31,3,31,15,2,15,8,31,0
	.byte	0,0,0,0,-128,-128,0,-64,-64,-32,-64,-32,-64,80,-64,64
	.byte	15,0,15,0,7,0,7,3,15,15,15,15,15,15,15,15
	.byte	-128,-128,-128,-128,0,0,-64,-64,-128,-32,-128,-16,0,-16,0,-8
	.byte	15,15,47,15,-81,15,-25,28,-25,30,103,24,3,4,3,4
	.byte	-128,-4,-128,-4,-64,-4,-64,-4,-128,-4,-128,120,-128,120,-112,112
	.byte	0,3,0,3,0,7,0,7,0,15,0,15,0,15,0,15
	.byte	0,-8,0,-8,0,-8,0,-16,0,-32,0,-64,0,-128,0,-64
	.byte	0,15,0,7,0,7,0,3,0,3,1,0,3,3,7,7
	.byte	0,-32,16,-16,16,-16,48,-48,-16,48,-32,32,-32,-32,-64,-64
	.byte	0,3,0,7,0,15,0,15,0,31,0,31,0,63,0,63
	.byte	0,-8,0,-8,0,-16,0,-8,0,-8,0,-40,0,-68,0,124
	.byte	0,63,0,30,8,6,28,0,-4,-32,124,124,60,60,8,8
	.byte	0,126,0,62,0,62,14,48,15,17,7,3,14,14,60,60
	.byte	0,0,0,3,0,7,32,46,48,28,56,8,124,4,120,0
	.byte	0,0,7,7,15,15,0,15,1,15,7,1,7,4,15,0
	.byte	48,64,-128,-16,-32,-16,0,-16,-32,-16,-32,112,-32,40,-32,32
	.byte	7,0,7,0,3,0,3,1,7,7,7,7,15,15,15,15
	.byte	-64,96,-64,112,-128,112,-32,-16,-128,-32,-128,-16,0,-16,0,-8
	.byte	47,15,-17,15,96,31,96,31,96,31,0,15,0,3,3,3
	.byte	0,-8,0,-8,0,-8,8,-8,8,-8,24,-8,56,-8,-8,-8
	.byte	0,-64,0,-32,0,-32,0,-32,0,-64,-128,64,-64,0,-32,-32
	.byte	0,0,0,0,0,0,0,0,0,0,60,60,126,126,0,127
	.byte	0,0,0,0,32,0,-32,30,96,31,96,31,32,31,0,15
	.byte	15,127,63,11,63,33,127,3,63,-61,62,-63,14,-13,14,-9
	.byte	0,-128,0,-128,0,64,0,0,0,-32,0,-16,0,-8,0,-8
	.byte	31,-1,31,127,31,31,31,31,31,31,15,15,15,15,15,15
	.byte	0,-4,-128,-4,-64,-2,-32,-2,-64,-2,-64,-4,-128,-4,-32,-104
	.byte	0,31,0,31,0,63,0,127,0,-1,0,-2,0,-2,0,-4
	.byte	-16,0,112,-120,96,-104,0,-16,0,-16,0,-8,0,-4,0,-2
	.byte	0,-4,0,124,0,120,16,40,60,4,60,12,120,120,-16,-16
	.byte	0,-2,0,-2,2,124,7,57,15,17,7,3,14,14,28,28
	.byte	0,0,-128,-128,-64,-64,0,-32,-32,-16,-32,112,-32,40,-32,32
	.byte	-64,64,-64,64,-128,0,-64,-64,-112,-16,-128,-16,0,-8,0,-8
	.byte	0,-8,8,-4,8,-1,8,-1,8,-1,25,-2,56,-8,-8,-8
	.byte	0,0,0,0,0,0,80,-112,-16,62,-16,31,112,16,0,0
	.byte	15,127,63,11,63,33,127,3,63,3,62,1,15,3,15,7
	.byte	31,31,31,31,31,31,31,63,31,63,15,127,15,-1,15,-1
	.byte	0,1,0,3,8,7,28,3,60,3,28,3,8,2,0,0
	.byte	6,-1,0,-17,0,-33,0,-65,0,127,0,-1,0,-2,0,-4
	.byte	15,15,31,31,63,63,63,49,95,68,-53,-51,-33,-63,-33,-64
	.byte	0,0,0,0,-128,-128,-64,-64,-64,-64,-64,-64,-64,64,-64,64
	.byte	-49,-64,-49,-64,-57,-64,-57,-61,-49,-49,-49,-49,-49,-49,-49,-49
	.byte	-128,-128,0,0,-32,-32,-64,-16,-128,-8,0,-8,0,-4,0,-4
	.byte	-49,-49,-17,-49,-17,79,-25,28,-25,30,103,24,3,4,3,4
	.byte	-128,-4,-128,-4,-64,-4,-64,-4,-128,-4,-128,120,-128,120,-112,112
	.byte	0,3,0,7,0,15,0,15,0,31,0,31,0,63,0,63
	.byte	0,-8,0,-8,0,-16,0,-8,0,-8,0,-40,0,-68,0,124
	.byte	0,63,0,30,8,6,28,0,-4,-32,124,124,60,60,8,8
	.byte	0,126,0,62,0,62,14,48,15,17,7,3,14,14,60,60
	.byte	0,3,0,3,0,7,0,7,0,15,0,15,0,15,0,15
	.byte	0,-8,0,-8,0,-8,0,-16,0,-32,0,-64,0,-128,0,-64
	.byte	0,15,0,7,0,7,0,3,0,3,1,0,3,3,7,7
	.byte	0,-32,16,-16,16,-16,48,-48,-16,48,-32,32,-32,-32,-64,-64
	.byte	0,0,0,0,0,0,0,0,0,0,1,1,3,3,3,3
	.byte	48,48,112,112,96,96,-64,-64,-64,-64,-128,-128,-128,-128,0,0
	.byte	15,15,31,31,63,63,63,49,31,4,11,13,31,1,31,0
	.byte	6,6,14,14,-116,-116,-36,-36,-8,-40,-8,-56,-8,64,-8,64
	.byte	7,0,7,0,3,0,3,1,7,7,7,7,15,15,15,15
	.byte	-128,-8,64,-8,-32,-16,-16,-16,-128,-16,0,-8,0,-8,0,-8
	.byte	47,15,-17,15,96,31,96,31,96,31,0,15,0,3,3,3
	.byte	0,-8,0,-8,0,-8,8,-8,8,-8,24,-8,56,-8,-8,-8
	.byte	0,-64,0,-32,0,-32,0,-32,0,-64,-128,64,-64,0,-32,-32
	.byte	-128,-128,-64,-64,-32,-32,112,112,56,56,28,28,14,14,7,7
	.byte	0,0,0,0,0,0,0,0,60,60,124,124,-2,-2,-1,-57
	.byte	3,3,1,1,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	-128,-128,-16,-64,-16,-32,120,38,112,15,48,15,0,31,0,7
	.byte	127,19,47,55,127,5,127,1,14,-78,63,-61,47,-33,15,-1
	.byte	0,0,0,0,0,0,0,0,-128,-32,0,-16,0,-8,0,-8
	.byte	31,-1,31,127,31,31,31,31,31,31,15,15,15,15,15,15
	.byte	0,-4,-128,-4,-64,-2,-32,-2,-64,-2,-64,-4,-128,-4,-32,-104
	.byte	0,31,0,31,0,63,0,127,0,-1,0,-2,0,-2,0,-4
	.byte	-16,0,112,-120,96,-104,0,-16,0,-16,0,-8,0,-4,0,-2
	.byte	0,-4,0,124,0,120,16,40,60,4,60,12,120,120,-16,-16
	.byte	0,-2,0,-2,2,124,7,57,15,17,7,3,14,14,28,28
	.byte	0,0,0,0,0,0,7,7,15,15,31,31,31,24,15,2
	.byte	6,6,14,14,12,12,-100,-100,-8,-104,-8,-56,-8,-32,-8,96
	.byte	5,30,15,48,15,48,7,56,7,56,3,29,3,15,7,0
	.byte	-32,-32,-32,-96,-32,32,-36,92,-26,126,-61,-1,-127,-1,-127,-1
	.byte	7,8,7,56,3,124,1,126,1,-1,1,-1,0,-1,0,-1
	.byte	-127,127,-127,127,1,-1,1,-1,3,-1,-58,-1,-4,-1,0,-1
	.byte	0,126,0,63,0,63,0,31,0,31,0,15,0,15,0,6
	.byte	32,32,48,48,112,-112,120,-104,56,-56,56,-120,24,8,56,56
	.byte	0,0,0,0,0,0,15,15,31,31,63,63,63,49,31,4
	.byte	0,0,0,0,0,0,0,0,0,0,-128,-128,-64,-64,-64,-64
	.byte	0,0,0,0,0,0,0,0,0,0,-1,-1,127,127,0,0
	.byte	0,0,0,0,0,0,0,1,60,3,-4,-13,-4,-29,24,3
	.byte	11,13,31,1,31,0,3,-20,15,-16,15,-11,7,-1,7,-8
	.byte	-64,-64,-64,64,-64,64,-80,48,-4,-4,-26,-2,-62,-2,-126,-2
	.byte	4,4,46,14,127,3,63,11,-97,3,-33,3,-1,7,63,3
	.byte	112,15,65,63,3,127,3,63,7,31,7,7,7,7,7,7
	.byte	-6,-126,-8,-34,-16,-2,-32,-1,-32,-1,-32,-1,-26,-7,-18,-16
	.byte	3,127,1,-2,3,-4,3,-4,11,-4,9,-2,4,-1,100,31
	.byte	-9,-7,-2,0,-2,0,-2,0,60,-64,-128,96,0,-64,0,-128
	.byte	0,1,0,3,0,7,12,3,30,1,62,2,126,126,-16,-16
	.byte	112,-120,120,-120,120,-104,112,-80,96,-32,-32,-32,-64,-64,0,0
	.byte	4,4,46,14,127,3,63,11,-97,3,-33,3,-1,7,63,3
	.byte	112,15,65,63,3,127,3,63,7,31,7,7,7,7,7,7
	.byte	-6,-126,-8,-34,-16,-2,-32,-1,-32,-1,-32,-1,-26,-7,-18,-16
	.byte	3,127,1,-2,3,-4,3,-4,11,-4,9,-2,4,-1,100,31
	.byte	-9,-7,-2,0,-2,0,-2,0,60,-64,-128,96,0,-64,0,-128
	.byte	0,1,0,3,0,7,12,3,30,1,62,2,126,126,-16,-16
	.byte	112,-120,120,-120,120,-104,112,-80,96,-32,-32,-32,-64,-64,0,0
	.byte	0,0,15,15,15,15,31,27,31,17,15,5,31,0,15,0
	.byte	0,0,-128,-128,-64,-64,-64,-64,-64,-64,-64,64,-64,64,-64,64
	.byte	15,0,3,0,3,1,7,7,4,7,0,7,8,15,8,15
	.byte	-128,-128,-128,-64,0,-16,56,-8,124,-4,124,-4,126,-2,126,-8
	.byte	24,31,24,31,28,7,28,3,28,1,-7,1,-14,3,-27,7
	.byte	63,-16,31,-16,7,-8,3,-8,123,-8,-121,-8,14,-16,14,-16
	.byte	8,11,0,7,0,15,0,15,0,31,0,30,0,30,0,62
	.byte	-128,-4,0,-8,0,-16,0,-80,0,120,0,-8,0,-8,0,124
	.byte	0,62,0,30,8,6,28,0,-4,-32,124,124,60,60,8,8
	.byte	0,124,0,124,4,56,14,48,15,1,15,3,30,30,60,60
	.byte	7,7,7,7,15,13,15,8,7,2,15,0,7,0,7,0
	.byte	-64,-64,-32,-32,-32,-32,-32,-32,-32,-96,-32,32,-32,32,-64,64
	.byte	1,0,1,1,2,3,0,3,0,7,0,7,0,7,0,7
	.byte	-64,64,0,-32,96,-16,-16,-8,-16,-8,-8,-8,-8,-8,-8,-56
	.byte	0,7,0,3,0,3,1,1,9,0,31,0,31,0,15,3
	.byte	-8,-120,112,-120,112,-120,-8,8,-32,24,-32,24,-64,56,0,-8
	.byte	5,7,0,3,0,3,0,7,0,7,0,15,0,15,0,15
	.byte	0,-16,0,-32,0,-32,0,-64,0,-128,0,-128,0,-128,0,-64
	.byte	0,15,0,7,0,7,0,3,0,1,0,0,3,3,7,7
	.byte	0,31,0,63,0,127,0,124,0,124,56,0,-1,68,-1,-4
	.byte	12,12,6,6,3,3,3,3,55,23,63,14,126,4,120,0
	.byte	0,0,7,7,15,15,0,15,1,15,7,1,7,4,15,0
	.byte	48,64,-128,-16,-32,-16,0,-16,-32,-16,-32,112,-32,40,-32,32
	.byte	7,0,7,0,3,0,3,1,7,7,7,7,15,15,15,15
	.byte	-64,96,-64,112,-128,112,-32,-16,-128,-32,-128,-16,0,-16,0,-8
	.byte	47,15,-17,15,96,31,96,31,96,31,0,15,0,3,3,3
	.byte	0,-8,0,-8,0,-8,8,-8,8,-8,24,-8,56,-8,-8,-8
	.byte	0,3,0,7,0,15,0,15,0,31,0,31,0,63,0,63
	.byte	0,-8,0,-8,0,-16,0,-8,0,-8,0,-40,0,-68,0,124
	.byte	0,63,0,30,8,6,28,0,-4,-32,124,124,60,60,8,8
	.byte	0,126,0,62,0,62,14,48,15,17,7,3,14,14,60,60
	.byte	0,3,0,3,0,7,0,7,0,15,0,15,0,15,0,15
	.byte	0,-8,0,-8,0,-8,0,-16,0,-32,0,-64,0,-128,0,-64
	.byte	0,15,0,7,0,7,0,3,0,3,1,0,3,3,7,7
	.byte	0,-64,0,-32,0,-32,0,-32,0,-64,-128,64,-64,0,-32,-32
	.byte	0,0,0,0,0,0,0,0,0,0,60,60,126,126,0,127
	.byte	0,0,0,0,32,0,-32,30,96,31,96,31,32,31,0,15
	.byte	15,127,63,11,63,33,127,3,63,-61,62,-63,14,-13,14,-9
	.byte	0,-128,0,-128,0,64,0,0,0,-32,0,-16,0,-8,0,-8
	.byte	31,-1,31,127,31,31,31,31,31,31,15,15,15,15,15,15
	.byte	0,-4,-128,-4,-64,-2,-32,-2,-64,-2,-64,-4,-128,-4,-32,-104
	.byte	0,31,0,31,0,63,0,127,0,-1,0,-2,0,-2,0,-4
	.byte	-16,0,112,-120,96,-104,0,-16,0,-16,0,-8,0,-4,0,-2
	.byte	0,-4,0,124,0,120,16,40,60,4,60,12,120,120,-16,-16
	.byte	0,-2,0,-2,2,124,7,57,15,17,7,3,14,14,28,28
	.byte	0,0,-128,-128,-64,-64,0,-32,-32,-16,-32,112,-32,40,-32,32
	.byte	-64,64,-64,64,-128,0,-64,-64,-112,-16,-128,-16,0,-8,0,-8
	.byte	0,-8,8,-4,8,-1,8,-1,8,-1,25,-2,56,-8,-8,-8
	.byte	12,12,30,30,-1,51,-9,17,-29,1,-61,3,6,6,12,12
	.byte	15,127,63,11,63,33,127,3,63,3,62,1,15,3,15,7
	.byte	31,31,31,31,31,31,31,63,31,63,15,127,15,-1,15,-1
	.byte	0,1,0,3,8,7,28,3,60,3,28,3,8,2,0,0
	.byte	6,-1,0,-17,0,-33,0,-65,0,127,0,-1,0,-2,0,-4
	.byte	48,0,-48,0,84,0,-4,0,-8,0,112,0,112,0,112,0
	.byte	4,4,46,14,127,3,63,11,-97,3,-33,3,-1,7,63,3
	.byte	112,15,65,63,3,127,3,63,7,31,7,7,7,7,7,7
	.byte	-6,-126,-8,-34,-16,-2,-32,-1,-32,-1,-32,-1,-26,-7,-18,-16
	.byte	3,127,1,-2,3,-4,3,-4,11,-4,9,-2,4,-1,100,31
	.byte	-9,-7,-2,0,-2,0,-2,0,60,-64,-128,96,0,-64,0,-128
	.byte	0,1,0,3,0,7,12,3,30,1,62,2,126,126,-16,-16
	.byte	112,-120,120,-120,120,-104,112,-80,96,-32,-32,-32,-64,-64,0,0
	.byte	0,0,0,0,-8,-32,108,116,60,-68,14,126,30,30,126,126
	.byte	14,6,28,4,56,8,112,16,121,25,121,15,63,7,31,1
	.byte	0,0,0,0,0,0,0,0,-64,-32,-64,-16,-24,-8,61,63
	.byte	0,0,0,0,0,0,60,48,118,122,127,127,63,39,31,23
	.byte	0,0,0,0,64,96,-128,-16,-56,-8,-8,-8,-104,-100,14,14
	.byte	0,0,3,0,4,3,3,4,8,7,24,7,28,3,15,16
	.byte	0,0,-64,0,32,-64,-64,32,16,-32,24,-32,56,-64,-16,8
	.byte	15,16,10,21,2,13,0,15,0,7,0,3,0,0,0,0
	.byte	-16,8,80,-88,64,-80,0,-16,0,-32,0,-64,0,0,0,0
	.byte	0,0,0,0,4,4,7,-4,7,124,4,4,0,0,0,0
	.byte	62,60,127,126,119,102,-61,-61,-127,-127,0,0,0,0,0,0
	.byte	56,48,112,96,-16,-32,-32,-64,-32,-64,-32,-32,96,96,48,48
	.byte	0,0,0,0,0,0,-127,-127,-61,-61,119,102,127,126,62,60
	.byte	28,12,14,6,15,7,7,3,7,3,7,7,6,6,12,12
	.byte	-128,7,68,15,49,15,19,14,2,61,0,127,26,-11,48,-17
	.byte	48,-17,26,-11,0,127,2,61,19,14,49,15,68,15,-128,7
	.byte	0,2,0,16,16,40,0,16,0,6,0,-114,2,12,0,1
	.byte	0,1,2,12,0,-114,0,6,0,16,16,40,0,16,0,2
	.byte	0,0,0,0,0,4,0,0,0,0,0,48,0,2,0,0
	.byte	0,0,0,2,0,48,0,0,0,0,0,4,0,0,0,0
.global	hazardTilePalettes
	.section	.progmem.data.hazardTilePalettes,"a",@progbits
	.type	hazardTilePalettes, @object
	.size	hazardTilePalettes, 120
hazardTilePalettes:
	.byte	48,51,67,68,68,68,68,68,68,68,68,68,68,68,68,85
	.byte	85,85,5,80,5,80,85,85,80,85,85,85,85,85,85,85
	.byte	85,85,16,80,85,1,68,68,68,68,68,68,102,102,102,102
	.byte	102,102,102,102,102,-122,-120,72,116,119,119,119,119,119,119,119
	.byte	119,113,119,119,119,17,119,116,119,119,119,23,119,113,23,119
	.byte	7,119,119,113,119,119,113,17,113,119,23,119,113,119,7,119
	.byte	119,119,103,20,17,17,68,68,68,3,0,0,0,0,0,0
	.byte	0,0,0,102,102,102,102,6
.global	hazardTiles2bpp
	.section	.progmem.data.hazardTiles2bpp,"a",@progbits
	.type	hazardTiles2bpp, @object
	.size	hazardTiles2bpp, 3824
hazardTiles2bpp:
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,3,2,7,1,15,6,15,9,31,9,31,22
	.byte	0,0,0,0,-64,64,-32,-128,-16,96,-16,-112,-8,-112,-8,104
	.byte	31,22,31,9,15,9,15,6,7,1,3,2,0,0,0,0
	.byte	-8,104,-8,-112,-16,-112,-16,96,-32,-128,-64,64,0,0,0,0
	.byte	0,0,0,0,3,0,7,0,15,12,15,14,31,7,30,3
	.byte	0,0,0,0,-64,0,-32,0,-64,48,-128,112,24,-32,56,-64
	.byte	28,3,24,7,1,14,3,12,7,0,3,0,0,0,0,0
	.byte	120,-64,-8,-32,-16,112,-16,48,-32,0,-64,0,0,0,0,0
	.byte	1,1,1,3,7,7,5,1,1,0,0,0,1,2,3,3
	.byte	13,14,-113,-97,121,-1,-17,-1,15,127,-33,-65,-2,-5,-113,-125
	.byte	96,-128,-128,96,-64,-16,64,-56,0,-32,-128,-112,0,-64,0,96
	.byte	14,2,-98,-121,124,79,120,88,-8,-36,120,126,-16,-40,112,28
	.byte	120,24,-8,-98,-4,-116,124,79,60,14,-68,-116,124,79,-4,-34
	.byte	120,120,-16,-100,-16,-72,112,48,120,28,60,14,31,7,15,1
	.byte	0,21,20,42,24,63,36,122,112,108,-64,-16,-64,-64,-128,-128
	.byte	0,24,0,62,0,124,56,7,42,20,126,1,60,2,12,0
	.byte	6,30,15,63,15,63,7,63,-63,127,-32,63,-31,62,7,30
	.byte	0,0,0,0,-128,-128,-128,-128,-64,-64,-64,-64,-64,0,-64,0
	.byte	30,30,61,63,123,127,119,119,115,115,113,113,48,0,0,-15
	.byte	-64,0,0,0,0,0,-128,-128,-64,-64,-64,-96,-128,64,0,-128
	.byte	6,30,14,62,14,62,14,62,28,62,60,30,120,30,102,30
	.byte	62,62,60,60,56,56,60,60,28,28,28,8,12,50,0,28
	.byte	0,0,2,0,15,1,15,1,1,1,0,0,0,0,0,0
	.byte	24,30,60,63,-4,-1,-8,-1,-32,-1,0,31,0,31,6,30
	.byte	16,0,112,0,112,0,48,32,56,56,60,60,31,31,108,111
	.byte	0,12,24,6,44,19,26,5,14,1,44,3,60,-61,24,-26
	.byte	-16,-13,-4,-1,-4,-1,-2,-1,-17,-17,111,15,95,-97,31,-33
	.byte	0,-8,24,-8,60,-4,58,-8,114,-16,-66,-8,-66,-72,-68,-68
	.byte	63,-65,60,-68,56,56,56,52,24,20,8,4,0,4,0,4
	.byte	0,0,60,0,122,4,-3,2,-3,2,95,16,-1,0,-65,0
	.byte	127,1,127,3,127,6,31,4,31,12,31,28,31,28,31,30
	.byte	0,-128,-32,0,-16,0,-40,32,-20,16,-12,8,-10,8,-2,0
	.byte	63,63,63,63,63,63,63,63,63,63,63,63,63,63,127,31
	.byte	-1,0,-17,-112,-9,-56,-9,-24,-9,-24,-2,-32,-2,-32,-2,-32
	.byte	-1,15,-33,15,-18,15,-32,15,0,15,0,7,0,15,0,15
	.byte	-2,-64,-68,-64,62,-64,30,-32,12,-14,0,-4,0,-4,0,-8
	.byte	31,0,31,0,63,0,63,0,63,0,63,0,63,0,63,0
	.byte	-8,0,-24,0,-40,0,-72,0,124,0,-4,0,126,0,126,0
	.byte	0,63,0,30,8,6,28,0,-4,-32,124,124,60,60,8,8
	.byte	0,126,0,62,0,62,14,48,15,17,7,3,14,14,60,60
	.byte	31,0,31,0,63,0,63,0,63,0,63,0,31,0,31,0
	.byte	-8,0,-8,0,-8,0,-16,0,-16,0,-32,0,-32,0,-32,0
	.byte	0,15,0,7,0,7,0,3,0,3,1,0,3,3,7,7
	.byte	0,-32,16,-16,16,-16,48,-48,-16,48,-32,32,-32,-32,-64,-64
	.byte	63,63,63,63,63,51,63,33,63,32,63,32,63,48,127,30
	.byte	-1,0,-1,-128,-1,-64,-1,-32,-9,8,-113,112,-1,0,-2,0
	.byte	-2,2,-128,-2,0,-2,0,-2,0,-2,0,-2,0,-4,0,-8
	.byte	-8,0,-8,0,-8,0,-8,0,-4,0,-4,0,126,0,126,0
	.byte	0,63,0,63,0,62,0,30,24,4,60,0,126,66,-2,-2
	.byte	0,126,0,127,0,63,12,51,14,16,15,1,63,49,127,127
	.byte	0,0,0,0,60,0,122,4,-3,2,-3,2,95,16,-1,0
	.byte	0,0,56,0,79,48,-65,64,-1,0,-17,0,112,0,0,0
	.byte	0,0,31,0,-15,14,-33,32,-1,0,-1,0,127,0,0,0
	.byte	-65,0,-1,-7,-113,-78,-1,-28,-1,-124,-1,-52,-1,-4,-1,-2
	.byte	0,0,-64,0,-32,0,-72,64,-52,48,-10,8,-2,0,-1,0
	.byte	127,127,63,63,63,63,63,63,63,63,63,63,31,30,31,30
	.byte	-1,-64,-1,-16,-1,-16,-9,-24,-9,-24,-18,-48,-2,64,-4,0
	.byte	15,12,7,4,15,12,12,15,0,15,0,15,0,15,0,15
	.byte	-4,4,-8,14,-32,30,0,-2,0,-2,0,-4,0,-4,0,-8
	.byte	-1,15,-29,31,-63,63,-128,127,0,127,0,127,0,127,0,127
	.byte	0,127,0,63,-104,-122,-4,-62,-4,-16,124,124,60,60,24,24
	.byte	0,0,0,0,7,0,15,0,31,0,31,0,11,2,31,0
	.byte	0,0,0,0,-128,0,64,-128,-96,64,-96,64,-32,0,-32,0
	.byte	23,0,15,15,1,14,15,12,-17,1,-9,6,-41,6,-25,6
	.byte	-32,0,-32,32,-16,64,-8,-128,-4,0,-4,0,-2,0,-2,0
	.byte	-17,7,-1,7,-1,15,127,15,127,15,63,15,15,15,15,127
	.byte	64,64,96,103,112,103,120,103,124,99,60,51,60,51,56,51
	.byte	0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-64,0
	.byte	-8,7,-2,1,-1,0,-1,0,-1,0,-1,0,-1,0,31,0
	.byte	3,0,3,0,3,0,3,0,1,0,1,0,0,0,0,0
	.byte	0,0,7,0,15,2,63,1,59,0,63,32,31,16,15,8
	.byte	0,0,0,0,-128,0,-64,-128,-64,64,-64,0,-64,0,-64,0
	.byte	-128,-125,-64,-97,-64,-65,-32,-97,-16,-49,-16,-49,112,111,48,47
	.byte	-16,15,-2,1,-1,0,-1,0,-1,0,-13,0,-17,0,95,0
	.byte	-8,0,-16,0,-32,0,-64,0,-64,0,-128,0,-128,0,0,0
	.byte	0,0,0,0,0,0,0,7,0,15,0,31,0,31,0,63
	.byte	0,0,0,0,0,0,0,-64,32,-32,112,-16,112,-16,112,-16
	.byte	7,63,3,127,27,-25,13,-13,61,-61,45,-47,8,64,0,0
	.byte	108,-22,92,-38,-4,-6,-8,-2,-16,-14,-32,-32,-64,-64,0,0
	.byte	0,0,0,0,0,24,30,46,62,94,62,94,61,61,59,63
	.byte	0,0,0,0,0,0,0,0,0,0,-64,-64,-64,-64,-32,-64
	.byte	123,127,71,127,15,127,7,127,3,127,0,63,0,7,0,0
	.byte	-72,-128,112,-120,120,-124,-40,-92,16,-20,0,-4,0,56,0,0
	.byte	0,0,0,3,0,7,3,0,1,2,7,0,3,1,15,15
	.byte	0,0,0,-64,0,-32,0,-32,64,-80,-128,112,-64,-8,-32,-4
	.byte	31,31,12,15,3,3,15,15,31,31,31,31,14,16,0,60
	.byte	-64,-2,0,-2,-32,-2,-16,-2,-8,-4,-8,-8,-16,-16,-32,-32
	.byte	0,0,0,0,0,1,1,0,0,0,1,0,3,0,0,0
	.byte	0,0,0,-16,64,-72,-32,24,96,-104,-16,12,-2,30,-1,63
	.byte	127,127,-57,-1,-125,-1,-125,-1,-125,-1,-63,-1,-63,-1,-32,-1
	.byte	-64,-64,-32,-32,-32,-32,-32,-32,-32,-32,-32,-32,-32,-32,-32,-32
	.byte	-16,-1,-32,-1,97,127,66,127,51,15,123,71,-2,-41,48,79
	.byte	-64,-64,-64,-64,0,-128,-64,-64,-32,-32,-128,-128,0,0,0,0
	.byte	0,127,0,127,0,-2,0,-4,0,126,0,63,7,0,31,0
	.byte	0,-1,0,-5,0,-5,0,121,0,125,0,124,56,0,-8,0
	.byte	0,-64,0,-16,0,-16,0,-32,32,-64,112,0,112,0,-32,0
	.byte	2,0,6,0,15,0,14,1,8,5,0,15,0,15,0,7
	.byte	0,0,0,0,0,1,0,3,3,0,0,1,3,0,7,0
	.byte	0,0,0,0,0,-32,-128,112,-64,48,-64,48,-4,28,-2,62
	.byte	-32,16,96,25,96,27,65,63,1,63,1,31,1,15,0,3
	.byte	-1,127,-113,-1,-121,-1,7,-1,3,-1,1,-1,-127,-1,-32,-1
	.byte	0,0,-128,-128,-64,-64,-64,-64,-64,-64,-64,-64,-64,-64,-64,-64
	.byte	1,0,0,1,0,1,1,3,1,3,1,7,1,31,32,31
	.byte	112,14,-16,12,48,8,16,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,30,30,63,63
	.byte	0,0,0,0,0,0,0,0,0,120,32,-36,-2,30,63,127
	.byte	0,96,0,16,12,0,31,9,62,25,60,1,0,2,0,12
	.byte	0,0,0,0,0,0,-128,-128,-16,-16,-68,76,-89,95,104,16
	.byte	7,103,3,19,13,1,31,9,62,25,60,1,0,2,0,12
	.byte	-32,-32,108,-20,-2,-14,-65,-13,-1,-1,-80,64,-96,88,104,16
	.byte	57,0,124,0,-50,48,-121,120,-124,120,-49,48,124,0,58,0
	.byte	62,0,120,0,-1,0,-50,48,-49,48,-2,0,124,0,61,0
	.byte	0,0,15,15,15,15,31,27,31,17,15,5,31,0,15,0
	.byte	0,0,-128,-128,-64,-64,-64,-64,-64,-64,-64,64,-64,64,-64,64
	.byte	15,0,3,0,3,1,7,7,4,7,0,7,8,15,8,15
	.byte	-128,-128,-128,-64,0,-16,56,-8,124,-4,124,-4,126,-2,126,-8
	.byte	24,31,24,31,28,7,28,3,28,1,-7,1,-14,3,-27,7
	.byte	63,-16,31,-16,7,-8,3,-8,123,-8,-121,-8,14,-16,14,-16
	.byte	8,11,0,7,0,15,0,15,0,31,0,30,0,30,0,62
	.byte	-128,-4,0,-8,0,-16,0,-80,0,120,0,-8,0,-8,0,124
	.byte	0,62,0,30,8,6,28,0,-4,-32,124,124,-1,60,-1,8
	.byte	0,124,0,124,4,56,14,48,15,1,15,3,-1,30,-1,60
	.byte	7,7,7,7,15,13,15,8,7,2,15,0,7,0,7,0
	.byte	-64,-64,-32,-32,-32,-32,-32,-32,-32,-96,-32,32,-32,32,-64,64
	.byte	1,0,1,1,2,3,0,3,0,7,0,7,0,7,0,7
	.byte	-64,64,0,-32,96,-16,-16,-8,-16,-8,-8,-8,-8,-8,-8,-56
	.byte	0,7,0,3,0,3,1,1,9,0,31,0,31,0,15,3
	.byte	-8,-120,112,-120,112,-120,-8,8,-32,24,-32,24,-64,56,0,-8
	.byte	5,7,0,3,0,3,0,7,0,7,0,15,0,15,0,15
	.byte	-16,-16,-32,-32,-32,-32,-64,-64,-128,-128,-128,-128,-128,-128,-64,-64
	.byte	0,15,0,7,0,7,0,3,0,1,0,0,-1,3,-1,7
	.byte	0,-32,16,-16,16,-16,48,-48,-16,48,-32,32,-1,-32,-1,-64
	.byte	8,0,24,0,28,0,24,0,28,4,15,14,7,6,3,0
	.byte	1,0,1,1,2,3,0,7,24,31,57,63,-7,31,-7,15
	.byte	-64,64,0,-32,96,-16,-16,-8,-16,-8,-8,-4,-8,-4,-8,-4
	.byte	-4,15,112,19,16,1,127,6,127,6,63,6,0,3,3,3
	.byte	-8,-52,-8,-124,-8,-124,-16,12,-16,12,-32,28,-32,-4,60,-4
	.byte	15,15,63,63,127,127,127,127,124,124,120,120,-8,-8,-8,-8
	.byte	-4,-4,-4,-4,-4,-4,-8,-8,-8,-8,-16,-16,-16,-16,-8,-8
	.byte	0,-4,0,-4,0,120,24,32,60,4,60,12,-1,120,-1,-16
	.byte	0,0,0,0,0,0,0,0,7,7,7,7,15,13,15,8
	.byte	0,0,0,0,0,0,0,0,0,-64,0,-32,0,-32,0,-32
	.byte	103,2,-17,0,-25,0,-57,0,-61,-62,-52,-49,-36,19,-2,17
	.byte	-32,-96,-32,32,-32,32,-64,64,0,-16,112,-8,-8,-4,-8,-4
	.byte	-2,25,-2,9,127,12,99,0,1,0,0,0,1,1,3,3
	.byte	7,2,15,0,7,0,103,0,-61,2,-28,7,-50,9,-34,17
	.byte	-2,25,-2,9,127,12,99,28,1,62,0,127,0,-1,0,-5
	.byte	0,-8,0,120,0,120,8,112,60,4,60,12,120,120,-16,-16
	.byte	124,124,126,126,-2,-34,-2,-114,126,42,-2,2,126,2,124,4
	.byte	24,24,56,51,124,99,-8,-57,-32,-25,-64,-49,0,7,0,0
	.byte	0,0,0,0,-32,-32,-16,-16,-8,-8,-2,-2,-1,-1,-1,-1
	.byte	0,0,3,3,6,7,14,15,24,31,27,12,59,-124,11,-4
	.byte	92,64,124,-58,124,-50,112,-1,6,-1,-113,127,-97,127,-97,111
	.byte	63,63,15,15,3,3,7,0,7,0,6,0,0,0,0,0
	.byte	9,-2,4,-1,14,-1,21,127,21,31,36,63,2,31,0,31
	.byte	-33,39,-2,2,124,-128,56,-64,16,-64,-128,-128,0,-128,0,-128
	.byte	15,15,15,15,15,15,30,30,30,30,30,30,62,62,60,60
	.byte	0,60,0,60,0,124,0,124,0,56,24,0,-1,34,-1,63
	.byte	0,0,0,0,15,15,15,15,31,27,31,17,15,5,31,0
	.byte	0,0,0,0,-128,-128,-64,-64,-64,-64,-64,-64,-64,64,-64,64
	.byte	0,0,112,0,-1,0,-33,0,103,0,0,0,0,0,0,0
	.byte	15,0,15,0,-4,63,-2,63,-1,127,-1,127,127,127,30,31
	.byte	-64,64,-128,-128,0,-64,16,-16,24,-8,12,-4,12,-4,14,-2
	.byte	12,15,0,7,0,7,0,7,0,3,0,3,0,3,3,3
	.byte	6,-2,4,-4,0,-8,0,-8,0,-8,56,-8,96,-8,-128,-8
	.byte	-4,-4,-3,-3,-5,-5,127,127,127,127,63,63,-1,63,-1,28
	.byte	15,0,15,0,3,0,27,30,57,63,112,127,112,127,-16,-1
	.byte	-64,64,-128,-128,-64,120,-100,-4,62,-2,62,-2,62,-2,30,-2
	.byte	-8,-97,-16,7,-16,7,-28,27,-2,1,127,-127,14,-15,0,-1
	.byte	31,-15,31,-32,15,-16,15,-16,23,-16,-2,-16,126,-127,124,-125
	.byte	120,7,48,15,0,31,0,62,12,50,12,16,-1,38,-1,63
	.byte	0,0,0,0,0,0,0,0,0,0,3,3,31,31,127,127
	.byte	0,1,0,3,0,7,12,3,62,33,120,97,-1,-8,-1,-4
	.byte	-1,-1,-1,-1,-2,-2,-8,-8,-32,-32,-64,-64,-1,0,-1,0
	.byte	-16,-16,-128,-128,0,0,0,0,0,0,0,0,-1,0,-1,0
	.byte	15,15,7,7,3,3,1,1,0,0,0,0,0,0,0,0
	.byte	0,-32,0,-32,48,-48,112,-112,112,48,96,32,96,96,-64,-64
	.byte	-128,-128,-64,-128,-64,-128,-32,-128,-32,-104,-32,-33,-16,-49,96,95
	.byte	0,0,0,0,0,0,1,1,1,1,3,3,3,-13,5,-6
	.byte	56,0,60,12,120,126,0,-1,7,-1,7,-1,15,-1,-113,127
	.byte	63,63,15,15,3,3,0,0,0,0,0,0,0,0,0,0
	.byte	1,-2,1,-2,0,-1,0,127,1,31,50,15,26,7,26,7
	.byte	-113,123,-17,17,-17,16,-1,-128,126,-128,94,-32,76,-16,64,-4
	.byte	-8,-8,-8,-8,-8,-8,-16,-16,-16,-16,-16,-16,-8,-8,-8,-8
	.byte	0,-4,0,124,0,124,0,126,0,62,2,60,7,25,7,9
	.byte	3,1,3,3,2,2,2,2,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,56,56,124,124,126,126,-2,-60
	.byte	-2,-108,-1,-96,63,1,39,1,15,3,2,3,0,7,0,15
	.byte	48,0,-48,0,84,0,-4,0,-8,0,112,0,112,0,112,0
	.byte	4,4,46,14,127,3,63,11,-97,3,-33,3,-1,7,63,3
	.byte	127,7,126,7,124,15,60,15,24,15,32,39,16,23,14,15
	.byte	122,-122,32,-34,14,-2,31,-1,31,-1,31,-1,31,-1,31,-1
	.byte	3,127,1,-2,3,-4,3,-4,11,-4,9,-2,4,-1,100,31
	.byte	-9,-7,-2,0,-2,0,-2,0,60,-64,-128,96,0,-64,0,-128
	.byte	0,1,0,3,0,7,12,3,30,1,62,2,126,126,-16,-16
	.byte	112,-120,120,-120,120,-104,112,-80,96,-32,-32,-32,-64,-64,0,0
	.byte	-64,12,104,6,108,19,-2,1,-4,3,120,7,40,22,0,60
	.byte	0,4,0,0,64,66,32,40,8,28,70,94,35,47,66,-13
	.byte	0,3,0,15,4,31,2,31,0,15,8,31,6,63,0,63
	.byte	0,31,18,31,12,15,0,31,0,31,2,15,1,7,0,1
	.byte	0,63,18,63,12,63,0,31,8,63,4,127,7,127,3,63
	.byte	0,2,0,16,16,40,0,16,0,6,0,-114,2,12,0,1
	.byte	0,0,0,0,0,4,0,0,0,0,0,48,0,2,0,0
	.byte	0,0,0,0,0,0,0,10,0,7,5,10,3,60,15,16
	.byte	15,16,3,60,5,10,0,7,0,10,0,0,0,0,0,0
	.byte	0,64,0,-30,0,52,0,-2,52,-53,30,-31,-83,82,-1,0
	.byte	-1,0,-83,82,30,-31,52,-53,0,-2,0,52,0,-30,0,64
	.byte	0,0,0,0,0,0,0,96,0,-88,8,-12,-92,90,-2,1
	.byte	-2,1,-92,90,8,-12,0,-88,0,96,0,0,0,0,0,0
	.byte	0,0,0,0,24,8,56,28,56,52,0,24,0,0,0,0
	.byte	0,0,2,2,7,7,7,7,7,5,7,0,3,2,7,0
	.byte	48,0,-8,-128,-8,-128,-16,-52,-64,-4,-32,-68,-32,-100,-32,30
	.byte	0,0,3,0,1,0,1,0,3,3,3,3,7,7,7,7
	.byte	-32,62,-32,62,-64,62,-64,-4,0,-4,4,-4,4,-4,12,-4
	.byte	7,7,7,7,7,7,7,7,3,3,3,3,3,3,3,3
	.byte	-100,-4,-4,-4,-4,-4,-8,-8,-8,-8,-8,-8,-8,-8,-4,-4
	.byte	0,3,0,3,0,7,0,7,0,15,0,15,0,15,0,15
	.byte	0,-8,0,-8,0,-8,0,-16,0,-32,0,-64,0,-128,0,-64
	.byte	0,15,0,7,0,7,0,3,0,3,1,0,3,3,7,7
	.byte	0,-32,16,-16,16,-16,48,-48,-16,48,-32,32,-32,-32,-64,-64
	.byte	0,0,11,11,31,31,31,31,31,23,31,2,15,10,31,0
	.byte	0,0,0,0,-128,-128,-64,-64,-64,-64,-64,-64,-64,64,-64,64
	.byte	15,0,15,0,7,0,7,3,15,15,15,15,15,15,15,15
	.byte	-128,-128,-128,-128,0,0,-64,-64,-128,-32,-128,-16,0,-16,0,-8
	.byte	63,15,-101,15,-8,15,48,15,-16,15,32,15,96,7,7,7
	.byte	0,-8,0,-8,0,-8,8,-8,8,-8,24,-8,56,-8,-8,-8
	.byte	0,-64,0,-32,0,-32,0,-32,0,-64,-128,64,-64,0,-32,-32
	.byte	0,15,0,15,0,15,0,15,0,15,0,15,0,15,0,15
	.byte	0,15,0,15,0,15,0,15,0,15,9,4,15,3,15,15
	.byte	-64,12,104,6,108,19,-2,1,-4,3,120,7,40,22,0,60
	.byte	56,6,120,7,80,15,1,15,1,3,1,1,1,1,2,3
	.byte	62,62,127,127,-97,-1,15,-1,15,-1,15,-1,15,-1,15,-1
	.byte	24,7,56,7,60,3,62,23,63,63,31,63,3,63,0,127
	.byte	30,-2,62,-2,124,-4,-4,-4,56,-8,-64,-32,-32,-32,-16,-16
	.byte	0,96,0,16,12,0,31,9,62,25,60,1,0,2,0,12
	.byte	0,0,0,0,0,0,-128,-128,-16,-16,-68,76,-89,95,104,16
	.byte	7,103,3,19,13,1,31,9,62,25,60,1,0,2,0,12
	.byte	-32,-32,108,-20,-2,-14,-65,-13,-1,-1,-80,64,-96,88,104,16
.global	hazardTiles
	.section	.progmem.data.hazardTiles,"a",@progbits
	.type	hazardTiles, @object
	.size	hazardTiles, 15296
hazardTiles:
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,95,55,40,40,40,40,40,55,55,95
	.byte	40,40,40,40,55,95,95,55,40,40,40,40,95,55,55,95
	.byte	40,40,40,55,95,55,55,95,40,40,40,95,55,95,95,55
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	55,95,40,40,40,40,40,40,95,55,55,40,40,40,40,40
	.byte	55,95,95,55,40,40,40,40,95,55,55,95,40,40,40,40
	.byte	95,55,55,95,55,40,40,40,55,95,95,55,95,40,40,40
	.byte	40,40,40,95,55,95,95,55,40,40,40,55,95,55,55,95
	.byte	40,40,40,40,95,55,55,95,40,40,40,40,55,95,95,55
	.byte	40,40,40,40,40,55,55,95,40,40,40,40,40,40,95,55
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	55,95,95,55,95,40,40,40,95,55,55,95,55,40,40,40
	.byte	95,55,55,95,40,40,40,40,55,95,95,55,40,40,40,40
	.byte	95,55,55,40,40,40,40,40,55,95,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,-81,-81,40,40,40,40,40,-81,-81,-81
	.byte	40,40,40,40,57,57,-81,-81,40,40,40,40,57,57,57,-81
	.byte	40,40,40,-81,-81,57,57,57,40,40,40,-81,-81,-81,57,7
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	-81,-81,40,40,40,40,40,40,-81,-81,-81,40,40,40,40,40
	.byte	-81,-81,7,7,40,40,40,40,-81,7,7,7,40,40,40,40
	.byte	7,7,7,-81,-81,40,40,40,7,7,-81,-81,-81,40,40,40
	.byte	40,40,40,-81,-81,-81,7,7,40,40,40,-81,-81,7,7,7
	.byte	40,40,40,40,7,7,7,-81,40,40,40,40,7,7,-81,-81
	.byte	40,40,40,40,40,-81,-81,-81,40,40,40,40,40,40,-81,-81
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	7,57,-81,-81,-81,40,40,40,57,57,57,-81,-81,40,40,40
	.byte	-81,57,57,57,40,40,40,40,-81,-81,57,57,40,40,40,40
	.byte	-81,-81,-81,40,40,40,40,40,-81,-81,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,57,40,40,40,40,40,40,7,57
	.byte	40,40,40,40,40,57,57,57,40,40,40,40,40,-81,40,57
	.byte	40,40,40,40,40,40,40,-81,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,7,-81,40,40,40,40,40,40,57,57
	.byte	40,40,40,40,57,57,7,-81,57,40,40,7,57,57,57,57
	.byte	7,57,57,57,57,7,7,57,57,57,57,7,57,57,57,57
	.byte	40,7,7,7,57,57,57,57,57,-81,7,57,57,57,57,57
	.byte	57,57,57,57,57,-81,57,7,57,40,40,40,-81,-81,57,57
	.byte	7,-81,-81,40,40,40,40,40,-81,7,7,40,40,40,40,40
	.byte	57,57,7,7,40,40,40,40,7,57,40,40,7,40,40,40
	.byte	7,7,7,40,40,40,40,40,57,40,40,7,40,40,40,40
	.byte	7,7,40,40,40,40,40,40,40,7,7,40,40,40,40,40
	.byte	40,40,40,40,-81,-81,57,40,57,40,40,-81,-81,57,57,7
	.byte	40,57,-81,-81,57,57,7,7,40,57,-81,57,57,40,40,40
	.byte	57,57,-81,57,57,7,40,40,40,57,57,57,57,7,7,40
	.byte	57,57,-81,57,7,40,40,40,40,-81,-81,57,7,7,40,40
	.byte	40,-81,-81,57,57,40,40,40,57,-81,-81,57,57,7,7,40
	.byte	57,-81,-81,-81,57,57,40,40,40,57,-81,-81,57,57,7,7
	.byte	40,40,-81,-81,57,57,7,40,57,40,-81,-81,57,57,40,40
	.byte	40,57,-81,-81,57,57,7,7,57,57,-81,57,57,57,7,40
	.byte	40,57,57,57,57,40,40,40,57,-81,-81,57,7,7,40,40
	.byte	57,-81,57,57,7,40,40,40,40,-81,57,57,40,40,40,40
	.byte	40,-81,-81,57,57,7,40,40,40,40,-81,-81,57,57,7,40
	.byte	40,40,40,-81,-81,57,57,57,40,40,40,40,-81,-81,-81,57
	.byte	40,40,40,7,40,7,40,7,40,40,7,-81,7,-81,7,40
	.byte	40,40,7,57,57,7,7,7,40,7,57,7,7,-81,7,40
	.byte	40,57,57,-81,7,7,40,40,57,57,7,7,40,40,40,40
	.byte	57,57,40,40,40,40,40,40,57,40,40,40,40,40,40,40
	.byte	40,40,40,7,7,40,40,40,40,40,7,7,7,7,7,40
	.byte	40,7,7,7,7,7,40,40,40,40,-81,-81,-81,7,7,7
	.byte	40,40,-81,7,-81,7,-81,40,40,-81,-81,-81,-81,-81,-81,7
	.byte	40,40,-81,-81,-81,-81,7,40,40,40,40,40,-81,-81,40,40
	.byte	40,40,40,7,7,57,57,40,40,40,7,7,57,57,57,57
	.byte	40,40,7,7,57,57,57,57,40,40,7,7,7,57,57,57
	.byte	-81,57,7,7,7,7,7,57,-81,-81,57,7,7,7,7,7
	.byte	-81,-81,57,7,7,7,7,-81,40,40,40,7,7,57,57,-81
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	57,40,40,40,40,40,40,40,57,40,40,40,40,40,40,40
	.byte	57,57,40,40,40,40,40,40,57,57,40,40,40,40,40,40
	.byte	-81,-81,40,40,40,40,40,40,-81,-81,40,40,40,40,40,40
	.byte	40,40,40,57,57,57,57,40,40,40,57,57,57,57,7,57
	.byte	40,57,57,57,57,7,57,57,40,57,57,57,40,57,57,57
	.byte	40,57,57,57,40,40,57,57,40,57,57,57,40,40,40,57
	.byte	40,40,-81,-81,40,40,40,40,7,7,7,7,40,40,40,7
	.byte	-81,-81,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,57,40,40,40,40,40,40,40
	.byte	57,57,40,40,40,40,40,40,57,-81,7,40,40,40,40,40
	.byte	-81,7,40,40,40,40,40,40,7,40,40,40,40,40,40,40
	.byte	40,40,40,7,7,57,57,40,40,40,7,7,57,57,57,40
	.byte	40,40,7,7,57,57,57,40,40,40,7,7,57,57,57,40
	.byte	40,40,7,57,57,57,7,40,40,40,-81,57,57,57,7,40
	.byte	40,-81,-81,57,57,7,7,40,40,-81,-81,7,7,57,57,40
	.byte	40,40,57,57,57,57,57,40,40,40,57,57,57,57,40,40
	.byte	40,40,57,57,57,40,40,40,40,40,57,57,57,57,40,40
	.byte	40,40,40,57,57,57,40,40,40,40,40,-81,57,-81,40,40
	.byte	40,40,7,7,-81,-81,7,40,40,40,40,7,7,7,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,-81,40
	.byte	40,40,40,40,-81,-81,-81,57,40,40,40,40,-81,-81,-81,57
	.byte	40,40,40,40,40,40,40,57,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,57,57,7,7,40,40,40,57,57,57,57,7,7
	.byte	57,57,57,57,57,57,7,7,57,57,57,57,57,7,7,7
	.byte	57,57,57,7,7,7,7,7,40,40,40,7,7,7,7,7
	.byte	40,40,40,7,7,7,7,7,40,40,40,7,7,57,57,40
	.byte	40,40,40,-81,40,40,40,40,40,-81,-81,-81,40,40,40,40
	.byte	40,-81,-81,-81,40,40,40,40,40,40,57,-81,40,40,40,40
	.byte	40,40,57,57,57,40,40,40,40,40,57,57,57,57,40,40
	.byte	40,40,40,57,57,57,57,57,40,57,57,40,57,57,7,7
	.byte	40,40,40,40,7,7,40,40,40,40,40,-81,-81,7,7,40
	.byte	40,40,-81,7,-81,-81,7,7,40,40,40,-81,-81,7,-81,7
	.byte	40,40,40,40,-81,-81,-81,7,40,40,-81,40,-81,-81,7,7
	.byte	7,7,-81,-81,-81,-81,7,7,7,7,7,-81,-81,7,7,40
	.byte	57,57,57,57,40,40,7,7,57,57,57,57,57,57,7,7
	.byte	57,57,57,57,57,57,7,7,57,57,57,57,57,57,57,7
	.byte	57,57,57,40,57,57,57,57,40,-81,-81,40,57,57,57,57
	.byte	7,-81,40,57,57,57,57,57,7,7,40,57,57,57,57,57
	.byte	7,7,7,7,7,40,40,40,7,7,7,57,57,40,40,40
	.byte	7,7,57,57,57,57,40,40,7,7,57,57,57,40,-81,40
	.byte	7,57,57,57,40,40,-81,40,57,7,57,57,57,-81,-81,40
	.byte	57,40,57,57,57,-81,-81,40,57,40,57,57,57,57,40,40
	.byte	7,40,57,57,57,57,57,57,7,40,57,57,57,57,40,40
	.byte	40,40,57,57,57,40,40,40,40,40,57,57,-81,7,40,40
	.byte	40,40,40,57,-81,7,40,40,40,40,40,40,-81,7,40,40
	.byte	40,40,40,40,40,7,40,40,40,40,40,40,40,7,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,29,29,29,29,40,40
	.byte	40,29,29,29,29,103,29,40,29,29,29,29,29,29,103,29
	.byte	29,29,29,29,29,29,103,29,40,29,40,-10,29,29,29,29
	.byte	29,29,29,29,29,29,29,29,29,40,29,29,29,29,29,29
	.byte	40,29,29,29,29,29,29,-10,40,29,29,29,29,29,-10,-10
	.byte	40,29,29,29,29,-10,-10,29,40,40,40,29,29,-10,29,29
	.byte	40,40,40,29,-10,-10,29,29,40,40,40,-10,-10,-10,29,29
	.byte	40,40,40,-10,-10,-10,29,29,40,40,40,-10,-10,-10,-10,29
	.byte	103,40,40,40,40,40,40,40,29,29,29,40,40,40,40,40
	.byte	29,29,29,29,40,40,40,40,29,29,103,29,29,40,40,40
	.byte	29,29,29,103,29,29,40,40,29,29,29,29,103,29,40,40
	.byte	29,29,29,29,103,29,29,40,29,29,29,29,29,29,29,40
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,29,29,-10,-10,-10,-10,-10
	.byte	29,29,29,29,29,29,29,29,-10,29,29,103,29,29,29,29
	.byte	-10,-10,29,29,103,29,29,29,-10,-10,-10,29,103,29,29,29
	.byte	-10,-10,-10,29,103,29,29,29,-10,-10,-10,29,29,29,29,40
	.byte	-10,-10,-10,29,29,29,29,40,-10,-10,-10,29,29,29,29,40
	.byte	29,29,29,29,-10,-10,-10,-10,29,29,40,29,-10,-10,-10,-10
	.byte	29,29,29,40,-10,-10,-10,103,29,29,29,40,103,103,103,103
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,40,103,103,103
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	-10,-10,29,29,29,29,29,40,-10,103,29,29,29,29,40,40
	.byte	103,103,29,29,29,29,29,40,103,103,103,29,29,29,29,40
	.byte	103,103,103,103,29,29,103,40,103,103,103,103,103,103,40,40
	.byte	103,103,103,103,103,103,40,40,103,103,103,103,103,40,40,40
	.byte	40,40,40,103,103,103,103,103,40,40,40,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,103,40,40,103,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,103,40,40,103,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,103,40,40,103,103,103,103,103,103
	.byte	103,103,103,103,103,40,40,40,103,103,103,40,103,40,40,40
	.byte	103,103,40,103,103,40,40,40,103,40,103,103,103,40,40,40
	.byte	40,103,103,103,103,103,40,40,103,103,103,103,103,103,40,40
	.byte	40,103,103,103,103,103,103,40,40,103,103,103,103,103,103,40
	.byte	40,40,103,103,103,103,103,103,40,40,40,103,103,103,103,40
	.byte	40,40,40,40,29,103,103,40,40,40,40,29,29,29,40,40
	.byte	-10,-10,-10,29,29,29,40,40,40,-10,-10,-10,-10,-10,40,40
	.byte	40,40,-10,-10,-10,-10,40,40,40,40,40,40,-10,40,40,40
	.byte	40,103,103,103,103,103,103,40,40,40,103,103,103,103,103,40
	.byte	40,40,103,103,103,103,103,40,40,40,103,103,29,29,29,40
	.byte	40,40,40,103,29,29,29,-10,40,40,40,40,40,29,-10,-10
	.byte	40,40,40,40,-10,-10,-10,40,40,40,-10,-10,-10,-10,40,40
	.byte	40,40,40,103,103,103,103,103,40,40,40,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,103,40,40,103,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,103,40,40,103,103,103,103,103,103
	.byte	40,40,40,103,103,103,103,103,40,40,40,103,103,103,103,103
	.byte	103,103,103,103,103,40,40,40,103,103,103,103,103,40,40,40
	.byte	103,103,103,103,103,40,40,40,103,103,103,103,40,40,40,40
	.byte	103,103,103,103,40,40,40,40,103,103,103,40,40,40,40,40
	.byte	103,103,103,40,40,40,40,40,103,103,103,40,40,40,40,40
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,40,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,103,103,40,40,40,40,40,40,40,29
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,40,-10,-10,-10
	.byte	103,103,103,40,40,40,40,40,103,103,103,-10,40,40,40,40
	.byte	103,103,103,-10,40,40,40,40,103,103,29,-10,40,40,40,40
	.byte	29,29,-10,-10,40,40,40,40,29,29,-10,40,40,40,40,40
	.byte	-10,-10,-10,40,40,40,40,40,-10,-10,40,40,40,40,40,40
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,29,29,-10,-10,40,40,-10,29,29,29,29,-10
	.byte	40,40,-10,29,29,29,29,29,40,40,-10,29,29,29,29,29
	.byte	40,40,-10,-10,29,29,29,29,40,29,29,-10,-10,-10,-10,29
	.byte	29,29,29,29,29,29,29,29,-10,29,29,29,29,29,29,29
	.byte	-10,-10,29,29,29,29,29,29,-10,-10,-10,29,29,29,29,29
	.byte	29,29,29,29,103,29,29,29,29,103,103,103,29,29,29,29
	.byte	29,29,29,29,29,29,29,29,29,29,29,29,29,29,29,40
	.byte	29,29,29,29,29,29,-10,40,-10,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,103,40,103,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,103,40,103,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,40,40,103,103,103,103,103,40,40,40
	.byte	103,103,103,103,103,40,40,40,103,103,103,103,103,40,40,40
	.byte	103,103,103,103,103,40,40,40,103,103,103,103,103,40,40,40
	.byte	103,103,103,103,103,103,40,40,103,103,103,103,103,103,40,40
	.byte	40,103,103,103,103,103,103,40,40,103,103,103,103,103,103,40
	.byte	40,40,103,103,103,103,103,103,40,40,103,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,40,40,40,40,103,103,103,103,40
	.byte	40,40,40,29,29,103,40,40,40,40,29,29,29,29,40,40
	.byte	40,-10,29,29,29,29,-10,40,-10,-10,-10,-10,-10,-10,-10,40
	.byte	40,103,103,103,103,103,103,40,40,103,103,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,103,40,40,103,103,29,29,103,103
	.byte	40,40,40,103,29,29,29,40,40,40,40,40,29,29,29,-10
	.byte	40,40,-10,-10,29,29,29,-10,40,-10,-10,-10,-10,-10,-10,-10
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,29,29,29,29,40,40,40,29,29,29,29,103,29,40
	.byte	29,29,29,29,29,29,103,29,29,29,29,29,29,29,103,29
	.byte	40,29,40,-10,29,29,29,29,29,29,29,29,29,29,29,29
	.byte	40,40,40,40,40,40,40,40,40,40,29,29,29,40,40,40
	.byte	40,29,103,103,29,29,29,29,29,103,29,29,29,29,29,29
	.byte	29,29,29,29,29,29,29,29,29,29,29,40,29,29,29,29
	.byte	40,29,29,29,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,29,29,29,29,29
	.byte	29,29,29,29,103,103,103,29,29,29,103,29,29,29,29,29
	.byte	29,29,29,29,29,29,29,29,29,29,29,29,29,29,29,29
	.byte	40,29,29,29,29,29,29,29,40,40,40,40,40,40,40,40
	.byte	29,40,29,29,29,29,29,29,-10,-10,-10,-10,-10,29,29,-10
	.byte	-10,40,103,103,29,29,-10,29,-10,-10,-10,29,29,-10,29,29
	.byte	-10,29,29,29,29,-10,29,29,-10,-10,29,29,-10,-10,29,29
	.byte	-10,-10,-10,-10,-10,-10,29,29,-10,-10,-10,-10,-10,-10,-10,29
	.byte	40,40,40,40,40,40,40,40,29,29,40,40,40,40,40,40
	.byte	29,29,29,40,40,40,40,40,29,103,29,29,29,40,40,40
	.byte	29,29,103,103,29,29,40,40,29,29,29,29,103,29,29,40
	.byte	29,29,29,29,29,29,29,40,29,29,29,29,29,29,29,29
	.byte	40,-10,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,40,-10,-10,-10,-10,29,40,40,40,-10,-10,-10,-10,29
	.byte	-10,-10,29,29,29,29,29,29,-10,-10,-10,-10,29,29,29,29
	.byte	-10,-10,-10,-10,29,29,29,29,-10,-10,-10,29,103,29,29,29
	.byte	-10,-10,-10,29,103,29,29,29,-10,-10,29,103,29,29,29,40
	.byte	29,-10,29,29,29,29,29,40,29,29,29,29,29,29,40,40
	.byte	40,40,40,40,-10,-10,29,29,40,40,40,40,40,-10,29,29
	.byte	40,40,40,40,-10,-10,29,29,40,40,40,40,-10,-10,103,103
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	29,29,29,29,29,-10,40,40,29,29,29,29,-10,103,103,40
	.byte	29,29,29,103,103,103,103,40,103,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,103,40,103,103,103,103,103,103,40,40
	.byte	103,103,103,103,103,103,40,40,103,103,103,103,103,40,40,40
	.byte	29,29,29,29,-10,-10,-10,-10,29,29,29,103,103,103,-10,-10
	.byte	29,29,103,103,103,103,103,-10,29,103,103,103,103,103,103,103
	.byte	40,103,103,103,103,103,103,103,40,103,103,103,103,103,103,103
	.byte	40,103,103,103,103,103,103,103,40,103,103,103,103,103,103,103
	.byte	40,103,103,103,103,103,103,103,40,40,103,103,103,103,103,103
	.byte	-10,40,40,29,29,103,103,40,-10,-10,29,29,29,29,103,40
	.byte	-10,-10,-10,-10,29,29,40,40,40,-10,-10,-10,-10,-10,40,40
	.byte	40,40,-10,-10,-10,-10,40,40,40,40,40,-10,-10,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,29,29,29,40,40,40,40,29,29,29,29
	.byte	40,40,40,29,29,29,29,29,40,40,40,29,29,29,29,29
	.byte	40,40,40,40,29,40,-10,29,40,40,40,29,29,29,29,29
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	29,40,40,40,40,40,40,40,103,29,40,40,40,40,40,40
	.byte	29,103,29,40,40,40,40,40,29,103,29,40,40,40,40,40
	.byte	29,29,29,40,40,40,40,40,29,29,29,40,40,40,40,40
	.byte	40,40,40,29,40,29,29,29,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,40,103,103,103,29,40,40,40,40,-10,-10,29,29
	.byte	29,29,29,40,29,29,29,-10,29,29,29,29,40,-10,-10,29
	.byte	29,29,40,29,40,-10,-10,29,29,29,29,40,40,-10,-10,29
	.byte	29,29,29,40,40,40,40,40,29,29,-10,40,40,40,40,40
	.byte	29,-10,29,29,40,40,40,40,-10,29,29,29,29,40,40,40
	.byte	29,29,29,29,29,29,40,40,29,29,29,29,29,29,40,40
	.byte	29,29,29,29,29,29,29,40,29,29,29,29,29,29,29,40
	.byte	29,29,29,40,29,-10,-10,-10,29,29,29,29,29,-10,-10,-10
	.byte	29,29,29,29,-10,-10,-10,-10,40,29,29,29,-10,-10,-10,-10
	.byte	40,29,29,29,-10,-10,-10,-10,40,40,29,29,-10,-10,-10,-10
	.byte	40,40,40,40,-10,-10,-10,-10,40,103,103,103,-10,-10,-10,-10
	.byte	40,-10,40,40,40,40,40,40,40,-10,-10,40,40,103,103,103
	.byte	40,-10,-10,29,40,103,103,103,40,-10,-10,29,29,103,103,103
	.byte	40,-10,-10,29,29,29,103,103,40,40,-10,-10,29,29,103,103
	.byte	40,40,-10,-10,29,29,103,103,40,40,-10,-10,29,40,103,103
	.byte	40,40,40,40,40,40,40,40,103,103,103,103,103,103,103,103
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
	.byte	103,103,103,103,103,103,103,103,103,103,40,40,40,40,40,40
	.byte	103,103,103,103,103,-10,-10,-10,103,103,103,103,103,103,103,-10
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
	.byte	103,103,103,103,103,103,103,103,40,40,40,103,103,103,103,103
	.byte	40,40,40,40,40,40,103,103,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,103,103,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,40,103,40,40,40,40,40,40,40,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,29,29,29
	.byte	40,40,40,40,29,29,-10,29,40,40,29,29,29,29,29,-10
	.byte	40,40,29,29,29,40,29,29,40,40,-10,29,29,29,29,29
	.byte	40,40,40,-10,29,29,29,29,40,40,40,40,-10,29,29,29
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	29,40,40,40,40,40,40,40,-10,29,40,40,40,40,40,40
	.byte	29,-10,40,40,40,40,40,40,29,29,40,40,40,40,40,40
	.byte	29,29,40,40,40,40,40,40,29,29,40,40,40,40,40,40
	.byte	-10,40,40,40,40,40,103,103,-10,29,40,103,103,103,103,103
	.byte	-10,29,103,103,103,103,103,103,-10,29,29,103,103,103,103,103
	.byte	-10,-10,29,29,103,103,103,103,-10,-10,29,29,103,103,103,103
	.byte	40,-10,-10,29,103,103,103,103,40,40,-10,29,103,103,103,103
	.byte	103,103,103,103,-10,-10,-10,-10,103,103,103,103,103,103,103,-10
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,40,40,103,103
	.byte	103,103,103,40,103,103,103,103,40,103,40,103,103,103,103,103
	.byte	103,103,103,103,103,40,40,40,103,103,103,103,40,40,40,40
	.byte	103,103,103,40,40,40,40,40,103,103,40,40,40,40,40,40
	.byte	103,103,40,40,40,40,40,40,103,40,40,40,40,40,40,40
	.byte	103,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,7,7,7
	.byte	40,40,40,40,7,7,7,7,40,40,40,7,7,7,7,7
	.byte	40,40,40,7,7,7,7,7,40,40,7,7,7,7,7,7
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,7,7,40,40,40,40,40,40
	.byte	7,7,57,40,40,40,40,40,7,57,57,57,40,40,40,40
	.byte	7,57,57,57,40,40,40,40,7,57,57,57,40,40,40,40
	.byte	40,40,7,7,7,57,57,57,40,7,7,7,7,7,57,57
	.byte	7,7,7,-81,-81,7,57,57,7,7,7,7,-81,-81,7,57
	.byte	7,7,-81,-81,-81,-81,7,57,7,7,-81,7,-81,-81,40,57
	.byte	40,7,40,40,-81,40,40,40,40,40,40,40,40,40,40,40
	.byte	7,57,57,40,57,-81,7,40,7,57,40,57,57,-81,7,40
	.byte	57,57,57,57,57,-81,7,40,57,57,57,57,57,7,7,40
	.byte	57,57,57,57,40,40,7,40,57,57,57,40,40,40,40,40
	.byte	57,57,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,7,7,40,40,40,40,40,7,-81,57,57,57,40
	.byte	40,7,-81,57,57,57,57,40,40,7,-81,57,57,57,57,40
	.byte	40,40,57,57,57,57,40,57,40,40,57,57,57,7,57,57
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,57,57,40,40,40,40,40,40
	.byte	57,57,40,40,40,40,40,40,57,57,-81,40,40,40,40,40
	.byte	40,57,57,57,57,7,57,57,40,57,7,7,7,57,57,57
	.byte	40,7,7,7,57,57,57,57,40,7,7,7,7,57,57,57
	.byte	40,7,7,7,7,7,57,57,40,40,7,7,7,7,7,7
	.byte	40,40,40,40,40,7,7,7,40,40,40,40,40,40,40,40
	.byte	57,40,-81,-81,-81,40,40,40,7,-81,-81,-81,7,40,40,40
	.byte	7,-81,-81,-81,-81,7,40,40,57,-81,7,-81,-81,7,40,40
	.byte	7,7,7,-81,7,7,40,40,7,7,7,7,7,7,40,40
	.byte	40,40,7,7,7,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,7,7
	.byte	40,40,40,40,40,7,7,7,40,40,40,40,40,40,-81,-81
	.byte	40,40,40,40,40,40,7,-81,40,40,40,40,40,-81,-81,-81
	.byte	40,40,40,40,40,40,-81,57,40,40,40,40,57,57,57,57
	.byte	40,40,40,40,40,40,40,40,7,7,40,40,40,40,40,40
	.byte	7,7,7,40,40,40,40,40,7,7,7,40,40,40,40,40
	.byte	7,-81,7,7,40,40,40,40,-81,7,7,7,40,40,40,40
	.byte	57,57,7,7,7,40,40,40,57,57,57,7,7,7,40,40
	.byte	40,40,40,57,57,57,57,57,40,40,40,40,57,57,7,7
	.byte	40,40,40,40,40,40,57,57,40,40,40,40,57,57,57,57
	.byte	40,40,40,57,57,57,57,57,40,40,40,57,57,57,57,57
	.byte	40,40,40,7,-81,-81,-81,40,40,40,7,7,7,7,40,40
	.byte	57,57,7,7,7,7,7,40,7,7,7,7,7,7,7,40
	.byte	57,57,57,7,7,7,7,40,57,57,57,57,7,7,7,40
	.byte	57,57,57,57,57,7,40,40,57,57,57,57,57,40,40,40
	.byte	57,57,57,57,40,40,40,40,57,57,57,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,28,40,40,40,40,40,40,40,-81
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,-81
	.byte	40,40,40,40,40,40,-81,-81,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,28,28,28,28,40,40,40,40
	.byte	28,-81,28,28,28,40,40,40,-81,-81,-81,28,28,40,40,40
	.byte	28,-81,-81,28,28,40,40,40,-81,-81,-81,-81,28,28,40,40
	.byte	-81,-81,-81,-11,-11,-11,-11,40,-81,-81,-11,-11,-11,-11,-11,-11
	.byte	40,-11,-11,-11,-11,-11,-11,-11,-11,-11,28,28,28,-11,-11,-11
	.byte	-11,28,28,28,28,28,-11,-11,-11,28,28,28,28,28,-11,-11
	.byte	-11,28,28,28,28,28,-11,-11,-11,-11,28,28,28,28,28,-11
	.byte	-11,-11,28,28,28,28,28,-11,-11,-11,-11,28,28,28,28,28
	.byte	-11,-11,40,40,40,40,40,40,-11,-11,-11,40,40,40,40,40
	.byte	-11,-11,-11,40,40,40,40,40,-11,-11,-11,40,40,40,40,40
	.byte	-11,-11,-11,40,40,40,40,40,-11,-11,-11,40,40,40,40,40
	.byte	-11,-11,-11,40,40,40,40,40,-11,-11,-11,40,40,40,40,40
	.byte	-11,-11,-11,-11,28,28,28,28,-11,-11,-11,28,28,28,28,28
	.byte	40,-11,-11,28,28,28,28,-11,40,-11,28,28,28,28,-11,28
	.byte	40,40,-81,-81,28,28,-11,-11,40,-11,-81,-81,-81,28,-11,-11
	.byte	-11,-11,-81,-11,-81,-11,-11,28,40,28,-81,-81,28,28,28,28
	.byte	-11,-11,40,40,40,40,40,40,-11,-11,40,40,40,40,40,40
	.byte	28,40,40,40,40,40,40,40,-11,-11,40,40,40,40,40,40
	.byte	-11,-11,-11,40,40,40,40,40,-11,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,28,28,28,28,28,28,28,40,28,28,28,28,28,28,28
	.byte	28,28,28,28,28,28,28,40,28,28,28,28,28,28,40,40
	.byte	40,28,28,28,28,28,28,40,40,40,28,28,28,28,28,28
	.byte	40,40,40,40,40,-81,-81,-81,40,40,40,-81,-81,-81,-81,-81
	.byte	28,28,28,28,28,28,28,28,28,28,28,28,28,40,28,28
	.byte	28,28,28,28,28,40,28,28,40,28,28,28,28,40,40,28
	.byte	40,28,28,28,28,28,40,28,40,28,28,28,28,28,40,40
	.byte	40,40,-81,-81,-81,40,40,40,-81,-81,-81,-81,-81,40,40,40
	.byte	28,28,40,40,40,40,40,40,28,28,28,28,40,40,40,40
	.byte	28,28,28,28,40,40,40,40,28,28,28,40,40,40,40,40
	.byte	28,28,-81,40,40,40,40,40,40,-81,-81,-81,40,40,40,40
	.byte	40,-81,-81,-81,40,40,40,40,-81,-81,-81,40,40,40,40,40
	.byte	40,40,40,40,40,40,-81,40,40,40,40,40,40,-81,-81,40
	.byte	40,40,40,40,-81,-81,-81,-81,40,40,40,40,-81,-81,-81,28
	.byte	40,40,40,40,-81,28,40,28,40,40,40,40,28,28,28,28
	.byte	40,40,40,40,28,28,28,28,40,40,40,40,40,28,28,28
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,28,40,40,40,40,40,40,28,28
	.byte	40,40,40,40,40,40,-81,-81,40,40,40,40,40,40,40,28
	.byte	40,40,40,40,40,40,-81,-81,40,40,40,40,40,-81,-81,-81
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	28,28,28,40,40,40,40,40,-81,28,28,28,40,40,40,40
	.byte	-81,-81,28,28,40,40,40,40,-81,-81,28,28,40,40,40,40
	.byte	-81,-81,-81,-11,-11,-11,40,40,-81,-81,-11,-11,-11,-11,-11,40
	.byte	-81,-81,-81,28,40,40,40,40,40,-81,-81,28,28,40,40,28
	.byte	40,-81,-81,28,28,40,28,28,40,-81,28,28,28,28,28,-11
	.byte	40,40,28,28,28,28,28,-11,40,40,40,28,28,28,28,-11
	.byte	40,40,40,40,28,28,28,-11,40,40,40,40,40,40,28,28
	.byte	-81,-11,-11,-11,-11,-11,-11,-11,-11,28,28,28,-11,-11,-11,-11
	.byte	-11,28,28,28,28,-11,-11,-11,28,28,28,28,28,-11,-11,-11
	.byte	28,28,28,28,28,28,-11,-11,28,28,28,28,28,28,28,-11
	.byte	-11,28,28,28,28,28,28,-11,-11,-11,-11,28,28,28,28,28
	.byte	40,40,40,40,40,40,40,40,-11,40,40,40,40,40,40,40
	.byte	-11,-11,40,40,40,40,40,40,-11,-11,40,40,40,40,40,40
	.byte	-11,-11,40,40,40,40,40,40,-11,-11,40,40,40,40,40,40
	.byte	-11,-11,40,40,40,40,40,40,-11,-11,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,-81,40,40,40,40,40,40,40,28
	.byte	40,40,40,40,40,40,40,28,40,40,40,40,40,40,28,-11
	.byte	40,40,40,40,40,40,28,-11,40,40,40,40,40,28,28,-11
	.byte	40,40,40,28,28,28,28,-11,40,40,-81,28,28,28,28,28
	.byte	40,-81,-81,-81,28,28,28,40,-81,-81,-81,-81,28,28,40,40
	.byte	40,40,-81,-81,28,40,40,40,40,40,40,-81,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,-11,-11,-11,-11,40,40,40,-11,-11,-11,-11,-11,-11
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,28,28,28,28,40,40,40,28,28,-81,28,28,28,40,40
	.byte	-81,-81,-81,-11,-11,-11,-11,40,40,28,-11,-11,-11,-11,-11,-11
	.byte	40,0,0,40,40,40,40,40,40,40,40,0,40,40,40,40
	.byte	40,40,40,40,-81,-81,40,40,40,40,40,-81,7,-81,-81,7
	.byte	40,40,-81,7,7,-81,-81,0,40,40,-81,-81,-81,-81,40,0
	.byte	40,40,40,40,40,40,0,40,40,40,40,40,0,0,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,7,40,40,40,40,40,40,40
	.byte	7,7,7,7,40,40,40,40,-81,0,-81,-81,7,7,40,40
	.byte	-81,0,-81,0,0,7,7,7,40,-81,-81,0,-81,40,40,40
	.byte	40,0,0,40,40,7,7,7,40,40,40,0,40,40,7,7
	.byte	40,40,40,40,-81,-81,40,7,40,40,40,-81,7,-81,-81,7
	.byte	40,40,-81,7,7,-81,-81,0,40,40,-81,-81,-81,-81,40,0
	.byte	40,40,40,40,40,40,0,40,40,40,40,40,0,0,40,40
	.byte	7,7,7,40,40,40,40,40,0,7,7,40,7,7,40,40
	.byte	7,7,7,7,-81,-81,7,40,7,0,7,7,-81,-81,7,7
	.byte	7,7,7,7,7,7,7,7,-81,0,-81,-81,40,40,40,40
	.byte	-81,0,-81,0,0,40,40,40,40,-81,-81,0,-81,40,40,40
	.byte	40,40,-81,-81,-81,40,40,-81,40,-81,-81,-81,-81,-81,40,40
	.byte	-81,-81,7,7,-81,-81,-81,40,-81,7,7,7,7,-81,-81,-81
	.byte	-81,7,7,7,7,-81,40,40,-81,-81,7,7,-81,-81,-81,-81
	.byte	40,-81,-81,-81,-81,-81,40,40,40,40,-81,-81,-81,40,-81,40
	.byte	40,40,-81,-81,-81,-81,-81,40,40,-81,-81,-81,-81,40,40,40
	.byte	-81,-81,-81,-81,-81,-81,-81,-81,-81,-81,7,7,-81,-81,-81,40
	.byte	-81,-81,7,7,-81,-81,-81,-81,-81,-81,-81,-81,-81,-81,-81,40
	.byte	40,-81,-81,-81,-81,-81,40,40,40,40,-81,-81,-81,-81,40,-81
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,7,7,7,7
	.byte	40,40,40,40,7,7,7,7,40,40,40,7,7,103,7,7
	.byte	40,40,40,7,103,103,103,7,40,40,40,40,103,7,103,7
	.byte	40,40,40,103,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,7,40,40,40,40,40,40,40
	.byte	7,7,40,40,40,40,40,40,7,7,40,40,40,40,40,40
	.byte	7,7,40,40,40,40,40,40,103,7,40,40,40,40,40,40
	.byte	103,7,40,40,40,40,40,40,103,7,40,40,40,40,40,40
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,103,7,40,40,40,40,40,7,7,7
	.byte	40,40,40,40,40,7,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,7,0,0,0,40,40,40,40,7,0,0,0
	.byte	7,40,40,40,40,40,40,40,7,0,40,40,40,40,40,40
	.byte	0,0,0,0,40,40,40,40,0,0,7,7,7,40,40,40
	.byte	0,7,7,7,7,7,40,40,0,7,7,7,7,7,40,40
	.byte	0,7,7,7,7,7,7,40,0,7,7,7,7,103,103,40
	.byte	40,40,40,7,7,0,0,0,40,40,40,7,7,0,0,0
	.byte	40,40,40,103,103,7,0,0,40,40,40,103,103,103,0,0
	.byte	40,40,40,103,103,103,40,0,103,103,103,103,103,40,40,7
	.byte	103,103,103,103,40,40,7,0,103,103,103,40,40,7,0,7
	.byte	0,0,7,7,103,103,103,103,0,0,0,7,103,103,103,103
	.byte	0,0,0,0,0,103,103,103,0,0,0,0,0,40,103,103
	.byte	0,7,7,7,7,40,103,103,7,0,0,0,0,103,103,103
	.byte	0,0,0,0,103,103,103,40,0,0,0,0,103,103,103,40
	.byte	40,40,40,40,7,40,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,40,0,0,0,0,0,40,40,40,0,0,0,0,40
	.byte	40,40,40,0,0,0,0,40,40,40,0,0,0,0,0,40
	.byte	7,0,0,0,0,0,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,40,40,40,40,0,40,0,0,40,40,40,40
	.byte	40,0,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,40,40,40,40,0,0,0,0,0,40,40
	.byte	40,40,0,0,0,0,0,40,40,40,40,0,0,0,0,40
	.byte	40,40,40,40,103,0,0,40,40,40,40,103,103,103,40,40
	.byte	7,7,7,103,103,103,40,40,40,7,7,7,7,7,40,40
	.byte	103,103,7,7,7,7,103,103,103,103,103,103,7,103,103,103
	.byte	40,0,0,0,0,0,40,40,40,0,0,0,0,0,40,40
	.byte	40,40,0,0,0,103,40,40,40,40,0,0,103,103,103,40
	.byte	40,40,40,40,103,103,103,7,40,40,40,40,103,103,7,7
	.byte	103,103,103,7,7,7,7,103,103,103,7,7,7,7,103,103
	.byte	40,40,40,40,40,7,7,7,40,40,40,40,40,7,7,7
	.byte	40,40,40,40,7,7,103,7,40,40,40,40,7,103,103,103
	.byte	40,40,40,40,40,103,7,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,103,103
	.byte	7,7,40,40,40,40,40,40,7,7,7,40,40,40,40,40
	.byte	7,7,7,40,40,40,40,40,7,7,7,40,40,40,40,40
	.byte	7,103,7,40,40,40,40,40,103,103,7,40,40,40,40,40
	.byte	103,103,7,40,40,40,40,40,103,7,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,103,40,40,40,40,40,40,40,7
	.byte	40,40,40,40,40,40,7,0,40,40,40,40,40,40,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,0,0,0
	.byte	103,7,40,40,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	0,7,7,0,40,40,40,40,7,7,7,7,0,40,40,40
	.byte	7,7,7,7,0,40,40,40,7,7,7,7,7,40,40,40
	.byte	7,7,7,7,7,40,40,40,7,7,103,103,7,40,40,40
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,40,0,0
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,40,40,7
	.byte	40,40,40,40,103,40,40,103,40,40,40,103,103,103,103,103
	.byte	40,40,40,103,103,103,103,103,40,40,40,40,103,103,7,7
	.byte	7,103,103,103,7,40,40,40,0,103,103,103,0,40,40,40
	.byte	0,103,103,103,0,40,40,40,103,103,103,103,7,40,40,40
	.byte	103,103,103,0,0,40,40,40,103,103,103,0,0,40,40,40
	.byte	103,103,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	40,40,40,40,40,7,0,7,40,40,40,40,40,40,0,0
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	0,0,0,0,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	0,0,0,40,40,40,40,40,0,0,40,40,40,40,40,40
	.byte	0,40,40,40,40,40,40,40,0,40,40,40,40,40,40,40
	.byte	0,40,40,40,40,40,40,40,0,0,40,40,40,40,40,40
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,40,0,0
	.byte	40,40,40,40,40,40,40,0,40,40,40,40,40,40,40,40
	.byte	103,103,103,103,103,103,7,7,103,103,103,103,103,7,7,7
	.byte	0,0,0,40,40,40,40,40,0,0,0,7,40,40,40,40
	.byte	0,0,0,7,40,40,40,40,0,0,103,7,40,40,40,40
	.byte	103,103,7,7,40,40,40,40,103,103,7,40,40,40,40,40
	.byte	7,7,7,103,103,103,103,103,7,7,103,103,103,103,103,103
	.byte	40,40,40,40,103,40,40,40,40,40,40,103,103,40,40,40
	.byte	40,40,40,103,103,103,40,40,40,40,40,103,103,40,40,40
	.byte	40,40,40,103,103,7,40,40,40,40,40,40,7,7,7,103
	.byte	40,40,40,40,40,7,7,103,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,40,103,40,40,40,40,40,40,40,7
	.byte	40,40,40,40,40,40,7,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,7,7,0,0,0,40,40,7,7,7,0,0,7
	.byte	103,103,103,7,7,0,0,7,103,103,103,103,7,0,0,7
	.byte	103,7,40,40,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	0,7,7,0,40,40,40,40,7,7,7,7,0,40,40,40
	.byte	7,7,7,7,0,40,40,40,7,7,7,7,7,0,40,40
	.byte	7,7,7,7,7,0,40,40,7,7,7,7,7,0,40,40
	.byte	103,103,103,103,7,7,0,0,40,103,103,7,40,40,0,0
	.byte	40,40,40,103,40,40,40,0,40,103,103,103,103,7,7,103
	.byte	40,103,103,103,103,7,7,103,40,40,103,103,103,7,7,103
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,40,7,7
	.byte	7,7,103,103,7,0,40,40,7,103,103,103,103,0,40,40
	.byte	7,103,103,103,103,0,40,40,103,103,103,103,0,0,40,40
	.byte	103,103,103,103,0,0,40,40,103,103,103,0,0,0,40,40
	.byte	7,7,7,0,0,0,40,40,0,0,7,7,7,7,40,40
	.byte	40,40,40,40,0,0,0,0,40,40,0,0,0,0,0,0
	.byte	40,0,0,0,0,0,0,0,40,0,0,0,0,0,0,0
	.byte	40,0,0,0,0,0,40,40,40,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,0,40,40,0,0,0,0,0,0,40,40
	.byte	0,0,0,0,0,0,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,0,0,40,40,40,40
	.byte	0,0,0,0,40,40,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,0,40,40,0,0,0,0,0,0,40,40
	.byte	40,0,0,0,0,40,40,40,40,40,0,103,103,40,40,40
	.byte	40,40,103,103,103,7,40,40,40,40,103,103,7,7,40,40
	.byte	103,7,7,7,7,103,103,103,7,7,7,7,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,7,7,7,40,40,40,40,40,7,7,7
	.byte	40,40,40,40,7,7,103,7,40,40,40,40,7,103,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	7,7,40,40,40,40,40,40,7,7,7,40,40,40,40,40
	.byte	7,7,7,40,40,40,40,40,7,7,7,40,40,40,40,40
	.byte	40,103,103,40,40,103,7,103,103,103,103,40,103,103,103,103
	.byte	103,103,103,40,40,103,103,103,103,103,40,40,40,103,103,103
	.byte	7,7,40,40,40,40,7,103,7,7,40,40,7,7,0,0
	.byte	103,103,40,7,103,103,0,0,103,103,103,7,103,103,103,0
	.byte	7,103,7,40,40,40,40,40,103,103,7,40,40,40,40,40
	.byte	103,103,7,40,40,40,40,40,103,7,40,40,40,40,40,40
	.byte	0,0,0,0,40,40,40,40,0,7,7,7,0,40,40,40
	.byte	7,7,7,7,7,0,40,40,7,7,7,7,7,0,40,40
	.byte	103,103,103,7,7,103,103,0,103,103,103,103,7,103,103,0
	.byte	40,103,103,103,7,7,103,103,40,103,103,40,40,40,103,103
	.byte	40,40,40,40,40,40,40,103,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,7,40,40,40,40,40,40,7,7
	.byte	40,40,40,40,40,103,7,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,103,103,40,40,103,103,103
	.byte	103,103,40,40,40,40,7,103,103,103,103,40,40,7,0,0
	.byte	103,103,40,40,7,103,103,0,103,103,40,7,103,103,103,0
	.byte	103,103,103,7,7,103,103,0,103,103,103,103,7,103,103,0
	.byte	40,103,103,103,7,7,103,103,40,103,103,0,0,0,103,103
	.byte	40,40,0,0,0,0,0,103,40,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,40,0,0
	.byte	0,0,0,0,0,40,40,40,40,0,0,0,0,40,40,40
	.byte	40,0,0,0,0,40,40,40,40,0,0,0,103,40,40,40
	.byte	40,40,103,103,103,7,40,40,40,40,103,103,7,7,40,40
	.byte	40,7,7,7,7,40,40,40,7,7,7,7,40,40,40,40
	.byte	40,7,7,7,7,7,40,40,40,7,7,7,7,7,7,40
	.byte	7,7,103,7,7,7,7,40,7,103,103,103,7,7,7,40
	.byte	40,103,7,103,7,103,7,40,103,103,103,103,103,103,7,40
	.byte	40,103,103,103,103,103,7,40,40,103,103,103,103,7,40,40
	.byte	40,40,40,7,7,40,40,40,40,40,7,7,103,40,0,0
	.byte	40,7,7,103,103,103,0,0,7,7,103,103,103,0,0,0
	.byte	7,7,7,40,40,0,0,0,7,7,40,40,0,0,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	0,0,0,40,40,40,40,40,0,0,0,0,40,40,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,0,0,0,0,0,40
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,7,7
	.byte	40,40,40,40,40,7,7,0,40,40,40,40,7,7,7,0
	.byte	40,40,40,7,7,0,0,0,40,40,40,103,7,0,103,103
	.byte	0,40,103,103,103,0,103,103,0,0,0,0,7,0,103,103
	.byte	40,7,40,103,103,103,40,40,0,7,103,103,103,7,0,40
	.byte	0,7,103,103,7,7,0,40,0,7,7,7,0,0,0,0
	.byte	0,0,0,0,0,7,7,0,103,0,0,0,7,7,7,7
	.byte	103,0,0,7,7,7,7,7,103,0,0,103,7,7,7,7
	.byte	40,40,0,0,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,103,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	0,0,0,0,7,0,0,103,0,0,0,0,0,7,0,0
	.byte	0,0,0,0,7,7,7,0,40,0,0,7,0,7,0,7
	.byte	40,40,40,7,0,7,0,7,40,40,7,0,0,7,0,0
	.byte	40,40,40,0,0,0,7,0,40,40,40,0,0,0,0,0
	.byte	103,103,0,103,103,7,7,7,103,103,103,103,103,103,7,40
	.byte	0,103,103,103,103,103,40,40,0,0,103,103,103,40,40,40
	.byte	0,0,40,103,40,40,40,40,7,40,40,40,40,40,40,40
	.byte	0,40,40,40,40,40,40,40,0,40,40,40,40,40,40,40
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,40,40,0,0,0,0,40,40,40,0,0,0,0,40
	.byte	40,40,40,0,0,0,0,40,40,40,40,0,0,0,0,40
	.byte	40,40,0,0,0,0,0,40,40,40,0,0,0,0,40,40
	.byte	40,40,0,0,0,0,40,40,40,40,0,0,0,0,40,40
	.byte	40,0,0,0,0,0,40,40,40,0,0,0,0,0,40,40
	.byte	40,40,0,0,0,40,40,40,40,40,40,103,103,40,40,40
	.byte	103,103,7,103,103,103,7,103,103,103,7,7,7,7,7,7
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,7,7,7,7,40,40,40,40,7,7,7,7
	.byte	40,40,40,7,7,103,7,7,40,40,40,7,103,103,103,7
	.byte	40,40,40,40,103,7,103,7,40,40,40,103,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	7,40,40,40,40,40,40,40,7,7,40,40,40,40,40,40
	.byte	7,7,40,40,40,40,40,40,7,7,40,40,40,40,40,40
	.byte	103,7,40,40,40,40,40,40,103,7,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,103,103,103,40,40,40,40
	.byte	103,103,103,103,103,103,103,103,103,103,40,103,103,103,103,103
	.byte	40,103,103,40,40,103,103,103,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	103,103,7,7,7,7,0,0,103,103,7,7,7,7,7,0
	.byte	103,7,7,7,7,7,7,7,103,7,7,7,7,7,7,7
	.byte	40,7,7,7,7,7,7,7,40,40,40,7,7,7,7,0
	.byte	103,7,40,40,40,40,40,40,7,40,40,40,40,40,40,40
	.byte	0,0,40,40,40,40,40,40,0,0,0,7,40,40,40,40
	.byte	0,0,0,7,7,40,40,40,0,0,0,0,7,7,40,40
	.byte	0,0,0,0,7,7,40,40,0,0,0,0,7,7,7,40
	.byte	40,40,40,40,7,7,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,40,0,0
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,40,7,7
	.byte	0,0,0,0,0,7,7,40,0,0,0,0,0,7,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,7,7,7,40,40,40
	.byte	0,7,7,0,0,40,40,40,7,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,0,40,40,0,0,0,0,0,0,40,0
	.byte	0,0,0,0,0,40,0,0,40,0,0,0,0,0,0,0
	.byte	40,0,0,0,0,0,0,0,40,40,0,0,0,0,0,0
	.byte	103,103,0,0,0,0,0,0,103,103,103,0,0,0,103,103
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,40,103,103,40,40,40,7,7,0,7,103
	.byte	40,40,7,7,7,0,0,7,40,7,7,7,0,0,0,0
	.byte	40,7,7,7,0,0,0,0,7,7,7,7,0,0,0,0
	.byte	103,7,40,40,40,40,40,40,7,40,40,40,40,40,40,40
	.byte	103,7,0,0,0,40,40,40,7,0,0,7,7,7,40,40
	.byte	0,0,7,7,7,7,7,40,0,0,7,7,7,7,7,40
	.byte	0,0,7,7,7,7,7,40,0,0,0,7,7,7,7,40
	.byte	7,103,103,7,7,0,0,0,103,103,103,103,40,0,0,0
	.byte	103,103,103,103,40,0,0,0,103,103,103,0,0,103,0,0
	.byte	103,103,103,103,103,103,103,0,0,103,103,103,103,103,103,7
	.byte	0,0,0,0,103,103,103,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,7,103,103,103,7,0,0,0,103,103,103,103,103
	.byte	0,0,0,0,103,103,103,103,0,0,0,0,103,103,103,103
	.byte	0,0,0,7,40,103,103,103,7,7,7,7,103,103,103,40
	.byte	0,103,103,103,103,103,103,0,0,103,103,103,103,103,0,0
	.byte	40,103,103,103,103,0,0,0,40,40,103,103,0,0,0,0
	.byte	40,40,40,0,0,0,0,0,40,40,0,0,0,0,0,40
	.byte	40,40,0,0,103,103,0,40,40,40,40,0,103,103,40,40
	.byte	103,103,7,103,103,7,7,103,103,103,7,7,7,7,7,7
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,0,0
	.byte	40,40,40,0,0,0,0,0,40,0,0,0,0,0,0,0
	.byte	40,40,40,40,40,40,40,0,40,40,40,40,40,40,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,103,103,0,0
	.byte	40,40,7,103,103,103,103,0,40,7,7,103,103,40,40,0
	.byte	7,7,7,7,7,103,103,103,7,7,7,7,7,7,103,103
	.byte	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,0,0,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,40,40,40,40,40,0,0,40,40,40,40,40,40
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
	.byte	0,0,0,0,40,40,40,40,0,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
	.byte	40,40,40,40,0,0,0,0,40,40,40,40,40,0,0,0
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,40,40,0
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	0,0,0,40,40,40,40,40,0,0,0,40,40,40,40,40
	.byte	0,0,103,7,40,40,40,40,0,103,103,7,40,40,40,40
	.byte	40,103,7,7,40,40,40,40,40,103,7,40,40,40,40,40
	.byte	40,7,7,40,40,40,40,40,7,7,40,40,40,40,40,40
	.byte	7,40,40,40,40,40,40,40,7,103,40,40,40,40,40,40
	.byte	7,103,40,40,40,40,40,40,7,103,103,40,40,40,40,40
	.byte	7,103,103,0,0,40,40,40,7,7,103,0,0,0,0,0
	.byte	7,7,103,103,0,0,0,0,40,7,103,0,0,0,0,0
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,7
	.byte	40,40,40,40,40,40,40,7,40,40,40,40,40,40,7,7
	.byte	0,0,0,0,40,40,7,7,0,0,0,0,0,103,0,103
	.byte	40,40,103,103,103,40,40,40,40,40,103,103,7,7,40,40
	.byte	40,7,7,7,7,0,0,40,0,0,0,0,0,0,0,0
	.byte	0,0,0,0,0,7,7,7,0,0,0,0,0,7,7,7
	.byte	0,0,0,0,7,7,7,7,103,0,0,0,7,7,7,7
	.byte	40,40,0,0,0,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,40,40,40,40,0,0,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	0,0,0,0,0,0,0,103,0,0,0,0,0,0,0,103
	.byte	0,0,0,0,0,0,0,0,40,0,0,0,0,0,0,0
	.byte	40,40,40,0,0,0,0,7,40,40,103,103,0,0,7,0
	.byte	40,40,40,103,103,0,7,0,40,40,40,103,103,0,7,0
	.byte	103,0,0,0,7,103,7,7,103,103,103,0,103,103,103,7
	.byte	103,103,103,0,103,103,103,103,7,103,103,103,103,103,103,103
	.byte	0,103,103,103,103,103,103,40,0,7,0,103,103,103,103,40
	.byte	0,7,0,0,103,103,40,40,0,7,0,0,0,0,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,0,0,40,40,40,40
	.byte	0,0,0,0,40,40,40,40,0,0,0,0,40,40,40,40
	.byte	0,0,0,0,0,40,40,40,0,0,0,0,0,40,40,40
	.byte	0,0,0,0,0,0,40,40,40,0,0,0,0,0,40,40
	.byte	40,0,0,0,0,0,40,40,40,0,0,0,0,0,0,40
	.byte	40,40,0,0,0,0,0,40,40,40,0,0,0,0,103,40
	.byte	40,40,40,0,0,103,103,7,40,40,40,40,0,103,103,7
	.byte	40,40,40,40,40,40,103,7,40,40,40,40,40,40,7,7
	.byte	40,40,40,40,40,40,7,40,40,40,40,40,40,40,7,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,7,7,7,40,40,40,40,7,7,7,7,7,40,40
	.byte	40,7,7,7,7,7,7,40,7,7,103,103,103,7,103,40
	.byte	7,103,103,7,103,7,103,40,7,103,7,103,103,103,103,103
	.byte	40,40,103,103,103,103,103,7,40,40,103,40,40,103,103,7
	.byte	40,40,40,40,103,103,7,7,40,40,40,40,40,40,7,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,0,0,0,0
	.byte	40,40,103,103,40,40,40,40,103,103,40,103,40,40,40,40
	.byte	40,103,40,103,40,103,40,40,103,103,103,103,103,103,40,40
	.byte	103,103,103,103,103,40,40,40,40,103,103,103,40,40,40,40
	.byte	40,103,103,103,40,40,40,40,40,103,103,103,40,40,40,40
	.byte	40,40,40,40,40,7,40,40,40,40,103,40,7,7,7,40
	.byte	40,103,103,103,103,103,7,7,40,40,103,103,7,103,7,7
	.byte	103,40,40,103,103,103,7,7,103,103,40,103,103,103,7,7
	.byte	103,103,103,103,103,7,7,7,40,40,103,103,103,103,7,7
	.byte	40,103,103,103,103,7,7,7,40,103,103,103,103,7,7,0
	.byte	40,103,103,103,7,7,0,0,40,40,103,103,7,7,0,0
	.byte	40,40,40,103,7,0,0,0,40,40,7,40,40,0,0,0
	.byte	40,40,40,7,40,0,0,0,40,40,40,40,7,7,7,0
	.byte	0,103,103,103,103,0,7,40,0,0,103,0,0,0,0,40
	.byte	0,0,0,0,7,7,7,40,0,0,0,7,7,7,7,7
	.byte	0,0,0,7,7,7,7,7,0,0,0,7,7,7,7,7
	.byte	0,0,0,7,7,7,7,7,0,0,0,7,7,7,7,7
	.byte	40,0,0,0,0,0,7,7,0,0,0,0,0,0,0,103
	.byte	0,0,0,0,0,0,103,103,0,0,0,0,0,0,103,103
	.byte	0,0,0,0,7,0,103,103,0,0,0,0,7,0,0,103
	.byte	0,0,0,0,0,7,0,0,40,103,103,0,0,7,0,0
	.byte	7,7,7,7,0,103,103,7,103,103,103,103,103,103,103,40
	.byte	103,103,103,103,103,103,103,40,103,103,103,103,103,103,103,40
	.byte	0,0,103,103,103,103,40,40,103,0,0,40,40,40,40,40
	.byte	0,0,40,40,40,40,40,40,0,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,0,40,40,40,40,40,40,0,0
	.byte	40,40,40,40,40,0,0,0,40,40,40,40,103,103,0,0
	.byte	40,40,40,103,103,103,103,0,40,40,103,103,103,103,7,40
	.byte	40,7,7,7,7,7,7,40,7,7,7,7,40,40,40,40
	.byte	0,103,103,103,0,40,40,40,0,103,103,103,7,40,40,40
	.byte	0,103,103,7,7,40,40,40,0,103,7,7,40,40,40,40
	.byte	0,7,7,40,40,40,40,40,7,7,7,40,40,40,40,40
	.byte	7,7,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	-81,-81,40,40,28,28,40,40,40,-81,-81,40,-81,28,28,40
	.byte	40,-81,-81,28,-81,-81,28,28,-81,-81,-81,-81,-81,-81,-81,28
	.byte	-81,-81,-81,-81,-81,-81,28,28,40,-81,-81,-81,-81,28,28,28
	.byte	40,40,-81,28,-81,28,28,40,40,40,28,28,28,28,40,40
	.byte	40,40,40,40,40,7,40,40,40,40,40,40,40,40,40,40
	.byte	40,57,40,40,40,40,7,40,40,40,57,40,7,40,40,40
	.byte	40,40,40,7,57,7,40,40,40,57,40,7,7,57,57,40
	.byte	40,40,57,40,7,7,57,57,7,57,7,7,40,40,57,7
	.byte	40,40,40,40,40,40,-10,-10,40,40,40,40,-10,-10,-10,-10
	.byte	40,40,40,-10,-10,0,-10,-10,40,40,40,-10,-10,-10,0,-10
	.byte	40,40,40,40,-10,-10,-10,-10,40,40,40,-10,0,-10,-10,-10
	.byte	40,40,-10,-10,-10,0,0,-10,40,40,-10,-10,-10,-10,-10,-10
	.byte	40,40,40,-10,-10,-10,-10,-10,40,40,40,0,-10,-10,0,-10
	.byte	40,40,40,40,0,0,-10,-10,40,40,40,-10,-10,-10,-10,-10
	.byte	40,40,40,-10,-10,-10,-10,-10,40,40,40,40,-10,-10,0,-10
	.byte	40,40,40,40,40,-10,-10,0,40,40,40,40,40,40,40,-10
	.byte	40,40,-10,-10,-10,-10,-10,-10,40,40,-10,0,-10,-10,0,-10
	.byte	40,40,-10,-10,0,0,-10,-10,40,40,40,-10,-10,-10,-10,-10
	.byte	40,40,-10,-10,0,-10,-10,-10,40,-10,-10,-10,-10,0,-10,-10
	.byte	40,-10,-10,-10,-10,0,0,0,40,40,-10,-10,-10,-10,0,0
	.byte	40,40,40,40,40,40,-10,40,40,40,40,-10,40,40,40,40
	.byte	40,40,-10,103,-10,40,40,40,40,40,40,-10,40,40,40,40
	.byte	40,40,40,40,40,-10,-10,40,-10,40,40,40,-10,-10,-10,40
	.byte	40,40,40,40,-10,-10,103,40,40,40,40,40,40,40,40,-10
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,-10,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,-10,-10,40,40,40,40
	.byte	40,40,40,40,40,40,-10,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,7,40,7,40
	.byte	40,40,40,40,40,7,7,7,40,40,40,40,7,-81,7,-81
	.byte	40,40,7,7,7,7,-81,-81,40,40,40,7,-81,-81,-81,-81
	.byte	40,40,40,7,-81,-81,-81,-81,40,40,7,7,7,7,-81,-81
	.byte	40,40,40,40,7,-81,7,-81,40,40,40,40,40,7,7,7
	.byte	40,40,40,40,7,40,7,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,7,40,40,40,40,40,40,7,7,7,40,40,40,7,40
	.byte	40,40,7,7,40,7,40,40,7,7,7,7,7,7,7,40
	.byte	7,7,-81,-81,7,-81,7,7,7,7,7,-81,-81,-81,-81,7
	.byte	-81,7,-81,7,-81,-81,7,-81,-81,-81,-81,-81,-81,-81,-81,-81
	.byte	-81,-81,-81,-81,-81,-81,-81,-81,-81,7,-81,7,-81,-81,7,-81
	.byte	7,7,7,-81,-81,-81,-81,7,7,7,-81,-81,7,-81,7,7
	.byte	7,7,7,7,7,7,7,40,40,40,7,7,40,7,40,40
	.byte	7,7,7,40,40,40,7,40,40,7,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,7,7,40,40,40,40,40
	.byte	7,40,7,40,7,40,40,40,7,7,7,7,-81,7,40,40
	.byte	-81,7,-81,7,7,-81,7,40,-81,-81,-81,-81,-81,-81,-81,7
	.byte	-81,-81,-81,-81,-81,-81,-81,7,-81,7,-81,7,7,-81,7,40
	.byte	7,7,7,7,-81,7,40,40,7,40,7,40,7,40,40,40
	.byte	40,7,7,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,55,95,40,40,40,40,40,55,95,95,32,40,40
	.byte	40,40,95,95,55,32,40,40,40,40,40,32,32,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,-125,40
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	40,40,40,40,40,-125,103,-125,40,40,40,40,40,103,103,103
	.byte	40,40,40,40,40,40,-125,103,40,40,40,40,40,103,103,103
	.byte	40,40,103,103,40,40,40,40,-125,103,103,103,103,40,40,40
	.byte	-125,103,103,103,103,40,40,40,-125,-125,103,103,-29,-29,40,40
	.byte	-125,-125,-29,-29,-29,-29,40,40,-125,103,-125,-29,-29,-29,40,40
	.byte	-125,103,103,-29,-29,-29,40,40,103,103,103,-29,-29,-29,-29,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,103,103
	.byte	40,40,40,40,40,40,40,103,40,40,40,40,40,40,40,103
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,40,-125,-125
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	103,103,-125,-29,-29,-29,-29,40,103,103,-125,-29,-29,-29,-29,40
	.byte	103,103,-29,-29,-29,-29,-29,40,-125,-125,-29,-29,-29,-29,40,40
	.byte	-29,-29,-29,-29,-29,-29,40,40,-29,-29,-29,-29,-29,-125,40,40
	.byte	-29,-29,-29,-29,-29,-125,40,40,-29,-29,-29,-29,-125,-125,40,40
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	40,40,40,40,40,-125,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,40,-125,-125
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,40,-125,-125
	.byte	-125,-29,-29,-125,-125,-125,40,40,-125,-125,-125,-125,-125,-125,40,40
	.byte	-125,-125,-125,-125,-125,-125,40,40,-125,-125,-125,-125,-125,40,40,40
	.byte	-125,-125,-125,-125,-125,40,40,40,-125,-125,-125,-125,-125,40,40,40
	.byte	-125,-125,-125,-125,-125,40,40,40,-125,-125,-125,-125,-125,-125,40,40
	.byte	40,40,40,40,40,40,-29,-29,40,40,40,40,40,40,-29,-29
	.byte	40,40,40,40,40,-29,-29,-29,40,40,40,40,40,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-29,40,40,40
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,40,40,40,40
	.byte	-29,-29,-29,40,40,40,40,40,-29,-29,40,40,40,40,40,40
	.byte	-29,40,40,40,40,40,40,40,-29,-29,40,40,40,40,40,40
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,40,-29,-29,-29
	.byte	40,40,40,40,40,-29,-29,-29,40,40,40,40,40,40,-29,-29
	.byte	40,40,40,40,40,40,-29,-29,40,40,40,40,40,40,40,103
	.byte	40,40,40,40,40,40,-125,-125,40,40,40,40,40,-125,-125,-125
	.byte	-29,-29,-29,40,40,40,40,40,-29,-29,-29,-125,40,40,40,40
	.byte	-29,-29,-29,-125,40,40,40,40,-29,-29,103,-125,40,40,40,40
	.byte	103,103,-125,-125,40,40,40,40,103,103,-125,40,40,40,40,40
	.byte	-125,-125,-125,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,-125,40,-125,-125
	.byte	40,40,40,-125,-125,-125,-125,-125,40,40,40,-125,-125,-125,-125,-125
	.byte	40,40,40,-125,103,-125,-125,-125,40,40,40,103,103,103,-125,103
	.byte	40,40,40,40,-125,103,-125,103,40,40,40,103,103,103,103,103
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	-125,40,40,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	-125,-125,40,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	103,-125,40,40,40,40,40,40,103,-125,40,40,40,40,40,40
	.byte	40,40,40,40,103,103,103,103,40,40,40,40,103,103,103,103
	.byte	40,40,40,40,40,103,103,103,40,40,40,40,40,103,-125,-125
	.byte	40,40,40,40,-125,-125,-125,-125,40,40,40,40,-125,-125,-125,-125
	.byte	40,40,40,40,-125,-125,-125,-125,40,40,40,40,-125,-125,-125,-125
	.byte	-125,40,40,40,40,40,40,40,-125,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,-125,-125,40,40,40,40,40,40
	.byte	-125,-29,-29,40,40,40,40,40,-125,-29,-29,-29,40,40,40,40
	.byte	-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29,-29,40,40,40
	.byte	40,40,103,103,-125,-125,-125,-125,103,40,40,103,-125,-29,-125,-125
	.byte	103,103,103,103,-125,-29,-29,-29,40,40,103,103,-29,-29,-29,-29
	.byte	103,103,103,103,-29,-29,-29,-29,40,40,103,40,-29,-29,-29,-29
	.byte	40,103,103,40,40,-29,-29,-29,40,40,40,40,40,-125,-125,-125
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-29,40,40,40
	.byte	-29,-29,-29,-29,-29,40,40,40,-29,-29,-29,-29,-125,40,40,40
	.byte	-29,-29,-29,-29,-125,40,40,40,-29,-29,-29,-125,-125,40,40,40
	.byte	-29,-29,-125,-125,-125,40,40,40,-125,-125,-125,-125,-125,40,40,40
	.byte	-29,-29,40,40,40,40,40,40,-29,-29,-29,40,40,40,40,40
	.byte	-29,-29,-29,40,40,40,40,40,-29,-29,-29,40,40,40,40,40
	.byte	-29,-29,40,40,40,40,40,40,103,-29,40,40,40,40,40,40
	.byte	103,103,40,40,40,40,40,40,-125,-125,-125,40,40,40,40,40
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,-29,-29,-29,-29
	.byte	40,40,40,40,-29,-29,-29,-29,40,40,40,40,103,-29,40,103
	.byte	40,40,40,40,103,103,-125,-125,40,40,40,40,-125,-125,-125,-125
	.byte	-81,-81,40,40,28,28,40,40,40,-81,-81,40,-81,28,28,40
	.byte	40,-81,-81,28,-81,-81,28,28,-81,-81,-81,-81,-81,-81,-81,28
	.byte	-81,-81,-81,-81,-81,-81,28,28,40,-81,-81,-81,-81,28,28,28
	.byte	40,40,-81,28,-81,28,28,40,40,40,28,28,28,28,40,40
	.byte	40,40,-81,-81,-81,28,28,40,40,-81,-81,-81,-81,28,28,28
	.byte	40,-81,40,-81,28,28,28,28,40,40,40,40,28,28,28,-11
	.byte	40,40,40,40,40,40,28,-11,40,40,40,40,40,40,40,-11
	.byte	40,40,40,40,40,40,40,-11,40,40,40,40,40,40,-11,28
	.byte	40,40,-11,-11,-11,-11,-11,40,40,-11,-11,-11,-11,-11,-11,-11
	.byte	-11,28,28,-11,-11,-11,-11,-11,28,28,28,28,-11,-11,-11,-11
	.byte	28,28,28,28,-11,-11,-11,-11,28,28,28,28,-11,-11,-11,-11
	.byte	28,28,28,28,-11,-11,-11,-11,28,28,28,28,-11,-11,-11,-11
	.byte	40,40,40,-81,-81,28,28,28,40,40,-81,-81,-81,28,28,28
	.byte	40,40,-81,-81,-81,-81,28,28,40,40,-81,-11,-81,-11,-11,28
	.byte	40,40,-11,-11,-11,-11,-11,-11,40,40,28,-11,-11,-11,-11,-11
	.byte	40,40,28,28,28,28,-11,-11,40,28,28,28,28,28,28,28
	.byte	28,28,28,-11,-11,-11,-11,40,28,28,-11,-11,-11,-11,-11,40
	.byte	28,-11,-11,-11,-11,-11,40,40,-11,-11,-11,-11,-11,-11,40,40
	.byte	28,28,-11,-11,-11,40,40,40,-11,-11,28,40,40,40,40,40
	.byte	-11,-11,-11,40,40,40,40,40,-11,-11,-11,-11,40,40,40,40
	.byte	40,28,28,40,40,40,40,40,40,40,40,28,40,40,40,40
	.byte	40,40,40,40,-81,-81,40,40,40,40,40,-81,-11,-81,-81,-11
	.byte	40,40,-81,-11,-11,-81,-81,28,40,40,-81,-81,-81,-81,40,28
	.byte	40,40,40,40,40,40,28,40,40,40,40,40,28,28,40,40
	.byte	40,40,40,40,40,40,40,40,40,40,40,40,40,40,40,40
	.byte	40,40,40,40,40,40,40,40,-11,40,40,40,40,40,40,40
	.byte	-11,-11,-11,-11,40,40,40,40,-81,28,-81,-81,-11,-11,40,40
	.byte	-81,28,-81,28,28,-11,-11,-11,40,-81,-81,28,-81,40,40,40
	.byte	40,28,28,40,40,-11,-11,-11,40,40,40,28,40,40,-11,-11
	.byte	40,40,40,40,-81,-81,40,-11,40,40,40,-81,-11,-81,-81,-11
	.byte	40,40,-81,-11,-11,-81,-81,28,40,40,-81,-81,-81,-81,40,28
	.byte	40,40,40,40,40,40,28,40,40,40,40,40,28,28,40,40
	.byte	-11,-11,-11,40,40,40,40,40,28,-11,-11,40,-11,-11,40,40
	.byte	-11,-11,-11,-11,-81,-81,-11,40,-11,28,-11,-11,-81,-81,-11,-11
	.byte	-11,-11,-11,-11,-11,-11,-11,-11,-81,28,-81,-81,40,40,40,40
	.byte	-81,28,-81,28,28,40,40,40,40,-81,-81,28,-81,40,40,40
