#include "types.h"
extern u8 *func_arm9_02062338(s32);
extern void sub_02064548(u8 *, u8 *, u8, s16, s16, s8);
void func_arm9_02064800(s32 x, u8 a, s16 b, s16 c, s8 d)
{
    u8 *p = func_arm9_02062338(x);
    if (p != 0 && *(s32 *)(p + 0xec) != 5) {
        *(s32 *)(p + 0x10c) = -1;
        if (*(s32 *)(p + 0xec) - 1U <= 1) *(s32 *)(p + 0x10c) = *(s32 *)(p + 0xec);
        *(s32 *)(p + 0xec) = 5;
        sub_02064548(p + 0xf0, p, a, b, c, d);
    }
}
