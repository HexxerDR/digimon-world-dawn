#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 hA;
    u16 hC;
    s16 hE;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
    u8 pad1A[2];
    s32 w1C;
    s32 w20;
    s32 w24;
} S020517E8;

typedef struct {
    u16 h0;
    s8 b2;
    u8 pad3[5];
    u16 h8;
} P020517E8;

extern P020517E8 *sub_0204fbdc(u8);
extern void sub_02051330(void *);
extern void sub_02052e3c(void *, s32, s16);
extern void sub_020525b0(void *, s16, s16, s32);
extern void sub_02051BC4(void *);

void func_arm9_020517E8(u8 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 hh6, u8 hh8, u16 h, u16 fl)
{
    S020517E8 s;
    P020517E8 *p = sub_0204fbdc(a);

    if (p->h0 & 1) {
        fl |= 1;
    }
    s.w0 = fl | 0x3000;
    s.h4 = p->b2;
    if (g >= 0x10000) {
        s.hA = g - 0x10000;
    } else {
        s.hA = p->h8 + g;
    }
    s.hC = h;
    s.h6 = hh6;
    s.h8 = hh8;
    s.h12 = d;
    s.h14 = e;
    s.w1C = -1;
    s.w20 = -1;
    sub_02051330(&s);
    sub_02052e3c(&s, f, d << 3);
    sub_020525b0(&s, b, c, a);
    sub_02051BC4(&s);
}


