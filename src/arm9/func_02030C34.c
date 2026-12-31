#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_021357C8[];

s32 func_arm9_02030C34(void) {
    s32 i = 0;
    s32 n = 0;
    do {
        u32 v = g_arm9_021357C8[i + 0x260 / 4];
        i++;
        if (v != 0) {
            n++;
        }
    } while (i < 10);
    return n;
}
