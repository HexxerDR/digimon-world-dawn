#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_020D9D34[];

u8 *sub_02082320(void *p, s32 n);

void func_arm9_02045C74(void)
{
    u32 *q;

    q = (u32 *)sub_02082320(g_arm9_020D9D34, 0x119);
    q[7] = 0;
    q[8] = 0;
}
