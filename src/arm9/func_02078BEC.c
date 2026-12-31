#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 p8;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s16 h1c;
    s16 h1e;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
} S1;

typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s32 pc;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s16 h1c;
    s16 h1e;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 b2c;
} S2;

extern void sub_02030d44(s32, u8 *);
extern void sub_020688c0(s32, void *);
extern void sub_02007528(void *, s32, s32);
extern void sub_02069768(s32, void *);

void func_arm9_02078BEC(u8 *o)
{
    S1 s1;
    S2 s2;

    sub_02030d44(*(s32 *)(o + 0x30), (u8 *)(*(s32 *)(o + 0x1c) + 0x18));
    *(u8 *)(*(s32 *)(o + 0x1c) + 0x33) = 0xff;
    *(u8 *)(*(s32 *)(o + 0x1c) + 0x35) = 0xff;
    s1.p8 = *(s32 *)(o + 0x1c) + 0x18;
    s1.b0 = *(u8 *)(o + 0x48);
    s1.h2 = 1;
    s1.h4 = 1;
    s1.hc = 0;
    s1.he = 1;
    s1.h12 = 2;
    s1.h14 = 5;
    s1.h16 = 0;
    s1.h18 = 0;
    s1.h1a = 0;
    s1.h1c = 0;
    s1.h1e = 0;
    s1.h20 = 0;
    s1.h22 = 0;
    s1.h24 = 1;
    s1.h26 = 2;
    s1.h28 = 9;
    sub_020688c0(0, &s1);
    sub_02007528(&s2, 0, 0x30);
    s2.pc = *(s32 *)(o + 0x1c) + 0x18;
    s2.b0 = *(u8 *)(o + 0x49);
    s2.h2 = 1;
    s2.h4 = 5;
    s2.h6 = 1;
    s2.h8 = 1;
    s2.h10 = 3;
    s2.h12 = 4;
    s2.h14 = 5;
    s2.h16 = 6;
    s2.h24 = 0;
    s2.h26 = 0x7a;
    s2.h28 = 2;
    s2.h2a = 1;
    s2.h22 = 1;
    s2.b2c = 0;
    sub_02069768(0, &s2);
}
