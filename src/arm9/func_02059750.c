#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216FB80[];

u8 *func_arm9_02059750(s32 i) {
    return g_arm9_0216FB80 + i * 0x28;
}
