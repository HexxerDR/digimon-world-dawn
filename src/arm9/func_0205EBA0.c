#include "types.h"
#include "arm9_cb.h"

extern s32 sub_0203d800_r(s32);
extern void sub_02051724_r(u8, s32, s32, s32, s32, void *, s32, s32, u16);

void func_arm9_0205EBA0(s32 a, u8 b, s16 c, s16 d, u16 e, s32 f, u16 g)
{
    sub_0204fe74(b, c, d, 8, 2, 0);
    if (a == 0xff) {
        sub_0204ff40(b);
        return;
    }
    sub_02051724_r(b, c, d, 8, 2, (void *)sub_0203d800_r(a), e + 1 + 0x10000, 2, g | 0x80);
}

