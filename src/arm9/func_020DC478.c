#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021FA878;

void func_arm9_020DC478(void)
{
    if (g_arm9_021FA878 == 0) {
        return;
    }
    sub_020dbe10();
    g_arm9_021FA878 = 0;
}
