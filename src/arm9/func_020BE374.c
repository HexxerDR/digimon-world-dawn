#include "types.h"

extern void sub_02019ad4(void *, void *, s32, s32);
extern void sub_020c1470(void *);
extern u8 g_arm9_0212CCE0[];
extern u8 data_0212CCD0[];

s32 func_arm9_020BE374(u8 *p, s32 x)
{
    u8 *o;

    if (p == 0) {
        sub_02019ad4(g_arm9_0212CCE0, data_0212CCD0, 0, 0xba);
    }
    if (p == 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x30) == 0) {
        return 1;
    }
    *(s32 *)(p + 0x24) = *(s32 *)(p + 0x24) + 1;
    o = *(u8 **)(p + 8);
    *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
    ((void (*)(u8 *, s32))*(s32 *)(p + 0x30))(p, x);
    *(s32 *)(p + 0x24) = *(s32 *)(p + 0x24) - 1;
    o = *(u8 **)(p + 8);
    *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) - 1;
    o = *(u8 **)(p + 8);
    if (*(s32 *)(o + 0x14) != 0) {
        if (*(s32 *)(o + 0x1c) == 0) {
            sub_020c1470(o);
            return 0;
        }
    }
    return 1;
}

