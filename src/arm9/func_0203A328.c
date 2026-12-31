#include "types.h"
#include "arm9_ca.h"

extern s32 sub_0204ef08(s32, s32, s32);
extern void sub_0204edbc(s32, s32, s8);

void func_arm9_0203A328(void)
{
    sub_0204ef08(1, 2, 0xf);
    sub_0204ef08(2, 3, 0xf);
    sub_0204ef08(4, 4, 0xf);
    sub_0204ef08(5, 5, 0xf);
    sub_0204edbc(2, 6, 0xf);
}
