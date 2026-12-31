#include "types.h"

extern u8 g_arm9_0212CD28[];
extern u8 g_arm9_0212CD30[];

s32 sub_020b0a28(s32);
void sub_02019ad4(void *, void *, s32, s32);
s32 *sub_020b09b8(s32, s32);
s32 sub_020beb68(u8 *, s32, s32);

s32 func_arm9_020BF83C(u8 *p)
{
    s32 r4;
    s32 *q;
    s32 r;
    s32 ret;

    r4 = sub_020b0a28(*(s32 *)(p + 0x60));
    if (r4 <= 0) {
        sub_02019ad4(g_arm9_0212CD28, g_arm9_0212CD30, 0, 0x475);
    }
    q = sub_020b09b8(*(s32 *)(p + 0x60), r4 - 1);
    r = sub_020beb68(p, *(s32 *)(p + 0x50) + q[0], q[1]);
    if (r == 0) {
        ret = 0;
    } else {
        ret = 0;
        *(s32 *)(p + 0x90) = ret;
        ret = 1;
    }
    return ret;
}
