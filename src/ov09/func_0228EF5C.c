#include "types.h"
#include "ov09_k.h"

u8 sub_0204e95c(s32, s32, s8);
u8 sub_0204f510(void *, u16, s32, s32);

void func_ov09_0228EF5C(u8 *p)
{
    u8 rec[0x30];
    u16 v = *(u16 *)(p + 0x54);
    u16 w;
    if (v & 0x40) {
        return;
    }
    w = v | 0x40;
    *(u16 *)(p + 0x54) = w;
    p[0x5c] = sub_0204e95c(0x66, -1, 3);
    *(u16 *)(rec + 0) = 1;
    *(s32 *)(rec + 4) = 0;
    *(s32 *)(rec + 8) = 0xd;
    *(s8 *)(rec + 0xc) = *(s8 *)(p + 0x5c);
    *(s32 *)(rec + 0x10) = 0x2f;
    *(s32 *)(rec + 0x14) = 8;
    *(s32 *)(rec + 0x18) = 0x10;
    *(s32 *)(rec + 0x1c) = 0xa;
    *(u16 *)(rec + 0x22) = 0;
    *(u16 *)(rec + 0x20) = 0;
    *(u16 *)(rec + 0x24) = 0x140;
    *(u16 *)(rec + 0x26) = 0;
    *(u16 *)(rec + 0x28) = 0xffff;
    *(s32 *)(rec + 0x2c) = 0;
    p[0x6c] = sub_0204f510(rec, 0xffff, 0x140, 0xa);
}
