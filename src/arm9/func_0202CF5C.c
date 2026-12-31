#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02082478(s32);

void func_arm9_0202CF5C(s32 a, s32 b)
{
    u8 *o;

    if (func_arm9_020537C8(1) == 0) {
        return;
    }
    o = func_arm9_02082478(g_02134A40[4]);
    sub_020517e8(o[0x3f], *(s8 *)(o + 0x54), *(s8 *)(o + 0x55), *(s8 *)(o + 0x56),
                 *(s8 *)(o + 0x57), a, 0, *(s8 *)(o + 0x3c), 3, 2, 0);
    sub_020517e8(o[0x3f], 4, 0xd, 7, 2, b, 0x78, *(s8 *)(o + 0x3c) + 1, 5, 2, 2);
}
