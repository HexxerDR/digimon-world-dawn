#include "types.h"

typedef struct {
    u8 b0;
    s16 h2;
    u16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s32 w14;
    u16 h18;
    u16 h1a;
} S;

extern u16 sub_0204a368(u8, s32, s32);
extern s32 sub_0204a470(S *);
extern void sub_0204cbb4(s32, s32, s32);

s32 func_arm9_0204B37C(u8 *p)
{
    S s;
    s32 r = 0;

    if (*(s32 *)(p + 0x18) != 0) {
        *(s16 *)(p + 2) = sub_0204a368(p[0], *(s16 *)(p + 2), *(s32 *)(p + 0x18));
    }
    if (*(s32 *)(p + 0x1c) != 0) {
        s.b0 = p[0];
        s.h2 = *(s16 *)(p + 2);
        s.h4 = *(s8 *)(p + 4);
        s.h6 = *(s16 *)(p + 6);
        s.h8 = *(s16 *)(p + 8);
        s.ha = *(s16 *)(p + 0xe);
        s.hc = *(s16 *)(p + 0x10);
        s.he = *(s16 *)(p + 0xa);
        s.h10 = *(s16 *)(p + 0xc);
        s.w14 = *(s32 *)(p + 0x1c) + 0xc;
        s.h18 = (u32)*(u16 *)*(s32 *)(p + 0x1c) >> 3;
        s.h1a = (u32)*(u16 *)(*(s32 *)(p + 0x1c) + 2) >> 3;
        r = sub_0204a470(&s);
    }
    if (*(s32 *)(p + 0x14) != 0) {
        sub_0204cbb4(s.h4 << 4, *(s8 *)(p + 5) << 4, *(s32 *)(*(s32 *)(p + 0x14) + 0xc));
    }
    return r;
}
