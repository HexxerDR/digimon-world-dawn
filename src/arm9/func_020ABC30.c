#include "types.h"

extern u8 g_arm9_0212AA60[];
extern s32 data_021F5A20;     /* num_local_ips (GameSpy qr2.c) */
extern s8 data_021F5A38[];
extern u8 g_arm9_0212AC4C[];

void *sub_0209ba14(s32);
s32 sub_020b1c18(void);
void sub_0201c6d0(void);
void sub_0201db78(void *, s32);
s32 sub_0201c69c(void);
void sub_020ab7b4(void);
void sub_0201c50c(void *, void *, s32);
s32 sub_020ab700(void *, s32, void *, s32);

s32 func_arm9_020ABC30(u8 **a, s32 b, s32 c, s32 d, s32 p5, s32 p6, s32 p7, s32 p8,
                       s32 p9, s32 p10, s32 p11, s32 p12, s32 p13, s32 p14)
{
    s32 i;
    s32 j;
    u8 *p;
    u8 loc[0x40];
    s32 r4v;
    s32 ret;

    if (a == 0) {
        p = g_arm9_0212AA60;
    } else {
        *a = sub_0209ba14(0x110);
        p = *a;
    }
    sub_020b1c18();
    sub_0201c6d0();
    sub_0201db78(p + 4, d);
    sub_0201db78(p + 0x44, p5);
    *(s32 *)(p + 0xc0) = c;
    *(s32 *)(p + 0xac) = 0;
    *(s32 *)(p + 0xb0) = 0;
    *(s32 *)p = b;
    *(s32 *)(p + 0xb8) = 1;
    *(s32 *)(p + 0x10c) = p14;
    *(s32 *)(p + 0x88) = p8;
    *(s32 *)(p + 0x8c) = p9;
    *(s32 *)(p + 0x90) = p10;
    *(s32 *)(p + 0x94) = p11;
    *(s32 *)(p + 0x98) = p12;
    *(s32 *)(p + 0x9c) = p13;
    *(s32 *)(p + 0xa0) = 0;
    *(s32 *)(p + 0xa4) = 0;
    *(s32 *)(p + 0xd4) = 0;
    *(s32 *)(p + 0xbc) = p6;
    *(s32 *)(p + 0xc4) = 0;
    *(s32 *)(p + 0xc8) = p7;
    *(s32 *)(p + 0x104) = 0;
    *(u16 *)(p + 0x108) = 0;
    *(s32 *)(p + 0xa8) = 0;
    *(s32 *)(p + 0xb4) = 0;
    for (i = 0; i < 4; i++) {
        s32 v = sub_0201c69c();
        (p + i)[0x84] = (u8)(v % 255);
    }
    for (j = 0; j < 10; j++) {
        ((s32 *)(p + 0xd8))[j] = -1;
    }
    *(s32 *)(p + 0x100) = 0;
    if (data_021F5A20 == 0) {
        sub_020ab7b4();
    }
    if (p6 != 0) {
        r4v = data_021F5A38[0];
        if (r4v == 0) {
            sub_0201c50c(loc, g_arm9_0212AC4C, d);
        }
        ret = sub_020ab700(r4v != 0 ? (void *)data_021F5A38 : (void *)loc, 0x6cfc, p + 0xcc, 0);
    } else {
        ret = 1;
    }
    return ret != 0 ? 0 : 3;
}
