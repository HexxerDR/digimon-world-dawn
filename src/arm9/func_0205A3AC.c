#include "types.h"
#include "arm9_ca.h"

extern s8 g_0216FB6C[];

s32 func_arm9_0205A3AC(s32 v)
{
    s8 i = 0;
    s8 *p = g_0216FB6C;
    do {
        if (*p == v) {
            g_0216FB6C[i] = -1;
            return 1;
        }
        i++;
        p++;
    } while (i < 8);
    return 0;
}
