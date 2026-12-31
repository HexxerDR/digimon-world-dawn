#include "types.h"

extern u8 *g_arm9_021F5010;
extern void sub_02004ED4(u8 *p);

void func_arm9_02098134(void) {
    u8 *p = g_arm9_021F5010;
    if (*(s32 *)(p + 0x1384) == 0) {
        return;
    }
    sub_02004ED4(p + 0x1318);
}
