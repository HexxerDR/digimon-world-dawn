#include "types.h"
#include "arm9_cb.h"

extern u8 *g_arm9_021FA884;
extern u8 g_arm9_021FA828[];
extern void sub_020dd0f8(void *, void *);

s32 func_arm9_020DD630(u8 *p)
{
    u8 *g = g_arm9_021FA884;
    u32 ok = (g != 0);
    u8 t;
    if (!ok) {
        return 0;
    }
    t = p[2];
    if (t != 0 && t != 0xc) {
        return 0;
    }
    sub_020dd0f8(g_arm9_021FA828, g + 0x420);
    return 1;
}
