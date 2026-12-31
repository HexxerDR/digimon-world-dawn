#include "types.h"
#include "ov09_k.h"

extern u8 g_0228F9E0[] __attribute__((aligned(4)));

u8 sub_0204e95c(s32, s32, s8);
u8 sub_0204f510(void *);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
s32 sub_0203d714(void *, s32);
void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void func_ov09_0228A050(u8 *p, s32 r1)
{
    u8 rec[0x30];
    u32 k = 0;
    s32 z = 0;
    u16 v = *(u16 *)(p + 0x54);
    if ((v & 1) == 0) {
        *(u16 *)(p + 0x54) = v | 1;
        (p + k)[0x56] = sub_0204e95c(0x97, -1, z);
        *(u16 *)(rec + 0) = 1;
        *(s32 *)(rec + 4) = 1;
        *(s32 *)(rec + 8) = 2;
        *(s8 *)(rec + 0xc) = *(s8 *)(p + k + 0x56);
        *(s32 *)(rec + 0x10) = 0x32;
        *(s32 *)(rec + 0x14) = 0x30;
        *(s32 *)(rec + 0x18) = 0xa;
        *(s32 *)(rec + 0x1c) = 8;
        *(u16 *)(rec + 0x22) = 0;
        *(u16 *)(rec + 0x20) = 0;
        *(u16 *)(rec + 0x24) = 0x30;
        *(u16 *)(rec + 0x26) = 0;
        *(u16 *)(rec + 0x28) = 0xffff;
        *(s32 *)(rec + 0x2c) = 0;
        (p + k)[0x66] = sub_0204f510(rec);
    }
    sub_0204fe74((p + k)[0x66], -1, -1, -1, -1, 0xFFFF);
    {
        s32 t = sub_0203d714(g_0228F9E0, r1);
        sub_02051724((p + k)[0x66], 1, 1, 8, 6, t, 0, 2, 0x80);
    }
}
