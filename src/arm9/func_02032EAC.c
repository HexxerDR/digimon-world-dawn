#include "types.h"
#include "arm9_ca.h"

extern u32 g_arm9_021357C8[];

u32 func_arm9_02032EAC(s32 idx)
{
    s32 i;
    s32 k;
    if (idx > 2) return 0;
    i = 0;
    k = 0;
    do {
        u32 v = g_arm9_021357C8[i + 0x98];
        if (v != 0) {
            if (idx == k) return v;
            k++;
        }
        i++;
    } while (i < 5);
    return 0;
}
