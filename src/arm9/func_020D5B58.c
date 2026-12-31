#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8168[];

void func_arm9_020D5B58(void)
{
    ((void (*)(void))g_arm9_021F8168[1])();
}
