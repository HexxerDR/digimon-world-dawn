#include "types.h"

extern s32 sub_0205ef5c(u16);
extern s32 sub_02030574(s32);
extern s32 sub_020330f0(s32);
extern void sub_02033f00(s32 *, s32, s32);

u8 func_ov08_02283E1C(u8 *o, s32 *q)
{
    s32 v;
    u32 sum;
    u32 i;

    switch (q[0]) {
    case 0:
        return 1;
    case 1:
        return *(s16 *)(o + 0x76) >= q[1];
    case 9:
        return *(s32 *)(o + 0x78) >= q[1];
    case 2:
        return *(s32 *)(o + 0x80) >= q[1];
    case 4:
        return *(s32 *)(o + 0x90) >= q[1];
    case 5:
        return *(s32 *)(o + 0x88) >= q[1];
    case 8:
        return *(s32 *)(o + 0x7C) >= q[1];
    case 3:
        return *(s32 *)(o + 0x84) >= q[1];
    case 7:
        return *(s32 *)(o + 0x8C) >= q[1];
    case 6:
        return *(s32 *)(o + 0x94) >= q[1];
    case 10:
        sum = 0;
        for (i = 0; i < 8; i++) {
            sum += ((u32 *)o)[i + 0x1E];
        }
        return sum >= (u32)q[1];
    case 11:
        return *(s16 *)(o + 0x48) >= q[1];
    case 12:
        return *(s16 *)(o + 0x4A) >= q[1];
    case 14:
        return *(s16 *)(o + 0x4C) >= q[1];
    case 15:
        return *(s16 *)(o + 0x52) >= q[1];
    case 18:
        return *(s16 *)(o + 0x70) >= q[1];
    case 19:
        return *(s16 *)(o + 0x70) < q[1];
    case 13:
        return *(s16 *)(o + 0x4E) >= q[1];
    case 20:
        return sub_0205ef5c((u16)q[1]) != 0;
    case 21:
        return sub_02030574(q[1]) > 0;
    case 22:
        return sub_020330f0(q[1]) != 0;
    case 24:
        sub_02033f00(&v, 0, 0);
        return v >= q[1];
    default:
        return 1;
    }
}
