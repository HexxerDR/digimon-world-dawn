#include "types.h"
#include "arm9_ha.h"

extern u32 g_arm9_0212F364[];
extern u8 g_arm9_0212F3D0[];

u32 func_arm9_020DA278(u32 i)
{
    if (i < 0x1b) {
        return g_arm9_0212F364[i];
    }
    return (u32)g_arm9_0212F3D0;
}
