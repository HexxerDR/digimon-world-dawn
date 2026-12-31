#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_02033F00(s32 *a, s32 *b, s32 *c)
{
    s32 t = ((s32 *)g_arm9_02134BE0)[0xe34 / 4];

    if (c != 0) {
        *c = (t % 3840) / 64;
    }
    if (b != 0) {
        *b = (t % 230400) / 3840;
    }
    if (a != 0) {
        *a = t / 230400;
    }
    return t;
}
