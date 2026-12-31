#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_0218A490[];

void func_arm9_0207E33C(void) {
    s32 i = 0;
    do {
        g_arm9_0218A490[i] = -1;
        i = i + 1;
    } while (i < 4);
}
