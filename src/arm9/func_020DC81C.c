#include "types.h"
#include "arm9_ha.h"

extern s32 *g_arm9_021FA878;

u8 func_arm9_020DC81C(void)
{
    u8 *p = (u8 *)g_arm9_021FA878;
    u32 ok = (p != 0);
    if (ok == 0) { return 0; }
    return p[0x30];
}
