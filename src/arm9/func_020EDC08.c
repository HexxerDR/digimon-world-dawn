#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021FA8EC;

void func_arm9_020EDC08(void)
{
    if (g_arm9_021FA8EC != 0) {
        sub_020823e8(g_arm9_021FA8EC);
    }
}
