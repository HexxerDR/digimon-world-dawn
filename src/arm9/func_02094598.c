#include "types.h"

s32 sub_02093bb0(s32);
s32 sub_02096950(void *);
s32 sub_020969f0(void *);

s32 func_arm9_02094598(u8 *o)
{
    u8 *q;
    u32 fl;

    q = (u8 *)sub_02093bb0(0x10);
    fl = (u32)(q[0xd0c] << 28) >> 28;
    if (fl == 0 || fl == 4) {
        if ((u8)((*(u16 *)(o + 0x2c) >> 4) & 1) == 1 && sub_02096950(o + 0xc) == 1) {
            return 6;
        }
    }
    fl = (u32)(q[0xd0c] << 28) >> 28;
    if (fl == 0 || fl == 5) {
        if ((u8)((*(u16 *)(o + 0x2c) >> 4) & 1) == 1 && sub_020969f0(o + 0xc) == 1) {
            return 7;
        }
    }
    return -1;
}
