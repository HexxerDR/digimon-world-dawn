#include "types.h"

extern s32 sub_0204cd00(s32, s32, s32, s16, s16);

void func_arm9_0202E088(s32 a, s32 b, s32 c)
{
    sub_0204cd00(0, 0x100, a, b, c);
    sub_0204cd00(0x900, 0x100, a, b, c);
    sub_0204cd00(0xa00, 0x800, a, b, c);
}

