#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_021F81A0[];
extern s32 g_arm9_021F8198[];

void func_arm9_020D9AD8(u8 *p)
{
    if (p == 0) {
        sub_02007528(g_arm9_021F81A0, 0, 0x30);
        g_arm9_021F8198[2] = 0;
        return;
    }
    sub_020075bc(p, g_arm9_021F81A0, 0x30);
    g_arm9_021F8198[2] = 1;
}
