#include "types.h"
#include "arm9_j.h"

extern s16 g_021359E0[];

s32 func_arm9_02033958(s16 v)
{
    g_021359E0[0x20] = v;
    if (g_021359E0[0x20] < 0) {
        g_021359E0[0x20] = 0;
    } else if (g_021359E0[0x20] > 0x3e7) {
        g_021359E0[0x20] = 0x3e7;
    }
    return g_021359E0[0x20];
}
