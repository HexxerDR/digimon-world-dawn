#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 b[16];
} Name0228D870;

typedef struct {
    u8 pad0[8];
    Name0228D870 name;
    u8 pad18[3];
    u8 b1b;
    u8 pad1c;
    u8 b1d;
    u8 pad1e[0x164 - 0x1e];
} Mon0228D870;

typedef struct {
    u8 pad0[0x154];
    u32 w154;
    s32 w158;
    s32 w15c;
    u8 pad1[0x8fc - 0x160];
    Mon0228D870 mon;
} In0228D870;

typedef struct {
    u8 pad0[0x1c];
    In0228D870 *p1c;
    u8 pad1[0x2c - 0x20];
    Mon0228D870 *w2c;
    u8 pad2[0x34 - 0x30];
    s32 w34;
    s32 w38;
    s32 w3c;
} Obj0228D870;

s32 sub_0228d218(Obj0228D870 *);
s32 sub_0228d30c(Obj0228D870 *);
s32 sub_0228d45c(Obj0228D870 *);
s32 sub_0228d2a0(Obj0228D870 *);
s32 sub_0228d3b4(Obj0228D870 *);
void sub_0228df88(Obj0228D870 *);
void sub_0228effc(s16, Mon0228D870 *);
void sub_0201a0e8(void *, void *, s32);
void sub_0203109c(void *, s32, u8 *);
void sub_0203154c(void *, s32, u8 *);
Name0228D870 *sub_0203d720(s16);
void sub_02030d44(s32, Mon0228D870 *);
s32 sub_02030698(s32);
void sub_0206143c(u16, s32, s32, u16, s32);
void sub_0207c2bc(s32, s32);
void sub_0207c250(s32, s32);

void func_ov07_0228D870(Obj0228D870 *o)
{
    u8 loc[4];
    Mon0228D870 *blk;

    if (o->w34 == o->w3c) {
        blk = o->w2c;
    } else if (sub_0228d218(o) != 0) {
        sub_0201a0e8(&o->p1c->mon, o->w2c, 0x164);
        sub_0203109c(&o->p1c->mon, o->w38, loc);
        blk = &o->p1c->mon;
        blk->name = *sub_0203d720(o->w38);
    } else if (sub_0228d45c(o) != 0) {
        sub_0201a0e8(&o->p1c->mon, o->w2c, 0x164);
        sub_0203154c(&o->p1c->mon, o->w38, loc);
        blk = &o->p1c->mon;
        blk->name = *sub_0203d720(o->w38);
    } else {
        sub_02030d44(o->w38, &o->p1c->mon);
        o->p1c->mon.b1b = 0xff;
        o->p1c->mon.b1d = 0xff;
        blk = &o->p1c->mon;
    }
    sub_0228effc(1, blk);
    sub_0206143c(sub_02030698(o->w38), 0, 0, 1, o->p1c->w154);
    sub_0228df88(o);
    if (sub_0228d218(o) != 0) {
        if (sub_0228d30c(o) != 0) {
            sub_0207c2bc(o->p1c->w158, 0x10);
            sub_0207c250(o->p1c->w15c, 0x10);
        } else {
            sub_0207c250(o->p1c->w158, 0x10);
            sub_0207c2bc(o->p1c->w15c, 0x10);
        }
    } else if (sub_0228d2a0(o) != 0) {
        if (sub_0228d3b4(o) != 0) {
            sub_0207c2bc(o->p1c->w158, 0x10);
            sub_0207c250(o->p1c->w15c, 0x10);
        } else {
            sub_0207c250(o->p1c->w158, 0x10);
            sub_0207c2bc(o->p1c->w15c, 0x10);
        }
    } else {
        sub_0207c250(o->p1c->w158, 0x10);
        sub_0207c250(o->p1c->w15c, 0x10);
    }
}
