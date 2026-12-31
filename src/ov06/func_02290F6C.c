#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02290F6C;
typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[0x24]; s16 f44; s16 f46; s16 f48; u8 pad4a[2]; s32 pad; } Dummy02290F6C;
typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[0x14]; s8 f34; s8 f35; s8 f36; u8 f37; s8 f38; u8 f39; u8 f3a; u8 pad3b; s32 f3c; s32 f40; s16 f44; s16 f46; s16 f48; u8 pad4a[2]; s32 f4c; s32 f50; } S02290F6C;
extern u8 g_02298834[];
extern s8 sub_0204e95c(s32, s32, s8);
extern s8 sub_0204f510(Cfg02290F6C *);
extern s8 sub_0204ed50(s32, s32, s32);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_022921bc(S02290F6C *);
extern void sub_022923d0(S02290F6C *, s32);
extern void sub_0229249c(S02290F6C *);
extern void sub_020cfc44(s32, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);

void func_ov06_02290F6C(S02290F6C *o)
{
    Cfg02290F6C c1;
    Cfg02290F6C c2;
    Cfg02290F6C c3;
    o->f1c = 0;
    o->f44 = 0;
    o->f46 = 0;
    o->f48 = 0;
    o->f36 = sub_0204e95c(0x99, -1, 8);
    c1.a = 3;
    c1.b = 0;
    c1.c = 0;
    c1.d = o->f36;
    c1.e = 0;
    c1.f = 0;
    c1.g = 0x20;
    c1.h = 0x18;
    c1.i = 0;
    c1.j = 0;
    c1.k = 0xffff;
    c1.l = 0x108;
    c1.m = 0xffff;
    c1.n = 0;
    o->f37 = sub_0204f510(&c1);
    o->f38 = sub_0204ed50(0x9f, -1, 0xb);
    c2.a = 0xd;
    c2.b = 0x26;
    c2.c = 6;
    c2.d = o->f38;
    c2.e = 0;
    c2.f = 8;
    c2.g = 7;
    c2.h = 10;
    c2.i = 0;
    c2.j = 0;
    c2.k = 0x40;
    c2.l = 0xffff;
    c2.m = 0xffff;
    c2.n = 0;
    o->f39 = sub_0204f510(&c2);
    c3.a = 0xd;
    c3.b = 0xe;
    c3.c = 0x1b;
    c3.d = o->f38;
    c3.e = 0;
    c3.f = 0;
    c3.g = 0x11;
    c3.h = 6;
    c3.i = 0;
    c3.j = 0;
    c3.k = 0x10;
    c3.l = 0xffff;
    c3.m = 0xffff;
    c3.n = 0;
    o->f3a = sub_0204f510(&c3);
    o->f3c = sub_020cf314(g_02298834, 0x12, 0, 1);
    sub_022921bc(o);
    sub_022923d0(o, o->f40);
    sub_0229249c(o);
    sub_020cfc44(o->f3c, 2, o->f40, 1);
    if (o->f50 == 0) {
        sub_020cfe24(o->f3c, 3, 999, 0);
        sub_020cfe24(o->f3c, 4, 999, 0);
        sub_020cfe24(o->f3c, 5, 999, 0);
        sub_020cfe24(o->f3c, 6, 999, 0);
    }
}
