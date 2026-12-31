#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216FD60[];

u8 *func_arm9_02059764(s32 i) {
    return g_arm9_0216FD60 + i * 0x220;
}
