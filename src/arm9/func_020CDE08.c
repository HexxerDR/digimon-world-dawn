#include "types.h"
#include "arm9_ha.h"

s32 sub_020ce934(u16);

s32 func_arm9_020CDE08(s32 a, s32 b)
{
    u8 *p = (u8 *)sub_020cdda0(a, b);
    if (b == 0) {
        return -1;
    }
    if (*(s32 *)p == 0) {
        return -1;
    }
    return sub_020ce934(*(u16 *)(p + 4));
}
