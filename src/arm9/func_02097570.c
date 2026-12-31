#include "types.h"

extern u8 *g_arm9_021F5010;
extern void func_arm9_02005B98(u8 *p);
extern void sub_02005B28(u8 *p);

void func_arm9_02097570(s32 v) {
    u8 *g;
    g = g_arm9_021F5010;
    func_arm9_02005B98(g + 0x13d8);
    g = g_arm9_021F5010;
    *(s32 *)(g + 0x1000 + 4) = v;
    g = g_arm9_021F5010;
    sub_02005B28(g + 0x13d8);
}
