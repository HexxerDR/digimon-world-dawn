#include "types.h"
#include "ov09_k.h"

extern u8 g_021357C8[];

u8 sub_0204e8d4(s32, s32, s8);
u8 sub_0204f510(void *, u16, s32, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
s32 sub_0203d67c(s32);
void sub_02051a04(u8, s32, u32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_ov09_0228A7D0(u8 *p)
{
    u8 rec[0x30];
    u32 i;
    u8 *b;
    u32 s;
    u16 v = *(u16 *)(p + 0x54);
    if ((v & 0x200) == 0) {
        *(u16 *)(p + 0x54) = v | 0x200;
        p[0x5f] = sub_0204e8d4(0xb2, -1, 0);
        *(u16 *)(rec + 0) = 0;
        *(s32 *)(rec + 4) = 5;
        *(s32 *)(rec + 8) = 7;
        *(s8 *)(rec + 0xc) = *(s8 *)(p + 0x5f);
        *(s32 *)(rec + 0x10) = 5;
        *(s32 *)(rec + 0x14) = 0x1d;
        *(s32 *)(rec + 0x18) = 0x16;
        *(s32 *)(rec + 0x1c) = 0xa;
        *(u16 *)(rec + 0x22) = 0;
        *(u16 *)(rec + 0x20) = 0;
        *(u16 *)(rec + 0x24) = 0xffff;
        *(u16 *)(rec + 0x26) = 0x1b8;
        *(u16 *)(rec + 0x28) = 0xffff;
        *(s32 *)(rec + 0x2c) = 0;
        p[0x6f] = sub_0204f510(rec, 0x1b8, 0xffff, 0xa);
    }
    sub_0204fe74(p[0x6f], -1, -1, -1, -1, 0xFFFF);
    i = 0;
    b = g_021357C8;
    s = 1;
    do {
        if (*(s32 *)(b + 0x3000 + 0xa34) != 0) {
            s32 res = sub_0203d67c(*(s32 *)(b + 0x3000 + 0xa34));
            sub_02051a04(p[0x6f], 6, s, 0xa, 2, res, (s & 0xffff) * 0x16 + 6, 0, 3, 2, 0);
        }
        i++;
        b += 0x78;
        s += 2;
    } while (i < 4);
}
