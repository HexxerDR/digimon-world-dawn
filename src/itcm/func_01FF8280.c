#include "types.h"

/* NitroSDK MIi_CpuClear32 (ITCM copy): an asm function in the SDK itself. */
asm void func_itcm_01FF8280(u32 v, u32 *p, u32 n)
{
    add ip, r1, r2
loop:
    cmp r1, ip
    stmltia r1!, {r0}
    blt loop
    bx lr
}