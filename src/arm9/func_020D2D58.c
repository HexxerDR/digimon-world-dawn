#include "types.h"
#include "arm9_ha.h"

s32 sub_020d2d78(void);

s32 func_arm9_020D2D58(void)
{
    s32 v;
    v = sub_020d2d78();
    if (v != -1) {
        return sub_02030698(v);
    }
    return 0xFFFF;
}
