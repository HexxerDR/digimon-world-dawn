#include "types.h"
#include "ov07_u.h"

typedef struct {
    u16 f00;
    u8 pad02[2];
    s32 f04;
    s32 f08;
    u8 f0c;
    u8 pad0d[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2a[2];
    s32 f2c;
} Desc022A0F4C;

typedef struct {
    u8 pad[0x60];
    u8 h;
} Obj022A0F4C;

u8 sub_0204f510(Desc022A0F4C *);

void func_ov07_022A0F4C(Obj022A0F4C *o)
{
    Desc022A0F4C d;

    d.f00 = 1;
    d.f04 = -0x20;
    d.f08 = 4;
    d.f0c = 1;
    d.f10 = 0x21;
    d.f14 = 0;
    d.f18 = 0x1f;
    d.f1c = 0x13;
    d.f20 = 0;
    d.f22 = 0;
    d.f24 = 0xffff;
    d.f26 = 0xffff;
    d.f28 = 0xffff;
    d.f2c = 0;
    o->h = sub_0204f510(&d);
}
