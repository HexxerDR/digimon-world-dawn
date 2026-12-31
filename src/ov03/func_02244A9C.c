#include "types.h"

// name in pokediamond's asm: ov13_02233F58 (template DWCi_SETTINGlSetWep, shape 0.94, used as a guide)

void sub_02007528(u8 *, s32, u8);
u8 sub_0224c8e8(u8 *, s32);
s32 sub_02244130(s32);
void sub_020075bc(void *, void *, s32);

extern u8 *data_02253B50;

void func_ov03_02244A9C(u8 *key)
{
    u8 length;
    s32 i;
    u8 *dest;

    sub_02007528(data_02253B50 + 0x480, 0, 0x10);
    length = sub_0224c8e8(key, 0x20);

    switch (length) {
    case 0:
    case 0xa:
    case 0x1a:
    case 0x20:
        data_02253B50[0x4e6] &= ~0xfc;
        dest = data_02253B50 + 0x480;
        for (i = 0; i < length; i += 2, dest++) {
            *dest = (sub_02244130(key[i]) << 4) + sub_02244130(key[i + 1]);
        }
        break;
    default:
        data_02253B50[0x4e6] = (data_02253B50[0x4e6] & ~0xfc) | 4;
        sub_020075bc(key, data_02253B50 + 0x480, 0x10);
        break;
    }

    switch (length) {
    case 0:
        data_02253B50[0x4e6] &= ~3;
        break;
    case 5:
    case 0xa:
        data_02253B50[0x4e6] = (data_02253B50[0x4e6] & ~3) | 1;
        break;
    case 0xd:
    case 0x1a:
        data_02253B50[0x4e6] = (data_02253B50[0x4e6] & ~3) | 2;
        break;
    default:
        data_02253B50[0x4e6] = (data_02253B50[0x4e6] & ~3) | 3;
        break;
    }
}
