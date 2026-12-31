#include "types.h"
#include "arm9_ca.h"

extern u32 g_arm9_021357C8[];

void func_arm9_02030BB0(u8 *p, u16 m)
{
    if (p == 0) {
        s32 i;
        u8 *q = (u8 *)g_arm9_021357C8;
        for (i = 0; i < 0x28; i++) {
            if (*(s32 *)(q + 0x288) != 0) {
                *(u16 *)(q + 0x3a8) &= ~m;
            }
            q += 0x164;
        }
        return;
    }
    *(u16 *)(p + 0x120) &= ~m;
}
