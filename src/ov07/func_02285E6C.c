#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
} Desc02285E6C;

typedef struct {
    u8 pad[2];
    s16 v;
} Src02285E6C;

typedef struct {
    u8 pad0[0x2c];
    Src02285E6C *a;
    Src02285E6C *b;
    u8 pad1[0x80 - 0x34];
    s16 *tbl;
    u8 pad2[0x86 - 0x84];
    u8 id;
    u8 pad3[0x9a - 0x87];
    s16 res;
} Obj02285E6C;

void sub_02071ca4(s32, Desc02285E6C *);
s16 *sub_02072158(s32);

void func_ov07_02285E6C(Obj02285E6C *o)
{
    Desc02285E6C d;
    s16 *t;

    d.f00 = o->id;
    d.f02 = 0;
    d.f04 = 0;
    d.f06 = 2;
    d.f08 = 3;
    d.f0a = 2;
    d.f0c = 1;
    d.f0e = 2;
    d.f10 = 0;
    d.f12 = o->b->v;
    sub_02071ca4(0, &d);
    t = sub_02072158(0);
    o->tbl = t;
    o->res = t[o->a->v + *(s16 *)((u8 *)o->a + 8)] + 0x121;
}
