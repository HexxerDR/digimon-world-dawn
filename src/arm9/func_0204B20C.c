#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 b0;
    u8 pad1;
    u16 h2;
    u8 b4;
    u8 b5;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u16 pad12;
    s32 w14;
    s32 w18;
    s32 w1c;
} S0204B20C;

extern void sub_0204b158(S0204B20C *);

u16 func_arm9_0204B20C(s32 *o, u8 a, u16 b, u8 c, s16 d, s16 e, s16 f, s16 g, s16 h, s16 i)
{
    S0204B20C s;
    s.b0 = a;
    s.h2 = b;
    s.b4 = c;
    s.b5 = (u32)sub_0207e2e4(o[0], o[3]) >> 5;
    s.h6 = d;
    s.h8 = e;
    s.ha = f;
    s.hc = g;
    s.he = h;
    s.h10 = i;
    s.w14 = o[3];
    s.w18 = o[4];
    s.w1c = o[5];
    sub_0204b158(&s);
    return s.h2;
}

