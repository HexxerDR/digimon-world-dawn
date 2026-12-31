#include "types.h"

extern u8 *sub_0204fbdc(u8);
extern void sub_02053068(u8 *);
extern void sub_0204fd1c(u8, s32, s32, s32, s32, u8 *);
extern void sub_0204a1d8(s32, s32, s32, s32);
extern void sub_0204a084(s32, s32, s32, s32);
extern void sub_0204ff40(u8);

void func_arm9_020533B4(u8 *p, s32 a, s32 b, u8 id)
{
    u8 *o;

    o = sub_0204fbdc(id);
    sub_02053068(p);
    sub_0204fd1c(id, a, b, *(s8 *)(p + 6), 1, p + 0x1c);
    if ((*(u16 *)o & 1) != 0) {
        sub_0204a1d8(*(s8 *)(o + 2), *(u16 *)(p + 2), *(s8 *)(p + 6), *(s32 *)(p + 0xa0));
    } else {
        sub_0204a084(*(s8 *)(o + 2), *(u16 *)(p + 2), *(s8 *)(p + 6), *(s32 *)(p + 0xa0));
    }
    sub_0204ff40(id);
}
