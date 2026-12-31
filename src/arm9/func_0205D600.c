#include "types.h"
#include "arm9_d.h"

typedef struct A0205D600_ {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    struct Y0205D600 *w8;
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
} A0205D600;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
} B0205D600;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u8 padA[2];
    s32 wc;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u8 pad18[10];
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 b2c;
    u8 pad2d[3];
} C0205D600;

typedef struct {
    u8 pad0[0x3a];
    u8 b3a;
    u8 pad3b[4];
    u8 b3f;
    u8 b40;
    u8 pad41[0x1f];
    s16 h60;
    s16 h62;
    s16 h64;
} O0205D600;

typedef struct Y0205D600 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x4c];
    u16 h54;
    u8 pad56[0x20];
    s16 h76;
} Y0205D600;

extern u8 *sub_02032ba4(s32);
extern void sub_0206c64c(s32, A0205D600 *);
extern void sub_0206b654(s32, B0205D600 *);
extern void sub_02007528(void *, s32, s32);
extern void sub_02069768(s32, C0205D600 *);

void func_arm9_0205D600(u8 *p)
{
    C0205D600 c;
    B0205D600 b;
    A0205D600 a;
    u8 *t;
    O0205D600 *o;

    o = (O0205D600 *)p;
    a.w8 = *(Y0205D600 **)(p + 0x34);
    t = sub_02032ba4(a.w8->w4);
    a.b0 = o->b40;
    a.h2 = 1;
    a.h4 = 0;
    a.hc = 7;
    a.h10 = 8;
    a.he = 9;
    a.h12 = 0;
    a.h14 = 1;
    a.h16 = 2;
    a.h18 = 3;
    a.h1a = 4;
    a.h1c = 5;
    a.h1e = 6;
    a.h20 = 2;
    a.h22 = o->h64;
    a.h24 = 2;
    a.h26 = 0;
    sub_0206c64c(0, &a);
    if (a.w8->h76 >= t[0x3d]) {
        b.ha = a.w8->h54;
    } else {
        b.ha = 0xffff;
    }
    b.b0 = o->b3f;
    b.h2 = 0;
    b.h4 = 4;
    b.h6 = 1;
    b.h8 = 1;
    b.hc = 3;
    b.he = 5;
    b.h10 = 4;
    b.h12 = 2;
    b.h14 = o->h62;
    b.h16 = 2;
    b.h18 = 1;
    sub_0206b654(0, &b);
    sub_02007528(&c, 0, 0x30);
    c.wc = *(s32 *)(p + 0x34);
    c.b0 = o->b3a;
    c.h2 = 1;
    c.h4 = 5;
    c.h6 = 1;
    c.h8 = 1;
    c.h10 = 0;
    c.h12 = 1;
    c.h14 = 2;
    c.h16 = 0xe;
    c.h24 = 2;
    c.h26 = o->h60;
    c.h28 = 2;
    c.h2a = 1;
    c.h22 = 2;
    c.b2c = 0;
    sub_02069768(0, &c);
}
