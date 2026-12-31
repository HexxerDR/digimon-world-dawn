#include "types.h"
#include "arm9_j.h"

s32 func_arm9_020537C8(s32 a);
u32 func_arm9_02082478(s32 a);
extern u8 g_0213D900[];

void func_arm9_02038444(s32 x)
{
    u8 *q;
    if (func_arm9_020537C8(0xc) == 0) {
        return;
    }
    q = (u8 *)func_arm9_02082478(*(s32 *)(g_0213D900 + 4));
    if (*(s8 *)(q + 0x22) != x) {
        *(s16 *)(q + 0x1c) = 0x258;
        *(u8 *)(q + 0x23) = x;
    }
}
