#include "types.h"

extern u8 *g_arm9_021F5010;
extern u8 data_0212962C[];
extern void sub_020996A4(s32 a);

void func_arm9_02098174(void) {
    u8 *g;
    s32 v;
    void (*fn)(void *, void *, s32);
    g = g_arm9_021F5010;
    if (g == 0) {
        return;
    }
    v = *(s32 *)(g + 0x1000 + 0x314);
    fn = *(void (**)(void *, void *, s32))(g + 0x1000 + 0x210);
    if (v != 0) {
        sub_020996A4(v);
    }
    fn(data_0212962C, g_arm9_021F5010, 0);
    g_arm9_021F5010 = 0;
}
