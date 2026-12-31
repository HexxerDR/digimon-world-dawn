#include "types.h"

extern u8 data_022AB9CC[];
extern u8 data_022ABE54[];

u32 func_ov13_022A7A2C(u32);
s32 sub_0203d528(s16);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_02051a04(u8, s32, s16, s32, s32, u32, u16, s32, s32, s32, s32);
void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);
void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, s32);
void sub_020cc81c(u16, s16, s16);

void func_ov13_022A7778(u8 *p, s32 a1)
{
    u16 i;
    s32 k;
    u8 *e;
    s32 j;
    s32 sb;
    s32 q;

    if (a1 == 0) {
        sub_0204fe74(p[0x94], -1, -1, -1, -1, 0xffff);
        for (i = 0; i < 5; i++) {
            j = 2 * i + 1;
            k = j * 0xe + 3;
            e = data_022AB9CC + i * 0xc;
            if (*(u16 *)(e + 4) != 0xffff) {
                if (*(u32 *)(e + 8) != 0) {
                    sb = 3;
                } else {
                    sb = (s32)func_ov13_022A7A2C(*(u16 *)(e + 4));
                }
                sub_02051a04(p[0x94], 3, (s16)j, 9, 2, sub_0203d528((s16)*(u16 *)(e + 4)), (u16)(k << 1), 0, 0xc, 2, 0);
                sub_020cc7e0((u16)(i + 0x19), 1);
                sub_020cc7b4((u16)(i + 0x19), sb);
            } else {
                sub_020cc7e0((u16)(i + 0x19), 0);
            }
        }
        return;
    }

    sub_0204fe74(p[0x95], -1, -1, -1, -1, 0xffff);
    k = 0;
    for (i = 0; i < 6; i++) {
        e = data_022ABE54 + (i + p[0xa6]) * 0xc;
        if (*(u16 *)(e + 4) != 0xffff) {
            if (*(u32 *)(e + 8) != 0) {
                sb = 3;
            } else {
                sb = (s32)func_ov13_022A7A2C(*(u16 *)(e + 4));
            }
            e = data_022ABE54 + (i + p[0xa6]) * 0xc;
            sub_02051724(p[0x95], 3, (s16)(2 * i + 1), 9, 2, sub_0203d528((s16)*(u16 *)(e + 4)), (u16)(k << 1), 2, 0x80);
            k += 0xa;
            sub_020cc7e0((u16)(i + 0x1e), 1);
            sub_020cc7b4((u16)(i + 0x1e), sb);
        } else {
            sub_020cc7e0((u16)(i + 0x1e), 0);
        }
    }

    if (p[0xa7] != 0) {
        sub_020cc7e0(0x24, 1);
        q = (s32)0x64 / (s32)p[0xa7];
        sub_020cc81c(0x24, 0xf0, (s16)((u16)(q * p[0xa6]) + 0x28));
    }
    sub_020cc7e0(0x25, 1);
    sub_020cc7b4(0x25, 1);
}
