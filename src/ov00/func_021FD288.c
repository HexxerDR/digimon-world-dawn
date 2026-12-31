#include "types.h"
#include "ov00_t.h"

extern void sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_0204fda8(u8, s32, s32, s32, s32, s32);
extern void sub_02050304(u8, s32, s16, s16);
extern void sub_021fd564(u8, s32);
extern void sub_021fd6e0(u8, s32);
extern void sub_021fdb34(u8, s32);
extern void sub_0204ff40(u8);

void func_ov00_021FD288(u8 a, s32 b, s32 c, s32 d)
{
    s32 i;
    sub_0204fbdc(a);
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0204fda8(a, -1, -1, -1, -1, 0xffff);
    sub_02050304(a, 0, 999, 999);
    sub_02050304(a, 1, 999, 999);
    for (i = 0; i < 4; i++) {
        sub_02050304(a, i + 2, 999, 999);
    }
    switch (c) {
    case 0:
        sub_021fd564(a, d);
        break;
    case 1:
        sub_021fd6e0(a, b);
        break;
    case 2:
        sub_021fdb34(a, b);
        break;
    }
    sub_0204ff40(a);
}
