#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_02134BE0[];

u32 func_arm9_0202E9D0(void) {
    u32 v = g_arm9_02134BE0[0xe44 / 4];
    do {
        do {
            v++;
        } while (v == 0);
    } while (v >= 0xffff0000u);
    g_arm9_02134BE0[0xe44 / 4] = v;    return v;
}
