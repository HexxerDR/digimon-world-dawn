#include "types.h"

void sub_020b0964(s32, s32 *);

void func_arm9_020AFD84(u8 *self, s32 b, s32 c, s32 d)
{
    sub_020b0964(*(s32 *)(self + 4), &b);
    ((void (*)(u8 *, s32, s32, s32))*(u32 *)(self + 0x488))(self, 0, b, *(s32 *)(self + 0x494));
}
