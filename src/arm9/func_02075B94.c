#include "types.h"
#include "arm9_cb.h"

extern void sub_020758cc(u8, u8);
extern s8 g_arm9_02181004;

s32 func_arm9_02075B94(u16 *p)
{
    s8 c = g_arm9_02181004;

    sub_020758cc(c, p[1] >> 8);
    g_arm9_02181004 = g_arm9_02181004 - 1;
    if (g_arm9_02181004 < 0) {
        g_arm9_02181004 = 0;
    }
    return c;
}
