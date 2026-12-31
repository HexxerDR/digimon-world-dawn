#include "types.h"
#include "arm9_d.h"

extern u8 *sub_0204F4FC(u32);
extern s32 sub_02081ebc(void *, s32);
extern s32 sub_02081fb8(void *, s32);
extern u16 sub_0204a32c(u8, s32, s32);
extern s32 sub_02081f64(void *, s32);
extern u32 sub_0207e2e4(s32, s32);
extern void sub_0204cba0(s32, s32, s32);

void func_arm9_0204E9E4(s32 *h, u32 id, s32 a, s32 b, u8 c)
{
    u8 *o = sub_0204F4FC(id);

    if ((*(u16 *)o & 1) != 0) {
        *(s16 *)(o + 8) = *(s16 *)(o + 8) + 1;
        return;
    }
    *(u16 *)o = 1;
    *(u16 *)(o + 2) = 0xffff;
    *(s16 *)(o + 8) = 1;
    *(u8 *)(o + 4) = c;
    *(s32 *)(o + 0x18) = sub_02081ebc(o + 0x24, h[1]);
    *(s32 *)(o + 0x14) = 0;
    *(s32 *)(o + 0x1c) = 0;
    if (h[2] != 0) {
        *(s32 *)(o + 0x1c) = sub_02081fb8(o + 0x28, h[2]);
        if (a == -1) {
            *(u16 *)o = *(u16 *)o | 2;
        }
        *(u16 *)(o + 6) = sub_0204a32c(c, a, *(s32 *)(o + 0x24));
        *(s32 *)(o + 0x18) = 0;
    } else {
        *(u16 *)o = *(u16 *)o | 0x10;
    }
    if (b < 0) {
        *(u16 *)(o + 0xa) = -b;
        return;
    }
    *(u16 *)(o + 0xa) = b;
    if (*h != 0) {
        u32 t;
        s32 w;
        *(s32 *)(o + 0x14) = sub_02081f64(o + 0x20, *h);
        t = sub_0207e2e4(*(s32 *)(o + 0x14), *(s32 *)(o + 0x20));
        w = *(s32 *)(o + 0x20);
        sub_0204cba0(b << 4, t >> 1, *(s32 *)(w + 0xc));
        *(s32 *)(o + 0x14) = 0;
    }
}
