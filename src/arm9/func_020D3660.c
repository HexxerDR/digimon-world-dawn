#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F814C[];

void func_arm9_020D3660(void)
{
    s32 *p;
    s32 v;
    p = (s32 *)sub_0208245c();
    v = p[12];
    g_arm9_021F814C[0] = 0;
    g_arm9_021F814C[1] = v;
}
