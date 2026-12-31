#include "types.h"

s32 sub_02093bb0(s32);
void sub_02007478(s32, void *, s32);
u8 sub_02095448(u8 *);
u8 sub_020951a0(u8 *);
u8 sub_0209515c(u8 *);
u8 sub_02095350(u8 *);

u8 func_arm9_02095504(s32 mode)
{
    u8 *p;

    p = (u8 *)sub_02093bb0(0x10);
    switch (mode) {
    case 0:
        sub_02007478(0, p + 0x300, 0x144);
        p[0xd10] = sub_02095448(p);
        break;
    case 1:
        p[0xd10] = sub_020951a0(p);
        p[0xd0f] = sub_0209515c(p);
        break;
    case 2:
        sub_02007478(0, p + 0x300, 0x144);
        p[0xd0f] = 0;
        p[0xd10] = sub_02095350(p);
        break;
    }
    return p[0xd10];
}
