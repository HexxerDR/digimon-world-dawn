#include "types.h"
#include "arm9_cb.h"


extern u8 *g_arm9_021FA884 __attribute__((aligned(4)));

s32 func_arm9_020DDD0C(void)
{
    u8 *o = g_arm9_021FA884;
    u32 ok = (o != 0);
    s32 r;
    if (!ok) {
        r = 0;
    } else {
        r = -*(s32 *)(o + 0x122c);
    }
    return r;
}
