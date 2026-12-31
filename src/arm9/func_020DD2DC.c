#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021FA87C[];

void func_arm9_020DD2DC(void)
{
    s32 v = g_arm9_021FA87C[1];

    if (v == 0) {
        return;
    }
    sub_020823e8(v);
    g_arm9_021FA87C[1] = 0;
}
