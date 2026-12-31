#include "types.h"
#include "arm9_cb.h"

extern s32 *g_arm9_021FA878;

void func_arm9_020DC4A4(void)
{
    s32 *p = g_arm9_021FA878;
    u32 ok = (p != 0);

    if (!ok) {
        return;
    }
    p[1] = -1;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
}
