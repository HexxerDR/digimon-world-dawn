#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020EDF48;

typedef struct {
    u8 pad0[0x1e];
    u8 b1e;
    u8 pad1f[0x76 - 0x1f];
    s16 h76;
} Sub020EDF48;

typedef struct {
    u8 pad0[0x1c];
    Sub020EDF48 *p1c;
    u8 pad20[4];
    s32 w24;
    s8 b28;
    s8 b29;
    s8 b2a;
    s8 b2b[3];
    u8 pad2e[4];
    u8 b32;
} O020EDF48;

extern s32 sub_0204f510(Cfg020EDF48 *);
extern s32 sub_020d2d58(u8 *, s32);
extern u16 sub_02060560(u16, s16, s16, s32);
extern void sub_02066dcc(u16, u16);
extern u8 *func_arm9_02062338(s32);
extern void sub_02062b9c(u8 *, s32);
extern s32 sub_020cce9c(Sub020EDF48 *);
extern s32 sub_020ccee8(Sub020EDF48 *);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 sub_020cce50(u8, Sub020EDF48 *);
extern s8 sub_0205014c(u16, s16, s16, u16, s32, s32, s32, s32, u8, s8);
extern void sub_02050304(u8, s32, s16, s32);
extern void sub_02050368(u8, s32, s32);
extern s32 sub_020cce24(s32);
extern u16 *sub_0203d86c(u32, u32, u8 *, s32);
extern u8 g_arm9_02135A50[];

void func_arm9_020EDF48(O020EDF48 *o)
{
    Cfg020EDF48 c;
    u8 buf[8];
    u8 *pb;
    s32 r;
    s32 i;
    s32 y;

    c.f0 = 4;
    c.f4 = 9;
    c.f8 = 0x11;
    c.fc = 0;
    c.f10 = 9;
    c.f14 = 0x11;
    c.f18 = 0x10;
    c.f1c = 2;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0x20;
    c.f26 = 0xffff;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b32 = sub_0204f510(&c);
    if (o->p1c == 0) return;
    {
        s32 t = sub_020d2d58(g_arm9_02135A50, *(s32 *)o->p1c);
        if (t != 0xffff) {
            u16 h = sub_02060560(t, 0x80, 0x84, 0);
            o->w24 = h;
            sub_02066dcc(h, 1);
            sub_02062b9c(func_arm9_02062338(o->w24), 3);
        }
    }
    pb = buf;
    r = sub_020cce9c(o->p1c);
    sub_02051724(o->b32, 0, 0, 8, 2, (void *)sub_020ccee8(o->p1c), 0, 1, 0x80);
    o->b28 = sub_0205014c(0x93, 0x90, 0x98, 0, 0, 0, 1, sub_020cce50(o->p1c->b1e, o->p1c), o->b32, -1);
    if (r != -1) {
        sub_02050304(o->b32, o->b28, 0x8c, 0x98);
        sub_02050368(o->b32, o->b28, r);
    }
    o->b29 = sub_0205014c(0x93, 0x90, 0x98, 0, 0, 1, 1, sub_020cce24(((u8 *)o->p1c)[0x1a]), o->b32, -1);
    o->b2a = sub_0205014c(0x1ef, 0x90, 0x98, 0, 0, 0, 1, 0, o->b32, -1);
    if (r == -1) {
        u16 *p = sub_0203d86c(o->p1c->h76, 2, pb, 0);
        *p = 0xffff;
        sub_02051724(o->b32, 0xc, 1, 2, 1, buf, 0x16, 5, 2);
    }
    y = 0x60;
    for (i = 0; i < 3; i++) {
        o->b2b[i] = sub_0205014c(0x168, y, 0x60, 1, 0, 0x41, 1, 5, o->b32, -1);
        y += 0x18;
    }
}
