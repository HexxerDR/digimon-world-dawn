#include "types.h"
#include "ov09_k.h"

extern u8 g_02139CFE[] __attribute__((aligned(4)));
extern u8 g_02139CFC[];
extern u8 g_0228F9E0[];

u8 sub_0204e8d4(s32, s32, s8);
u8 sub_0204f510(void *);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
s32 sub_0203d714(void *, s32);
void sub_0203d86c(s32, s32, void *, s32);
void sub_02051a04(u8, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

void func_ov09_0228E7A8(u8 *p, u32 id)
{
    u8 rec[0x30];
    u8 buf[0x14];
    u32 k = 0xe;
    u32 i;
    s32 z = 0;
    s32 val;
    u16 x;
    u32 o;
    s32 res;
    u16 v = *(u16 *)(p + 0x54);
    if ((v & 0x4000) == 0) {
        *(u16 *)(p + 0x54) = v | 0x4000;
        (p + k)[0x56] = sub_0204e8d4(0xb2, -1, z);
        *(u16 *)(rec + 0) = 0;
        *(s32 *)(rec + 4) = 0x10;
        *(s32 *)(rec + 8) = 0x13;
        *(s8 *)(rec + 0xc) = *(s8 *)(p + k + 0x56);
        *(s32 *)(rec + 0x10) = 0x10;
        *(s32 *)(rec + 0x14) = 5;
        *(s32 *)(rec + 0x18) = 0xe;
        *(s32 *)(rec + 0x1c) = 4;
        *(u16 *)(rec + 0x22) = 0;
        *(u16 *)(rec + 0x20) = 0;
        *(u16 *)(rec + 0x24) = 0xffff;
        *(u16 *)(rec + 0x26) = 0x14;
        *(u16 *)(rec + 0x28) = 0xffff;
        *(s32 *)(rec + 0x2c) = 0;
        (p + k)[0x66] = sub_0204f510(rec);
    }
    sub_0204fe74((p + k)[0x66], -1, -1, -1, -1, 0xFFFF);
    val = 0;
    for (i = 0; i < 0x39; i++) {
        o = i << 3;
        if (id == *(u16 *)(g_02139CFC + o)) {
            val = *(s16 *)(g_02139CFE + o);
        }
    }
    x = 0;
    res = sub_0203d714(g_0228F9E0, 0x23);
    sub_02051a04((p + k)[0x66], 1, 1, 4, 2, res, x, 0, 3, 2, 8);
    x += 8;
    sub_0203d86c(val, 3, buf, 0);
    *(u16 *)(buf + 6) = 0xffff;
    sub_02051a04((p + k)[0x66], 8, 1, 4, 2, (s32)buf, x, 0, 3, 2, 8);
}
