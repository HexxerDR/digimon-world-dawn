#include "types.h"
#include "ov14_p.h"

void func_ov14_022A57D0(u8 *p)
{
    P_Spr a;
    P_Spr b;
    s32 r;
    u32 u;

    *(s32 *)(p + 0x24) = 0;
    *(u16 *)(p + 0x1e) = 0;
    r = sub_020cd124();
    *(u16 *)(p + 0x1c) = 1;
    switch (r) {
    case 4:
        *(u16 *)(p + 0x1c) |= 0x10;
    case 3:
        *(u16 *)(p + 0x1c) |= 8;
    case 2:
        *(u16 *)(p + 0x1c) |= 4;
    case 1:
        *(u16 *)(p + 0x1c) |= 2;
    case 0:
    default:
        break;
    }
    *(u8 *)(p + 0x38) = sub_0204e95c(0xa0, -1, *(s8 *)(p + 0x20));

    a.h00 = 3;
    a.w04 = 1;
    a.w08 = 5;
    a.b0c = *(s8 *)(p + 0x38);
    a.w10 = 0;
    a.w14 = 0;
    a.w18 = 0x1f;
    a.w1c = 0xe;
    a.h20 = 0;
    a.h22 = 0;
    a.h24 = 0xffff;
    a.h26 = 0x120;
    a.h28 = 0xffff;
    a.w2c = 0;
    *(u8 *)(p + 0x39) = sub_0204f510(&a);

    b.h00 = 3;
    b.w04 = 0;
    b.w08 = 0;
    b.b0c = *(s8 *)(p + 0x38);
    b.w10 = 0;
    b.w14 = 0x16;
    b.w18 = 0x20;
    b.w1c = 4;
    b.h20 = 0;
    b.h22 = 0;
    b.h24 = 0xffff;
    b.h26 = 0x12;
    b.h28 = 0xffff;
    b.w2c = 0;
    *(u8 *)(p + 0x3a) = sub_0204f510(&b);

    *(s32 *)(p + 0x3c) = sub_020cf314(&g_022A73C8, 0x10, *(u8 *)(p + 0x21), 1);
    *(s16 *)(p + 0x4c) = 0;
    *(s16 *)(p + 0x4e) = 0;
    *(s16 *)(p + 0x50) = 0;
    r = sub_020c6d68(g_0218EA0C_P, 0x80, 4);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10_P) {
            u = g_0218EA10_P;
        }
        g_0218EA10_P = u;
    }
    *(s32 *)(p + 0x40) = r;
    sub_02007528((void *)r, 0, 0x80);
    *(u16 *)(p + 0x52) = *(u16 *)(p + 0x1e);
    *(s32 *)(p + 0x44) = sub_022a63e4(p);
    sub_022a65a4(p);
    sub_020cfd94(*(s32 *)(p + 0x3c), 5);
    sub_020cfd94(*(s32 *)(p + 0x3c), 6);
    if (*(s16 *)(p + 0x4c) > *(s32 *)(p + 0x44)) {
        *(s16 *)(p + 0x4c) = 0;
        *(s16 *)(p + 0x4e) = 0;
        *(s16 *)(p + 0x50) = 0;
    }
    sub_020cfd94(*(s32 *)(p + 0x3c), 3);
    sub_020cfd94(*(s32 *)(p + 0x3c), 4);
    sub_020cfec4(*(s32 *)(p + 0x3c), 3, *(s16 *)(p + 0x50) * 16 + 0x30, 0);
    sub_020cfec4(*(s32 *)(p + 0x3c), 4, *(s16 *)(p + 0x50) * 16 + 0x30, 0);
    sub_020cfec4(*(s32 *)(p + 0x3c), 7,
                 (s32)(96.0f * (float)*(s16 *)(p + 0x4e) / (float)(*(s32 *)(p + 0x44) - 6)) + 0x28, 0);
    sub_020cfd94(*(s32 *)(p + 0x3c), 7);
}
