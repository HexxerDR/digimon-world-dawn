#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_020F547C[];

s32 func_arm9_02032E4C(u32 idx) {
    if (idx >= 0x205) return 0;
    return (s32)g_arm9_020F547C + idx * 0x1C;
}
