#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02135A50[];

s32 func_arm9_02032B4C(s32 i) {
    if (i < 0) return 0;
    if (i >= 0x28) return 0;
    return (s32)g_arm9_02135A50 + i * 0x164;
}
