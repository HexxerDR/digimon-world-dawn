#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0216C104[];

void func_arm9_02053E34(u32 *src) {
    s32 i = 0;
    do {
        g_arm9_0216C104[i] = *src;
        i = i + 1;
        src = src + 1;
    } while (i < 5);
}
