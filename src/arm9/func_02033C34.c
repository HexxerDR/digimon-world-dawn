#include "types.h"
#include "arm9_j.h"
extern u32 g_arm9_0213A23C[];
u32 *func_arm9_02033C34(s32 idx) {
    if (idx < 0x41 || idx >= 0x1f5) { return g_arm9_0213A23C; } return g_arm9_0213A23C + idx;
}
