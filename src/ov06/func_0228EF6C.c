#include "types.h"
#include "ov06_s.h"

extern s16 g_022983a0[4][4];

s32 func_ov06_0228EF6C(s32 a)
{
    s32 i;
    if (a < 0 || a > 3) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (g_022983a0[a][i] == -1) {
            break;
        }
    }
    return i;
}
