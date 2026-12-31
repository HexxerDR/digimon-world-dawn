#include "types.h"

/* sqrtf on a single-precision bit pattern (runtime helper written in assembly in
 * the original): bit-by-bit root, round to nearest even; negative or NaN input sets
 * errno = EDOM (33) and returns a quiet NaN. The original writes r4 without saving it. */
extern int data_02134960; /* errno */

asm u32 func_arm9_020287B0(u32 a)
{
    nofralloc
    stmfd sp!, {lr}
    mov r2, #0xff
    cmp r0, r2, lsl #23
    bhs special
    movs ip, r0, lsr #23
    beq denorm
    bic r0, r0, r2, lsl #23
    orr r0, r0, #0x800000
odd:
    movs ip, ip, asr #1
    bcs go
    sub ip, ip, #1
    mov r0, r0, lsl #1
go:
    movs r1, r0, lsl #1
    mov r0, #0
    mov r2, #0
    mov lr, #0x1000000
loop:
    add r3, r2, lr
    cmp r3, r1
    addle r2, r3, lr
    suble r1, r1, r3
    addle r0, r0, lr
    mov r1, r1, lsl #1
    movs lr, lr, lsr #1
    bne loop
    cmp r1, #0
    biceq r0, r0, #1
    movs r0, r0, lsr #1
    adc r0, r0, #0
    add r0, r0, #0x20000000
    sub r0, r0, #0x800000
    add r0, r0, ip, lsl #23
    ldmfd sp!, {lr}
    bx lr
denorm:
    cmp r0, #0
    ldmeqfd sp!, {lr}
    bxeq lr
    clz ip, r0
    movs r0, r0, lsl ip
    rsb ip, ip, #9
    mov r0, r0, lsr #8
    b odd
special:
    ldmeqfd sp!, {lr}
    bxeq lr
    tst r0, #0x80000000
    beq nan
    bics r3, r0, #0x80000000
    ldmeqfd sp!, {lr}
    bxeq lr
nan:
    ldr r2, =0x7fc00000
    orr r0, r0, r2
    ldr r3, =data_02134960
    mov r4, #0x21
    str r4, [r3]
    ldmfd sp!, {lr}
    bx lr
}
