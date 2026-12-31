#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_02134BE0[];

u32 func_arm9_02033918(s32 add) {
    u32 v = g_arm9_02134BE0[0xe2c / 4] + add;
    g_arm9_02134BE0[0xe2c / 4] = v;
    if (v > 0xf423f) {
        g_arm9_02134BE0[0xe2c / 4] = 0xf423f;
    }
    return g_arm9_02134BE0[0xe2c / 4];
}
