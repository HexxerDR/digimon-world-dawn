#include "types.h"

typedef struct {
    u32 w0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s32 w1c;
    s32 w20;
    s32 w24;
} S51A04;

extern u8 *sub_0204fbdc(u8);
extern u8 *sub_0204F4FC(u32);
extern void sub_02051330(void *);
extern void sub_02052e3c(void *, s32, s16);
extern void sub_02052518(void *, s16, s16, u8);
extern void sub_02051BC4(void *);

void func_arm9_02051A04(u8 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, u8 i, u16 j, u16 k)
{
    S51A04 s;
    u8 *o;

    o = sub_0204fbdc(a);
    if (h == 0xff) {
        h = *(s16 *)(sub_0204F4FC(o[0x29]) + 0xa);
    }
    if (*(u16 *)o & 1) {
        k |= 1;
    }
    s.w0 = k | 0x3000;
    s.h4 = *(s8 *)(o + 3);
    if (g >= 0x10000) {
        s.ha = g - 0x10000;
    } else {
        s.ha = *(u16 *)(o + 0xa) + g;
    }
    s.hc = j;
    s.h6 = h;
    s.h8 = i;
    s.h12 = d;
    s.h14 = e;
    s.w1c = -1;
    s.w20 = -1;
    sub_02051330(&s);
    sub_02052e3c(&s, f, d << 3);
    sub_02052518(&s, b, c, a);
    sub_02051BC4(&s);
}
