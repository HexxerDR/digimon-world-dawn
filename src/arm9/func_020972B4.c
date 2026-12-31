#include "types.h"

void func_arm9_020048EC(s32, s32, void *, s32, u8);
extern u8 g_arm9_02129514[];

void func_arm9_020972B4(s32 a0, u8 a1, s32 a2) {
    func_arm9_020048EC(a2, 0xd, g_arm9_02129514, a0, a1);
}
