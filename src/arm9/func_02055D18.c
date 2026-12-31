#include "types.h"
#include "arm9_ca.h"

extern s32 g_arm9_0211E2EC[];

s32 func_arm9_02055D18(s32 a)
{
    u32 i;
    s32 j;
    s32 *p;
    i = 0;
    p = g_arm9_0211E2EC;
    do {
        j = 0;
        do {
            if (a == p[j]) {
                return *(s32 *)((u8 *)g_arm9_0211E2EC + i * 0x14);
            }
            j++;
        } while (j < 5);
        i++;
        p = (s32 *)((u8 *)p + 0x14);
    } while (i < 0x11);
    return a;
}
