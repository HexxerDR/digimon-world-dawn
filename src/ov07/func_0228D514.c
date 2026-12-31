#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    u8 *w8;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    s16 h14;
    s16 h16;
    u16 h18;
} Src0228D514;

typedef struct {
    u8 pad0[0x13c];
    s32 w13c;
    s32 w140;
    s32 w144;
    u8 pad1[0x150 - 0x148];
    s32 w150;
    s32 w154;
    s32 w158;
    s32 w15c;
} In0228D514;

typedef struct {
    u8 pad0[4];
    s32 w4;
} Id0228D514;

typedef struct {
    u8 pad0[0x1c];
    In0228D514 *p1c;
    u8 pad1[0x2c - 0x20];
    Id0228D514 *p2c;
    u8 pad2[0x34 - 0x30];
    s32 w34;
    s32 w38;
    s32 w3c;
    u8 pad3[0x54 - 0x40];
    u8 b54;
    u8 b55;
} Obj0228D514;

void func_ov07_0228ECD4(s32, Src0228D514 *);
s32 sub_0228d218(Obj0228D514 *);
s32 sub_0228d45c(Obj0228D514 *);
void sub_0201a0e8(void *, void *, s32);
void sub_0203154c(void *, s32, u8 *);
void sub_0203109c(void *, s32, u8 *);
void sub_02030d44(s32, u8 *);
u8 *sub_0203d720(s16);
s32 sub_0207aaa8(u16, s32, s32, u16, u16);
void sub_0207c250(s32, s32);
s32 sub_02030698(s32);
s32 sub_02060a74(u16, s32, s32, s32);

void func_ov07_0228D514(Obj0228D514 *o)
{
    u8 loc[4];
    Src0228D514 x;

    x.b0 = o->b54;
    x.h2 = 1;
    x.h4 = 3;
    x.w8 = (u8 *)o->p2c;
    x.hc = 0xd;
    x.he = 0xe;
    x.h10 = 5;
    x.h12 = 1;
    x.h14 = 0;
    x.h16 = 0;
    x.h18 = 1;
    func_ov07_0228ECD4(0, &x);
    x.b0 = o->b55;
    x.h2 = 1;
    x.h4 = 3;
    if (o->w34 == o->w3c) {
        x.w8 = (u8 *)o->p2c;
    } else if (sub_0228d218(o) != 0) {
        sub_0201a0e8((u8 *)o->p1c + 0x8fc, o->p2c, 0x164);
        sub_0203109c((u8 *)o->p1c + 0x8fc, o->w38, loc);
        x.w8 = (u8 *)o->p1c + 0x8fc;
        {
            u32 k;
            u8 *b;
            u8 *a;
            b = sub_0203d720(o->w38);
            a = x.w8 + 8;
            k = 8;
            do {
                u8 t0 = b[0], t1 = b[1];
                b += 2;
                a[0] = t0;
                a[1] = t1;
                a += 2;
            } while (--k);
        }
    } else if (sub_0228d45c(o) != 0) {
        sub_0201a0e8((u8 *)o->p1c + 0x8fc, o->p2c, 0x164);
        sub_0203154c((u8 *)o->p1c + 0x8fc, o->w38, loc);
        x.w8 = (u8 *)o->p1c + 0x8fc;
        {
            u32 k;
            u8 *b;
            u8 *a;
            b = sub_0203d720(o->w38);
            a = x.w8 + 8;
            k = 8;
            do {
                u8 t0 = b[0], t1 = b[1];
                b += 2;
                a[0] = t0;
                a[1] = t1;
                a += 2;
            } while (--k);
        }
    } else {
        sub_02030d44(o->w38, (u8 *)o->p1c + 0x8fc);
        ((u8 *)o->p1c)[0x917] = 0xff;
        ((u8 *)o->p1c)[0x919] = 0xff;
        x.w8 = (u8 *)o->p1c + 0x8fc;
    }
    x.hc = 0xd;
    x.he = 0xe;
    x.h10 = 5;
    x.h12 = 1;
    x.h14 = 0;
    x.h16 = 0x29;
    x.h18 = 1;
    func_ov07_0228ECD4(1, &x);
    o->p1c->w13c = sub_0207aaa8(0x235, 0, 0, 0xc, 0);
    o->p1c->w140 = sub_0207aaa8(0x236, 0, 0, 0xc, 0);
    o->p1c->w144 = sub_0207aaa8(0x238, 0, 0, 0xc, 0);
    sub_0207c250(o->p1c->w144, 0x10);
    o->p1c->w150 = sub_02060a74(sub_02030698(o->p2c->w4), 0, 0, 0);
    o->p1c->w154 = sub_02060a74(sub_02030698(o->w38), 0, 0, 1);
    o->p1c->w158 = sub_0207aaa8(0x228, 0, 0, 0xa, 0);
    sub_0207c250(o->p1c->w158, 0x10);
    o->p1c->w15c = sub_0207aaa8(0x229, 0, 0, 0xa, 0);
    sub_0207c250(o->p1c->w15c, 0x10);
}
