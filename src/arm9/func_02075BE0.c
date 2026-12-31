#include "types.h"
#include "arm9_cb.h"

extern s8 g_arm9_02181004[];
void sub_02075928(u8, u8);

s32 func_arm9_02075BE0(u16 *p)
{
    s8 c = g_arm9_02181004[2];
    sub_02075928(c, p[1] >> 8);
    g_arm9_02181004[2] = g_arm9_02181004[2] - 1;
    if (g_arm9_02181004[2] < 0) {
        g_arm9_02181004[2] = 0;
    }
    return c;
}
