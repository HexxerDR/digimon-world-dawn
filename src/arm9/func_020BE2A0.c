#include "types.h"

extern u8 g_arm9_0212CCE0[];
extern u8 data_0212CCD0[];

void sub_02019ad4(void *, void *, s32, s32);
void sub_020c1470(void *);

s32 func_arm9_020BE2A0(u8 *obj, s32 arg)
{
    u8 *b;
    void (*fp)(u8 *, s32);

    if (obj == 0) {
        sub_02019ad4(g_arm9_0212CCE0, data_0212CCD0, 0, 0xd9);
    }
    if (obj == 0) {
        return 1;
    }
    if (*(s32 *)(obj + 0x34) == 0) {
        return 1;
    }
    *(s32 *)(obj + 0x24) += 1;
    b = *(u8 **)(obj + 8);
    *(s32 *)(b + 0x1c) += 1;
    fp = (void (*)(u8 *, s32))*(s32 *)(obj + 0x34);
    fp(obj, arg);
    *(s32 *)(obj + 0x24) -= 1;
    b = *(u8 **)(obj + 8);
    *(s32 *)(b + 0x1c) -= 1;
    b = *(u8 **)(obj + 8);
    if (*(s32 *)(b + 0x14) != 0 && *(s32 *)(b + 0x1c) == 0) {
        sub_020c1470(b);
        return 0;
    }
    return 1;
}
