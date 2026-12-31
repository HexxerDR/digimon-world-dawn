#include "types.h"

extern u8 *g_arm9_021F5010;
extern void sub_02007528(void *a, u8 b, s32 c);
extern void sub_020075BC(u8 *a, void *b, s32 c);

void func_arm9_02098050(s32 *p) {
    s32 v;
    if (g_arm9_021F5010 == 0) {
        sub_02007528(p, 0, 0x1c4);
    }
    sub_020075BC(g_arm9_021F5010 + 0x1008, p, 0x1c4);
    v = *p;
    if (v < 0x4e20 || v >= 0x7530) {
        *p = 0x5206;
    }
    v = *p;
    if (v >= 0x4e84) {
        *p = -v;
    }
}
