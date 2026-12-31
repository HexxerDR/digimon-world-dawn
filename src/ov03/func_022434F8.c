#include "types.h"

extern u8 *data_02253B48;
extern u8 data_022500B0[];

void func_ov03_022434F8(s32 k, u8 *o)
{
    *(u16 *)o = *(u16 *)(data_02253B48 + 0x10);
    *(u16 *)(o + 4) = *(u16 *)o + 0xc;
    switch (k) {
    case 0:
        break;
    case 1:
        *(u16 *)(o + 2) = *(u16 *)(data_02253B48 + 0x12) + *(u8 *)(data_02253B48 + 0x1a);
        *(u16 *)(o + 6) = *(u16 *)(o + 2) + data_022500B0[*(u8 *)(data_02253B48 + 0x1b)];
        break;
    case 2:
        *(u16 *)(o + 2) = *(u16 *)(data_02253B48 + 0x12) - 0xd;
        *(u16 *)(o + 6) = *(u16 *)(data_02253B48 + 0x12);
        break;
    case 3:
        *(u16 *)(o + 2) = *(u16 *)(data_02253B48 + 0x12) + *(u8 *)(data_02253B48 + 0x19);
        *(u16 *)(o + 6) = *(u16 *)(o + 2) + 0xd;
        break;
    case 4:
        *(u16 *)(o + 2) = *(u16 *)(data_02253B48 + 0x12);
        *(u16 *)(o + 6) = *(u16 *)(o + 2) + *(u8 *)(data_02253B48 + 0x19);
        break;
    default:
        break;
    }
}
