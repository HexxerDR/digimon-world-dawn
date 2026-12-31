#include "types.h"
#include "arm9_ca.h"

extern u32 g_arm9_021357C8[];

s32 func_arm9_02032F74(void)
{
    s32 i;
    s32 n;

    n = i = 0;
    for (; i < 5; i++) {
        if (g_arm9_021357C8[0x98 + i] != 0) {
            n++;
        }
    }
    if (n >= 3) {
        for (; i < 8; i++) {
            if (g_arm9_021357C8[0x98 + i] == 0) {
                return i;
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (g_arm9_021357C8[0x98 + i] == 0) {
                return i;
            }
        }
    }
    return -1;
}
