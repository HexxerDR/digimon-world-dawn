#include "types.h"
#include "ov09_k.h"

u8 sub_02032d88(u16);
u8 sub_0204e95c(s32, s32, s8);
u8 sub_0204f510(void *, u16, s32, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
s32 sub_0203d528(s16);
s32 sub_0203d5d0(s16);
void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);
void sub_020cc7e0(u16, s32);
void sub_0228e5d0_u8(u8, u8 *, u16);

void func_ov09_0228E35C(u8 *p, u16 arg)
{
    u8 bits[8];
    u8 rec[0x30];
    u8 *q;
    u16 v;
    q = (u8 *)sub_02032d88(arg);
    v = *(u16 *)(p + 0x54);
    if ((v & 0x20) == 0) {
        *(u16 *)(p + 0x54) = v | 0x20;
        p[0x5b] = sub_0204e95c(0x66, -1, 3);
        *(u16 *)(rec + 0) = 1;
        *(s32 *)(rec + 4) = 0x10;
        *(s32 *)(rec + 8) = 4;
        *(s8 *)(rec + 0xc) = *(s8 *)(p + 0x5b);
        *(s32 *)(rec + 0x10) = 0;
        *(s32 *)(rec + 0x14) = 0;
        *(s32 *)(rec + 0x18) = 0xf;
        *(s32 *)(rec + 0x1c) = 0x10;
        *(u16 *)(rec + 0x22) = 0;
        *(u16 *)(rec + 0x20) = 0;
        *(u16 *)(rec + 0x24) = 0x168;
        *(u16 *)(rec + 0x26) = 0;
        *(u16 *)(rec + 0x28) = 0xffff;
        *(s32 *)(rec + 0x2c) = 0;
        p[0x6b] = sub_0204f510(rec, 0xffff, 0x168, 0xf);
    }
    sub_0204fe74(p[0x6b], -1, -1, -1, -1, 0xFFFF);
    sub_02051724(p[0x6b], 1, 1, 0xa, 2, sub_0203d528((s16)arg), 0, 2, 0x80);
    sub_02051724(p[0x6b], 1, 5, 0xd, 8, sub_0203d5d0((s16)arg), 0x14, 2, 0x80);
    sub_020cc7e0(0xf, 1);
    sub_020cc7e0(0x10, 1);
    bits[0] = (*(u32 *)(q + 0x10) << 3) >> 31;
    bits[1] = (*(u32 *)(q + 0x10) << 4) >> 31;
    bits[2] = (*(u32 *)(q + 0x10) << 5) >> 31;
    bits[3] = (*(u32 *)(q + 0x10) << 6) >> 31;
    bits[4] = (*(u32 *)(q + 0x10) << 7) >> 31;
    sub_0228e5d0_u8(*(u32 *)(q + 0x10) >> 31, bits, 4);
}
