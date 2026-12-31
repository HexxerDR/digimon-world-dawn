#include "types.h"
#include "arm9_d.h"

extern void sub_02007528(void *, s32, s32);
extern void sub_020075bc(s32, void *, s32);
extern u8 *g_arm9_021FA888;

void func_arm9_020DF0DC(s32 a, s32 b, s32 n)
{
    u32 ok = g_arm9_021FA888 != 0;

    if (!ok) {
        return;
    }
    if (n < 0) {
        return;
    }
    if (n > 0x40) {
        return;
    }
    sub_02007528(g_arm9_021FA888 + 0x40, 0, 0x40);
    if (n <= 0) {
        return;
    }
    sub_020075bc(b, g_arm9_021FA888 + 0x40, n);
}
