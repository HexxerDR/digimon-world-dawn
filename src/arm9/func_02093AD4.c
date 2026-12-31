#include "types.h"

extern u8 *g_arm9_021F5004;
extern s32 sub_02093AC4(s32);

void func_arm9_02093AD4(s32 a) {
    u8 *p;
    u8 v = sub_02093AC4(a);
    p = g_arm9_021F5004;
    p[0x17] = v;
}
