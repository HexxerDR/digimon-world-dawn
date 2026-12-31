#include "types.h"

extern u16 *sub_0204fbdc(s32);
extern void sub_0207c078(u32, s16, s16);
extern void sub_0207c034(u32, s16, s16);

void func_arm9_02050378(s32 a, s32 b, s32 c, s32 d)
{
    u16 *p = sub_0204fbdc(a);
    u32 v;
    if (p != 0 && (v = *((u8 *)p + b + 0x2e)) != 0xff) {
        if (*p & 1) {
            sub_0207c078(v, c, d);
        } else {
            sub_0207c034(v, c, d);
        }
    }
}
