#include "types.h"

extern u8 data_020EB084[];
extern u8 data_020EB120[];
extern u8 data_020EB1BC[];
extern u8 data_020EB24C[];

s16 *sub_0204a05c(u32);
void sub_020194ec(s32, s32, s32, s32, s16 *);

static inline u32 Clz(u32 x)
{
    asm {
        clz x, x
    }
    return x;
}

static inline s32 Log2(u32 x)
{
    return 31 - Clz(x);
}

void func_arm9_020EA6DC(s32 a0, s32 a1, u32 a2)
{
    s32 bits;
    u32 v;
    u32 size;
    s16 *p;
    v = 0x28;
    bits = Log2(v);
    if (bits <= 0) {
        size = 4;
    } else {
        size = (u32)((Log2(v) + 1) << 2) << 1;
    }
    p = sub_0204a05c(size);
    switch (a2) {
    case 0:
        sub_020194ec(a0, a1, 8, (s32)data_020EB084, p);
        break;
    case 1:
        sub_020194ec(a0, a1, 8, (s32)data_020EB120, p);
        break;
    case 2:
        sub_020194ec(a0, a1, 8, (s32)data_020EB1BC, p);
        break;
    case 3:
        sub_020194ec(a0, a1, 8, (s32)data_020EB24C, p);
        break;
    default:
        break;
    }
}




