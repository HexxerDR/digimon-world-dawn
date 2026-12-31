#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0214AFF8[];

s32 func_arm9_0203E58C(s32 v)
{
    s32 i = 0;
    u32 *t = (u32 *)g_arm9_0214AFF8[7];
    for (;;) {
        if (v == (s32)t[i]) break;
        i++;
    }
    return i;
}
