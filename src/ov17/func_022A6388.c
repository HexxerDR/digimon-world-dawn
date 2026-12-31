#include "types.h"
#include "ov17_e.h"

s32 sub_02032ba4(s32);
s32 sub_0203d720(s16);
s32 sub_0204fbdc(s32);
void sub_02051724(s32, s32, s16, s8, s32, s32, u16, u16, u16);
void sub_0203d86c(s32, s32, u8 *, s32);
s32 sub_02062338(s32);
s32 sub_02030714(s32);
void sub_02050368(s32, s32, s32);

void func_ov17_022A6388(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u8 buf[32];
    s32 base;
    s32 dat;
    s32 ptr;
    base = sub_02032ba4(b);
    if (d == 0) {
        d = sub_0203d720((s16)b);
    }
    dat = sub_0204fbdc(a);
    sub_02051724(a, 1, 3, 8, 2, d, 0, 1, 0);
    sub_0203d86c(c, 2, buf, 0);
    sub_02051724(a, 8, 2, 2, 1, (s32)buf, 0x10, 5, 2);
    ptr = sub_02062338(e);
    *(s16 *)(ptr + 2) = *(s16 *)(dat + 0xe) * 8 + 0x10;
    *(s16 *)(ptr + 6) = *(s16 *)(dat + 0x10) * 8 + 0x14;
    sub_02050368(a, 0, sub_02030714(b) + 0x12);
    sub_02050368(a, 1, *(u8 *)(base + 3));
}
