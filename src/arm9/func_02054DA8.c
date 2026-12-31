#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_02032d88(void);

s32 func_arm9_02054DA8(s32 a, s32 b)
{
    u8 *p = sub_02032d88();
    s16 r;
    if (p[0xb] == 0) {
        r = *(s16 *)(p + 0xc);
    } else if (p[0xb] == 1) {
        r = (b * *(s16 *)(p + 0xc)) / 100;
    }
    return r;
}
