#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_02134984[];

u32 func_arm9_02029D8C(void) {
    return g_arm9_02134984[4] & 0xFFFF;
}
