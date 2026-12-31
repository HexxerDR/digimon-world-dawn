#include "types.h"

extern u8 g_arm9_0212CCE0[];
extern u8 data_0212CCD0[];

void sub_02019ad4(void *, void *, s32, s32);
s32 *sub_020b09b8(s32, s32);
void sub_020c1470(void *);

s32 func_arm9_020BE080(u8 *self, s32 b, s32 c, s32 d, s32 e)
{
    s32 *fp;
    u8 *ip;

    if (self == 0) {
        sub_02019ad4(g_arm9_0212CCE0, data_0212CCD0, 0, 0x12d);
    }
    if (self == 0) {
        return 1;
    }
    fp = sub_020b09b8(*(s32 *)(self + 0x9c), b);
    if (fp == 0) {
        return 1;
    }
    if (d == 0 || c == 0) {
        c = 0;
        d = 0;
    }
    *(s32 *)(self + 0x24) += 1;
    ip = *(u8 **)(self + 8);
    *(s32 *)(ip + 0x1c) += 1;
    ((void (*)(u8 *, s32, s32, s32, s32))fp[0])(self, b, c, d, e);
    *(s32 *)(self + 0x24) -= 1;
    ip = *(u8 **)(self + 8);
    *(s32 *)(ip + 0x1c) -= 1;
    ip = *(u8 **)(self + 8);
    if (*(s32 *)(ip + 0x14) != 0 && *(s32 *)(ip + 0x1c) == 0) {
        sub_020c1470(ip);
        return 0;
    }
    return 1;
}
