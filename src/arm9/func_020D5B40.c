#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8168[];

void func_arm9_020D5B40(s32 a, s32 b, s32 c)
{
    ((void (*)(s32, s32, s32))g_arm9_021F8168[0])(a, b, c);
}
