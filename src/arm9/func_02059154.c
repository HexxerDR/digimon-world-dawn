#include "types.h"

extern void sub_0207a6a4(s32, s16, s16, u16, s32, s32);
extern u16 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207c1b4(s32, s32);
extern void sub_0207a7f0(u16, s16, s16, u16, u16, s32);
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207c1e8(s32, s32);

void func_arm9_02059154(u8 *o)
{
    s32 v = *(s32 *)(o + 0xc);

    if (v < 0x80 || v == 0xff) {
        if (v != 0xff) {
            sub_0207a6a4(*(u16 *)(o + 8), *(s16 *)(o + 0x16), *(s16 *)(o + 0x1a), *(u16 *)(o + 0x10), *(u16 *)(o + 0x12), v);
        } else {
            *(s32 *)(o + 0xc) = sub_0207a944(*(u16 *)(o + 8), *(s16 *)(o + 0x16), *(s16 *)(o + 0x1a), *(u16 *)(o + 0x10), *(u16 *)(o + 0x12));
        }
        sub_0207c1b4(*(s32 *)(o + 0xc), 0x10);
    } else {
        if (v != 0xfe) {
            sub_0207a7f0(*(u16 *)(o + 8), *(s16 *)(o + 0x16), *(s16 *)(o + 0x1a), *(u16 *)(o + 0x10), *(u16 *)(o + 0x12), v - 0x80);
        } else {
            *(s32 *)(o + 0xc) = sub_0207aaa8(*(u16 *)(o + 8), *(s16 *)(o + 0x16), *(s16 *)(o + 0x1a), *(u16 *)(o + 0x10), *(u16 *)(o + 0x12)) + 0x80;
        }
        *(u32 *)o |= 0x80000000;
        sub_0207c1e8(*(s32 *)(o + 0xc) - 0x80, 0x10);
    }
    *(u32 *)o &= ~2;
}
