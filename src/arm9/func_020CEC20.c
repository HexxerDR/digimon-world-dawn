#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020CEC20(s32 a)
{
    if (a < 0 || a >= 0x520) {
        return -1;
    }
    return (a & 0xff00) >> 8;
}
