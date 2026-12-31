#include "types.h"
#include "arm9_j.h"
extern u8 g_arm9_0213D300[] __attribute__((aligned(4)));

void func_arm9_020344E4(void)
{
    s32 i;
    for (i = 0; i < 0x28; i++) {
        g_arm9_0213D300[i] = 0;
    }
}
