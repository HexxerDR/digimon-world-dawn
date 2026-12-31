#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021FA8E4[];

void func_arm9_020E92E4(void)
{
    if (g_arm9_021FA8E4[0] != 0) {
        sub_020823e8(g_arm9_021FA8E4[0]);
    }
}
