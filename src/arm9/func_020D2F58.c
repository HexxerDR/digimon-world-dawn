#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8148;

void func_arm9_020D2F58(void)
{
    if (g_arm9_021F8148 != 0) {
        sub_020823e8(g_arm9_021F8148);
    }
}
