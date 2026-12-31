#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    u8 *p8;
    u16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
} In_A;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s32 wc;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
} In_B;

extern void func_arm9_0206E1FC(s16 idx, In_A *in);
extern void sub_0206de4c(s16 idx, In_B *in);

void func_arm9_0205D7CC(u8 *o)
{
    In_B b;
    In_A a;
    a.b0 = o[0x3e];
    a.h2 = 0;
    a.h4 = 0;
    a.p8 = *(u8 **)(o + 0x34);
    a.hc = 1;
    a.he = 2;
    a.h10 = *(s16 *)(o + 0x64);
    a.h12 = 2;
    a.h14 = 0;
    func_arm9_0206E1FC(0, &a);
    b.ha = *(s16 *)(a.p8 + 0x22);
    b.wc = *(s32 *)(a.p8 + 0x2c);
    b.b0 = o[0x3d];
    b.h2 = 1;
    b.h4 = 4;
    b.h6 = 1;
    b.h8 = 1;
    b.h10 = 0;
    b.h12 = 1;
    b.h14 = 2;
    b.h16 = *(s16 *)(o + 0x66);
    b.h18 = 2;
    b.h1a = 0;
    sub_0206de4c(0, &b);
}


