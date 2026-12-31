#include "types.h"

extern s32 g_arm9_021F7C20;
extern s32 g_arm9_0212CDCC;

s32 func_arm9_020CA004(void) {
    if (g_arm9_021F7C20 != 0) {
        return -1;
    }
    return g_arm9_0212CDCC;
}
