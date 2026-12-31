#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_02181C50[];

s32 func_arm9_0207A294(s32 v)
{
    s32 i = 0;
    do {
        if (v == g_arm9_02181C50[i]) {
            return i;
        }
        i++;
    } while (i < 4);
    return -1;
}
