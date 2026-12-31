#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_021699E8[];
extern u8 *sub_0204F4FC(u32);
extern void sub_0204e9e4(s32, s8, s32, s8, u8);

s8 func_arm9_0204E8D4(s32 h, s32 a, s32 b)
{
    s32 r;
    u8 *o;

    r = sub_0204f148(h, g_arm9_021699E8[0]);
    if (r == -1) {
        r = sub_0204f114();
    }
    o = sub_0204F4FC(r);
    sub_0204e9e4((s32)sub_0205adf0(h), r, a, b, g_arm9_021699E8[0]);
    *(u16 *)(o + 2) = h;
    return r;
}
