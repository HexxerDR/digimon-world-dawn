#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02176A34[];
extern u8 g_arm9_02176A10[];

u8 *func_arm9_02062370(u32 idx)
{
    if (idx >= 0x30) {
        return 0;
    }
    if ((*(u32 *)(g_arm9_02176A34 + idx * 0x130) & 1) != 0) {
        return g_arm9_02176A10 + idx * 0x130;
    }
    return 0;
}
