#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_021699E8[];
extern u8 *sub_0204F4FC(u32);
extern void sub_0204eb04(s32, s8, s32, s8, u8);

s8 func_arm9_0204E95C(s32 h, s32 a, s32 b)
{
    s32 r;
    u8 *o;

    r = sub_0204f1a4(h, g_arm9_021699E8[3]);
    if (r == -1) {
        r = sub_0204f114();
    }
    o = sub_0204F4FC(r);
    sub_0204eb04((s32)sub_0205adf0(h), r, a, b, g_arm9_021699E8[3]);
    *(u16 *)(o + 2) = h;
    return r;
}
