#include "types.h"

extern void sub_020075BC(u8 *a, void *b, s32 c);
extern void sub_02096940(u8 *a, u8 *b);
extern void sub_020969C8(u8 *a, u8 *b);

s32 func_arm9_02094860(u8 *base, s32 mode, u8 *p) {
    u8 *t;
    switch (mode) {
    case 2:
        t = base + 0x100;
        goto add0;
    case 1:
        t = base;
    add0:
        t += 0x100;
        goto tail0;
    case 0:
        t = base;
    tail0:
        p[0] = (u8)((u32)(t[0xe6] << 30) >> 30);
        sub_020075BC(t + 0x80, p + 2, 0x50);
        break;
    case 5:
        t = base + 0x100;
        goto add4;
    case 4:
        t = base;
    add4:
        t += 0x100;
        goto tail3;
    case 3:
        t = base;
    tail3:
        t += 0xd1;
        p[0] = 1;
        sub_020075BC(t, p + 2, 0x14);
        p[0x16] = 0;
        break;
    case 6:
        p[0] = 2;
        sub_02096940(base + 0x47c + base[0xd13] * 0xc0, p + 2);
        break;
    case 7:
        p[0] = 2;
        sub_020969C8(base + 0x47c + base[0xd13] * 0xc0, p + 2);
        break;
    case 8:
    case 9:
    default:
        break;
    }
    return p[0] != 0;
}



