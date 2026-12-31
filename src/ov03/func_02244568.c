#include "types.h"

// name in pokediamond's asm: ov13_02233A24 (the 0.89 template is an unrelated function, not used)

void sub_02007528(u8 *, s32, u8);
void sub_020075bc(void *, void *, s32);
void sub_02244680(void);

extern u8 *data_02253B50;

void func_ov03_02244568(u8 *a0)
{
    u8 *r5;
    s32 i;
    u8 *p;
    u8 *q;
    s32 r4;

    r5 = data_02253B50 + 0x400;

    sub_02007528(r5, 0, 0xef);
    sub_020075bc(a0, r5 + 0x40, 0x20);

    switch (*(s32 *)(a0 + 0x20)) {
    case 1:
        r5[0xe6] = (r5[0xe6] & ~3) | 1;
        r4 = 5;
        break;
    case 2:
        r5[0xe6] = (r5[0xe6] & ~3) | 2;
        r4 = 0xd;
        break;
    case 3:
        r5[0xe6] = (r5[0xe6] & ~3) | 3;
        r4 = 0x10;
        break;
    default:
        r5[0xe6] &= ~3;
        r4 = 0;
        break;
    }

    r5[0xe6] &= ~0xfc;
    q = r5 + 0x80;
    p = a0 + 0x28;
    for (i = 0; i < 4; i++) {
        sub_020075bc(p, q, r4);
        q += 0x10;
        p += 0x20;
    }

    r5[0xe7] = 2;
    sub_02007528(r5 + 0xf0, 0, 4);
    r5[0xf5] = 1;
    r5[0xf6] = 1;
    sub_02244680();
}
