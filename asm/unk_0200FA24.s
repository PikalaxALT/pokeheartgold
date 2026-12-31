	.include "macros.inc"
	.include "unk_0200FA24.inc"
	.include "global.inc"

	.text

	.extern sub_0200FEE4
	.extern sub_0200FF5C

	thumb_func_start sub_02010014
sub_02010014: ; 0x02010014
	bx lr
	.balign 4, 0
	thumb_func_end sub_02010014

	thumb_func_start sub_02010018
sub_02010018: ; 0x02010018
	ldr r2, _02010028 ; =0x0000FFFF
	cmp r1, r2
	bne _02010024
	mov r1, #0x15
	lsl r1, r1, #4
	ldrh r1, [r0, r1]
_02010024:
	add r0, r1, #0
	bx lr
	.balign 4, 0
_02010028: .word 0x0000FFFF
	thumb_func_end sub_02010018

	thumb_func_start sub_0201002C
sub_0201002C: ; 0x0201002C
	ldr r1, [r0, #0xc]
	cmp r1, #1
	bne _02010038
	add r2, r0, #0
	add r2, #0x14
	b _0201003C
_02010038:
	add r2, r0, #0
	add r2, #0x44
_0201003C:
	ldr r1, [r2, #0x28]
	cmp r1, #1
	bne _02010046
	ldrh r0, [r2, #0x24]
	bx lr
_02010046:
	mov r1, #0x15
	lsl r1, r1, #4
	ldrh r0, [r0, r1]
	bx lr
	.balign 4, 0
	thumb_func_end sub_0201002C

	thumb_func_start sub_02010050
sub_02010050: ; 0x02010050
	push {r4, lr}
	add r4, r0, #0
	ldr r0, [r1, #0x10]
	mov r1, #0
	bl SetMasterBrightness
	add r0, r4, #0
	bl SysTask_Destroy
	pop {r4, pc}
	thumb_func_end sub_02010050

	thumb_func_start sub_02010064
sub_02010064: ; 0x02010064
	push {r3, lr}
	add r1, r0, #0
	ldr r0, [r1, #0x28]
	cmp r0, #0
	bne _0201008A
	ldrh r2, [r1, #0x24]
	ldr r0, _0201008C ; =0x00007FFF
	cmp r2, r0
	beq _0201007A
	cmp r2, #0
	bne _0201008A
_0201007A:
	ldr r0, [r1, #0x2c]
	cmp r0, #0
	bne _0201008A
	mov r2, #1
	ldr r0, _02010090 ; =sub_02010050
	lsl r2, r2, #0xa
	bl SysTask_CreateOnVWaitQueue
_0201008A:
	pop {r3, pc}
	.balign 4, 0
_0201008C: .word 0x00007FFF
_02010090: .word sub_02010050
	thumb_func_end sub_02010064

	thumb_func_start sub_02010094
sub_02010094: ; 0x02010094
	push {r4, lr}
	add r4, r0, #0
	ldr r0, [r4, #0x28]
	cmp r0, #1
	bne _020100BC
	ldrh r1, [r4, #0x24]
	ldr r0, _020100C0 ; =0x00007FFF
	cmp r1, r0
	beq _020100AA
	cmp r1, #0
	bne _020100BC
_020100AA:
	ldr r0, [r4, #0x2c]
	cmp r0, #0
	bne _020100BC
	ldr r0, [r4, #0x10]
	bl sub_0200FBF4
	ldr r0, [r4, #0x10]
	bl ResetVisibleHardwareWindows
_020100BC:
	pop {r4, pc}
	nop
_020100C0: .word 0x00007FFF
	thumb_func_end sub_02010094

	thumb_func_start sub_020100C4
sub_020100C4: ; 0x020100C4
	push {r4, lr}
	add r4, r0, #0
	add r2, r4, #0
	mov r1, #0x14
	mov r0, #0
_020100CE:
	strb r0, [r2]
	add r2, r2, #1
	sub r1, r1, #1
	bne _020100CE
	add r0, r4, #0
	add r0, #0x14
	mov r1, #0
	mov r2, #0x30
	bl memset
	add r0, r4, #0
	add r0, #0x44
	mov r1, #0
	mov r2, #0x30
	bl memset
	add r2, r4, #0
	add r2, #0x74
	mov r1, #0x18
	mov r0, #0
_020100F6:
	strb r0, [r2]
	add r2, r2, #1
	sub r1, r1, #1
	bne _020100F6
	add r4, #0x8c
	add r0, r4, #0
	mov r1, #0
	mov r2, #0xc0
	bl memset
	pop {r4, pc}
	thumb_func_end sub_020100C4
