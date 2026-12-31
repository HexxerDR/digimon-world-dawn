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
} Desc022A0E84;

typedef struct {
    u8 pad[0x62];
    u8 h;
} Obj022A0E84;

u8 sub_0204f510(Desc022A0E84 *);

void func_ov07_022A0E84(Obj022A0E84 *o)
{
    Desc022A0E84 d;

    d.f00 = 0;
    d.f04 = 0x10;
    d.f08 = -0x2c;
    d.f0c = 1;
    d.f10 = 0;
    d.f14 = 0x12;
    d.f18 = 0x11;
    d.f1c = 0xe;
    d.f20 = 0;
    d.f22 = 0;
    d.f24 = 0xffff;
    d.f26 = 0xffff;
    d.f28 = 0xffff;
    d.f2c = 0;
    o->h = sub_0204f510(&d);
}
