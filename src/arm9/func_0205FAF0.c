#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_02170F28[];

void func_arm9_0205FAF0(void) {
    s32 i = 0;
    do {
        g_arm9_02170F28[i] = -1;
        i = i + 1;
    } while (i < 4);
}
