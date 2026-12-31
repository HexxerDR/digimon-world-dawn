#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0213E2A0[];

u32 func_arm9_0203D40C(s32 i) {
    u32 base = g_arm9_0213E2A0[1];
    return base + ((u32 *)base)[i];
}
