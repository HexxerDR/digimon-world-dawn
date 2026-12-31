#include "types.h"

extern s32 sub_0204f148(s32, s32);
extern s32 sub_0204f114(void);
extern u8 *sub_0204F4FC(u32);
extern s32 *sub_0205adf0(s32);
extern void sub_0204ec2c(s32 *, s32, s32, s8);
extern u8 g_arm9_021699E8[];

s32 func_arm9_0204ECE4(s32 a, s32 b, s32 c)
{
    s32 r;
    u8 *p;
    r = sub_0204f148(a, g_arm9_021699E8[2]);
    if (r == -1) {
        r = sub_0204f114();
    }
    p = sub_0204F4FC(r);
    sub_0204ec2c(sub_0205adf0(a), r, b, c);
    *(s16 *)(p + 2) = a;
    return r;
}
