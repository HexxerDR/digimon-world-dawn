#include "types.h"
#include "arm9_j.h"

extern u8 *func_arm9_02032E70(s32);

s32 func_arm9_02054E08(s32 a, s32 b)
{
    u8 *p;
    s32 x;
    p = func_arm9_02032E70(a);
    if (p[5] == 0) {
        return *(s16 *)(p + 6);
    }
    x = b * *(s16 *)(p + 6);
    return x / 100;
}
