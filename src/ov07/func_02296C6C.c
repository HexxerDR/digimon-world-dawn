#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 a;
    u8 pad;
    s16 b;
    s16 c;
    s16 pad2;
    s32 d;
    s16 e, f, g, h, i, j;
} Msg18;

typedef struct {
    u8 a;
    u8 pad;
    s16 b;
    s16 c;
    s16 d;
    s16 e, f, g, h, i, j;
} Msg14;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    s32 f0c;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 pad18[0xa];
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2a;
    u8 f2c;
    u8 pad2d[3];
} Desc02296C6C;

typedef struct {
    s32 *w0;
    u8 pad4[0x1c4 - 4];
} Sub02296C6C;

typedef struct {
    u8 pad[0x1c4];
    s32 *v;
} Sub2_02296C6C;

typedef struct {
    u8 pad0[0x24];
    Sub2_02296C6C *sub;
    u8 pad1[0x38 - 0x28];
    u8 *p38;
    u8 pad2[0x7f - 0x3c];
    u8 b7f;
    u8 pad80;
    u8 b81;
    u8 b82;
} Obj02296C6C;

void func_0206F0DC(s32, Msg18 *);
s32 sub_0205f804(s32, u8);
void sub_0206e700(s32, Msg14 *);
void sub_02007528(void *, u8, s32);
void sub_02069768(s32, Desc02296C6C *);

void func_ov07_02296C6C(Obj02296C6C *o)
{
    Msg14 n;
    Msg18 m;
    Desc02296C6C d;

    m.a = o->b82;
    m.b = 0;
    m.c = 0;
    m.d = (s32)o->sub->v;
    m.e = 5;
    m.f = 6;
    m.g = 2;
    m.h = 0xb1;
    m.i = 2;
    m.j = 0;
    func_0206F0DC(0, &m);
    n.d = sub_0205f804(*o->sub->v, *(s16 *)(o->p38 + 8));
    n.a = o->b81;
    n.b = 0;
    n.c = 0;
    n.e = 3;
    n.f = 4;
    n.g = 2;
    n.h = 1;
    n.i = 2;
    n.j = 0;
    sub_0206e700(0, &n);
    sub_02007528(&d, 0, 0x30);
    d.f0c = (s32)o->sub->v;
    d.f00 = o->b7f;
    d.f02 = 1;
    d.f04 = 5;
    d.f06 = 1;
    d.f08 = 1;
    d.f10 = 0;
    d.f12 = 1;
    d.f14 = 2;
    d.f16 = 0xe;
    d.f24 = 2;
    d.f26 = 0x50;
    d.f28 = 2;
    d.f2a = 1;
    d.f22 = 2;
    d.f2c = 1;
    sub_02069768(0, &d);
}
