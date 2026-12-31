#include "types.h"
#include "arm9_j.h"

extern s8 g_0216FB6C[];

s32 func_arm9_0205A3F8(s32 v)
{
    s32 i;
    s8 *p;
    i = 0;
    p = g_0216FB6C;
    do {
        if (*p == v) {
            return i;
        }
        i = (s8)(i + 1);
        p++;
    } while (i < 8);
    return -1;
}
