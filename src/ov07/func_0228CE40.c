#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x120];
    s32 h120;
    s32 w124;
    u16 st;
} Sub0228CE40;

typedef struct {
    u8 pad0[0x1c];
    Sub0228CE40 *sub;
    u8 pad1[0x38 - 0x20];
    s32 w38;
} Obj0228CE40;

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad1[2];
    s16 y;
    u8 pad2[0x1c - 8];
    u8 b1c;
    u8 b1d;
} Spr0228CE40;

void func_0228CE10(Obj0228CE40 *);
s32 sub_0203d720(s16);
Spr0228CE40 *sub_0207c2f4(s32);
s32 sub_0203c984(s32, s32, s32, s32, u16, s32, s32, s32);

void func_ov07_0228CE40(Obj0228CE40 *o)
{
    s32 h;
    Spr0228CE40 *s;

    switch (o->sub->st) {
    case 0:
        return;
    case 10:
        func_0228CE10(o);
        o->sub->st++;
        return;
    case 11:
        h = sub_0203d720(o->w38);
        s = sub_0207c2f4(o->sub->h120);
        if (s == 0) {
            o->sub->st = 0;
            return;
        }
        o->sub->w124 = sub_0203c984(h, s->x + 8, s->y, 8, s->b1d - 1, s->b1c, 1, 0);
        o->sub->st = 0;
        return;
    }
}
