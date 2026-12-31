#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    s8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg02035F3C;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1e[2];
    s16 h20;
    u8 pad22[2];
    s32 w24;
    u16 h28;
    u8 b2a;
    u8 b2b;
    u8 b2c;
    s8 b2d;
    s8 b2e;
    s8 b2f;
    u8 b30;
    u8 b31;
    u16 h32;
    s32 w34;
    u16 h38[7];
    u16 h46[7];
    u8 b54[8];
    s16 h5c;
} O02035F3C;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
} Rec02035F3C;

extern s32 g_arm9_0213D900[];
extern s32 sub_02082478(s32);
extern O02035F3C *sub_0208245c(void);
extern u32 sub_02080abc(void);
extern void sub_0204e848(s32, s32);
extern void sub_02036d40(void);
extern s8 sub_0204e8d4(s32, s32, u8);
extern s32 sub_0204e95c(s32, s32, s32);
extern s32 sub_0204f510(Cfg02035F3C *);
extern Rec02035F3C *sub_0204fbdc(u8);
extern s32 sub_0202e4a0(s32, s16, s16, s32, s32, s32, s32, s16);
extern void sub_0203e998(void);
extern s32 sub_0203ebb4(void);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern u32 sub_0204fc64(u8);
extern void sub_0203642c(u8, s32, s32);
extern void sub_02036608(u8, s32, u16 *, s32);
extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern void func_arm9_02036330(void);
extern s32 sub_0202bb44(s16, s32, s32);
extern void sub_0203eb5c(void);
extern void sub_02036c9c(void);

void func_arm9_02035F3C(void)
{
    O02035F3C *o;
    Cfg02035F3C c;
    Rec02035F3C *r;
    s32 i;
    s32 k;
    u16 v;

    sub_02082478(g_arm9_0213D900[0]);
    o = sub_0208245c();
    sub_02080abc();
    switch (o->h1c) {
    case 0:
        sub_0204e848(0, 1);
        if ((o->h28 & 1) == 0) {
            sub_02036d40();
        }
        o->b2e = sub_0204e8d4(0xcf, -1, o->b2a);
        o->b2f = sub_0204e95c(0xcf, -1, o->b2b);
        o->h20 = 0;
        o->h5c = -1;
        o->h32 = 0xffff;
        i = 0;
        do {
            o->h38[i] = 0xffff;
            o->h46[i] = 0xffff;
            i = i + 1;
        } while (i < 7);
        o->h1c = o->h1c + 1;
        return;
    case 1:
        c.f0 = 0;
        c.f4 = 0x26;
        c.f8 = 5;
        c.fc = o->b2e;
        c.f10 = 0x20;
        c.f14 = 0;
        c.f18 = 0x14;
        c.f1c = 9;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0x42;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b30 = sub_0204f510(&c);
        r = sub_0204fbdc(o->b30);
        r->b2e = sub_0202e4a0(0x93, r->he * 8 + 0x20, r->h10 * 8 + 0x40f, o->b2c, 0, 0x40, 1, 0);
        c.f0 = 1;
        c.f4 = -0x20;
        c.f8 = 0;
        c.fc = o->b2f;
        c.f10 = 0;
        c.f14 = 0;
        c.f18 = 0x1f;
        c.f1c = 0x15;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0xffff;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b31 = sub_0204f510(&c);
        o->h1c = o->h1c + 1;
        return;
    case 2:
        if ((o->h28 & 1) != 0) {
            sub_0203e998();
        }
        o->h1c = o->h1c + 1;
        return;
    case 3:
        if ((o->h28 & 1) != 0 && sub_0203ebb4() == 1) {
            return;
        }
        sub_0204fc2c(o->b30, 6, 5, 2, 0);
        sub_0204fc2c(o->b31, 0, 0, 2, 0);
        o->h1c = o->h1c + 1;
        return;
    case 4:
        if (sub_0204fc64(o->b30) != 0) {
            return;
        }
        if (sub_0204fc64(o->b31) != 0) {
            return;
        }
        sub_0203642c(o->b30, o->w24, 0);
        sub_02036608(o->b31, o->w24, o->h38, o->b2d);
        o->w34 = sub_0202a7c4(0x30, 0, func_arm9_02036330);
        i = 0;
        do {
            v = o->h38[i];
            if (v != 0xffff) {
                k = sub_0202bb44(v, 0, o->w34);
                o->b54[k] = i;
            }
            i = i + 1;
        } while (i < 7);
        o->h1c = 500;
        return;
    case 500:
        if (o->h20 != 0) {
            o->h1c = 10000;
        }
        return;
    case 10000:
        if ((o->h28 & 1) != 0) {
            sub_0203eb5c();
        }
        o->h1c = o->h1c + 1;
        return;
    case 10001:
        if ((o->h28 & 1) != 0 && sub_0203ebb4() == 1) {
            return;
        }
        sub_02036c9c();
        return;
    }
}
