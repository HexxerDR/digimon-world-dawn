#include "types.h"

extern s32 sub_02081b40();
extern s32 sub_02080b9c();
extern u16 g_arm9_02126F94[];
extern u8 data_021EDB70[];

void func_arm9_02081BDC(s32 x, s32 y, u8 *p)
{
    u16 attr;
    u8 c;

    if (x < 0) {
        return;
    }
    if (x >= 0x20) {
        return;
    }
    if (y < 0) {
        return;
    }
    if (y >= 0x18) {
        return;
    }
    if (sub_02081b40() & 0x100) {
        s32 q = sub_02080b9c() / 30;
        if (q & 1) {
            return;
        }
    }
    c = *p;
    if (c == 0) {
        return;
    }
    attr = ((u32)g_arm9_02126F94[0] << 24) >> 12;
    do {
        ((u16 (*)[32])data_021EDB70)[y][x] = (u16)(c | attr);
        x = (s16)(x + 1);
        if (x >= 0x20) {
            return;
        }
        p++;
        c = *p;
    } while (c != 0);
}

