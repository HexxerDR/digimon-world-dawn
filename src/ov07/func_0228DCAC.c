#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 b[16];
} Name0228DCAC;

typedef struct {
    u8 pad0[8];
    Name0228DCAC name;
    u8 pad18[0x48 - 0x18];
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    u8 pad1[2];
    s16 h52;
    u8 pad54[0x164 - 0x54];
} Cmp0228DCAC;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    Cmp0228DCAC *w8;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    u16 h14;
    u16 h16;
    u16 h18;
    s16 h1a;
    s16 h1c;
    u16 h1e;
} Src0228DCAC;

typedef struct {
    u8 pad0[0x13c];
    s32 w13c;
    s32 w140;
    s32 w144;
    u8 pad148[0x8fc - 0x148];
    Cmp0228DCAC mon;
} In0228DCAC;

typedef struct {
    u8 pad0[0x1c];
    In0228DCAC *p1c;
    u8 pad1[0x2c - 0x20];
    Cmp0228DCAC *p2c;
    u8 pad2[0x34 - 0x30];
    s32 w34;
    s32 w38;
    s32 w3c;
    u8 pad3[0x54 - 0x40];
    u8 b54;
    u8 b55;
} Obj0228DCAC;

void func_ov07_0228F734(s32, Src0228DCAC *);
void sub_0201a0e8(void *, void *, s32);
void sub_0203154c(void *, s32, u8 *);
void sub_0203109c(void *, s32, u8 *);
Name0228DCAC *sub_0203d720(s16);
void sub_0207c2bc(s32, s32);
void sub_0207c250(s32, s32);

void func_ov07_0228DCAC(Obj0228DCAC *o, s32 flag)
{
    u8 loc[4];
    Src0228DCAC x;

    x.b0 = o->b54;
    x.h2 = 1;
    x.h4 = 8;
    x.w8 = o->p2c;
    x.h16 = 0xb;
    x.hc = 0;
    x.he = 0;
    x.h10 = 0;
    x.h12 = 0;
    x.h14 = 0;
    x.h18 = 1;
    x.h1a = 0;
    x.h1c = 0x52;
    x.h1e = 9;
    func_ov07_0228F734(0, &x);
    x.b0 = o->b55;
    x.h2 = 1;
    x.h4 = 8;
    if (o->w34 == o->w3c) {
        x.w8 = o->p2c;
    } else {
        sub_0201a0e8(&o->p1c->mon, o->p2c, 0x164);
        if (flag != 0) {
            sub_0203154c(&o->p1c->mon, o->w38, loc);
            o->p1c->mon.name = *sub_0203d720(o->w38);
        } else {
            sub_0203109c(&o->p1c->mon, o->w38, loc);
            o->p1c->mon.name = *sub_0203d720(o->w38);
        }
        x.w8 = &o->p1c->mon;
    }
    x.h16 = 0xb;
    if (x.w8->h48 > o->p2c->h48) {
        x.hc = 1;
    } else if (x.w8->h48 < o->p2c->h48) {
        x.hc = 2;
    } else {
        x.hc = 0;
    }
    if (x.w8->h4a > o->p2c->h4a) {
        x.he = 1;
    } else if (x.w8->h4a < o->p2c->h4a) {
        x.he = 2;
    } else {
        x.he = 0;
    }
    if (x.w8->h4c > o->p2c->h4c) {
        x.h10 = 1;
    } else if (x.w8->h4c < o->p2c->h4c) {
        x.h10 = 2;
    } else {
        x.h10 = 0;
    }
    if (x.w8->h4e > o->p2c->h4e) {
        x.h12 = 1;
    } else if (x.w8->h4e < o->p2c->h4e) {
        x.h12 = 2;
    } else {
        x.h12 = 0;
    }
    if (x.w8->h52 > o->p2c->h52) {
        x.h14 = 1;
    } else if (x.w8->h52 < o->p2c->h52) {
        x.h14 = 2;
    } else {
        x.h14 = 0;
    }
    x.h18 = 1;
    x.h1a = 0;
    x.h1c = 0x70;
    x.h1e = 9;
    func_ov07_0228F734(1, &x);
    sub_0207c2bc(o->p1c->w13c, 0x10);
    if (flag == 0) {
        sub_0207c250(o->p1c->w140, 0x10);
        sub_0207c2bc(o->p1c->w144, 0x10);
    }
}
