#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_02124C88[];

u32 func_arm9_0205ADF0(s32 idx) {
    if (idx >= 0x11E) return 0;
    return g_arm9_02124C88[idx];
}
