#include "types.h"

/* NitroSDK MATH_CountLeadingZerosFunc: an asm function in the SDK itself (no C form emits clz) */
asm u32 func_arm9_02006E1C(u32 x)
{
    clz r0, r0
    bx lr
}

