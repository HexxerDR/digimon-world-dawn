#include "types.h"

extern s32 sub_0204cd5c(s32, s32, s32, s16, s16);

void func_arm9_0202E110(s32 a, s32 b, s32 c) {
    sub_0204cd5c(0, 0x100, a, b, c);
    sub_0204cd5c(0x100, 0x800, a, b, c);
    sub_0204cd5c(0x900, 0x100, a, b, c);
    sub_0204cd5c(0xa00, 0x800, a, b, c);
}
