#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_021357C8[];
extern u8 g_arm9_02135A50[];

s32 func_arm9_020CDD2C(void)
{
    s32 i;
    u8 acc;
    u8 *p = g_arm9_021357C8;
    u8 *q = g_arm9_02135A50;
    acc = 0;
    i = acc;
    for (;  i < 0x28; i++) {
        if (*(s32 *)(p + 0x288) != 0) {
            if ((func_arm9_02030C20((s32)q) & 2) != 0) acc = acc | 1;
            if ((func_arm9_02030C20((s32)q) & 4) != 0) acc = acc | 2;
        }
        p += 0x164;
        q += 0x164;
    }
    return acc != 0;
}
