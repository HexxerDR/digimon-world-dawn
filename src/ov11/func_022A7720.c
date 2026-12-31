#include "types.h"
#include "ov11_y.h"

s32 sub_0207a944(u16, s16, s32, u16, u16);
s32 sub_020774a4(s32, void *);

void func_ov11_022A7720(u8 *obj)
{
    struct {
        u16 f00;
        u16 f02;
        s16 f04;
        u16 f06;
        u16 f08;
        u16 f0a;
        u16 f0c;
        s32 f10;
        u16 f14;
        s16 f16;
    } s;

    *(s32 *)(obj + 0x60) = sub_0207a944(0x15c, 0, 0, 5, 0);
    s.f00 = *(s16 *)(*(u8 **)(obj + 0x30) + 2);
    s.f02 = *(s16 *)(*(u8 **)(obj + 0x30) + 0xc);
    s.f04 = *(s16 *)(*(u8 **)(obj + 0x30) + 6) + *(s16 *)(*(u8 **)(obj + 0x30) + 0xc);
    s.f06 = 0xe8;
    s.f08 = 0x10;
    s.f0a = 0x10;
    s.f0c = 0x80;
    s.f10 = *(s32 *)(obj + 0x60);
    s.f14 = 0;
    s.f16 = -8;
    *(s32 *)(obj + 0x38) = sub_020774a4(0, &s);
}
