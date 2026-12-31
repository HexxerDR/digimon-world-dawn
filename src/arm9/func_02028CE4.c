#include "types.h"
#include "arm9_lib9.h"

extern void sub_02028b9c(void);
extern void sub_02028f54(void);

asm void func_arm9_02028CE4(void)
{
    nofralloc
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #1
    orrs r5, r3, r2
    bne chk
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
chk:
    orrs r5, r1, r3
    bne sub_02028b9c
    mov r1, r2
    bl sub_02028f54
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
}
