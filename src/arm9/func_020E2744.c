#include "types.h"
#include "arm9_cb.h"

extern void sub_0204edbc(s32, s32, s8);
extern s32 sub_0204ef08(s32, s32, s32);

void func_arm9_020E2744(void)
{
    sub_0204edbc(4, -1, 0x1f);
    sub_0204edbc(5, -1, 0xf);
    sub_0204edbc(1, -1, 0xe);
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(4, -1, 0xf);
    sub_0204ef08(5, -1, 0xf);
    sub_0204ef08(1, -1, 0xe);
    sub_0204ef08(2, -1, 0xf);
}
