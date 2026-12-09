; Register-only frames shared by combat, rendering and scene code.
; The seeded bodies use Z as continuation and expect Y = SP.
; Zero locals need no SP/SREG writes or X frame-size argument.
; KfuSaveZero never reads X; bodies initialize X before using it.
; Do not route a local frame here.
.macro KFU_SAVE_ZERO count
	ldi r30,lo8(gs(1f))
	ldi r31,hi8(gs(1f))
	jmp KfuSaveZero+((18-\count)*2)
.endm

.macro KFU_RESTORE_ZERO count
	.section .text.KfuRestoreZero\count,"ax",@progbits
	.type KfuRestoreZero\count,@function
KfuRestoreZero\count:
	pop r29
	pop r28
	.irp reg,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2
	.if \reg >= 20-\count
	pop r\reg
	.endif
	.endr
	ret
	.size KfuRestoreZero\count,.-KfuRestoreZero\count
.endm

	.section .text.KfuSaveZero,"ax",@progbits
	.type KfuSaveZero,@function
KfuSaveZero:
	.irp reg,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,28,29
	push r\reg
	.endr
	in r28,__SP_L__
	in r29,__SP_H__
	ijmp
	.size KfuSaveZero,.-KfuSaveZero

	KFU_RESTORE_ZERO 7
	KFU_RESTORE_ZERO 8
	KFU_RESTORE_ZERO 9
	KFU_RESTORE_ZERO 10
	KFU_RESTORE_ZERO 11
	KFU_RESTORE_ZERO 12
	KFU_RESTORE_ZERO 13
	KFU_RESTORE_ZERO 14
	KFU_RESTORE_ZERO 15
	KFU_RESTORE_ZERO 17
	KFU_RESTORE_ZERO 18
