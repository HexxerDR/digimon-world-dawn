#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_021357C8[];

void func_arm9_02032F4C(u32 *src) {
    s32 i;
    for (i = 0; i < 10; i++) {
        g_arm9_021357C8[0x98 + i] = src[i];
    }
}
