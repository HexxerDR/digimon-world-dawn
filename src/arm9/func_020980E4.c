#include "types.h"

extern u8 *g_arm9_021F5010;
extern void func_arm9_02005B98(u8 *p);
extern void sub_02005B28(u8 *p);

s32 func_arm9_020980E4(void) {
    u8 *g;
    s32 r4;
    g = g_arm9_021F5010;
    if (g == 0) {
        return 0x16;
    }
    func_arm9_02005B98(g + 0x13d8);
    g = g_arm9_021F5010;
    r4 = *(s32 *)(g + 0x1000 + 4);
    sub_02005B28(g + 0x13d8);
    return r4;
}
