#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021FA8D0;

void func_arm9_020E6044(void)
{
    if (g_arm9_021FA8D0 != 0) {
        sub_020823e8(g_arm9_021FA8D0);
    }
}
