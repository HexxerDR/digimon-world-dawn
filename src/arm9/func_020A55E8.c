#include "types.h"

extern u8 data_021F527C[];
extern u8 data_021F52A0[];
extern u8 g_arm9_0212A9FC[];
extern u8 g_arm9_0212AA08[];
extern u8 g_arm9_0212A938[];

u8 *sub_0209FE30(void);
void sub_020a5580(u8 *, s32, u8, u8);
void func_arm9_020048EC(s32, s32, void *, s32, s32);
s32 sub_020ad284(s32);
s32 sub_020ad39c(s32, s32, s32, void *, s32, void *, s32);

s32 func_arm9_020A55E8(u8 *obj)
{
    u8 buf[0x1a4];
    s32 n;
    s32 i;
    u8 *tab;
    u8 *q;
    s32 r;
    u32 v5;
    s32 g;

    buf[0x100] = 8;
    buf[0x101] = 10;
    buf[0x102] = 0x32;
    buf[0x103] = 0x33;
    buf[0x104] = 0x34;
    buf[0x105] = 0x35;
    buf[0x106] = 0x36;
    v5 = (u32)obj;
    n = 7;

    if (*(u8 *)(sub_0209FE30() + 0x15) == 0 || *(u8 *)(sub_0209FE30() + 0x15) == 1) {
        q = buf + 0x107;
        tab = data_021F52A0;
        for (i = 0; i < 0x9a; i++, tab += 0xc) {
            u8 c = *tab;
            if (c != 0) {
                *q++ = c;
                n++;
            }
        }
    }

    switch (*(s32 *)(sub_0209FE30() + 0x1a0)) {
    case 3:
        if (*(s32 *)(sub_0209FE30() + 0x208) == 0) {
            u8 *pa = sub_0209FE30();
            u8 *pb = sub_0209FE30();
            u8 *pc = sub_0209FE30();
            s32 w1 = *(volatile s32 *)(pa + 0x200);
            u8 w2 = *(volatile u8 *)(pb + 0x16);
            u8 w3 = *(volatile u8 *)(pc + 0x15);
            sub_020a5580(buf, w1, w2, w3);
            g = *(s32 *)data_021F527C;
            if (g != 0) {
                func_arm9_020048EC((s32)buf, 0x100, g_arm9_0212A9FC, (s32)buf, g);
            }
            break;
        }
        v5 = *(u32 *)(sub_0209FE30() + 0x208);
    case 2:
    case 4:
    case 5:
        func_arm9_020048EC((s32)buf, 0x100, g_arm9_0212AA08, (s32)g_arm9_0212A938, v5);
        *(u32 *)(sub_0209FE30() + 0x204) = v5;
        break;
    default:
        break;
    }
    sub_020ad284(*(s32 *)(sub_0209FE30() + 0xe4));

    for (i = 0; i < 5; i++) {
        r = sub_020ad39c(*(s32 *)(sub_0209FE30() + 0xe4), 1, 0, buf + 0x100, n, buf, 6);
        if (r == 0) {
            return r;
        }
        if (r != 2) {
            return r;
        }
    }
    return r;
}
