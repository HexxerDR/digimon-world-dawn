#include "types.h"
#include "arm9_ha.h"

s32 sub_02096ea8(u8 *);

s32 func_arm9_020DC928(u8 *p)
{
    s32 r;

    if (sub_020dc860(p) == 0) {
        sub_020dc86c((s32)p, 0);
    }
    r = sub_02096ea8(p);
    return r == 1;
}
