#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8160;

void func_arm9_020D4A44(void)
{
    if (g_arm9_021F8160 != 0) {
        sub_020823e8(g_arm9_021F8160);
    }
}
