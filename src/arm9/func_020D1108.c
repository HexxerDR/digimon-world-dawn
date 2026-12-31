#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D1108(s32 flag, u16 b, s16 c, s16 d, u16 e)
{
    if (flag != 0) {
        sub_02060560(b, c, d, e);
        return;
    }
    sub_02060a74(b, c, d, e);
}
