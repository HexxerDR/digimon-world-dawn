#include "types.h"

extern s32 func_arm9_02049800(s32);
extern u8 *sub_0207c2f4(u16);
extern void sub_0207c37c(s32, s32, s32);
extern u8 *sub_0207c338(u16);
extern void sub_0207c3c8(s32, s32, s32);

void func_arm9_02044498(u8 *o)
{
    s32 x = func_arm9_02049800((s32)o);
    s32 y = func_arm9_02049800((s32)o);
    if (*(u16 *)(o + 0x20) != 0xffff) {
        u8 *t = sub_0207c2f4(*(u16 *)(o + 0x20));
        sub_0207c37c(*(u16 *)(o + 0x20), *(s16 *)(t + 2) + x, *(s16 *)(t + 6) + y);
    }
    if (*(u16 *)(o + 0x22) != 0xffff) {
        u8 *t = sub_0207c338(*(u16 *)(o + 0x22));
        sub_0207c3c8(*(u16 *)(o + 0x22), *(s16 *)(t + 2) + x, *(s16 *)(t + 6) + y);
    }
}
