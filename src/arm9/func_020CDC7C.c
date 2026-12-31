#include "types.h"
#include "arm9_cb.h"

extern u32 sub_02030c10(s32);

s32 func_arm9_020CDC7C(s32 *p)
{
    s32 i;

    if (p == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        s32 h = p[i + 0x14];
        if (h == 0) {
            break;
        }
        if (sub_02030c10(h) & 2) {
            return 1;
        }
    }
    return 0;
}
