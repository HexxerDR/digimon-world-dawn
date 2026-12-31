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
} Cfg020E946C;

typedef struct {
    u8 pad0[0x28];
    u8 b28;
    u8 pad29[3];
    u16 h2c;
    s8 b2e;
    u8 b2f;
    u32 w30;
    u8 pad34[4];
    s32 w38;
    u8 pad3c[0x10];
    s8 b4c;
    u8 b4d;
    u8 b4e;
    u8 b4f;
    s32 w50;
    s32 w54;
    s32 w58;
    u8 pad5c[4];
    s16 h60;
    s16 h62;
    s16 h64;
    u16 h66;
} Obj020E946C;

typedef struct {
    u8 pad0[10];
    s16 ha;
    s16 hc;
    s16 he;
} Arg020E946C;

extern u8 data_02130468[];
extern u8 data_02130638[];
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern s32 sub_0204e95c(s32, s32, u16);
extern s32 sub_0204f510(Cfg020E946C *);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cfd94(s32, s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_02007528(void *, s32, s32);
extern s32 sub_020ea4f8(Obj020E946C *);
extern void sub_020ea6dc(s32, s32, s32);
extern void sub_020ea920(Obj020E946C *);
extern void sub_020cfec4(s32, s32, s32, s32);

void func_arm9_020E946C(Obj020E946C *o, Arg020E946C a)
{
    Cfg020E946C c1;
    Cfg020E946C c2;
    Cfg020E946C c3;
    s32 buf;
    u32 v;
    s32 k;

    o->w38 = 0;
    o->b4c = sub_0204e95c(0xa0, -1, o->b2e);
    c1.f0 = 3;
    c1.f4 = 1;
    c1.f8 = 5;
    c1.fc = o->b4c;
    c1.f10 = 0;
    c1.f14 = 0;
    c1.f18 = 0x1f;
    c1.f1c = 0xe;
    c1.f20 = 0;
    c1.f22 = 0;
    c1.f24 = 0xffff;
    c1.f26 = 0x120;
    c1.f28 = 0xffff;
    c1.f2c = 0;
    o->b4d = sub_0204f510(&c1);
    c2.f0 = 3;
    c2.f4 = 0;
    c2.f8 = 0;
    c2.fc = o->b4c;
    c2.f10 = 0;
    c2.f14 = 0x16;
    c2.f18 = 0x20;
    c2.f1c = 4;
    c2.f20 = 0;
    c2.f22 = 0;
    c2.f24 = 0xffff;
    c2.f26 = 0x12;
    c2.f28 = 0xffff;
    c2.f2c = 0;
    o->b4e = sub_0204f510(&c2);
    c3.f0 = 3;
    c3.f4 = 0x19;
    c3.f8 = 0x13;
    c3.fc = o->b4c;
    c3.f10 = 0x19;
    c3.f14 = 0x13;
    c3.f18 = 9;
    c3.f1c = 2;
    c3.f20 = 0;
    c3.f22 = 0;
    c3.f24 = 0xffff;
    c3.f26 = 0x12;
    c3.f28 = 0xffff;
    c3.f2c = 0;
    o->b4f = sub_0204f510(&c3);
    if ((o->w30 & 0x20) == 0) {
        o->w50 = sub_020cf314(data_02130468, 0x1d, o->b2f, 1);
    } else {
        o->w50 = sub_020cf314(data_02130638, 0x1d, o->b2f, 1);
        o->w30 = o->w30 & ~3;
    }
    if ((o->w30 & 2) != 0) {
        sub_020cfd94(o->w50, 1);
    }
    if ((o->w30 & 4) != 0) {
        sub_020cfd94(o->w50, 8);
        sub_020cfd94(o->w50, 9);
    }
    if ((o->w30 & 8) != 0) {
        sub_020cfd94(o->w50, 2);
    }
    o->h60 = a.ha;
    o->h62 = a.hc;
    o->h64 = a.he;
    buf = sub_020c6d68(g_arm9_0218EA0C[0], 0x140, 4);
    if (buf != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_arm9_0218EA10[0]) {
            v = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = v;
    }
    o->w54 = buf;
    sub_02007528((void *)buf, 0, 0x140);
    o->h66 = o->h2c;
    o->w58 = sub_020ea4f8(o);
    sub_020ea6dc(o->w54, o->w58, o->b28);
    sub_020ea920(o);
    sub_020cfd94(o->w50, 5);
    sub_020cfd94(o->w50, 6);
    if (o->h60 > o->w58) {
        o->h60 = 0;
        o->h62 = 0;
        o->h64 = 0;
    }
    sub_020cfd94(o->w50, 3);
    sub_020cfd94(o->w50, 4);
    sub_020cfec4(o->w50, 3, o->h64 * 16 + 0x30, 0);
    sub_020cfec4(o->w50, 4, o->h64 * 16 + 0x30, 0);
    k = (s32)((96.0f * (float)o->h62) / (float)(o->w58 - 6));
    sub_020cfec4(o->w50, 7, k + 0x28, 0);
    sub_020cfd94(o->w50, 7);
}
