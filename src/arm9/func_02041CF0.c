#include "types.h"
#include "arm9_j.h"

extern s16 sub_020497b0(u8 *, s16);
extern void sub_0203e8ec(s32, s16);

void func_arm9_02041CF0(u8 *p)
{
    s16 a;
    s16 r;
    a = (*(s16 **)(p + 0x18))[0];
    r = sub_020497b0(p, (*(s16 **)(p + 0x18))[1]);
    sub_0203e8ec(a, r);
    *(s32 *)(p + 0x18) += 4;
}
