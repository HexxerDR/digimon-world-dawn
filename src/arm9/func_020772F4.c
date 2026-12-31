#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_02181C08[];

u8 func_arm9_020772F4(void)
{
    if (g_arm9_02181C08[0] == 1) {
        return 2;
    }
    if (g_arm9_02181C08[0] == -1) {
        return 3;
    }
    if (g_arm9_02181C08[1] == 0) {
        return 1;
    }
    return 0;
}
