#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    s16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
} Desc02285DC8;

typedef struct {
    s16 on;
    s16 x;
    u8 pad1[4];
    s16 y;
} Pos02285DC8;

typedef struct {
    u8 pad0[0x30];
    Pos02285DC8 *pos;
    u8 pad1[0x80 - 0x34];
    s16 *tbl;
    u8 pad2[0x85 - 0x84];
    u8 b;
} Obj02285DC8;

void sub_02071724(s32, Desc02285DC8 *);

void func_ov07_02285DC8(Obj02285DC8 *o)
{
    Desc02285DC8 d;

    if (o->pos->on == 0) {
        return;
    }
    d.f00 = o->b;
    d.f02 = 0;
    d.f04 = 0;
    d.f06 = o->tbl[o->pos->x + o->pos->y] + 0x121;
    d.f08 = 0;
    d.f0a = 2;
    d.f0c = 0x51;
    d.f0e = 2;
    d.f10 = 1;
    sub_02071724(0, &d);
}
