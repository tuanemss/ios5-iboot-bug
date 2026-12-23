.syntax unified
.arm
.text
.global _start
_start:
    b cont
    .space 0x7a, 0

.org 0x84
cont:
    ldr sp, =STAGE1_STACK
    ldr r5, =STAGE1_HFS_CONTEXT
    ldr r5, [r5]                @ hfs_context (ih)

    mov r0, r5
    ldr r1, =STAGE2_BASE
    mov r2, #0x4000
    mov r3, #0
    mov r4, #0x2000
    sub sp, sp, #8
    str r4, [sp]
    str r3, [sp, #4]
    ldr r4, =STAGE1_HFS_WRAPPER
    blx r4
    add sp, sp, #8

    ldr r4, =ARM_CLEAN_CACHES
    blx r4

    ldr r0, =STAGE2_BASE
    adds r0, r0, #1             @ Thumb mode entry
    bx r0
.ltorg
