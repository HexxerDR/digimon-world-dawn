#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020E609C;

typedef struct {
    s32 w0;
    s32 w4;
    s16 h8;
    s16 ha;
    s32 wc;
    s32 w10;
    s16 h14;
    u8 pad16[2];
    s32 w18;
    u8 pad1c[4];
} Ent020E609C;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    Ent020E609C *p2c;
    u8 b30;
    u8 pad31[7];
    s32 w38;
    u8 pad3c[4];
    u8 b40;
} O020E609C;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern s32 sub_020e6b50(s32);
extern void sub_0203d354(u16);
extern void sub_0204edbc(s32, s32, s8);
extern u8 sub_0204f510(Cfg020E609C *);
extern void sub_020e6ab8(O020E609C *);
extern void sub_020e6cb4(O020E609C *, s32, s32);

void func_arm9_020E609C(O020E609C *o)
{
    Cfg020E609C a;
    Cfg020E609C b;
    s32 r;
    u32 u;
    s32 i;
    s32 q;
    s32 off;
    s32 off2;
    Ent020E609C *e;

    o->w1c = 0;
    o->w20 = 0;
    o->w24 = 0;
    r = sub_020c6d68(g_arm9_0218EA0C[0], 0x1ec, 4);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10[0]) {
            u = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = u;
    }
    o->w28 = r;
    o->w20 = 1;
    o->w24 = sub_020e6b50(o->w28);
    q = sub_020c6d68(g_arm9_0218EA0C[0], 0x120, 4);
    if (q != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10[0]) {
            u = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = u;
    }
    i = 0;
    off = i;
    off2 = i;
    o->p2c = (Ent020E609C *)q;
    do {
        e = (Ent020E609C *)((u8 *)o->p2c + off);
        e->w0 = 0;
        e->w4 = -1;
        e->h8 = 0xc0;
        e->ha = 0x80;
        e->wc = 1;
        e->w10 = -1;
        e->h14 = i;
        i = i + 1;
        e->w18 = off2;
        off = off + 0x20;
        off2 = off2 + 0x3c;
    } while (i < 9);
    sub_0203d354(0x11);
    sub_0204edbc(2, -1, 0xf);
    sub_0204edbc(1, -1, 0xe);
    sub_0204edbc(0, -1, 0xd);
    sub_0204edbc(6, -1, 0xc);
    a.f0 = 4;
    a.f4 = 0;
    a.f8 = 0;
    a.fc = 0;
    a.f10 = 0;
    a.f14 = 0;
    a.f20 = 0;
    a.f22 = 0;
    a.f2c = 0;
    a.f18 = 0x20;
    a.f1c = 0xc;
    a.f24 = 0x180;
    a.f26 = 0xffff;
    a.f28 = 0xffff;
    o->b30 = sub_0204f510(&a);
    o->w38 = 0;
    sub_020e6ab8(o);
    b.f4 = 0;
    b.f0 = 0x2002;
    b.f8 = 0;
    b.fc = 0;
    b.f10 = 0;
    b.f14 = 0;
    b.f20 = 0;
    b.f22 = 0;
    b.f2c = 0;
    b.f18 = 0xc;
    b.f1c = 2;
    b.f26 = 0x18;
    b.f24 = 0xffff;
    b.f28 = 0xffff;
    o->b40 = sub_0204f510(&b);
    sub_020e6cb4(o, -1, -1);
}
