#include "types.h"

extern s32 g_arm9_0211E2EC[][5];

s32 func_arm9_02055CA0(s32 key)
{
    u32 i;
    s32 j;
    s32 k;
    for (i = 0; i < 0x11; i++) {
        for (j = 0; j < 5; j++) {
            if (key == g_arm9_0211E2EC[i][j]) {
                for (k = 0; k < 5; k++) {
                    if (g_arm9_0211E2EC[i][k] == -1) {
                        return k;
                    }
                }
                return k;
            }
        }
    }
    return -1;
}
