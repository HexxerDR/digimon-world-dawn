#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216FB74[];

s32 func_arm9_02059778(s32 idx) {
    u8 v = g_arm9_0216FB74[idx];
    if (v == 0) {
        return 0;
    }
    if (v == 2) {
        g_arm9_0216FB74[idx] = 0;
    }
    return 1;
}
