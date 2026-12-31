#include "types.h"

extern u8 *g_arm9_021F5004;

// template: DWCi_SBlGetState-like accessor (ov04_021EB720 in pokediamond asm)
u8 func_arm9_02093B38(void) {
    return g_arm9_021F5004[9];
}
