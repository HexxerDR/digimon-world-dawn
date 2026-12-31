#include "types.h"
#include "arm9_ha.h"

extern u16 g_arm9_021F7C38[];
extern u8 g_arm9_021F7C24[];

void func_arm9_020CC888(u16 *src, s32 v)
{
    u8 i = 0;

    do {
        g_arm9_021F7C38[i] = src[i];
        i++;
    } while (i < 7);
    *(s32 *)(g_arm9_021F7C24 + 0x10) = v;
}
