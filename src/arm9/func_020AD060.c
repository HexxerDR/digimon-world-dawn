#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 *sub_020b0d14(s32, s32 *);
extern u8 g_arm9_0212B1E4[];
extern u8 g_arm9_0212B1EC[];

s32 func_arm9_020AD060(u8 *p, s32 a, s32 c)
{
    s32 tmp;
    s32 unused;
    s32 *r;

    if (p == 0) {
        sub_02019ad4(g_arm9_0212B1E4, g_arm9_0212B1EC, 0, 0x97);
    }
    if (p == 0) {
        return 0;
    }
    tmp = a;
    r = sub_020b0d14(*(s32 *)(p + 0x18), &tmp);
    if (r != 0) {
        c = r[1];
    }
    return c;
}
