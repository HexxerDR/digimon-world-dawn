#include "types.h"
#include "arm9_ca.h"

s32 func_arm9_02032A5C(u8 *a, s32 b, s32 c)
{
    s32 *p = (s32 *)sub_02032db8(*(s32 *)(a + 4));
    if (*p == b && sub_020326c0(a, (u8 *)(p + 4) + c * 8) != 0) {
        return 1;
    }
    return 0;
}
