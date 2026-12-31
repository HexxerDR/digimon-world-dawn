#include "types.h"

void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204f384(s32);
void sub_0204f99c(u8);

void func_ov09_0228F008(u8 *r0)
{
    u8 *r4 = r0;
    u16 flags;

    flags = *(u16 *)(r4 + 0x54);
    if (!(flags & 0x40)) {
        return;
    }
    flags &= ~0x40;
    *(u16 *)(r4 + 0x54) = flags;

    sub_0204fe74(r4[0x6c], -1, -1, -1, -1, 0xffff);
    sub_0204f384((s8)r4[0x5c]);
    sub_0204f99c(r4[0x6c]);
}
