#include "types.h"
#include "arm9_ca.h"

extern s32 g_arm9_02169A18[];
extern s32 g_arm9_02169A58[];

s32 func_arm9_0204F8FC(s32 a, u32 flag)
{
    s32 *t;
    s32 v;
    s32 i;

    if (flag & 1) {
        t = g_arm9_02169A18;
    } else {
        t = g_arm9_02169A58;
    }
    i = 15;
    do {
        if (t[i] != 0) break;
        i--;
    } while (i >= 0);
    v = t[i];
    if (i < 15) {
        t[i + 1] = v + a * 2;
    }
    return v;
}
