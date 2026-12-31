#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02176A34[];
extern u8 g_arm9_02176A90[];

void func_arm9_02061924(u32 a, u32 b)
{
    if (a >= 0x30 || (*(u32 *)(g_arm9_02176A34 + a * 0x130) & 1) == 0) {
        return;
    }
    *(u32 *)(g_arm9_02176A90 + a * 0x130) = b;
}