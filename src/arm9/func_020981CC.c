#include "types.h"

extern u8 *g_arm9_021F5010;
extern void func_arm9_02005B98(u8 *p);
extern void sub_02005B28(u8 *p);
extern void func_arm9_02099C98(u8 *self);
extern void sub_02004ED4(u8 *p);

void func_arm9_020981CC(void) {
    u8 *g;
    u8 *v;
    g = g_arm9_021F5010;
    if (g == 0) {
        return;
    }
    func_arm9_02005B98(g + 0x13d8);
    g = g_arm9_021F5010;
    *(s32 *)(g + 0x1000 + 0x3f0) = 1;
    sub_02005B28(g_arm9_021F5010 + 0x13d8);
    g = g_arm9_021F5010;
    v = *(u8 **)(g + 0x1000 + 0x314);
    if (v != 0) {
        func_arm9_02099C98(v);
    }
    g = g_arm9_021F5010;
    if (*(s32 *)(g + 0x1000 + 0x384) == 0) {
        return;
    }
    sub_02004ED4(g + 0x1318);
}
