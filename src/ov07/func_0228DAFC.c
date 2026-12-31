#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
} Pos0228DAFC;

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad1[2];
    s16 y;
    u8 pad2[0x84 - 8];
    s16 h84;
} Spr0228DAFC;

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
} In0228DAFC;

typedef struct {
    u8 pad0[0x1c];
    In0228DAFC *p1c;
    u8 pad1[0x54 - 0x20];
    u8 b54;
    u8 b55;
} Obj0228DAFC;

Pos0228DAFC *sub_0204fbdc(u8);
Spr0228DAFC *sub_0207c338(s32);
Spr0228DAFC *sub_02062370(s32);

void func_ov07_0228DAFC(Obj0228DAFC *o)
{
    Pos0228DAFC *a;
    Pos0228DAFC *b;
    Spr0228DAFC *s;

    if (o->b54 == 0xff || o->b55 == 0xff) {
        return;
    }
    a = sub_0204fbdc(o->b54);
    b = sub_0204fbdc(o->b55);
    s = sub_0207c338(o->p1c->w13c);
    if (s != 0) {
        s->x = (a->h0e + 5) << 3;
        s->y = (a->h10 + 1) << 3;
    }
    s = sub_02062370(o->p1c->w150);
    if (s != 0) {
        s->x = (a->h0e + 3) << 3;
        s->y = (a->h10 + 3) << 3;
        s->h84 = 1;
    }
    s = sub_0207c338(o->p1c->w140);
    if (s != 0) {
        s->x = (b->h0e + 1) << 3;
        s->y = (b->h10 + 1) << 3;
    }
    s = sub_0207c338(o->p1c->w144);
    if (s != 0) {
        s->x = (b->h0e + 1) << 3;
        s->y = (b->h10 + 1) << 3;
    }
    s = sub_02062370(o->p1c->w154);
    if (s != 0) {
        s->x = (b->h0e + 0xc) << 3;
        s->y = (b->h10 + 3) << 3;
        s->h84 = 1;
    }
    s = sub_0207c338(o->p1c->w158);
    if (s != 0) {
        s->x = (b->h0e + 0xa) << 3;
        s->y = (b->h10 + 1) << 3;
    }
    s = sub_0207c338(o->p1c->w15c);
    if (s != 0) {
        s->x = (b->h0e + 0xa) << 3;
        s->y = (b->h10 + 1) << 3;
    }
}
