#include "types.h"

s32 func_arm9_020C7EA4(u8 *p);

s32 func_arm9_020C7CC4(u8 *p)
{
    s32 r = func_arm9_020C7EA4(p);
    if (r != 0)
    {
        *(s32 *)(p + 0xc) = 0;
        return r;
    }
    return r;
}
