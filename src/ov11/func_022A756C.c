#include "types.h"
#include "ov11_y.h"

void sub_0204f510(void *);

void func_ov11_022A756C(s32 a0, s32 a1)
{
    struct {
        u16 f00;
        s32 f04;
        s32 f08;
        u8 f0c;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1c;
        u16 f20;
        u16 f22;
        u16 f24;
        u16 f26;
        u16 f28;
        s32 f2c;
    } s;

    s.f00 = 0;
    s.f04 = a0;
    s.f08 = a1;
    s.f0c = 0;
    s.f10 = 0x11;
    s.f14 = 0x1c;
    s.f18 = 0x1a;
    s.f1c = 4;
    s.f20 = 0;
    s.f22 = 0;
    s.f24 = 0xffff;
    s.f26 = 0xffff;
    s.f28 = 0xffff;
    s.f2c = 0;
    sub_0204f510(&s);
}
