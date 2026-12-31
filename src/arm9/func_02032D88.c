#include "types.h"
#include "arm9_j.h"
extern u8 g_arm9_020EF3A8[];
u8 *func_arm9_02032D88(u32 idx) {
    if (idx < 0x56 || idx >= 0x8f) return 0;
    return g_arm9_020EF3A8 + (idx - 0x56) * 0x14;
}
