#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8168[];

void func_arm9_020D5B70(s32 a)
{
    ((void (*)(s32))g_arm9_021F8168[2])(a);
}
