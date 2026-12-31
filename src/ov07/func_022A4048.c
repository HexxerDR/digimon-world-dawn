#include "types.h"

extern s16 *g_022A4920[8]; /* the values that move */
extern s16 g_022A48A0[8];  /* their steps */
extern s16 g_022A48B0[8];  /* their targets */

s32 func_ov07_022A4048(s32 i)
{
    *g_022A4920[i] += g_022A48A0[i];
    if (g_022A48A0[i] > 0) {
        if (*g_022A4920[i] >= g_022A48B0[i]) {
            *g_022A4920[i] = g_022A48B0[i];
            return 1;
        }
    } else if (g_022A48A0[i] < 0) {
        if (*g_022A4920[i] <= g_022A48B0[i]) {
            *g_022A4920[i] = g_022A48B0[i];
            return 1;
        }
    } else {
        *g_022A4920[i] = g_022A48B0[i];
        return 1;
    }
    return 0;
}
