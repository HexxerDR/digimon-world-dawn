#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020571A0;

typedef struct {
    s32 idx;
    u16 a;
    s16 b;
    s16 c;
    u16 d;
    u16 e;
    u16 f;
    u16 g;
    u16 h;
} Ent020571A0;

typedef struct {
    u8 pad0[0x1c];
    u8 b1c;
    u8 b1d;
    u8 b1e;
    u8 pad1f[2];
    u8 b21;
    u8 b22;
    u8 b23;
    u8 b24;
    u8 b25;
    u8 b26;
    u8 b27;
    u8 b28;
    u8 pad29[2];
    u8 b2b;
    u8 b2c;
    u8 pad2d[3];
    u16 h30[8];
    u16 h40[16];
} Obj020571A0;

extern Ent020571A0 g_arm9_0211F8BC[];
extern u16 sub_02058b9c(u16, s16, s16, u16, u16, s32);
extern void sub_020590f4(u16, s32);
extern void sub_0205904c(u16, u8);
extern void sub_02058ee4(u16);
extern void sub_02059094(u16, s32);
extern void sub_0204b64c(s32, s32, s32);
extern s32 sub_0204ef08(s32, s32, s32);
extern void sub_0204e848(s32, s32);
extern s32 sub_0204e95c(s32, s32, s32);
extern void sub_0204b62c(s32, s32, s32);
extern s32 sub_0204edbc(s32, s32, s32);
extern void sub_0204e82c(s32, s32);
extern s32 sub_0204e8d4(s32, s32, s32);
extern s32 sub_0204f510(Cfg020571A0 *);

void func_arm9_020571A0(Obj020571A0 *o)
{
    Cfg020571A0 c;
    u32 i;
    Ent020571A0 *t;
    s32 col;

    t = g_arm9_0211F8BC;
    if (o->b1c & 1) {
        col = 0xfe;
    } else {
        col = 0xff;
    }
    for (i = 0; i < 0x11; i++) {
        if (o->b21 >= 4 && t->idx >= 5 && t->idx <= 7) {
            t++;
            continue;
        }
        {
            ((u16 *)o)[t->idx + 0x18] = sub_02058b9c(t->a, t->b, t->c, o->b23 + t->d, t->e, col);
            if (t->f != 0) {
                sub_020590f4(((u16 *)o)[t->idx + 0x18], t->f);
            }
            if (t->g != 0) {
                sub_0205904c(((u16 *)o)[t->idx + 0x18], t->g);
            }
            if (t->h == 1) {
                sub_02058ee4(((u16 *)o)[t->idx + 0x18]);
            }
        }
        t++;
    }
    for (i = 0; (s32)i < o->b2c; i++) {
        sub_02058ee4(o->h40[i]);
        if (o->b2b == i) {
            sub_02059094(o->h40[i], 0);
        } else {
            sub_02059094(o->h40[i], 1);
        }
    }
    if (o->b1c & 1) {
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        o->b27 = sub_0204ef08(2, -1, o->b22 + 3);
        o->b28 = sub_0204ef08(0, -1, o->b22 + 4);
        sub_0204e848(0, 1);
        o->b24 = sub_0204e95c(0xad, -1, o->b22);
        c.f0 = 1;
        } else {
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        o->b27 = sub_0204edbc(2, -1, o->b22 + 3);
        o->b28 = sub_0204edbc(0, -1, o->b22 + 4);
        sub_0204e82c(0, 1);
        o->b24 = sub_0204e8d4(0xad, -1, o->b22);
        c.f0 = 0;
    }
    c.f4 = 0;
    c.f8 = 1;
    c.fc = o->b24;
    c.f10 = 0;
    c.f14 = 1;
    c.f18 = 0x20;
    c.f1c = 4;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0xffff;
    c.f26 = 0x3a;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b25 = sub_0204f510(&c);
    c.f4 = 1;
    c.f8 = 5;
    c.fc = o->b24;
    c.f10 = 1;
    if (o->b21 <= 3) {
        c.f14 = 5;
    } else {
        c.f14 = 0x16;
    }
    c.f18 = 0x1d;
    c.f1c = 0x11;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0xffff;
    c.f26 = 0x13e;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b26 = sub_0204f510(&c);
    o->b1d = 1;
    o->b1e = 0;
}
