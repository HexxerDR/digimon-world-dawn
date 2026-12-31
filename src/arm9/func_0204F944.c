#include "types.h"
#include "arm9_ca.h"

extern s32 g_arm9_02169A18[];
extern s32 g_arm9_02169A58[];

void func_arm9_0204F944(s32 a, u32 b)
{
    s32 *t; s32 x;
    s32 i;
    s32 j;
    if (b & 1) {
        t = g_arm9_02169A18;
    } else {
        t = g_arm9_02169A58;
    }
    for (i = 0; i < 16; i++) {
        x = t[i]; if (x != a) continue;
        j = i + 1;
        for (; j < 16; j++) {
            t[j] = 0;
        }
        return;
    }
}
