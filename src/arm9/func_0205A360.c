#include "types.h"
#include "arm9_ca.h"

extern s8 g_0216FB6C[];

s32 func_arm9_0205A360(s8 v)
{
    s8 i = 0;
    s8 *p = g_0216FB6C;
    do {
        if (*p == -1) {
            g_0216FB6C[i] = v;
            return i;
        }
        i++;
        p++;
    } while (i < 8);
    return -1;
}
