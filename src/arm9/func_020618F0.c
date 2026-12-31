#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217A334[];
extern u8 g_arm9_0217A390[];

void func_arm9_020618F0(u32 a, u32 b)
{
    if (a >= 0x30 || (*(u32 *)(g_arm9_0217A334 + a * 0x130) & 1) == 0) {
        return;
    }
    *(u32 *)(g_arm9_0217A390 + a * 0x130) = b;
}