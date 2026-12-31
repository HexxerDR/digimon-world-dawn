#include "types.h"
#include "arm9_ha.h"

s32 sub_020ce964(u16);

s32 func_arm9_020CDDD4(s32 a, s32 b)
{
    u8 *p = (u8 *)sub_020cdda0(a, b);
    if (b == 0) {
        return 0;
    }
    if (*(s32 *)p == 0) {
        return 0;
    }
    return sub_020ce964(*(u16 *)(p + 4));
}
