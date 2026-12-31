#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D13F8(s32 flag, u8 *b, s32 c, s32 d, u16 e)
{
    if (flag != 0) {
        sub_0207f158(b, c, d, e);
        return;
    }
    sub_0207f194(b, c, d, e);
}
