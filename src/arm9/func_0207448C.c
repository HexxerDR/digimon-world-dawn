#include "types.h"

extern s16 *g_arm9_0217EA3C[8]; /* the values that move */
extern s16 g_arm9_0217EA1C[8];  /* their steps */
extern s16 g_arm9_0217EA2C[8];  /* their targets */

s32 func_arm9_0207448C(s32 i)
{
    *g_arm9_0217EA3C[i] += g_arm9_0217EA1C[i];
    if (g_arm9_0217EA1C[i] > 0) {
        if (*g_arm9_0217EA3C[i] >= g_arm9_0217EA2C[i]) {
            *g_arm9_0217EA3C[i] = g_arm9_0217EA2C[i];
            return 1;
        }
    } else if (g_arm9_0217EA1C[i] < 0) {
        if (*g_arm9_0217EA3C[i] <= g_arm9_0217EA2C[i]) {
            *g_arm9_0217EA3C[i] = g_arm9_0217EA2C[i];
            return 1;
        }
    } else {
        *g_arm9_0217EA3C[i] = g_arm9_0217EA2C[i];
        return 1;
    }
    return 0;
}
