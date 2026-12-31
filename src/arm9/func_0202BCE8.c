#include "types.h"
#include "arm9_ca.h"

void func_arm9_0202BCE8(s32 a, s32 b)
{
    u8 *p = (u8 *)func_arm9_02082478(b);
    u32 i;
    if (p != NULL && (i = (p + a)[0x2c]) != 0xff) {
        *(u16 *)((u8 *)g_arm9_02134A58 + i * 12) &= ~0x20;
    }
}
