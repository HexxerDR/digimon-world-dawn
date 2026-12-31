#include "types.h"

extern s32 sub_0204cdb4(s32, s32, s32, s16, s16);

void func_arm9_0202E1BC(s32 a, s32 b, s32 c) {
    sub_0204cdb4(0, 0x100, a, b, c);
    sub_0204cdb4(0x100, 0x800, a, b, c);
    sub_0204cdb4(0x900, 0x100, a, b, c);
    sub_0204cdb4(0xa00, 0x800, a, b, c);
}

