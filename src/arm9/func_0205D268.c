#include "types.h"
#include "arm9_cb.h"

extern void sub_0204edbc(s32, s32, s8);
extern s32 sub_0204ef08(s32, s32, s32);

void func_arm9_0205D268(void)
{
    sub_0204edbc(1, 3, 0xf);
    sub_0204edbc(2, 5, 0xf);
    sub_0204edbc(4, 7, 0xf);
    sub_0204edbc(5, 9, 0xf);
    sub_0204ef08(1, 2, 0xf);
    sub_0204ef08(2, 4, 0xf);
    sub_0204ef08(4, 6, 0xf);
    sub_0204ef08(5, 8, 0xf);
}
